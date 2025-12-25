/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

/**************************************************************************************************/
/*                                                                                                */
/*                                                                                                */
/*                               C++test Runtime Library                                          */
/*                                                                                                */
/*                                                                                                */
/**************************************************************************************************/
#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest/cpptest.h"
#include "cpptest/logger.h"

#include "cpptest/impl/common.inc"

#define DISABLED 0
#define ENABLED 1

/**************************************************************************************************/
/* 1 Communication configuration                                                                  */
/**************************************************************************************************/

#ifndef CPPTEST_INTERNAL_BUFFER
#  define CPPTEST_INTERNAL_BUFFER DISABLED
#endif

#ifndef CPPTEST_INTERNAL_BUFFER_SIZE
#  define CPPTEST_INTERNAL_BUFFER_SIZE 512U
#endif

#ifndef CPPTEST_MULTI_PROCESSES_LOG
#  define CPPTEST_MULTI_PROCESSES_LOG DISABLED
#endif

#ifndef CPPTEST_FLUSH_DATA_IMMEDIATELY
#  define CPPTEST_FLUSH_DATA_IMMEDIATELY DISABLED
#endif

/***********************************************************************/
/* 1.1 No Communication Implementation                                 */
/***********************************************************************/ 
#ifndef CPPTEST_NULL_COMMUNICATION
#  define CPPTEST_NULL_COMMUNICATION DISABLED
#endif

#if CPPTEST_NULL_COMMUNICATION

#include "cpptest/impl/transport/null.inc"

#endif /* CPPTEST_NULL_COMMUNICATION */

/***********************************************************************/
/* 1.2 File Communication Implementation                               */
/***********************************************************************/ 
#ifndef CPPTEST_FILE_COMMUNICATION
#  define CPPTEST_FILE_COMMUNICATION DISABLED
#endif

#if CPPTEST_FILE_COMMUNICATION

#ifndef CPPTEST_LOG_FILE_NAME
#  define CPPTEST_LOG_FILE_NAME "cpptest_results.clog"
#endif

#ifndef CPPTEST_LOG_FILE_APPEND
#  define CPPTEST_LOG_FILE_APPEND 1
#endif

#include "cpptest/impl/transport/file.inc"

#endif /* CPPTEST_FILE_COMMUNICATION */

/***********************************************************************/
/* 1.3 Split file Communication Implementation                      */
/***********************************************************************/ 
#ifndef CPPTEST_SPLIT_FILE_COMMUNICATION
#  define CPPTEST_SPLIT_FILE_COMMUNICATION DISABLED
#endif

#if CPPTEST_SPLIT_FILE_COMMUNICATION

#ifndef CPPTEST_LOG_FILE_NAME
#  define CPPTEST_LOG_FILE_NAME "cpptest_results.clog"
#endif

#ifndef CPPTEST_MAX_ALLOWED_NUMBER_OF_BYTES_PER_FILE
#  define CPPTEST_MAX_ALLOWED_NUMBER_OF_BYTES_PER_FILE 2000000000
#endif

#include "cpptest/impl/transport/file_split.inc"

#endif /* CPPTEST_SPLIT_FILE_COMMUNICATION */

/***********************************************************************/
/* 1.4 Unix Socket Communication Implementation                        */
/***********************************************************************/ 
#ifndef CPPTEST_UNIX_SOCKET_COMMUNICATION
#  define CPPTEST_UNIX_SOCKET_COMMUNICATION DISABLED
#endif

#if CPPTEST_UNIX_SOCKET_COMMUNICATION

#ifndef CPPTEST_LOG_SOCKET_HOST
#  define CPPTEST_LOG_SOCKET_HOST "localhost"
#endif

#ifndef CPPTEST_LOG_SOCKET_PORT
#  define CPPTEST_LOG_SOCKET_PORT 2345
#endif

#ifndef CPPTEST_GETHOSTBYNAME_ENABLED
#  define CPPTEST_GETHOSTBYNAME_ENABLED 1
#endif

#include "cpptest/impl/transport/socket_tcp_unix.inc"

#endif /* CPPTEST_UNIX_SOCKET_COMMUNICATION */

/***********************************************************************/
/* 1.5 Unix UDP Socket Communication Implementation                    */
/***********************************************************************/ 
#ifndef CPPTEST_UNIX_SOCKET_UDP_COMMUNICATION
#  define CPPTEST_UNIX_SOCKET_UDP_COMMUNICATION DISABLED
#endif

#if CPPTEST_UNIX_SOCKET_UDP_COMMUNICATION

#ifndef CPPTEST_LOG_SOCKET_HOST
#  define CPPTEST_LOG_SOCKET_HOST "localhost"
#endif

#ifndef CPPTEST_LOG_SOCKET_PORT
#  define CPPTEST_LOG_SOCKET_PORT 2345
#endif

#ifndef CPPTEST_GETHOSTBYNAME_ENABLED
#  define CPPTEST_GETHOSTBYNAME_ENABLED 1
#endif

#include "cpptest/impl/transport/socket_udp_unix.inc"

#endif /* CPPTEST_UNIX_SOCKET_UDP_COMMUNICATION */

