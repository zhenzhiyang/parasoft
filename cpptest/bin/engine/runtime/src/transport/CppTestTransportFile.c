/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_FILE_COMMUNICATION

#  include "cpptest_transport.h"
#  include "cpptest_stddef.h"

#  include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */ 

#  if CPPTEST_STD_HEADERS_ALLOWED

#    include CPPTEST_stdio
     CPPTEST_using_namespace_std

#  else

     typedef struct _FILE FILE;
     EXTERN_C FILE* fopen(const char* filename, const char* mode);
     EXTERN_C int fclose(FILE* stream);
     EXTERN_C int fputc(int c, FILE* stream);
     EXTERN_C CppTest_SizeType fwrite(const void* ptr, CppTest_SizeType size, CppTest_SizeType count, FILE* stream);
     EXTERN_C int fflush(FILE* stream);
#    ifndef EOF
#      define EOF -1
#    endif

#  endif

#  if CPPTEST_FILE_IO_NOT_THREAD_SAFE
#    define CPPTEST_LOCK_DECLARE_FIELD_FILE(a) CPPTEST_LOCK_DECLARE_FIELD(a)
#    define CPPTEST_LOCK_INIT_FILE(a) CPPTEST_LOCK_INIT(a)
#    define CPPTEST_LOCK_DESTROY_FILE(a) CPPTEST_LOCK_DESTROY(a)
#    define CPPTEST_LOCK_FILE(a) CPPTEST_LOCK(a)
#    define CPPTEST_UNLOCK_FILE(a) CPPTEST_UNLOCK(a)
#  else
#    define CPPTEST_LOCK_DECLARE_FIELD_FILE(a)
#    define CPPTEST_LOCK_INIT_FILE(a)
#    define CPPTEST_LOCK_DESTROY_FILE(a)
#    define CPPTEST_LOCK_FILE(a)
#    define CPPTEST_UNLOCK_FILE(a)
#  endif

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

static int initializeFileStream(
                    CppTestStream* stream, const char* fileName, int append)
{
    if (fileName == 0) {
    	return 0;
    }
    stream->file = fopen(fileName, append ? "ab" : "wb");
    if (!stream->file) {
        return 0;
    }

    CPPTEST_LOCK_INIT_FILE(stream->fileLock)

    return 1;
}

void CDECL_CALL cpptestInitializeStreams(void)
{
    if (cpptestIsTestLogEnabled()) {
        const char* fileName = cpptestGetPropertyEx("testlog.file", CPPTEST_TEST_LOG_FILE);
        int append = cpptestGetBoolPropertyEx("testlog.append", CPPTEST_TEST_LOG_APPEND);
        if (initializeFileStream(&_testLogStream, fileName, append)) {
            cpptestSetTestLogStream(&_testLogStream);
        }
    }
    if (cpptestIsCoverageLogEnabled()) {
        const char* fileName = cpptestGetPropertyEx("covlog.file", CPPTEST_COVERAGE_LOG_FILE);
        int append = cpptestGetBoolPropertyEx("covlog.append", CPPTEST_COVERAGE_LOG_APPEND);
        if (initializeFileStream(&_coverageLogStream, fileName, append)) {
            cpptestSetCoverageLogStream(&_coverageLogStream);
        }
    }
}


/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/


static void finalizeFileStream(CppTestStream* stream)
{
    CPPTEST_LOCK_FILE(stream->fileLock)

    fclose(stream->file);
    stream->file = 0;

    CPPTEST_UNLOCK_FILE(stream->fileLock)
    CPPTEST_LOCK_DESTROY_FILE(stream->fileLock)
}

void CDECL_CALL cpptestFinalizeStreams(void)
{
    if (cpptestIsTestLogEnabled() && _testLogStream.file) {
        finalizeFileStream(&_testLogStream);
        cpptestSetTestLogStream(0);
    }
    if (cpptestIsCoverageLogEnabled() && _coverageLogStream.file) {
        finalizeFileStream(&_coverageLogStream);
        cpptestSetCoverageLogStream(0);
    }
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/

int CDECL_CALL cpptestSendByte(CppTestStream* stream, char data)
{
    int ret = 0;
    if (stream) {
        CPPTEST_LOCK_FILE(stream->fileLock)

        ret = fputc(data, stream->file) != EOF;

        CPPTEST_UNLOCK_FILE(stream->fileLock)
    }
    return ret;
}

int CDECL_CALL cpptestSendData(CppTestStream* stream, const char* data, unsigned size)
{
    int ret = 0;
    if (stream) {
        CPPTEST_LOCK_FILE(stream->fileLock)
        ret = fwrite(data, sizeof(char), size, stream->file) == size;
        CPPTEST_UNLOCK_FILE(stream->fileLock)
    }
    return ret;
}

int CDECL_CALL cpptestFlushData(CppTestStream* stream)
{
    int ret = 0;
    if (stream) {
        CPPTEST_LOCK_FILE(stream->fileLock)
        ret = (fflush(stream->file) == 0);
        CPPTEST_UNLOCK_FILE(stream->fileLock)
    }
    return ret;
}

#else /* !CPPTEST_USE_FILE_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void CppTestTransportFile_ExternalDeclaration(void);

#endif /* CPPTEST_USE_FILE_COMMUNICATION */
