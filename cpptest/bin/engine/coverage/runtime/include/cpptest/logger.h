/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_logger_h__
#define __cpptest_logger_h__

#include "cpptest/common.h"

#ifndef CPPTEST_RUNTIME_LOG_ENABLED
#  define CPPTEST_RUNTIME_LOG_ENABLED 0
#endif

#if CPPTEST_RUNTIME_LOG_ENABLED
#  include CPPTEST_stdio
   CPPTEST_using_namespace_std
#endif

# define CPPTEST_FMT_1(msg, arg1) sprintf(_localBuf_, msg, arg1)
# define CPPTEST_FMT_2(msg, arg1, arg2) sprintf(_localBuf_, msg, arg1, arg2)
# define CPPTEST_FMT_3(msg, arg1, arg2, arg3) sprintf(_localBuf_, msg, arg1, arg2, arg3)
# define CPPTEST_FMT_4(msg, arg1, arg2, arg3, arg4) sprintf(_localBuf_, msg, arg1, arg2, arg3, arg4)
# define CPPTEST_FMT_5(msg, arg1, arg2, arg3, arg4, arg5) sprintf(_localBuf_, msg, arg1, arg2, arg3, arg4, arg5)


#if CPPTEST_RUNTIME_LOG_ENABLED > 1
#  define CPPTEST_FATAL(msg) { fprintf(stdout, "%s:%d: %s\n", __FILE__, __LINE__, msg); fflush(stdout); }
#  define CPPTEST_FATAL_FMT(fmt) { char _localBuf_[1024]; fmt; CPPTEST_FATAL(_localBuf_); }
#elif CPPTEST_RUNTIME_LOG_ENABLED == 1
#  define CPPTEST_FATAL(msg) { fprintf(stdout, "%s\n", msg); fflush(stdout); }
#  define CPPTEST_FATAL_FMT(fmt) { char _localBuf_[1024]; fmt; CPPTEST_FATAL(_localBuf_); }
#else
#  define CPPTEST_FATAL(msg)
#  define CPPTEST_FATAL_FMT(fmt)
#endif

#if CPPTEST_RUNTIME_LOG_ENABLED > 1
#  define CPPTEST_ERROR(msg) CPPTEST_FATAL(msg)
#  define CPPTEST_ERROR_FMT(fmt) CPPTEST_FATAL_FMT(fmt)
#else
#  define CPPTEST_ERROR(msg)
#  define CPPTEST_ERROR_FMT(fmt)
#endif

#if CPPTEST_RUNTIME_LOG_ENABLED > 2
#  define CPPTEST_WARN(msg) CPPTEST_FATAL(msg)
#  define CPPTEST_WARN_FMT(fmt) CPPTEST_FATAL_FMT(fmt)
#else
#  define CPPTEST_WARN(msg)
#  define CPPTEST_WARN_FMT(fmt)
#endif

#if CPPTEST_RUNTIME_LOG_ENABLED > 3
#  define CPPTEST_LOG(msg) CPPTEST_FATAL(msg)
#  define CPPTEST_LOG_FMT(fmt) CPPTEST_FATAL_FMT(fmt)
#else
#  define CPPTEST_LOG(msg)
#  define CPPTEST_LOG_FMT(fmt)
#endif

#if CPPTEST_RUNTIME_LOG_ENABLED > 4
#  define CPPTEST_TRACE(msg) CPPTEST_FATAL(msg)
#  define CPPTEST_TRACE_FMT(fmt) CPPTEST_FATAL_FMT(fmt)
#else
#  define CPPTEST_TRACE(msg)
#  define CPPTEST_TRACE_FMT(fmt)
#endif

#endif /* __cpptest_logger_h__ */
