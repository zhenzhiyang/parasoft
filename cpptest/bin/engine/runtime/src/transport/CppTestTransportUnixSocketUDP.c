/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_UNIX_SOCKET_UDP_COMMUNICATION

/**
* Experimental implementation of the UDP communication channel.
**/

#  include "cpptest_common.h"
#  include "cpptest_transport.h"

#  include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */

#  include CPPTEST_stdlib
#  include CPPTEST_string


#  ifdef CPPTEST_VXWORKS
#    include <sockLib.h>
#    include <hostLib.h>
#  endif

#include <stdio.h>

#  include <sys/types.h>
#  include <sys/socket.h>
#  include <netinet/in.h>
#  include <netdb.h>
#  include <unistd.h>
#  include <arpa/inet.h>


#  if CPPTEST_SOCKET_IO_NOT_THREAD_SAFE
#    define CPPTEST_LOCK_DECLARE_FIELD_SOCKET(a) CPPTEST_LOCK_DECLARE_FIELD(a)
#    define CPPTEST_LOCK_INIT_SOCKET(a) CPPTEST_LOCK_INIT(a)
#    define CPPTEST_LOCK_DESTROY_SOCKET(a) CPPTEST_LOCK_DESTROY(a)
#    define CPPTEST_LOCK_SOCKET(a) CPPTEST_LOCK(a)
#    define CPPTEST_UNLOCK_SOCKET(a) CPPTEST_UNLOCK(a)
#  else
#    define CPPTEST_LOCK_DECLARE_FIELD_SOCKET(a)
#    define CPPTEST_LOCK_INIT_SOCKET(a)
#    define CPPTEST_LOCK_DESTROY_SOCKET(a)
#    define CPPTEST_LOCK_SOCKET(a)
#    define CPPTEST_UNLOCK_SOCKET(a)
#  endif

/****************************************************************************
 *
 * Definition of CppTestStreamImpl
 *
 ****************************************************************************/

#define STREAM_DESCRIPTOR int

#  define STREAM_DESCRIPTOR int
#  define INVALID_SOCKET -1
#  define NORM_MESG_ID 0
#  define LAST_MESG_ID 4321
#  define ENDIAN_MESG_ID 8765
#  define BUFFER_SIZE 1024U  //as set in socket listener
#  define MESG_SIZE (BUFFER_SIZE - 100U)

void intToByteArray(unsigned inputValue, char output[]);
int writeToBuff(CppTestStream* stream, unsigned inputValue, int pos, char outputBuff[]);
int writeMesgToBuff(const char* message, int pos, char outputBuff[], unsigned size);
int prepareMessage(CppTestStream* stream, int sequenceNumber, const char * message, int msgID, char outBuff[], unsigned size);

struct CppTestStreamImpl
{
    STREAM_DESCRIPTOR socket;
    int msgSequenceNumber;
    char* buff;
    char* tmpBuff;
    struct sockaddr_in server_addr;
    /* Lock to synchronize socket access access */
    CPPTEST_LOCK_DECLARE_FIELD_SOCKET(socketLock)
};

/****************************************************************************
 *
 * TestLog and CoverageLog streams
 *
 ****************************************************************************/

static CppTestStream _testLogStream;
static CppTestStream _coverageLogStream;


/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

/**
 * Initializes socket communication.
 *
 * @param stream initialized stream.
 * @param host name of the receiver host
 * @param port numer of the receiver port
 * @return 1 if success, otherwise 0
 */
