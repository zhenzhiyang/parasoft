
/**
* Experimental implementation of the UDP communication channel.
**/

#include CPPTEST_stdlib
#include CPPTEST_string

#ifdef CPPTEST_VXWORKS
#  include <sockLib.h>
#  include <hostLib.h>
#endif

#include <stdio.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <arpa/inet.h>

/****************************************************************************
 *
 * Stream data
 *
 ****************************************************************************/

#define STREAM_DESCRIPTOR int
#define INVALID_SOCKET -1
#define NORM_MESG_ID 0
#define LAST_MESG_ID 4321
#define ENDIAN_MESG_ID 8765
#define BUFFER_SIZE 1024U
#define MSG_SIZE (BUFFER_SIZE - 100U)

static unsigned prepareMessage(int sequenceNumber, const char * message, int msgID, char *outBuff, unsigned size);

static STREAM_DESCRIPTOR _socket = INVALID_SOCKET;
static int _msgSequenceNumber = 0;
static char _buff[BUFFER_SIZE];
static struct sockaddr_in _server_addr;

static char _transmissionStartStr[] = "Transmission start.";
static char _transmissionEndStr[] = "End of transmission";

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

/**
 * Initializes socket communication.
 *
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

    STREAM_DESCRIPTOR sock = INVALID_SOCKET;
    int pos = 0;
    int receiveResult;
    int senderAddrSize;

    printf("Initializing UDP communication...\n");

    /* Get socket file descriptor from system */
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    printf("Sending to:\n");
    printf("Host name: %s\n", hostName);
    printf("Port number: %d\n", portNo);
    printf("Socket number: %d\n", sock);
    if (sock < 0) {
        return 0;
    }


    /* server initialization by name, IP addresses handled as well */
#if CPPTEST_GETHOSTBYNAME_ENABLED
    server = gethostbyaddr(hostName, 4, AF_INET);
    if (NULL == server) {
        return 0;
    }
#endif

    /* server description structure initialization */
    memset((char *) &_server_addr, 0, sizeof(_server_addr));
    _server_addr.sin_family = AF_INET;
    _server_addr.sin_port = htons(portNo);
#if CPPTEST_GETHOSTBYNAME_ENABLED
    memcpy((char *)&server_addr.sin_addr.s_addr,
            (char *)server->h_addr,
            server->h_length);
#else
#  if defined(CPPTEST_DCC_VXWORKS) && defined(CERT)
    _server_addr.sin_addr.s_addr = inet_addr((char *)hostName);
#  else
    _server_addr.sin_addr.s_addr = inet_addr(hostName);
#  endif
#endif

    _socket = sock;
    _msgSequenceNumber = 1;

    /* Send first datagram to determine endiannes of the platform */

    pos = prepareMessage(_msgSequenceNumber++, _transmissionStartStr, ENDIAN_MESG_ID, _buff, sizeof(_transmissionStartStr) - 1);
    sendto(_socket, _buff, pos, 0, (struct sockaddr *) &_server_addr, sizeof(_server_addr));
    senderAddrSize = sizeof(_server_addr);
    receiveResult = recvfrom(_socket, _buff, 20, 0, (struct sockaddr *) &(_server_addr), &senderAddrSize);

    return 1;
}


/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/


static void cpptestFinalizeStream(void)
{
    int pos = 0;

    pos = prepareMessage(_msgSequenceNumber++, _transmissionEndStr, LAST_MESG_ID, _buff, sizeof(_transmissionEndStr) - 1);
    sendto(_socket, _buff, pos, 0, (struct sockaddr *) &_server_addr, sizeof(_server_addr));

    close(_socket);
    _socket = 0;
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/

static int cpptestSendData(const char* data, unsigned size)
{
    int result = 0;
    int pos = 0;
    int j;

    int receiveResult;
    int senderAddrSize;
    int sizeToSend;

    sizeToSend = size;
    do {
        if (size > MSG_SIZE) {
            sizeToSend = MSG_SIZE - 1;
        } else {
            sizeToSend = size;
        }

        pos = prepareMessage(_msgSequenceNumber++, data, NORM_MESG_ID, _buff, sizeToSend);
        result = sendto(_socket, _buff, pos, 0, (struct sockaddr *) &_server_addr, sizeof(_server_addr));

        senderAddrSize = sizeof(_server_addr);
        receiveResult = recvfrom(_socket, _buff, 20, 0, (struct sockaddr *) &_server_addr, &senderAddrSize);

        size = size - sizeToSend;
        if (size > 0) {
            data = data + sizeToSend;
        }
    } while (size > 0);

    return result;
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


/****************************************************************************
 *
 * Utility methods
 *
 ****************************************************************************/

static char* writeIntToBuff(unsigned inputValue, char* buff)
{
    *buff++ = ((unsigned int)inputValue & 0xFF000000) >> 24;
    *buff++ = (char)((inputValue & 0x00FF0000) >> 16);
    *buff++ = (inputValue & 0x0000FF00) >> 8;
    *buff++ = inputValue & 0x000000FF;

    return buff;
}

static char* writeMsgToBuff(const char* message, char* buff, unsigned size)
{
    unsigned i = 0;
    for (i = 0; i < size; ++i) {
        *buff++ = *message++;
    }
    return buff;
}

static unsigned prepareMessage(int sequenceNumber, const char* message, int msgID, char* outBuff, unsigned size)
{
    outBuff = writeIntToBuff(sequenceNumber, outBuff);
    outBuff = writeIntToBuff(msgID, outBuff);
    outBuff = writeIntToBuff(size, outBuff);
    outBuff = writeMsgToBuff(message, outBuff, size);

    return 12U + size;
}
