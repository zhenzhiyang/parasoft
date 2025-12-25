/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_runtime.h"
#include "cpptest_common.h"

#include "CppTestInternal.h"

#if CPPTEST_C_STREAMS_REDIRECT_ENABLED || CPPTEST_CPP_STREAMS_REDIRECT_ENABLED

#include CPPTEST_string
#include CPPTEST_stdio
#include CPPTEST_stdlib

#include <fcntl.h>

#ifndef CPPTEST_WIN32
#include <unistd.h>
#define _get_osfhandle(fd) fd
#else
#ifdef CPPTEST_CYGWIN
#include <unistd.h>
#endif
#include <windows.h>
#include <io.h>
#endif

struct CppTest_StreamRedirectStruct
{
    CppTest_ClearFlush flush;
    char* tmpFileName;
    CppTest_StreamRedirect* next;

    int fd;
    int fdCopy;
    int tmpFd;

};

static CppTest_StreamRedirect* redirects = 0;

static int getTempFile(CppTest_StreamRedirect* stream)
{
#ifdef CPPTEST_WIN32
    char tempPath[MAX_PATH];
    char tempFileName[MAX_PATH];
    if (!GetTempPathA(sizeof(tempPath), tempPath)) {
        fprintf(stderr, "Cannot get path for temporary files.\n");
        return -1;
    }
    if (!GetTempFileNameA(tempPath, "XXX_cpptest_streams", 0U, tempFileName)) {
        fprintf(stderr, "Cannot get temporary file name.\n");
        return -1;
    }
 
    stream->tmpFileName = cpptestStrDup(tempFileName);
    stream->tmpFd = open(stream->tmpFileName, O_WRONLY);
#else
    stream->tmpFileName = cpptestStrDup("/tmp/cpptest_streams_XXXXXX");
    stream->tmpFd = mkstemp(stream->tmpFileName);
#endif    
    return stream->tmpFd;
}

static int CDECL_CALL defaultDup(long handle, int fd)
{
    return dup2((int)handle, fd);
}

/*--------------------------------------------------------------------------------------------
 * Internal runtime API (function used in other runtime source files, local*)
 *------------------------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------------------------
 * Functions from runtime API (cpptest*)
 *------------------------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------------------------
 * Functions from C++Test Runtime API (CppTest_*)
 *------------------------------------------------------------------------------------------*/

static CppTest_StreamRedirect* init(int fd, CppTest_ClearFlush flush)
{
    CppTest_StreamRedirect* ret = 
        (CppTest_StreamRedirect*)localInternalMalloc(sizeof(CppTest_StreamRedirect));
    ret->fdCopy = -1;
    ret->tmpFd = -1;
    ret->tmpFileName = 0;
    ret->fd = fd;
    ret->flush = flush;
    ret->next = redirects;
    redirects = ret;

    if (flush) {
        flush();
    }

    if (getTempFile(ret) == -1) {
        perror("temp file");
        CppTest_StreamReset(ret);
        return 0;
    }

    /* Create copy of descriptor, we'll restore it later */
    ret->fdCopy = dup(fd);

    return ret;
}

CppTest_StreamRedirect* CDECL_CALL CppTest_StreamRedirectNInput(int fd, const char* value,
        unsigned int size, CppTest_ClearFlush clear, CppTest_StreamDup dup)
{
    CppTest_StreamRedirect* ret = init(fd, 0);
    long handle = 0L;

    if (!ret) {
        return 0;
    }

    /* Write user data to "input" */
    if (write(ret->tmpFd, value, size) != (int)size) {
        perror("write");
        CppTest_StreamReset(ret);
        return 0;
    };

    /* Close and open again to read */
    close(ret->tmpFd);
    ret->tmpFd = open(ret->tmpFileName, O_RDONLY);
    if (ret->tmpFd == -1) {
        perror("open");
        CppTest_StreamReset(ret);
        return 0;
    }
 
    /* Just before duplication we have to close descriptor */
    close(fd);

    if (clear) {
        /* Now stdin is closed we can clear it. It should not block. */
        clear();
    }

    if (dup == 0) {
        dup = &defaultDup;
        handle = ret->tmpFd;
    } else {
        handle = (long)_get_osfhandle(ret->tmpFd);
    }

    /* Set temporary file as input */
    if (dup(handle, fd) == -1) {
        perror("input dup");
        CppTest_StreamReset(ret);
        return 0;
    }
   
    return ret;
}

CppTest_StreamRedirect* CDECL_CALL CppTest_StreamRedirectInput(int fd, const char* value,
        CppTest_ClearFlush flush, CppTest_StreamDup dup)
{
    return CppTest_StreamRedirectNInput(fd, value, cpptestStrLen(value), flush, dup);
}