static int initializeSocketStream(CppTestStream* stream, const char* hostName, int portNo)
{
    /* structures to describe socket connection */
    struct sockaddr_in server_addr;
#if CPPTEST_GETHOSTBYNAME_ENABLED
    struct hostent* server = 0;
#endif

    STREAM_DESCRIPTOR sock = -1;
    int pos = 0;
    int receiveResult;
    int senderAddrSize;

    printf("Initializing UDP communication...\n");

    /* Get socket file descriptor from system */
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    printf("Sending to:\n");
    printf("Host name: %s\n", hostName);
    printf("Port number: %d\n", portNo);
    printf("Socket number: %d\n", sock);
    if (sock < 0) {
        return 0;
    }


    /* server initialization by name, IP addresses handled as well */
#if CPPTEST_GETHOSTBYNAME_ENABLED
    server = gethostbyaddr(hostName, 4, AF_INET);
    if (NULL == server) {
        return 0;
    }
#endif

    /* server description structure initialization */
    cpptestMemset((char *) &(stream->server_addr), 0, sizeof(stream->server_addr));
    stream->server_addr.sin_family = AF_INET;
    stream->server_addr.sin_port = htons(portNo);
#if CPPTEST_GETHOSTBYNAME_ENABLED
    cpptestMemCpy((char *)&server_addr.sin_addr.s_addr,
                  (char *)server->h_addr,
                  server->h_length);
#else
#if defined(CPPTEST_DCC_VXWORKS) && defined(CERT)
    stream->server_addr.sin_addr.s_addr = inet_addr((char *)hostName);
#  else
    stream->server_addr.sin_addr.s_addr = inet_addr(hostName);
#  endif
#endif

    stream->socket = sock;
    stream->msgSequenceNumber = 1;
    CPPTEST_LOCK_INIT_SOCKET(stream->socketLock)



    stream->buff = (char *)cpptestAlloc(BUFFER_SIZE);
    if (stream->buff) {
        printf("UDP initialized!\n");
    } else {
        printf("Not enough memory. Please check memory and/or linker configuration\n");
    }
    stream->tmpBuff = (char *) cpptestAlloc(4);

    /* Send first datagram to determine endiannes of the platform */
    CPPTEST_LOCK_SOCKET(stream->socketLock)

    pos = prepareMessage(stream, (stream->msgSequenceNumber)++, "Transmission start.", ENDIAN_MESG_ID, stream->buff, 19);
    sendto(stream->socket, stream->buff, pos, 0, (struct sockaddr *) &(stream->server_addr), sizeof(stream->server_addr));
    senderAddrSize = sizeof(stream->server_addr);
    receiveResult = recvfrom(stream->socket, stream->buff, 20, 0, (struct sockaddr *) &(stream->server_addr), &senderAddrSize);

    CPPTEST_UNLOCK_SOCKET(stream->socketLock)
    return 1;
}


void cpptestInitializeStreams(void)
{
    if (cpptestIsTestLogEnabled()) {
        const char* hostName = cpptestGetProperty("testlog.host");
        int portNo = (int)cpptestGetIntProperty("testlog.port");
        if (initializeSocketStream(&_testLogStream, hostName, portNo)) {
            cpptestSetTestLogStream(&_testLogStream);
        }
    }
    if (cpptestIsCoverageLogEnabled()) {
        const char* hostName = cpptestGetPropertyEx("covlog.host", CPPTEST_COVERAGE_LOG_HOST);
        int portNo = cpptestGetIntPropertyEx("covlog.port", CPPTEST_COVERAGE_LOG_PORT);
        if (initializeSocketStream(&_coverageLogStream, hostName, portNo)) {
            cpptestSetCoverageLogStream(&_coverageLogStream);
        }
    }
}

/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/


static void finalizeSocketStream(CppTestStream* stream)
{
    int pos = 0;
    CPPTEST_LOCK_SOCKET(stream->socketLock)

    pos = prepareMessage(stream, (stream->msgSequenceNumber)++, "End of transmission", LAST_MESG_ID, stream->buff, 19);
    sendto(stream->socket, stream->buff, pos, 0, (struct sockaddr *) &(stream->server_addr), sizeof(stream->server_addr));

    close(stream->socket);
    stream->socket = 0;

    cpptestFree(stream->buff);
    cpptestFree(stream->tmpBuff);

    CPPTEST_UNLOCK_SOCKET(stream->socketLock)
    CPPTEST_LOCK_DESTROY_SOCKET(stream->socketLock)
    printf("\n Done!\n");
}

