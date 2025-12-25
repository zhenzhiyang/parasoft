
#if CPPTEST_MULTI_PROCESSES_LOG

#ifndef PROCESS_ID
#  if defined(_MSC_VER)
#    include <windows.h>
#    define PROCESS_ID (int)GetCurrentProcessId()
#  else
#    include <unistd.h>
#    define PROCESS_ID (int)getpid()
#  endif
#endif /* PROCESS_ID */

static int _processId = 0;

#else /* !CPPTEST_MULTI_PROCESSES_LOG */

#define _processId 0

#endif /* CPPTEST_MULTI_PROCESSES_LOG */

#if !defined(CPPTEST_INT32) || !defined(CPPTEST_INT16)
#  include CPPTEST_limits
#endif /* !defined(CPPTEST_INT32) || !defined(CPPTEST_INT16) */

#ifndef CPPTEST_INT32
#  if UINT_MAX == 0xffffffff
#    define CPPTEST_INT32 int
#    define CPPTEST_UINT32 unsigned int
#  elif USHRT_MAX == 0xffffffff
#    define CPPTEST_INT32 short
#    define CPPTEST_UINT32 unsigned short
#  elif ULONG_MAX == 0xffffffff
#    define CPPTEST_INT32 long
#    define CPPTEST_UINT32 unsigned long
#  else
#    error 32-bit type required; you must define CPPTEST_INT32 and CPPTEST_UINT32
#  endif
#endif /* defined(CPPTEST_INT32) */

#ifndef CPPTEST_INT16
#  if UINT_MAX == 0xffff
#    define CPPTEST_INT16 int
#    define CPPTEST_UINT16 unsigned int
#  elif USHRT_MAX == 0xffff
#    define CPPTEST_INT16 short
#    define CPPTEST_UINT16 unsigned short
#  elif ULONG_MAX == 0xffff
#    define CPPTEST_INT16 long
#    define CPPTEST_UINT16 unsigned long
#  else
#    error 16-bit type required; you must define CPPTEST_INT16 and CPPTEST_UINT16
#  endif
#endif /* defined(CPPTEST_INT16) */

#ifndef CPPTEST_INT8
#  define CPPTEST_INT8 signed char
#  define CPPTEST_UINT8 unsigned char
#endif /* defined(CPPTEST_INT8) */


/* 2(tag) + 2(recLen) + 4(PID) */
#define CHUNK_HEADER_SIZE 8U

static char* marshallWord(CPPTEST_INT16 data, char* buf)
{
    *buf++ = (char)(data & 0x00FF);
    *buf++ = (char)(((CPPTEST_UINT16)data & 0xFF00) >> 8);
    return buf;
}

static char* marshallDWord(CPPTEST_INT32 data, char* buf)
{
    *buf++ = (char)(data & 0x000000FF);
    *buf++ = (char)((data & 0x0000FF00) >> 8);
    *buf++ = (char)((data & 0x00FF0000) >> 16);
    *buf++ = (char)(((CPPTEST_UINT32)data & 0xFF000000) >> 24);
    return buf;
}

static char* marshallHeader(char* buf, unsigned dataLen, int tag)
{
    buf = marshallWord((CPPTEST_INT16)tag, buf);
    buf = marshallWord((CPPTEST_INT16)dataLen, buf);
    buf = marshallDWord(_processId, buf);

    return buf;
}

#if CPPTEST_MULTI_PROCESSES_LOG

static void initializeCommunication(void)
{
    _processId = PROCESS_ID;
    cpptestInitializeStream();
}

#else /* !CPPTEST_MULTI_PROCESSES_LOG */

#define initializeCommunication() cpptestInitializeStream()

#endif /* CPPTEST_MULTI_PROCESSES_LOG */


#if CPPTEST_INTERNAL_BUFFER

static char _sendBuffer[CPPTEST_INTERNAL_BUFFER_SIZE];
static unsigned int _sendBufferPos = 0U;

static void sendBuffer(void)
{
    if (_sendBufferPos > 0U) {
        cpptestSendData(_sendBuffer, _sendBufferPos);
#if CPPTEST_FLUSH_DATA_IMMEDIATELY
        cpptestFlushData();
#endif /* CPPTEST_FLUSH_DATA_IMMEDIATELY */
        _sendBufferPos = 0U;
    }
}

static void sendData(const char* ptr, unsigned int size)
{
    if (CPPTEST_INTERNAL_BUFFER_SIZE - _sendBufferPos < size) {
        sendBuffer();
    }

    if (size > CPPTEST_INTERNAL_BUFFER_SIZE) {
        cpptestSendData(ptr, size);
#if CPPTEST_FLUSH_DATA_IMMEDIATELY
        cpptestFlushData();
#endif /* CPPTEST_FLUSH_DATA_IMMEDIATELY */
    } else if (size > 0U) {
        unsigned i = size;
        char* dst = _sendBuffer + _sendBufferPos;
        
        for (; i != 0; --i) {
            *dst++ = *ptr++;
        }
        _sendBufferPos += size;
    }
}

static void flushData(void)
{
    sendBuffer();
    cpptestFlushData();
}

#else /* CPPTEST_INTERNAL_BUFFER */

#if CPPTEST_FLUSH_DATA_IMMEDIATELY

static void sendData(const char* ptr, unsigned int size)
{
    cpptestSendData(ptr, size);
    cpptestFlushData();
}

#else /* !CPPTEST_FLUSH_DATA_IMMEDIATELY */

#define sendData(PTR, SIZE) cpptestSendData(PTR, SIZE)

#endif /* CPPTEST_FLUSH_DATA_IMMEDIATELY */

#define flushData() cpptestFlushData()

#endif /* CPPTEST_INTERNAL_BUFFER */

static void finalizeCommunication(void)
{
    flushData();
    cpptestFinalizeStream();
}
