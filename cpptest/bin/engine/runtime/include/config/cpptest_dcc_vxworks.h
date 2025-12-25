/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_DCC 1
#define CPPTEST_DCC_VXWORKS 1

/*
 * Configuration for CERT VxWorks image type
 */
#ifdef CERT
#  ifndef CPPTEST_VXWORKS_CERT
#    define CPPTEST_VXWORKS_CERT 1
#  endif
#  ifndef CPPTEST_ALLOC_IMPL
#    define CPPTEST_ALLOC_IMPL 1
#  endif
#  ifndef CPPTEST_THREADS_ENABLED
#    define CPPTEST_THREADS_ENABLED 0
#  endif
#  ifndef CPPTEST_C_STREAMS_REDIRECT_ENABLED
#    define CPPTEST_C_STREAMS_REDIRECT_ENABLED 0
#  endif
#  ifndef CPPTEST_CSV_DATA_SOURCE_ENABLED
#    define CPPTEST_CSV_DATA_SOURCE_ENABLED 0
#  endif
#  ifndef CPPTEST_HAS_GETENV
#    define CPPTEST_HAS_GETENV 0
#  endif
#  ifndef CPPTEST_GETHOSTBYNAME_ENABLED
#    define CPPTEST_GETHOSTBYNAME_ENABLED 0
#  endif
#  ifndef CPPTEST_RUNTIME_LOG_ENABLED
#    define CPPTEST_RUNTIME_LOG_ENABLED 0
#  endif
#  ifndef CPPTEST_TIME_MODE
#    define CPPTEST_TIME_MODE CPPTEST_TIME_NOTIME
#  endif
#  if !defined(CPPTEST_USE_UNIX_SOCKET_COMMUNICATION) && \
      !defined(CPPTEST_USE_UNIX_SOCKET_UDP_COMMUNICATION) && \
      !defined(CPPTEST_USE_TEMPLATE_COMMUNICATION) && \
      !defined(USE_CUSTOM_COMMUNICATION_CHANNEL)
#    define CPPTEST_USE_UNIX_SOCKET_COMMUNICATION 1
#  endif
#  ifndef CPPTEST_EXIT
#    ifdef __cplusplus
#      define CPPTEST_EXIT_DECL EXTERN_C_LINKAGE void sys_exit(int);
#      define CPPTEST_EXIT(code) sys_exit(code)
#    else
#      define CPPTEST_EXIT_DECL  void sys_exit(int);
#      define CPPTEST_EXIT(code) sys_exit(code)
#    endif
#  endif
#endif

#ifndef CPPTEST_EXPORT
#  define CPPTEST_EXPORT
#endif

#ifndef CPPTEST_IMPORT
#  define CPPTEST_IMPORT
#endif

#ifndef CDECL_CALL
#  define CDECL_CALL
#endif

#ifndef CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING
#  define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 1
#endif

#ifndef CPPTEST_FILE_IO_NOT_THREAD_SAFE
#  define CPPTEST_FILE_IO_NOT_THREAD_SAFE 1
#endif

#define CPPTEST_FLOAT long double

#if !defined(_CPPTEST_ENTRY_POINT_TYPE_DEFINED) && !defined(__RTP__)
/* this blocks main routine generation; we can just directly call 
   test-runner's CppTest_Main */
#  define CPPTEST_EPT_no_main
#  define _CPPTEST_ENTRY_POINT_TYPE_DEFINED
#endif

#ifndef CPPTEST_INSTRUMENTATION

#  include <vxWorks.h>
#  include <version.h>

#  if !defined(CPPTEST_VXWORKS_5) && (!defined(_WRS_VXWORKS_MAJOR) || _WRS_VXWORKS_MAJOR < 6)
#    define CPPTEST_VXWORKS_5
#  endif

#  ifndef CPPTEST_TIME_MODE
#    ifdef CPPTEST_VXWORKS_5
#      define CPPTEST_TIME_MODE CPPTEST_TIME_TICKLIB
#    else
#      define CPPTEST_TIME_MODE CPPTEST_TIME_ANSI
#    endif
#  endif

#  ifndef CPPTEST_USE_STD_NS
#    ifdef CPPTEST_VXWORKS_5
#      define CPPTEST_USE_STD_NS 0
#    else
#      define CPPTEST_USE_STD_NS 1
#    endif
#  endif

#  define CPPTEST_PRINTF_FLOAT double
#  define CPPTEST_PRINTF_FLOAT_FMT "%le"
#  define CPPTEST_SCANF_FLOAT double
#  define CPPTEST_SCANF_FLOAT_FMT "%le"

#endif /* CPPTEST_INSTRUMENTATION */

#ifndef CPPTEST_THREADS_IMPLEMENTATION
#  if (_WRS_VXWORKS_MAJOR > 6) || ((_WRS_VXWORKS_MAJOR == 6) && (_WRS_VXWORKS_MINOR >= 9))
#    define CPPTEST_THREADS_IMPLEMENTATION CPPTEST_THREADS_VXWORKS_KWORD
#  elif defined(_WRS_KERNEL) || defined(CPPTEST_VXWORKS_5)
#    define CPPTEST_THREADS_IMPLEMENTATION CPPTEST_THREADS_VXWORKS_KERNEL
#  elif (_WRS_VXWORKS_MAJOR == 6) && (_WRS_VXWORKS_MINOR >= 6)
#    define CPPTEST_THREADS_IMPLEMENTATION CPPTEST_THREADS_VXWORKS_SMP
#  else
#    define CPPTEST_THREADS_IMPLEMENTATION CPPTEST_THREADS_VXWORKS_RTP
#  endif
#endif

/* Features turned off by default. */

#ifndef CPPTEST_C_STREAMS_REDIRECT_ENABLED
#  define CPPTEST_C_STREAMS_REDIRECT_ENABLED 0
#endif

#ifndef CPPTEST_CPP_STREAMS_REDIRECT_ENABLED
#  define CPPTEST_CPP_STREAMS_REDIRECT_ENABLED 0
#endif

#ifndef CPPTEST_EXTERNAL_ASSERTS_AND_POST_CONDITIONS_ENABLED
#  define CPPTEST_EXTERNAL_ASSERTS_AND_POST_CONDITIONS_ENABLED 0
#endif

#ifndef CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED
#  define CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED 0
#endif

#ifndef CPPTEST_HAS_IO_HEADER
#  define CPPTEST_HAS_IO_HEADER 0
#endif

#ifndef CPPTEST_HAS_MEMORY_HEADER
#  define CPPTEST_HAS_MEMORY_HEADER 0
#endif

#ifndef CPPTEST_HAS_SYS_TIME_HEADER
#  if defined(_WRS_KERNEL) || defined(CPPTEST_VXWORKS_5)
#    define CPPTEST_HAS_SYS_TIME_HEADER 0
#  endif
#endif

#ifndef CPPTEST_HAS_SYS_UIO_HEADER
#  define CPPTEST_HAS_SYS_UIO_HEADER 0
#endif

#if __VERSION_NUMBER__ >= 5900 && __VERSION_NUMBER__ < 6000
# ifndef CPPTEST_TRIGGER_ENABLED
#   define CPPTEST_TRIGGER_ENABLED 0
# endif
#endif

/* End features. */