CppTest_StreamRedirect* CDECL_CALL CppTest_StreamRedirectOutput(int fd,
        CppTest_ClearFlush flush)
{
    CppTest_StreamRedirect* ret = init(fd, flush);
 
    if (!ret) {
        return 0;
    }
    
    /* Just before duplication we have to close descriptor */
    close(fd);
    /* Set temporary file as output */
    if (dup2(ret->tmpFd, fd) == -1) {
        CppTest_StreamReset(ret);
        perror("output dup");
        return 0;
    }

    return ret;
}

#define MAXBUF 256U


char* CDECL_CALL CppTest_StreamReadData(CppTest_StreamRedirect* status, unsigned int* len)
{
    int readed = 0;
    char buf[MAXBUF];
    int fd = -1 ;
    CppTestExpandableString es;
    char* data = 0;

    cpptestExpandableStringInit(&es, MAXBUF);

    if (status->flush) {
        status->flush();
    }

    fd = open(status->tmpFileName, O_RDONLY);
    if (fd == -1) {
        perror("check open");
        cpptestExpandableStringDispose(&es);
        return 0;
    }

    do {
        readed = (int)read(fd, buf, MAXBUF);
        if (readed == -1) {
            close(fd);
            perror("read string");
            cpptestExpandableStringDispose(&es);
            return 0;
        }

        cpptestExpandableStringAppend(&es, buf, readed);
       
    } while (readed != 0);
    
    if (len) {
        *len = (unsigned int)es.len;
    }
    
    data = (char*)cpptestMalloc(es.len + 1U);
    cpptestMemCpy(data, es.ptr, es.len + 1U);
    cpptestExpandableStringDispose(&es);

    close(fd);
    return data;
} 

int CDECL_CALL CppTest_StreamNCompare(CppTest_StreamRedirect* status, const char* value, unsigned int size)
{
    int ret = 0;
    unsigned int minSize = size;
    unsigned int len = 0U;
    char* readed = CppTest_StreamReadData(status, &len);
    
    if (readed == 0) {
        return -1;
    }
    
    if (len < size) {
        minSize = len;
    }

    ret = memcmp(value, readed, minSize);
    if (ret == 0) {
        if (size > len) {
            ret = 1;
        } else if (size < len) {
            ret = -1;
        }
    }
    cpptestFree(readed);

    return ret;
} 

int CDECL_CALL CppTest_StreamCompare(CppTest_StreamRedirect* status, const char* value)
{
    return CppTest_StreamNCompare(status, value, cpptestStrLen(value));
} 

int CDECL_CALL CppTest_StreamSearch(CppTest_StreamRedirect* status, const char* value)
{
    const char* ret = 0;
    unsigned int len = 0U;
    char* readed = CppTest_StreamReadData(status, &len);
    
    if (readed == 0) {
        return -1;
    }
    
    ret = strstr(readed, value);
    cpptestFree(readed);

    return (ret == 0) ? -1: (int)(ret - readed);
} 

int CDECL_CALL CppTest_StreamNSearch(CppTest_StreamRedirect* status, const char* pattern, unsigned int size)
{
    unsigned int len = 0U;
    char* readed = CppTest_StreamReadData(status, &len);
    char* i = readed;
    int found = -1;
    
    if (readed == 0 || size > len) {
        return -1;
    }

    for (i = readed; i <= readed + len - size; ++i) {
        if (memcmp(i, pattern, size) == 0) {
            found = (int)(i - readed);
            break;
        }
    }
    
    cpptestFree(readed);
    return found;
} 

void CDECL_CALL CppTest_StreamReset(CppTest_StreamRedirect* status)
{
    if (status->tmpFd != -1) {
        close(status->tmpFd);
        status->tmpFd = -1;
    }

    if (status->fdCopy != -1) {
        /* Restore original descriptor */
        close(status->fd);
        if (dup2(status->fdCopy, status->fd) == -1) {
            perror("restore dup");
        }
        close(status->fdCopy);
        status->fdCopy = -1;
    }
    
    if (status->tmpFileName) {
        unlink(status->tmpFileName);
        localInternalFree(status->tmpFileName);
        status->tmpFileName = 0;
    }

}

void CDECL_CALL CppTest_ClearRedirects()
{
    while (redirects) {
        CppTest_StreamRedirect* next = redirects->next;
        
        CppTest_StreamReset(redirects);
        localInternalFree(redirects);

        redirects = next;
    };
}

#endif /* CPPTEST_C_STREAMS_REDIRECT_ENABLED || CPPTEST_CPP_STREAMS_REDIRECT_ENABLED */
