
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

/****************************************************************************
 *
 * Stream data
 *
 ****************************************************************************/

static int _socket = -1;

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
static int cpptestInitializeStream(void)
{
    const char* hostName = CPPTEST_LOG_SOCKET_HOST;
    int portNo = CPPTEST_LOG_SOCKET_PORT;

    /* structures to describe socket connection */
    struct sockaddr_in server_addr;
#if CPPTEST_GETHOSTBYNAME_ENABLED
    struct hostent* server = 0;
#endif

    int sock = -1;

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
    memset((char *) &server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(portNo);
#if CPPTEST_GETHOSTBYNAME_ENABLED
    memcpy((char *)&server_addr.sin_addr.s_addr,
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

    _socket = sock;

    return 1;
}

/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/

static void cpptestFinalizeStream(void)
{
    close(_socket);
    _socket = -1;
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/

static int cpptestSendData(const char* data, unsigned size)
{
    return send(_socket, data, size, 0) == (int)size;
}

/****************************************************************************
 *
 * Flushing data
 *
 ****************************************************************************/

static int cpptestFlushData(void)
{
    return 1;
}
