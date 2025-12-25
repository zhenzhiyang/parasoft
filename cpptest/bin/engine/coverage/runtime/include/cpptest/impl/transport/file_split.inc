
#include CPPTEST_stdio
#include "cpptest/fileutil.h"

CPPTEST_using_namespace_std


/****************************************************************************
 *
 * Stream data
 *
 ****************************************************************************/

static FILE* _file = 0;
unsigned int _sentBytes = 0;
unsigned int _id = 0;

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

static int cpptestInitializeStream(void)
{
    if (strLen(CPPTEST_LOG_FILE_NAME) + 6 > CPPTEST_MAX_ALLOWED_PATH_LENGTH) {
        return 0;
    }
    _file = cpptestFileOpen(CPPTEST_LOG_FILE_NAME, "wb");
    if (!_file) {
        return 0;
    }
    _sentBytes = 0;
    _id = 0;

    return 1;
}

static int reinitializeFileStream(void)
{
    int ret = 0;
    
    if (_id == 9999) {
        _sentBytes = 0;
        ret = 1;
    
    } else if (_file) {
        char newFileName[CPPTEST_MAX_ALLOWED_PATH_LENGTH];
        const char* baseFileName = CPPTEST_LOG_FILE_NAME;
        unsigned idx = 0;

        fclose(_file);
        ++_id;
        _sentBytes = 0;

        while (*baseFileName) {
            newFileName[idx] = *baseFileName;
            ++baseFileName;
            ++idx;
        }
        newFileName[idx] = '.';
        newFileName[idx + 1] = '0' + ((_id / 1000) % 10);
        newFileName[idx + 2] = '0' + ((_id / 100) % 10);
        newFileName[idx + 3] = '0' + ((_id / 10) % 10);
        newFileName[idx + 4] = '0' + (_id % 10);
        newFileName[idx + 5] = 0;

        _file = cpptestFileOpen(newFileName, "wb");
        if (_file) {
            ret = 1;
        }
    }
    return ret;
}

/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/

static void cpptestFinalizeStream(void)
{
    if (_file) {
        fclose(_file);
        _file = 0;
    }
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/

static int cpptestSendData(const char* data, unsigned size)
{
    int ret = 1;

    while (size) {
        unsigned freeBytes = CPPTEST_MAX_ALLOWED_NUMBER_OF_BYTES_PER_FILE - _sentBytes;
        if (size > freeBytes) {
            if (fwrite(data, sizeof(char), freeBytes, _file) != freeBytes) {
                ret = 0;
                break;
            }
            _sentBytes += freeBytes;
            size -= freeBytes;
            data += freeBytes;
            if (!reinitializeFileStream()) {
                ret = 0;
                break;
            }
        } else {
            if (fwrite(data, sizeof(char), size, _file) != size) {
                ret = 0;
                break;
            }
            _sentBytes += size;
            size = 0;
        }
    }
    return ret;
}

/****************************************************************************
 *
 * Flushing data
 *
 ****************************************************************************/

static int cpptestFlushData(void)
{
    return fflush(_file) == 0;
}
