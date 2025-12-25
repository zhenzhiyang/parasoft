/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_UNIX_SOCKET_COMMUNICATION

#  include "cpptest_common.h"
#  include "cpptest_transport.h"

#  include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */ 

#  include CPPTEST_stdlib
#  include CPPTEST_string

#  ifdef CPPTEST_VXWORKS
#    include <sockLib.h>
#    include <hostLib.h>
#  endif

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
    /* structures to describe socket connection */
    struct sockaddr_in server_addr;
#if CPPTEST_GETHOSTBYNAME_ENABLED
    struct hostent* server = 0;
#endif

    STREAM_DESCRIPTOR sock = -1;

    /* Get socket file descriptor from system */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        return 0;
    }

    /* server initialization by name, IP addresses handled as well */
#if CPPTEST_GETHOSTBYNAME_ENABLED
    server = gethostbyname(hostName);
    if (NULL == server) {
        return 0;
    }
#endif

    /* server description structure initialization */
    cpptestMemset((char *) &server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(portNo);
#if CPPTEST_GETHOSTBYNAME_ENABLED
    cpptestMemCpy((char *)&server_addr.sin_addr.s_addr,
                  (char *)server->h_addr,
                  server->h_length);
#else
#if defined(CPPTEST_DCC_VXWORKS) && defined(CPPTEST_VXWORKS_CERT)
    server_addr.sin_addr.s_addr = inet_addr((char *)hostName);
#  else
    server_addr.sin_addr.s_addr = inet_addr(hostName);
#  endif
#endif

    /* establish connection with server */
    if (connect(sock,
                (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0)
    {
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

    close(stream->socket);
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

#else /* !CPPTEST_USE_UNIX_SOCKET_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void  CppTestTransportUnixSocket_ExternalDeclaration(void);

#endif /* CPPTEST_USE_UNIX_SOCKET_COMMUNICATION */