void cpptestFinalizeStreams(void)
{
    if (cpptestIsTestLogEnabled() && _testLogStream.socket) {
        finalizeSocketStream(&_testLogStream);
        cpptestSetTestLogStream(0);
    }
    if (cpptestIsCoverageLogEnabled() && _coverageLogStream.socket) {
        finalizeSocketStream(&_coverageLogStream);
        cpptestSetCoverageLogStream(0);
    }
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/

int cpptestSendByte(CppTestStream* stream, char data)
{
    return cpptestSendData(stream, &data, 1U);
}

int cpptestSendData(CppTestStream* stream, const char* data, unsigned size)
{
    int result = 0;
    int pos = 0;
    int j;

    int receiveResult;
    int senderAddrSize;
    int sizeToSend;

    if (stream) {
        sizeToSend = size;
        do {
            CPPTEST_LOCK_SOCKET(stream->socketLock)

            if (size > MESG_SIZE ) {
                printf("Warning: Message size is greater than buffer size\n", pos);
                sizeToSend = MESG_SIZE - 1;
            } else {
                sizeToSend = size;
            }

            pos = prepareMessage(stream, (stream->msgSequenceNumber)++, data, NORM_MESG_ID, stream->buff, sizeToSend);
            result = sendto(stream->socket, stream->buff, pos, 0, (struct sockaddr *) &(stream->server_addr), sizeof(stream->server_addr));

            printf(".");
            senderAddrSize = sizeof(stream->server_addr);
            receiveResult = recvfrom(stream->socket, stream->buff, 20, 0, (struct sockaddr *) &(stream->server_addr), &senderAddrSize);

            CPPTEST_UNLOCK_SOCKET(stream->socketLock)

            size = size - sizeToSend;
            if (size > 0) {
                data = data + sizeToSend;
            }
        }while (size > 0);
    }
    return result;
}

int cpptestFlushData(CppTestStream* stream)
{
    return 1;
}


/****************************************************************************
 *
 * Utility methods
 *
 ****************************************************************************/

void intToByteArray(unsigned inputValue, char output[])
{
    int i = 0;
    unsigned char result[4];

    result[0] = (unsigned char)(inputValue >> 24);
    result[1] = (unsigned char)(inputValue >> 16);
    result[2] = (unsigned char)(inputValue >> 8);
    result[3] = (unsigned char)inputValue;

    for (i = 0; i < 4; ++i) {
        output[i] = result[i];
    }
}

int writeToBuff(CppTestStream* stream, unsigned inputValue, int pos, char outputBuff[])
{
    int result = 0;
    if (stream->tmpBuff) {
        intToByteArray(inputValue, stream->tmpBuff);

        outputBuff[pos++] = stream->tmpBuff[0];
        outputBuff[pos++] = stream->tmpBuff[1];
        outputBuff[pos++] = stream->tmpBuff[2];
        outputBuff[pos++] = stream->tmpBuff[3];

        result = pos;
    } else {
        result = -1;
    }
    return result;
}

int writeMesgToBuff(const char* message, int pos, char outputBuff[], unsigned size)
{
    unsigned i = 0;
    for (i = 0; i < size; ++i) {
        outputBuff[pos++] = message[i];
    }
    return pos;
}

int prepareMessage(CppTestStream* stream, int sequenceNumber, const char* message, int msgID, char* outBuff, unsigned size)
{
    int pos = 0;

    pos = writeToBuff(stream, sequenceNumber, pos, outBuff);
    pos = writeToBuff(stream, msgID, pos, outBuff);
    pos = writeToBuff(stream, size, pos, outBuff);
    pos = writeMesgToBuff(message, pos, outBuff, size);

    return pos;
}

#else /* !CPPTEST_USE_UNIX_SOCKET_UDP_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void  CppTestTransportUnixSocketUDP_ExternalDeclaration(void);

#endif /* CPPTEST_USE_UNIX_SOCKET_UDP_COMMUNICATION */
