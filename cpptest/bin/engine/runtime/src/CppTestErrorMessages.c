/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_runtime.h"

#include "CppTestInternal.h"

#if CPPTEST_SEH_EXCEPTIONS_ENABLED && defined(CPPTEST_WIN32)
#  include <windows.h>
#endif

#if CPPTEST_SIGNALS_HANDLING_ENABLED
#  if !defined(CPPTEST_WIN32)
#    include CPPTEST_signal
#  else
#    define SIGHUP 1
#    define SIGQUIT 3
#    define SIGINT 2
#    define SIGILL 4
#    define SIGTRAP 5
#    define SIGABRT 6
#    define SIGEMT 7
#    define SIGFPE 8
#    define SIGKILL 9
#    define SIGBUS 10
#    define SIGSEGV 11
#    define SIGSYS 12
#    define SIGPIPE 13
#    define SIGALRM 14
#    define SIGTERM 15
#    define SIGURG 16
#    define SIGSTOP 17
#    define SIGTSTP 18
#    define SIGCONT 19
#    define SIGCHLD 20
#    define SIGCLD 20
#    define SIGTTIN 21
#    define SIGTTOU 22
#    define SIGIO 23
#    define SIGPOLL SIGIO
#    define SIGXCPU 24
#    define SIGXFSZ 25
#    define SIGVTALRM 26
#    define SIGPROF 27
#    define SIGWINCH 28
#    define SIGLOST 29
#    define SIGRTMIN 32
#    define SIGUSR1 30
#    define SIGUSR2 31
#  endif
#endif

#if CPPTEST_SEH_EXCEPTIONS_ENABLED && defined(CPPTEST_WIN32)
/**
 * Prepares C++test error code for win32 structured exception.
 *
 * @param code win32 structured exception code
 */
CppTest_ErrorCode localGetHandledWin32ExceptionErrorCode(unsigned int code)
{
    CppTest_ErrorCode descr = CPPTEST_UNKNOWN_EXCEPTION;

    switch (code) {
    case EXCEPTION_ACCESS_VIOLATION:
        descr = CPPTEST_ACCESS_VIOLATION;
        break;
    case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:
        descr = CPPTEST_ARRAY_BOUNDS_EXCEEDED;
        break;
    case EXCEPTION_BREAKPOINT:
        descr = CPPTEST_BREAKPOINT;
        break;
    case EXCEPTION_DATATYPE_MISALIGNMENT:
        descr = CPPTEST_DATATYPE_MISALIGNMENT;
        break;
    case EXCEPTION_FLT_DENORMAL_OPERAND:
        descr = CPPTEST_FLT_DENORMAL_OPERAND;
        break;
    case EXCEPTION_FLT_DIVIDE_BY_ZERO:
        descr = CPPTEST_FLT_DIVIDE_BY_ZERO;
        break;
    case EXCEPTION_FLT_INEXACT_RESULT:
        descr = CPPTEST_FLT_INEXACT_RESULT;
        break;
    case EXCEPTION_FLT_INVALID_OPERATION:
        descr = CPPTEST_FLT_INVALID_OPERATION;
        break;
    case EXCEPTION_FLT_OVERFLOW:
        descr = CPPTEST_FLT_OVERFLOW;
        break;
    case EXCEPTION_FLT_STACK_CHECK:
        descr = CPPTEST_FLT_STACK_CHECK;
        break;
    case EXCEPTION_FLT_UNDERFLOW:
        descr = CPPTEST_FLT_UNDERFLOW;
        break;
    case EXCEPTION_ILLEGAL_INSTRUCTION:
        descr = CPPTEST_ILLEGAL_INSTRUCTION;
        break;
    case EXCEPTION_IN_PAGE_ERROR:
        descr = CPPTEST_IN_PAGE_ERROR;
        break;
    case EXCEPTION_INT_DIVIDE_BY_ZERO:
        descr = CPPTEST_INT_DIVIDE_BY_ZERO;
        break;
    case EXCEPTION_INT_OVERFLOW:
        descr = CPPTEST_INT_OVERFLOW;
        break;
    case EXCEPTION_INVALID_DISPOSITION:
        descr = CPPTEST_INVALID_DISPOSITION;
        break;
    case EXCEPTION_NONCONTINUABLE_EXCEPTION:
        descr = CPPTEST_NONCONTINUABLE_EXCEPTION;
        break;
    case EXCEPTION_PRIV_INSTRUCTION:
        descr = CPPTEST_PRIV_INSTRUCTION;
        break;
    case EXCEPTION_SINGLE_STEP:
        descr = CPPTEST_SINGLE_STEP;
        break;
    case EXCEPTION_STACK_OVERFLOW:
        descr = CPPTEST_STACK_OVERFLOW;
        break;
    default:
        descr = CPPTEST_UNKNOWN_EXCEPTION;
        break;
    }
    
    return descr;
}
#endif


