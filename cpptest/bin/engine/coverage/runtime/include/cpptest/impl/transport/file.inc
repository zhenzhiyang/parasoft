
#include CPPTEST_stdio
#include "cpptest/fileutil.h"

CPPTEST_using_namespace_std


/****************************************************************************
 *
 * Stream data
 *
 ****************************************************************************/

static FILE* _file = 0;

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

static int cpptestInitializeStream(void)
{
    _file = cpptestFileOpen(CPPTEST_LOG_FILE_NAME, CPPTEST_LOG_FILE_APPEND ? "ab" : "wb");
    return _file != 0;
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
    return fwrite(data, sizeof(char), size, _file) == size;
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
