/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#if defined(CPPTEST_USE_RS232_UNIX_COMMUNICATION) || \
    defined(CPPTEST_USE_RS232_WIN_COMMUNICATION) || \
    defined(CPPTEST_USE_ITM_COMMUNICATION) || \
    defined(CPPTEST_USE_RS232_STM32F103ZE_COMMUNICATION) || \
    defined(CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION) || \
    defined(USE_CUSTOM_SERIAL_COMMUNICATION_CHANNEL)

#include "cpptest_transport.h"

#include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */

#include CPPTEST_stdio
#include CPPTEST_stdlib
#include CPPTEST_string
#include CPPTEST_math
#ifndef errno
#include CPPTEST_errno
#endif

#if defined(CPPTEST_SOLARIS) || defined(CPPTEST_LINUX)
#include <unistd.h>
#endif

#include "CppTestTransportRS232Common.h"


/* define */

#if CPPTEST_RS232_IO_NOT_THREAD_SAFE
#  define CPPTEST_LOCK_DECLARE_FIELD_RS232(a) CPPTEST_LOCK_DECLARE_FIELD(a)
#  define CPPTEST_LOCK_INIT_RS232(a) CPPTEST_LOCK_INIT(a)
#  define CPPTEST_LOCK_DESTROY_RS232(a) CPPTEST_LOCK_DESTROY(a)
#  define CPPTEST_LOCK_RS232(a) CPPTEST_LOCK(a)
#  define CPPTEST_UNLOCK_RS232(a) CPPTEST_UNLOCK(a)
#else
#  define CPPTEST_LOCK_DECLARE_FIELD_RS232(a)
#  define CPPTEST_LOCK_INIT_RS232(a)
#  define CPPTEST_LOCK_DESTROY_RS232(a)
#  define CPPTEST_LOCK_RS232(a)
#  define CPPTEST_UNLOCK_RS232(a)
#endif

#define ACK_POS      0
#define STX_POS      0
#define CHNL_ID_POS  1
#define COUNT_POS    2
#define DATA_POS     3
#define CHK_SUM_POS  3
#define ETX_POS      4
#define FRAME_SIZE   5
#define ONE_HOUR     3600000 /* One hour on milisecond */
#define NO_ACK_SLEEP 100 /* Waiting 100 ms if we didn't get ACK */


/***********************************
*
*   Static declarations
*
***********************************/

/* handle to the serial port being used */

static CppTestStreamParameters _streamParameters;
static char _errorText[255] = "Unknown error!";

static int sendOnePack(int id, unsigned char *b1, unsigned char *b2, int count);
static int rsInitSerial(void);
static int rsUninitSerial(void);

#if CPPTEST_RS232_SAFE_MODE
static unsigned char rsCheckSum(unsigned char *buff, CppTest_SizeType size);
#endif

char *localGetErrorText(void)
{
    return _errorText;
}

/****************************************************************************
 *
 * TestLog and CoverageLog streams
 *
 ****************************************************************************/
#define STREAM_DESCRIPTOR int

struct CppTestStreamImpl
{
    STREAM_DESCRIPTOR id;
    /* Lock to synchronize rs232 access */
    CPPTEST_LOCK_DECLARE_FIELD_RS232(rs232Lock)
};

static CppTestStream _testLogStream;
static CppTestStream _coverageLogStream;


#if CPPTEST_RS232_SAFE_MODE
static unsigned char rsCheckSum(unsigned char *buff, CppTest_SizeType size)
{
    CppTest_SizeType i = 0;
    unsigned char check = 255; 

    for(i=0; i<size; i++) {
        check ^= buff[i];
    }
    return check;
}
#endif

static int sendOnePack(int id, unsigned char *b1, unsigned char *b2, int count) 
{
    int res = 0;
#if CPPTEST_RS232_SAFE_MODE
    unsigned char res_c = 0;
    int i = 0;
#endif
    int status = 0;
    int is_ok = 0;

    if(count <= 0) {
        return 0;
    }
   
    is_ok = 0; 
#if CPPTEST_RS232_SAFE_MODE
    for(i=0;i<MAX_SEND_ATTEMPTS;i++) {
#endif
        cpptestMemset(b1, 0, MAX_BUF_SIZE-1);
        b1[STX_POS] = STX;
        b1[CHNL_ID_POS] = (unsigned char)id;
        b1[COUNT_POS] = (unsigned char)count;
        cpptestMemCpy(b1+DATA_POS, b2, count);
#if CPPTEST_RS232_SAFE_MODE    
        b1[count+CHK_SUM_POS] = rsCheckSum(b2, count);
#else
        b1[count+CHK_SUM_POS] = 0; /* In the raw mode checksum is not compute */
#endif        
        b1[count+ETX_POS] = ETX;
        res = count+FRAME_SIZE;
        status = localRsSendInternalStr(&_streamParameters, b1, &res);
        if (status != RS_OK) {
            return status;
        }
#if CPPTEST_RS232_SAFE_MODE
        res_c = 1;
        status = localRsRecvInternalByte(&_streamParameters, b1, &res_c);
        if (status != RS_OK) {
            return status;
        }

        if(b1[ACK_POS] == ACK) {
            is_ok = 1;
            break;
        }
        localFlushInternalRS(&_streamParameters);
        CPPTEST_WARN("Not ACK, repeat");
        localRsSleep(NO_ACK_SLEEP); /* 0.1 second */
    }
#else
    is_ok = 1;
#endif        

    return (is_ok ? RS_OK: RS_ERROR);
}

