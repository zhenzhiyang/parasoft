/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_RENRX_GDB_COMMUNICATION

#  include "cpptest_transport.h"

#  include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */

#  include CPPTEST_stdio
#  include CPPTEST_string

CPPTEST_using_namespace_std


#if CPPTEST_FILE_IO_NOT_THREAD_SAFE
#  define CPPTEST_LOCK_DECLARE_FIELD_FILE(a) CPPTEST_LOCK_DECLARE_FIELD(a)
#  define CPPTEST_LOCK_INIT_FILE(a) CPPTEST_LOCK_INIT(a)
#  define CPPTEST_LOCK_DESTROY_FILE(a) CPPTEST_LOCK_DESTROY(a)
#  define CPPTEST_LOCK_FILE(a) CPPTEST_LOCK(a)
#  define CPPTEST_UNLOCK_FILE(a) CPPTEST_UNLOCK(a)
#else
#  define CPPTEST_LOCK_DECLARE_FIELD_FILE(a)
#  define CPPTEST_LOCK_INIT_FILE(a)
#  define CPPTEST_LOCK_DESTROY_FILE(a)
#  define CPPTEST_LOCK_FILE(a)
#  define CPPTEST_UNLOCK_FILE(a)
#endif

#ifndef FILE_COMMUNICATION_BUFFER_SIZE
#define FILE_COMMUNICATION_BUFFER_SIZE 1000000U
#endif

/****************************************************************************
 *
 * Definition of CppTestStreamImpl
 *
 ****************************************************************************/

struct CppTestStreamImpl
{
    FILE* file;
    /* Lock to synchronize file access access */
    CPPTEST_LOCK_DECLARE_FIELD_FILE(fileLock)
    /* File name */
    char* fileName;
    /* I/O flags */
    char fileType;
    /* Buffer */
    char buff[FILE_COMMUNICATION_BUFFER_SIZE];
    /* Number of bytes stored in the buffer */
    unsigned int bytesStored;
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
 * Disk operations
 *
 ****************************************************************************/


static int cpptestInternalInitFile(CppTestStream* stream)
{
    // Empty stub for GDBServer
    return 1;
}

static int cpptestInternalFlushBuffer(CppTestStream* stream)
{
    stream->bytesStored = 0U;
    return 0;
}

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

static int cpptestInternalInitializeFileStream(
                    CppTestStream* stream, const char* fileName, int append)
{
	int i;
    stream->bytesStored = 0U;
    stream->fileName = cpptestStrDup(fileName);
    if (&_testLogStream == stream) {
    	stream->fileType = 't';
    } else if (&_coverageLogStream == stream) {
    	stream->fileType = 'c';
	}
    stream->file = 0;

    return 1;
}

void cpptestInitializeStreams(void)
{
    if (cpptestIsTestLogEnabled()) {
        const char* fileName = cpptestGetProperty("testlog.file");
        int append = cpptestGetBoolProperty("testlog.append");
        cpptestInternalInitializeFileStream(&_testLogStream, fileName, append);
        cpptestSetTestLogStream(&_testLogStream);
    }
    if (cpptestIsCoverageLogEnabled()) {
        const char* fileName = cpptestGetProperty("covlog.file");
        int append = cpptestGetBoolProperty("covlog.append");
        cpptestInternalInitializeFileStream(&_coverageLogStream, fileName, append);
        cpptestSetCoverageLogStream(&_coverageLogStream);
    }
}


/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/

static void cpptestInternalFinalizeFileStream(CppTestStream* stream)
{
    cpptestInternalFlushBuffer(stream);
}

void cpptestFinalizeStreams(void)
{
    if (cpptestIsTestLogEnabled()) {
        cpptestInternalFinalizeFileStream(&_testLogStream);
        cpptestSetTestLogStream(0);
    }
    if (cpptestIsCoverageLogEnabled()) {
        cpptestInternalFinalizeFileStream(&_coverageLogStream);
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
    int ret = 0;
    if (stream) {
        CPPTEST_LOCK_FILE(stream->fileLock)
        ret = fputc(data, stream->file) != EOF;
        CPPTEST_UNLOCK_FILE(stream->fileLock)
    }
    return ret;
}

int cpptestSendData(CppTestStream* stream, const char* data, unsigned size)
{
    if (!size) {
        return 1;
    }

    if (size < (FILE_COMMUNICATION_BUFFER_SIZE - stream->bytesStored)) {
        cpptestMemCpy(stream->buff+stream->bytesStored, data, size);
        stream->bytesStored += size;
    }
    else {
        unsigned lsize = size, ltmp = FILE_COMMUNICATION_BUFFER_SIZE - stream->bytesStored;
        char *ldata = (char *)data; /* parasoft-suppress CODSTA-14 "Accepted" */

        cpptestMemCpy(stream->buff+stream->bytesStored, ldata, ltmp);
        lsize -= ltmp;
        ldata += ltmp;
        stream->bytesStored = FILE_COMMUNICATION_BUFFER_SIZE;
        cpptestInternalFlushBuffer(stream);

        while (lsize > 0U) {
            if (lsize < FILE_COMMUNICATION_BUFFER_SIZE) {
                cpptestMemCpy(stream->buff+stream->bytesStored, ldata, lsize);
                stream->bytesStored += lsize;
                break;
            }
            else {
                cpptestMemCpy(stream->buff, ldata, FILE_COMMUNICATION_BUFFER_SIZE);
                stream->bytesStored = FILE_COMMUNICATION_BUFFER_SIZE;
                lsize -= FILE_COMMUNICATION_BUFFER_SIZE;
                ldata += FILE_COMMUNICATION_BUFFER_SIZE;
                cpptestInternalFlushBuffer(stream);
            }
        }
    }

    return 1;
}

int cpptestFlushData(CppTestStream* stream)
{
    return 1;
}


// used but unimplemented by default for Renesas RX generic targets
int write(int fileno, char *buf, int  count)
{
    return 0;
}

// used but unimplemented by default for Renesas RX generic targets
int close(int fileno)
{
    return 0;
}

// used but unimplemented by default for Renesas RX generic targets
int open(char *name, int  mode)
{
    return 0;
}





#else /* !CPPTEST_USE_RENRX_GDB_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void CppTestTransportRenrxGDB_ExternalDeclaration(void);

#endif /* CPPTEST_USE_RENRX_GDB_COMMUNICATION */
