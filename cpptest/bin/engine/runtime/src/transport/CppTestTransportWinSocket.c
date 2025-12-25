/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_WIN_SOCKET_COMMUNICATION

#  include "cpptest_common.h"
#  include "cpptest_transport.h"

#  include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */ 

#  include CPPTEST_stdlib

#  include <winsock.h>
#  pragma comment(lib,"Wsock32.lib")

/* value representing an invalid file descriptor */
#  define INVALID_FDESCR INVALID_SOCKET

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

#  define STREAM_DESCRIPTOR SOCKET

struct CppTestStreamImpl
{
    STREAM_DESCRIPTOR socket;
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
    WSADATA wsaData;
    struct sockaddr_in server_addr;
#if CPPTEST_GETHOSTBYNAME_ENABLED
    struct hostent* server = 0;
#endif

    STREAM_DESCRIPTOR sock = INVALID_SOCKET;

    /* Initialize sockets */
    if (WSAStartup(0x101U, &wsaData) != 0) {
        return 0;
    }

    /* Get socket file descriptor */
    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        return 0;
    }

    /* server initizlization by name, IP addresses handled as well */
#if CPPTEST_GETHOSTBYNAME_ENABLED
    server = gethostbyname(hostName);
    if (NULL == server) {
        return 0;
    }
#endif

    /* server description */
    cpptestMemset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(portNo);
#if CPPTEST_GETHOSTBYNAME_ENABLED
    cpptestMemCpy(&server_addr.sin_addr.s_addr, server->h_addr, server->h_length);
#else
    server_addr.sin_addr.s_addr = inet_addr(hostName);
#endif

    /* Connect to the server */
    if (connect(sock,
                (struct sockaddr*)&server_addr,
                sizeof(server_addr)) == SOCKET_ERROR)
    {
        closesocket(sock);
        return 0;
    }

    stream->socket = sock;
    CPPTEST_LOCK_INIT_SOCKET(stream->socketLock)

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
    CPPTEST_LOCK_SOCKET(stream->socketLock)

    shutdown(stream->socket, 2);
    closesocket(stream->socket);
    WSACleanup();
    stream->socket = 0;

    CPPTEST_UNLOCK_SOCKET(stream->socketLock)
    CPPTEST_LOCK_DESTROY_SOCKET(stream->socketLock)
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
    int ret = 0;
    if (stream) {
        CPPTEST_LOCK_SOCKET(stream->socketLock)
        
        ret = send(stream->socket, data, size, 0) == (int)size;
     
        CPPTEST_UNLOCK_SOCKET(stream->socketLock)
    }
    return ret;
}

int cpptestFlushData(CppTestStream* stream)
{
    return 1;
}

#else /* !CPPTEST_USE_WIN_SOCKET_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void  CppTestTransportWinSocket_ExternalDeclaration(void);

#endif /* CPPTEST_USE_WIN_SOCKET_COMMUNICATION */