static int rsInitSerial(void)
{
    int res = localRsInitInternalSerial(&_streamParameters);
    if(res != RS_OK) {
        return res;
    }
    return cpptestStartTransmission();

} /* rsInitSerial() */

static int rsUninitSerial(void)
{
    cpptestEndTransmission();
    localFlushInternalRS(&_streamParameters);
    return localRsUninitInternalSerial(&_streamParameters);
} /* rsUninitSerial() */

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

/**
 * Initializes RS232 communication stream.
 *
 * @param stream initialized stream.
 * @param streamId id of stream
 * @return 1 if success, otherwise 0
 */
static int initializeRS232Stream(CppTestStream* stream, int streamId)
{
    stream->id = streamId;

    CPPTEST_LOCK_INIT_RS232(stream->rs232Lock)
    return 1;
}


void cpptestInitializeStreams(void)
{
    char *c_tmp = NULL;
    int is_init = 0;

    if (cpptestIsTestLogEnabled()) {
        if (initializeRS232Stream(&_testLogStream, 1)) {
            cpptestSetTestLogStream(&_testLogStream);
            is_init = 1;
        }
        else {
            CPPTEST_FATAL(_errorText); 
            cpptestSetTestLogStream(NULL);
        }
    }
    if (cpptestIsCoverageLogEnabled()) {
        if (initializeRS232Stream(&_coverageLogStream, 2)) {
            is_init = 1;
            cpptestSetCoverageLogStream(&_coverageLogStream);
        }
        else {
            cpptestSetCoverageLogStream(NULL);
        }
    }
    if(is_init) {
#if  !defined(CPPTEST_USE_ITM_COMMUNICATION) && !defined(CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION)
        c_tmp = (char *)cpptestGetProperty("rs232par.port");
        if(c_tmp) {
            strncpy(_streamParameters.serial_device, c_tmp, 15);
        }
        else {
            CPPTEST_FATAL("RS232 port not set!"); 
            cpptestSetCoverageLogStream(NULL);
            cpptestSetTestLogStream(NULL);
            CPPTEST_EXIT(-1);
        }
        c_tmp = (char *)cpptestGetProperty("rs232par.baud_rate");
        if(c_tmp) {
            _streamParameters.baud_rate = atoi(c_tmp);
        }
        else {
            CPPTEST_FATAL("RS232 speed not set!"); 
            cpptestSetCoverageLogStream(NULL);
            cpptestSetTestLogStream(NULL);
            CPPTEST_EXIT(-1);
        }
        c_tmp = (char *)cpptestGetProperty("rs232par.byte_size");
        if(c_tmp) {
            _streamParameters.byte_size = atoi(c_tmp);
        }
        else {
            CPPTEST_FATAL("RS232 byte size not set!"); 
            cpptestSetCoverageLogStream(NULL);
            cpptestSetTestLogStream(NULL);
            CPPTEST_EXIT(-1);
        }
        c_tmp = (char *)cpptestGetProperty("rs232par.parity");
        if(c_tmp) {
            localSetParity(&_streamParameters.parity, c_tmp);
        }
        else {
            CPPTEST_FATAL("RS232 parity not set!"); 
            cpptestSetCoverageLogStream(NULL);
            cpptestSetTestLogStream(NULL);
            CPPTEST_EXIT(-1);
        }
        c_tmp = (char *)cpptestGetProperty("rs232par.stop_bit");
        if(c_tmp) {
            localSetStop(&_streamParameters.stop_bit, atoi(c_tmp));
        }
        else {
            CPPTEST_FATAL("RS232 stop bit not set!"); 
            cpptestSetCoverageLogStream(NULL);
            cpptestSetTestLogStream(NULL);
            CPPTEST_EXIT(-1);
        }
        c_tmp = (char *)cpptestGetProperty("rs232par.timeout");
        if(c_tmp) {
            _streamParameters.max_timeout = atoi(c_tmp)*MS_FACTOR;
        }
        else {
            _streamParameters.max_timeout = ONE_HOUR; /* 1h */
        }

        _streamParameters.timeout = 0;

#endif /* !defined(CPPTEST_USE_ITM_COMMUNICATION) && !defined(CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION) */
        if(rsInitSerial() != RS_OK) {
            CPPTEST_FATAL(_errorText); 
            cpptestSetCoverageLogStream(NULL);
            cpptestSetTestLogStream(NULL);
            CPPTEST_EXIT(-1);
        }
    }
}