/***********************************************************************/
/* 1.6 Windows Socket Communication Implementation                     */
/***********************************************************************/ 
#ifndef CPPTEST_WIN_SOCKET_COMMUNICATION
#  define CPPTEST_WIN_SOCKET_COMMUNICATION DISABLED
#endif

#if CPPTEST_WIN_SOCKET_COMMUNICATION

#ifndef CPPTEST_LOG_SOCKET_HOST
#  define CPPTEST_LOG_SOCKET_HOST "localhost"
#endif

#ifndef CPPTEST_LOG_SOCKET_PORT
#  define CPPTEST_LOG_SOCKET_PORT 2345
#endif

#ifndef CPPTEST_GETHOSTBYNAME_ENABLED
#  define CPPTEST_GETHOSTBYNAME_ENABLED 1
#endif

#include "cpptest/impl/transport/socket_tcp_windows.inc"

#endif /* CPPTEST_WIN_SOCKET_COMMUNICATION */

/***********************************************************************/
/* 1.7 Serial port on Linux Communication Implementation               */
/***********************************************************************/ 
#ifndef CPPTEST_RS232_UNIX_COMMUNICATION
#  define CPPTEST_RS232_UNIX_COMMUNICATION DISABLED
#endif

#if CPPTEST_RS232_UNIX_COMMUNICATION

#ifndef CPPTEST_RS232_DEVICE_NAME
#  define CPPTEST_RS232_DEVICE_NAME "COM1"
#endif

#ifndef CPPTEST_RS232_BAUD_RATE
#  define CPPTEST_RS232_BAUD_RATE B19200
#endif

#ifndef CPPTEST_RS232_BYTE_SIZE
#  define CPPTEST_RS232_BYTE_SIZE 8
#endif

#ifndef CPPTEST_RS232_PARITY
#  define CPPTEST_RS232_PARITY 0
#endif

#ifndef CPPTEST_RS232_STOP_BIT
#  define CPPTEST_RS232_STOP_BIT 0
#endif

#ifndef CPPTEST_RS232_TIMEOUT
#  define CPPTEST_RS232_TIMEOUT /*one hour*/3600000
#endif

#include "cpptest/impl/transport/rs232_unix.inc"

#endif /* CPPTEST_RS232_UNIX_COMMUNICATION */

/***********************************************************************/
/* 1.8 Serial port on Windows Communication Implementation             */
/***********************************************************************/ 
#ifndef CPPTEST_RS232_WIN_COMMUNICATION
#  define CPPTEST_RS232_WIN_COMMUNICATION DISABLED
#endif

#if CPPTEST_RS232_WIN_COMMUNICATION

#ifndef CPPTEST_RS232_DEVICE_NAME
#  define CPPTEST_RS232_DEVICE_NAME "COM1"
#endif

#ifndef CPPTEST_RS232_BAUD_RATE
#  define CPPTEST_RS232_BAUD_RATE 19200
#endif

#ifndef CPPTEST_RS232_BYTE_SIZE
#  define CPPTEST_RS232_BYTE_SIZE 8
#endif

#ifndef CPPTEST_RS232_PARITY
#  define CPPTEST_RS232_PARITY NOPARITY
#endif

#ifndef CPPTEST_RS232_STOP_BIT
#  define CPPTEST_RS232_STOP_BIT ONESTOPBIT
#endif

#ifndef CPPTEST_RS232_TIMEOUT
#  define CPPTEST_RS232_TIMEOUT /*one hour*/3600000
#endif

#include "cpptest/impl/transport/rs232_windows.inc"

#endif /* CPPTEST_RS232_WIN_COMMUNICATION */

/***********************************************************************/
/* 1.9 RS232STM32F103ZE port Communication Implementation              */
/***********************************************************************/ 
#ifndef CPPTEST_RS232_STM32F103ZE_COMMUNICATION
#  define CPPTEST_RS232_STM32F103ZE_COMMUNICATION DISABLED
#endif

#if CPPTEST_RS232_STM32F103ZE_COMMUNICATION

#include "cpptest/impl/transport/rs232_STM32F103ZE.inc"

#endif /* CPPTEST_RS232_STM32F103ZE_COMMUNICATION */

/***********************************************************************/
/* 1.10 NXT Communication Implementation                               */
/***********************************************************************/ 
#ifndef CPPTEST_NXT_COMMUNICATION
#  define CPPTEST_NXT_COMMUNICATION DISABLED
#endif

#if CPPTEST_NXT_COMMUNICATION

#include "cpptest/impl/transport/nxt.inc"

#endif /* CPPTEST_NXT_COMMUNICATION */

/***********************************************************************/
/* 1.11 Hew Simulator IO Communication Implementation                  */
/* Log file must be with full path                                     */
/***********************************************************************/ 
#ifndef CPPTEST_HEW_SIMIO_COMMUNICATION
#  define CPPTEST_HEW_SIMIO_COMMUNICATION DISABLED
#endif

#if CPPTEST_HEW_SIMIO_COMMUNICATION

