
#include CPPTEST_stdlib

#include <winsock.h>
#pragma comment(lib,"Wsock32.lib")

/****************************************************************************
 *
 * Stream data
 *
 ****************************************************************************/

static SOCKET _socket = INVALID_SOCKET;

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

static int cpptestInitializeStream(void)
{
    const char* hostName = CPPTEST_LOG_SOCKET_HOST;
    int portNo = CPPTEST_LOG_SOCKET_PORT;

    WSADATA wsaData;
    struct sockaddr_in server_addr;
#if CPPTEST_GETHOSTBYNAME_ENABLED
    struct hostent* server = 0;
#endif

    SOCKET sock = INVALID_SOCKET;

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
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(portNo);
#if CPPTEST_GETHOSTBYNAME_ENABLED
    memcpy(&server_addr.sin_addr.s_addr, server->h_addr, server->h_length);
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
    shutdown(_socket, 2);
    closesocket(_socket);
    WSACleanup();
    _socket = INVALID_SOCKET;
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