int cpptestStartTransmission(void)
{
    unsigned char c = ENQ;
    unsigned char res = 1;
    int status = 0;

    CPPTEST_LOG("Enter startTransmission");
    status = localRsSendInternalByte(&_streamParameters, c, &res);
    if (status != RS_OK) {
        sprintf(_errorText, "Send byte problem!");
        return status;
    }

#if CPPTEST_RS232_SAFE_MODE
    res = 1;
    status = localRsRecvInternalByte(&_streamParameters, &c, &res);
    if (status != RS_OK) {
        sprintf(_errorText, "Receive byte problem!");
        return status;
    }

    if(c != ACK) {
        sprintf(_errorText, "No ACK (%d). Probably listener not ready!", c);
        return RS_ERROR;
    }
#endif    
    CPPTEST_LOG("Transmission started OK");

    return RS_OK;
}

/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/


static void finalizeRS232Stream(CppTestStream* stream)
{
    CPPTEST_LOCK_RS232(stream->rs232Lock)
    stream->id = 0;

    CPPTEST_UNLOCK_RS232(stream->rs232Lock)
    CPPTEST_LOCK_DESTROY_RS232(stream->rs232Lock)
}

void cpptestFinalizeStreams(void)
{

    if (cpptestIsTestLogEnabled() && _testLogStream.id) { 
        finalizeRS232Stream(&_testLogStream);
        cpptestSetTestLogStream(NULL);
    }
    if (cpptestIsCoverageLogEnabled() && _coverageLogStream.id) {
        finalizeRS232Stream(&_coverageLogStream);
        cpptestSetCoverageLogStream(NULL);
    }
    rsUninitSerial();
}

int cpptestEndTransmission(void) 
{
    unsigned char c = EOT;
    unsigned char res = 1;
    int status = 0;

    res = 1;
    status = localRsSendInternalByte(&_streamParameters, c, &res);
#ifdef CPPTEST_USE_ITM_COMMUNICATION /* Workaround for problem with flushing last byte on uVision4 ITM comm */
    status = localRsSendInternalByte(&_streamParameters, c, &res);
#endif

    if (status != RS_OK) {
        sprintf(_errorText, "Send byte problem!");
        return status;
    }
#if CPPTEST_RS232_SAFE_MODE
    res = 1;
    status = localRsRecvInternalByte(&_streamParameters, &c, &res);
    if (status != RS_OK) {
        sprintf(_errorText, "Receive byte problem!");
        return -1;
    }
    if(c != ACK) {
        sprintf(_errorText, "No ACK (%d). Probably listener not ready!", c);
        return RS_ERROR;
    }
#endif    
    CPPTEST_LOG("Transmission ended OK");
    return RS_OK;
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/


int cpptestSendByte(CppTestStream* stream, char data)
{
    return cpptestSendData(stream, &data, 1);
}

int cpptestSendData(CppTestStream* stream, const char* data, unsigned size)
{
    unsigned fullPacketsNo = 0;
    unsigned restPacketLen = 0;
    int i = 0;
    int status = 0;
    unsigned char *buff = NULL;

    if(!stream) {
        return 1;
    } 
   
    if(size <= 0) {
        return 1;
    }

    CPPTEST_LOCK_RS232(stream->rs232Lock)

    buff = (unsigned char *)localInternalMalloc(MAX_BUF_SIZE);
    fullPacketsNo = size / (MAX_PACKET_SIZE);
    restPacketLen = size % (MAX_PACKET_SIZE);

    if(!buff) {
        CPPTEST_FATAL("Memory allocation problem");
        cpptestSetCoverageLogStream(NULL);
        cpptestSetTestLogStream(NULL);
        rsUninitSerial();
        CPPTEST_UNLOCK_RS232(stream->rs232Lock)
        CPPTEST_EXIT(-1);
    }
 
    for (i = 0; i < (int)fullPacketsNo; ++i) {
        status = sendOnePack(stream->id, buff, (unsigned char *)data, MAX_PACKET_SIZE);
        if(status != RS_OK) { 
            localInternalFree(buff);
            if(status == RS_TIMEOUT) {
                CPPTEST_FATAL("Timeout exceded..."); 
            }
            else {
                CPPTEST_FATAL(_errorText); 
            }
            cpptestSetCoverageLogStream(NULL);
            cpptestSetTestLogStream(NULL);
            rsUninitSerial();
            CPPTEST_UNLOCK_RS232(stream->rs232Lock)
            CPPTEST_EXIT(status);
        }

        data += MAX_PACKET_SIZE;
    }
   
    status = sendOnePack(stream->id, buff, (unsigned char *)data, restPacketLen);
    localInternalFree(buff);
    if(status != RS_OK) {
        if(status == RS_TIMEOUT) {
            CPPTEST_FATAL("Timeout exceded..."); 
        }
        else {
            CPPTEST_FATAL(_errorText); 
        }
        cpptestSetCoverageLogStream(NULL);
        cpptestSetTestLogStream(NULL);
        rsUninitSerial();
        CPPTEST_UNLOCK_RS232(stream->rs232Lock)
        CPPTEST_EXIT(status);
    }
    CPPTEST_UNLOCK_RS232(stream->rs232Lock)
    return status;
}

int cpptestFlushData(CppTestStream* stream)
{
    return 1;
}

#else

/* External declaration to avoid compilation warnings */

void  CppTestTransportRS232_Common_ExternalDeclaration(void);

#endif
