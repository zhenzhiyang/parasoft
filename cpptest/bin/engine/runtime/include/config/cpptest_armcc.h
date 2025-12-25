/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_ARMCC 1

#ifndef CPPTEST_EXPORT
#  define CPPTEST_EXPORT
#endif

#ifndef CPPTEST_IMPORT
#  define CPPTEST_IMPORT
#endif

#ifndef CDECL_CALL
#  define CDECL_CALL
#endif

#ifdef CPPTEST_KEIL_UV3
#  define CPPTEST_KEIL_UV
#endif

/* Needed for armclang */
#if (defined(__UVISION_VERSION) && defined(__clang__))
#  ifndef CPPTEST_TIME_MODE
#    define CPPTEST_TIME_MODE CPPTEST_TIME_NOTIME
#  endif
__asm(".global __use_no_semihosting\n\t");
#endif

#ifndef CPPTEST_TIME_MODE
#  ifdef CPPTEST_KEIL_UV
#    define CPPTEST_TIME_MODE CPPTEST_TIME_NOTIME
#  else
#    define CPPTEST_TIME_MODE CPPTEST_TIME_ANSI
#  endif
#endif

#ifndef CPPTEST_USE_STD_NS
#  if __ARMCC_VERSION < 300000
#    define CPPTEST_USE_STD_NS 0
#  else
#    define CPPTEST_USE_STD_NS 1
#  endif
#endif

#if  __ARMCC_VERSION >= 6000000 && __aarch64__ == 1
/* Clang base ARM compiler is missing long double support */
#  define CPPTEST_FLOAT double
#  define CPPTEST_HAS_LONG_DOUBLE 0
#  define CPPTEST_PRINTF_FLOAT_FMT "%le"
#  define CPPTEST_SCANF_FLOAT_FMT "%le"
#else
#  define CPPTEST_FLOAT long double
#  define CPPTEST_PRINTF_FLOAT_FMT "%Le"
#  define CPPTEST_SCANF_FLOAT_FMT "%Le"
#endif
#define CPPTEST_PRINTF_FLOAT CPPTEST_FLOAT
#define CPPTEST_SCANF_FLOAT CPPTEST_FLOAT

#ifndef CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING
#  define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 1
#endif

#ifndef CPPTEST_MAX_MESSAGE_SIZE
#    define CPPTEST_MAX_MESSAGE_SIZE 1024U
#endif

#ifdef CPPTEST_KEIL_UV
#  if __ARMCC_VERSION > 5000000 && __ARMCC_VERSION < 6000000
// force no semihosting for MDK > 4.54 (armcc 410894)
// practically starting from MDK 4.60 (armcc 5020028)
#    pragma import(__use_no_semihosting)
#  endif
#  define CPPTEST_CSV_DATA_SOURCE_ENABLED 0
#  ifdef __MICROLIB
#    define CPPTEST_EXIT_DECL EXTERN_C_LINKAGE void _sys_exit(int);
#    define CPPTEST_EXIT(CODE) _sys_exit(CODE)
#    define CPPTEST_EXIT
#  endif
#  ifndef _CPPTEST_ENTRY_POINT_TYPE_DEFINED
#    define CPPTEST_EPT_void_main_no_args_with_exit
#    define _CPPTEST_ENTRY_POINT_TYPE_DEFINED
#    ifndef CPPTEST_EXIT
#      define CPPTEST_EXIT_DECL EXTERN_C_LINKAGE void _sys_exit(int);
#      define CPPTEST_EXIT
#    endif
#    define EXIT_STATEMENT _sys_exit(0);
#  endif
#if !defined(USE_CUSTOM_COMMUNICATION_CHANNEL) && \
    !defined(CPPTEST_USE_ITM_COMMUNICATION) && \
    !defined(CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION) && \
    !defined(CPPTEST_USE_TEMPLATE_COMMUNICATION)
#define CPPTEST_USE_RS232_STM32F103ZE_COMMUNICATION
#endif
#endif

#ifdef CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION
#  define CPPTEST_FDX_ARM 1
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

#ifndef CPPTEST_EXCEPTIONS_ENABLED
#  if __ARMCC_VERSION < 300000 || !defined(__EXCEPTIONS)
#    define CPPTEST_EXCEPTIONS_ENABLED 0
#  endif
#endif

#ifndef CPPTEST_THREADS_ENABLED
#  define CPPTEST_THREADS_ENABLED 0
#endif

#ifndef CPPTEST_THREADS_IMPLEMENTATION
#  define CPPTEST_THREADS_IMPLEMENTATION CPPTEST_NO_THREADS
#endif

#ifndef CPPTEST_RS232_SAFE_MODE
#  define CPPTEST_RS232_SAFE_MODE 0
#endif

#ifndef CPPTEST_HAS_GETENV
#  define CPPTEST_HAS_GETENV 0
#endif

#if defined(__ARMCOMPILER_VERSION)
#  define CPPTEST_HAS_ASSERT_HEADER 1
#endif

#ifndef CPPTEST_HAS_UNISTD_HEADER
#  define CPPTEST_HAS_UNISTD_HEADER 0
#endif

#ifndef CPPTEST_HAS_FCNTL_HEADER
#  define CPPTEST_HAS_FCNTL_HEADER 0
#endif

#ifndef CPPTEST_HAS_SYS_UIO_HEADER
#  define CPPTEST_HAS_SYS_UIO_HEADER 0
#endif

#ifndef CPPTEST_HAS_SYS_MMAN_HEADER
#  define CPPTEST_HAS_SYS_MMAN_HEADER 0
#endif

#ifndef CPPTEST_HAS_SYS_STAT_HEADER
#  define CPPTEST_HAS_SYS_STAT_HEADER 0
#endif

#ifndef CPPTEST_HAS_AIO_HEADER
#  define CPPTEST_HAS_AIO_HEADER 0
#endif

#ifndef CPPTEST_HAS_UTIME_HEADER
#  define CPPTEST_HAS_UTIME_HEADER 0
#endif

#ifndef CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED
#  define CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED 0
#endif

#if __ARMCC_VERSION < 200000
# ifndef CPPTEST_NAMESPACES_ALLOWED
#   define CPPTEST_NAMESPACES_ALLOWED 0
# endif

#endif

/* End features. */