#ifndef CPPTEST_LOG_FILE_NAME
#  define CPPTEST_LOG_FILE_NAME "c:\\tmp\\cpptest_results_hew_9_3.clog"
#endif

#ifndef CPPTEST_LOG_FILE_APPEND
#  define CPPTEST_LOG_FILE_APPEND 0
#endif

#include "cpptest/impl/transport/hew_sim_io.inc"

#endif /* CPPTEST_HEW_SIMIO_COMMUNICATION */

/***********************************************************************/
/* 1.12 Lauterbach FDX Communication Implementation                    */
/***********************************************************************/ 
#ifndef CPPTEST_LAUTERBACH_FDX_COMMUNICATION
#  define CPPTEST_LAUTERBACH_FDX_COMMUNICATION DISABLED
#endif

#if CPPTEST_LAUTERBACH_FDX_COMMUNICATION

#include "cpptest/impl/transport/lauterbach_fdx.inc"

#endif /* CPPTEST_LAUTERBACH_FDX_COMMUNICATION */

/***********************************************************************/
/* 1.13 ITM Communication Implementation                               */
/***********************************************************************/ 
#ifndef CPPTEST_ITM_COMMUNICATION
#  define CPPTEST_ITM_COMMUNICATION DISABLED
#endif

#if CPPTEST_ITM_COMMUNICATION

#include "cpptest/impl/transport/itm.inc"

#endif /* CPPTEST_ITM_COMMUNICATION */

/***********************************************************************/
/* 1.14 Custom Communication Implementation                            */
/***********************************************************************/
#ifndef CPPTEST_CUSTOM_COMMUNICATION
#  define CPPTEST_CUSTOM_COMMUNICATION DISABLED
#endif

#if CPPTEST_CUSTOM_COMMUNICATION

static int cpptestInitializeStream(void)
{
    /* Custom implementation */
    return 1;
}

static void cpptestFinalizeStream(void)
{
    /* Custom implementation */
}

static int cpptestSendData(const char* data, unsigned size)
{
    /* Custom implementation */
    return 1;
}

static int cpptestFlushData(void)
{
    /* Custom implementation */
    return 1;
}

#endif /* CPPTEST_CUSTOM_COMMUNICATION */

/**************************************************************************************************/
/* 2 Multithreading configuration                                                                 */
/**************************************************************************************************/ 

/***********************************************************************/
/* 2.1 No Multithreading Implementation                                */
/***********************************************************************/ 
#ifndef CPPTEST_NO_THREADS
#  define CPPTEST_NO_THREADS DISABLED
#endif

#if CPPTEST_NO_THREADS

#include "cpptest/impl/thread/null.inc"

#endif /* CPPTEST_NO_THREADS */

/***********************************************************************/
/* 2.2 Windows Multithreading Implementation                           */
/***********************************************************************/ 
#ifndef CPPTEST_WINDOWS_THREADS
#  define CPPTEST_WINDOWS_THREADS DISABLED
#endif

#if CPPTEST_WINDOWS_THREADS

#include "cpptest/impl/thread/windows.inc"

#endif /* CPPTEST_WINDOWS_THREADS */

/***********************************************************************/
/* 2.3 Unix Multithreading Implementation                              */
/***********************************************************************/ 
#ifndef CPPTEST_UNIX_THREADS
#  define CPPTEST_UNIX_THREADS DISABLED
#endif

#if CPPTEST_UNIX_THREADS

#include "cpptest/impl/thread/unix.inc"

#endif /* CPPTEST_UNIX_THREADS */

/***********************************************************************/
/* 2.4 VxWorks Multithreading Implementation                           */
/***********************************************************************/ 
#ifndef CPPTEST_VXWORKS_THREADS
#  define CPPTEST_VXWORKS_THREADS DISABLED
#endif

#if CPPTEST_VXWORKS_THREADS

#include "cpptest/impl/thread/vxworks.inc"

#endif /* CPPTEST_VXWORKS_THREADS */

/***********************************************************************/
/* 2.5 Custom Multithreading Implementation                            */
/***********************************************************************/ 

#ifndef CPPTEST_CUSTOM_THREADS
#  define CPPTEST_CUSTOM_THREADS DISABLED
#endif

#if CPPTEST_CUSTOM_THREADS

static int cpptestLock(void)
{
    /* Custom implementation */
    return 1;
}

static int cpptestUnlock(void)
{
    /* Custom implementation */
    return 1;
}

#endif /* CPPTEST_CUSTOM_THREADS */

/**************************************************************************************************/
/* 3 Initialization/Finalization                                                                  */
/**************************************************************************************************/ 

#ifndef CPPTEST_AUTO_INITIALIZATION
#  define CPPTEST_AUTO_INITIALIZATION ENABLED
#endif


static void CppTest_CustomInitialize(void)
{
    /* Custom initialization code */
}

static void CppTest_CustomFinalize(void)
{
    /* Custom finalization code */
}


/**************************************************************************************************/
/* C++test runtime implementation                                                                 */
/**************************************************************************************************/ 

#include "cpptest/impl/transport.inc"
#include "cpptest/impl/runtime.inc"
#include "cpptest/impl/coverage.inc"


