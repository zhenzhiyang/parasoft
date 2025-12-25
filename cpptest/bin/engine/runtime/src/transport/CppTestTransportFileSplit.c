/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_FILE_SPLIT_COMMUNICATION

#  include "cpptest_transport.h"

#  include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */ 

#  include CPPTEST_stdio

CPPTEST_using_namespace_std


/****************************************************************************
 *
 * Definition of CppTestStreamImpl
 *
 ****************************************************************************/

struct CppTestStreamImpl
{
    /* Handler */
    FILE* file;
    /* Number of sent bytes */
    unsigned int sentBytes;
    /* Id of this file stream */
    unsigned int id;
    /* Base name */
    const char* baseFileName;
    /* Lock to synchronize file access access */
    CPPTEST_LOCK_DECLARE_FIELD(fileLock)
};


/****************************************************************************
 *
 * TestLog and CoverageLog streams
 *
 ****************************************************************************/

static CppTestStream _testLogStream;
static CppTestStream _coverageLogStream;

static unsigned int _maxAllowedNumberOfBytesPerFile = 0;

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

static int initializeFileStream(CppTestStream* stream, const char* fileName)
{
    if (fileName == 0) {
    	return 0;
    }
    if (cpptestStrLen(fileName) + 6U > CPPTEST_MAX_ALLOWED_PATH_LENGTH) {
        return 0;
    }

    stream->file = fopen(fileName, "wb");
    if (!stream->file) {
        return 0;
    }
    stream->sentBytes = 0;
    stream->id = 0;
    stream->baseFileName = fileName;

    CPPTEST_LOCK_INIT(stream->fileLock)

    return 1;
}

static int reinitializeFileStream(CppTestStream* stream)
{
    int ret = 0;
    
    if (stream->id == 9999) {
        stream->sentBytes = 0;
        ret = 1;
    
    } else if (stream->file) {
        char newFileName[CPPTEST_MAX_ALLOWED_PATH_LENGTH];
        const char* baseFileName = stream->baseFileName;
        unsigned idx = 0;

        fclose(stream->file);
        ++stream->id;
        stream->sentBytes = 0;

        while (*baseFileName) {
            newFileName[idx] = *baseFileName;
            ++baseFileName;
            ++idx;
        }
        newFileName[idx] = '.';
        newFileName[idx + 1] = '0' + ((stream->id / 1000) % 10);
        newFileName[idx + 2] = '0' + ((stream->id / 100) % 10);
        newFileName[idx + 3] = '0' + ((stream->id / 10) % 10);
        newFileName[idx + 4] = '0' + (stream->id % 10);
        newFileName[idx + 5] = 0;

        stream->file = fopen(newFileName, "wb");
        if (stream->file) {
            ret = 1;
        }
    }
    return ret;
}

void CDECL_CALL cpptestInitializeStreams(void)
{
    if (cpptestIsTestLogEnabled()) {
        const char* fileName = cpptestGetPropertyEx("testlog.file", CPPTEST_TEST_LOG_FILE);
        if (initializeFileStream(&_testLogStream, fileName)) {
            cpptestSetTestLogStream(&_testLogStream);
        }
    }
    if (cpptestIsCoverageLogEnabled()) {
        const char* fileName = cpptestGetPropertyEx("covlog.file", CPPTEST_COVERAGE_LOG_FILE);
        if (initializeFileStream(&_coverageLogStream, fileName)) {
            cpptestSetCoverageLogStream(&_coverageLogStream);
        }
    }
    _maxAllowedNumberOfBytesPerFile = (unsigned int)cpptestGetUIntPropertyEx(
            "file.max_allowed_number_of_bytes_per_file", 
            CPPTEST_MAX_ALLOWED_NUMBER_OF_BYTES_PER_FILE);

}


/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/


static void finalizeFileStream(CppTestStream* stream)
{
    CPPTEST_LOCK(stream->fileLock)

    fclose(stream->file);
    stream->file = 0;

    CPPTEST_UNLOCK(stream->fileLock)
    CPPTEST_LOCK_DESTROY(stream->fileLock)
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
    return cpptestSendData(stream, &data, 1U);
}

int CDECL_CALL cpptestSendData(CppTestStream* stream, const char* data, unsigned size)
{
    int ret = 0;
    if (stream) {
        CPPTEST_LOCK(stream->fileLock)

        ret = 1;
        while (size) {
            unsigned int freeBytes = _maxAllowedNumberOfBytesPerFile - stream->sentBytes;
            if (size > freeBytes) {
                if (fwrite(data, sizeof(char), freeBytes, stream->file) != freeBytes) {
                    ret = 0;
                    break;
                }
                stream->sentBytes += freeBytes;
                size -= freeBytes;
                data += freeBytes;
                if (!reinitializeFileStream(stream)) {
                    ret = 0;
                    break;
                }
            } else {
                if (fwrite(data, sizeof(char), size, stream->file) != size) {
                    ret = 0;
                    break;
                }
                stream->sentBytes += size;
                size = 0;
            }
        }

        CPPTEST_UNLOCK(stream->fileLock)
    }
    return ret;
}

int CDECL_CALL cpptestFlushData(CppTestStream* stream)
{
    int ret = 0;
    if (stream) {
        CPPTEST_LOCK(stream->fileLock)
        ret = (fflush(stream->file) == 0);
        CPPTEST_UNLOCK(stream->fileLock)
    }
    return ret;
}

#else /* !CPPTEST_USE_FILE_SPLIT_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void CppTestTransportSplitFile_ExternalDeclaration(void);

#endif /* CPPTEST_USE_FILE_SPLIT_COMMUNICATION */