#if CPPTEST_SIGNALS_HANDLING_ENABLED
/**
 * Prepares C++test error code for signal.
 *
 * @param sigNo signal number
 */
CppTest_ErrorCode localGetHandledSignalErrorCode(unsigned int sigNo)
{
    CppTest_ErrorCode descr = CPPTEST_UNKNOWN_SIGNAL;

    switch (sigNo) {
#ifdef SIGHUP
    case SIGHUP:
        descr = CPPTEST_SIGHUP;
        break;
#endif
#ifdef SIGINT
    case SIGINT:
        descr = CPPTEST_SIGINT;
        break;
#endif
#ifdef SIGQUIT
    case SIGQUIT:
        descr = CPPTEST_SIGQUIT;
        break;
#endif
#ifdef SIGILL
    case SIGILL:
        descr = CPPTEST_SIGILL;
        break;
#endif
#ifdef SIGABRT
    case SIGABRT:
        descr = CPPTEST_SIGABRT;
        break;
#endif
#ifdef SIGBUS
    case SIGBUS:
        descr = CPPTEST_SIGBUS;
        break;
#endif
#ifdef SIGFPE
    case SIGFPE:
        descr = CPPTEST_SIGFPE;
        break;
#endif
#ifdef SIGUSR1
    case SIGUSR1:
        descr = CPPTEST_SIGUSR1;
        break;
#endif
#ifdef SIGSEGV
    case SIGSEGV:
        descr = CPPTEST_SIGSEGV;
        break;
#endif
#ifdef SIGUSR2
    case SIGUSR2:
        descr = CPPTEST_SIGUSR2;
        break;
#endif
#ifdef SIGPIPE
    case SIGPIPE:
        descr = CPPTEST_SIGPIPE;
        break;
#endif
#ifdef SIGALRM
    case SIGALRM:
        descr = CPPTEST_SIGALRM;
        break;
#endif
#ifdef SIGTERM                        
    case SIGTERM:
        descr = CPPTEST_SIGTERM;
        break;
#endif
#ifdef SIGSTKFLT
    case SIGSTKFLT:
        descr = CPPTEST_SIGSTKFLT;
        break;
#endif
#ifdef SIGTSTP
    case SIGTSTP:
        descr = CPPTEST_SIGTSTP;
        break;
#endif
#ifdef SIGTTIN
    case SIGTTIN:
        descr = CPPTEST_SIGTTIN;
        break;
#endif
#ifdef SIGTTOU
    case SIGTTOU:
        descr = CPPTEST_SIGTTOU;
        break;
#endif
#ifdef SIGXCPU
    case SIGXCPU:
        descr = CPPTEST_SIGXCPU;
        break;
#endif
#ifdef SIGXFSZ
    case SIGXFSZ:
        descr = CPPTEST_SIGXFSZ;
        break;
#endif
#ifdef SIGVTALRM
    case SIGVTALRM:
        descr = CPPTEST_SIGVTALRM;
        break;
#endif
#ifdef SIGPROF
    case SIGPROF:
        descr = CPPTEST_SIGPROF;
        break;
#endif
#ifdef SIGPOLL
    case SIGPOLL:
        descr = CPPTEST_SIGPOLL;
        break;
#endif
#ifdef SIGTRAP
    case SIGTRAP:
        descr = CPPTEST_SIGTRAP;
        break;
#endif
#ifdef SIGLOST
#if !defined(SIGABRT) || (SIGABRT != SIGLOST)
    case SIGLOST:
        descr = CPPTEST_SIGLOST;
        break;
#endif
#endif
#ifdef SIGEMT
    case SIGEMT:
        descr = CPPTEST_SIGEMT;
        break;
#endif
#ifdef SIGSYS
    case SIGSYS:
        descr = CPPTEST_SIGSYS;
        break;
#endif
    default:
        descr = CPPTEST_UNKNOWN_SIGNAL;
        break;
    }

    return descr;
}
#endif

