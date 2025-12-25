/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_FILE_BUFFERED_COMMUNICATION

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
    char mode[3];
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


static int initFile(CppTestStream* stream)
{
    if (!stream) {
        return 1;
    }

    stream->file = fopen(stream->fileName, stream->mode);
    if (!stream->file) {
        return 0;
    }

    CPPTEST_LOCK_INIT_FILE(stream->fileLock)

        return 1;
}

static void closeFile(CppTestStream* stream)
{
    CPPTEST_LOCK_FILE(stream->fileLock)

    if (stream->file) {
        fclose(stream->file);
        stream->file = 0;
    }

    CPPTEST_UNLOCK_FILE(stream->fileLock)
    CPPTEST_LOCK_DESTROY_FILE(stream->fileLock)
}

static int flushBuffer(CppTestStream* stream)
{
    int ret = 0;

    if (!stream->file) {
        initFile(stream);
    }

    if (stream && stream->bytesStored) {
        CPPTEST_LOCK_FILE(stream->fileLock)

        if (stream->file) {
            ret = fwrite(stream->buff, sizeof(char), stream->bytesStored, stream->file) == stream->bytesStored;
            ret = ret && (fflush(stream->file) == 0);
        }
        stream->bytesStored = 0U;

        CPPTEST_UNLOCK_FILE(stream->fileLock)
    }
    return ret;
}

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

static int initializeFileStream(
                    CppTestStream* stream, const char* fileName, int append)
{
    stream->bytesStored = 0U;
    stream->mode[0] = append ? 'a' : 'w';
    stream->mode[1] = 'b';
    stream->mode[2] = '\0';
    stream->fileName = cpptestStrDup(fileName);
    stream->file = 0;

    return 1;
}

void cpptestInitializeStreams(void)
{
    if (cpptestIsTestLogEnabled()) {
        const char* fileName = cpptestGetProperty("testlog.file");
        int append = cpptestGetBoolProperty("testlog.append");
        initializeFileStream(&_testLogStream, fileName, append);
        cpptestSetTestLogStream(&_testLogStream);
    }
    if (cpptestIsCoverageLogEnabled()) {
        const char* fileName = cpptestGetProperty("covlog.file");
        int append = cpptestGetBoolProperty("covlog.append");
        initializeFileStream(&_coverageLogStream, fileName, append);
        cpptestSetCoverageLogStream(&_coverageLogStream);
    }
}


/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/

static void finalizeFileStream(CppTestStream* stream)
{
    flushBuffer(stream);
    closeFile(stream);
}

void cpptestFinalizeStreams(void)
{
    if (cpptestIsTestLogEnabled()) {
        finalizeFileStream(&_testLogStream);
        cpptestSetTestLogStream(0);
    }
    if (cpptestIsCoverageLogEnabled()) {
        finalizeFileStream(&_coverageLogStream);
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
        flushBuffer(stream);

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
                flushBuffer(stream);
            }
        }
    }

    return 1;
}

int cpptestFlushData(CppTestStream* stream)
{
    return 1;
}

#else /* !CPPTEST_USE_FILE_BUFFERED_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void CppTestTransportFileBuffered_ExternalDeclaration(void);

#endif /* CPPTEST_USE_FILE_BUFFERED_COMMUNICATION */
