/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Test_I_h__
#define __CppTest_Test_I_h__

#include "cpptest_portinfo.h"

#include "cpptest_runtime_i.h"

/* Helper macros used to collect stack trace. */

#if CPPTEST_COLLECT_STACK_TRACE

#ifdef __cplusplus

struct __CPTR_FunctionCallHolder {
    __CPTR_FunctionCallHolder(unsigned int id)
        : funcCallId(id)
#if CPPTEST_EXCEPTIONS_ENABLED && !defined(CPPTEST_CPPTESTCC) 
# if CPPTEST_USE_TRY_CATCH_EXCEPTION_CHECKING
        , uncaughtException(0)
#else
        , uncaughtException(CppTest_uncaughtException())
#endif
#endif
    {
    }
    
    ~__CPTR_FunctionCallHolder()
    {
#if CPPTEST_EXCEPTIONS_ENABLED
# if defined(CPPTEST_CPPTESTCC)
        cpptestStackTraceExitRoutine(funcCallId);
# elif CPPTEST_USE_TRY_CATCH_EXCEPTION_CHECKING
        cpptestStackTraceExitCppRoutine(funcCallId, uncaughtException);
# else
        cpptestStackTraceExitCppRoutine(funcCallId, !uncaughtException && CppTest_uncaughtException());
# endif
#else /* !CPPTEST_EXCEPTIONS_ENABLED */
        cpptestStackTraceExitRoutine(funcCallId);
#endif /* CPPTEST_EXCEPTIONS_ENABLED */
    }
    unsigned int funcCallId;
#if CPPTEST_EXCEPTIONS_ENABLED && !defined(CPPTEST_CPPTESTCC) 
    int uncaughtException;
#endif
};

struct __CPTR_ExceptionHandlerCallHolder {
    __CPTR_ExceptionHandlerCallHolder(unsigned int id)
        : funcCallId(id)
#if CPPTEST_EXCEPTIONS_ENABLED && !defined(CPPTEST_CPPTESTCC) 
# if CPPTEST_USE_TRY_CATCH_EXCEPTION_CHECKING_IN_HANDLER
        , uncaughtException(0)
# endif
#endif
    {
    }
    
    ~__CPTR_ExceptionHandlerCallHolder()
    {
#if CPPTEST_EXCEPTIONS_ENABLED
# if defined(CPPTEST_CPPTESTCC)
        cpptestStackTraceExitExceptionHandler(funcCallId, 0);
# elif CPPTEST_USE_TRY_CATCH_EXCEPTION_CHECKING_IN_HANDLER
        cpptestStackTraceExitExceptionHandler(funcCallId, uncaughtException);
# elif CPPTEST_HAS_UNCAUGHT_EXCEPTION_PROBLEM_IN_EXCEPTION_HANDLER_IF_RETHROW
        cpptestStackTraceExitExceptionHandler(funcCallId, 1);
# else
        cpptestStackTraceExitExceptionHandler(funcCallId, CppTest_uncaughtException());
# endif
#else /* !CPPTEST_EXCEPTIONS_ENABLED */
        cpptestStackTraceExitExceptionHandler(funcCallId, 0);
#endif /* CPPTEST_EXCEPTIONS_ENABLED */
    }
    unsigned int funcCallId;
#if CPPTEST_EXCEPTIONS_ENABLED && !defined(CPPTEST_CPPTESTCC) 
# if CPPTEST_USE_TRY_CATCH_EXCEPTION_CHECKING_IN_HANDLER
    unsigned int uncaughtException;
# endif
#endif
};

#if CPPTEST_EXCEPTIONS_ENABLED && CPPTEST_USE_TRY_CATCH_EXCEPTION_CHECKING && !defined(CPPTEST_CPPTESTCC)
#define CPPTEST_STACK_TRACE_TRY try {
#define CPPTEST_STACK_TRACE_CATCH } catch (...) { __CPTR_CallHolder.uncaughtException = true; throw; }
#else
#define CPPTEST_STACK_TRACE_TRY
#define CPPTEST_STACK_TRACE_CATCH
#endif

#if CPPTEST_EXCEPTIONS_ENABLED && CPPTEST_USE_TRY_CATCH_EXCEPTION_CHECKING_IN_HANDLER && !defined(CPPTEST_CPPTESTCC)
#define CPPTEST_STACK_TRACE_HANDLER_TRY try {
#define CPPTEST_STACK_TRACE_HANDLER_CATCH } catch (...) { __CPTR_CallHolder.uncaughtException = true; throw; }
#else
#define CPPTEST_STACK_TRACE_HANDLER_TRY
#define CPPTEST_STACK_TRACE_HANDLER_CATCH
#endif

/* Function start callback with variable declaration */
#define CPPTEST_STACK_TRACE_FUNC_NO_EXCEPT_START_INFO() \
    __CPTR_FunctionCallHolder __CPTR_CallHolder(cpptestStackTraceFuncStartInfo(__CPTR_tui)); \

#define CPPTEST_STACK_TRACE_FUNC_START_INFO() \
    CPPTEST_STACK_TRACE_FUNC_NO_EXCEPT_START_INFO() \
    CPPTEST_STACK_TRACE_TRY

/* Exit routine callback */
#define CPPTEST_STACK_TRACE_EXIT_ROUTINE_NO_EXCEPT()

#define CPPTEST_STACK_TRACE_EXIT_ROUTINE() \
    CPPTEST_STACK_TRACE_EXIT_ROUTINE_NO_EXCEPT() \
    CPPTEST_STACK_TRACE_CATCH

/* Exception handler start callback with variable declaration */
#define CPPTEST_STACK_TRACE_EXCEPTION_HANDLER_START_INFO() \
    __CPTR_ExceptionHandlerCallHolder __CPTR_CallHolder(cpptestStackTraceExceptionHandlerStartInfo(__CPTR_tui)); \
    CPPTEST_STACK_TRACE_HANDLER_TRY

/* Exit Exception handler callback */
#define CPPTEST_STACK_TRACE_EXIT_EXCEPTION_HANDLER() \
    CPPTEST_STACK_TRACE_HANDLER_CATCH

#else /* __cplusplus */

/* Function start callback with variable declaration */
#define CPPTEST_STACK_TRACE_FUNC_START_INFO() \
    unsigned int __CPTR_FuncCallId = cpptestStackTraceFuncStartInfo(__CPTR_tui);

/* Exit routine callback */
#define CPPTEST_STACK_TRACE_EXIT_ROUTINE() \
    cpptestStackTraceExitRoutine(__CPTR_FuncCallId);

#endif /* __cplusplus */


#ifdef __cplusplus

/* Statement callback */
#define CPPTEST_STACK_TRACE_STMT_INFO(STMT_ID) \
    cpptestStackTraceStmtInfo(STMT_ID, __CPTR_CallHolder.funcCallId);

/* Variable declaration callback */
#define CPPTEST_STACK_TRACE_VARIABLE_INFO(VAR_NAME, STMT_ID) \
    cpptestStackTraceStmtInfo(STMT_ID, __CPTR_CallHolder.funcCallId);

/* Block end callback */
#define CPPTEST_STACK_TRACE_BLOCK_END_INFO(STMT_ID) \
    cpptestStackTraceStmtInfo(STMT_ID, __CPTR_CallHolder.funcCallId);

/* Do while condition callback */
#define CPPTEST_STACK_TRACE_DO_WHILE_COND_INFO(STMT_ID) \
    cpptestStackTraceStmtInfo(STMT_ID, __CPTR_CallHolder.funcCallId);

/* If condition callback */
#define CPPTEST_STACK_TRACE_IF_COND_INFO(STMT_ID) \
    cpptestStackTraceStmtInfo(STMT_ID, __CPTR_CallHolder.funcCallId)

#else /* __cplusplus */

/* Statement callback */
#define CPPTEST_STACK_TRACE_STMT_INFO(STMT_ID) \
    cpptestStackTraceStmtInfo(STMT_ID, __CPTR_FuncCallId);

/* Variable declaration callback */
#define CPPTEST_STACK_TRACE_VARIABLE_INFO(VAR_NAME, STMT_ID) \
    int VAR_NAME = cpptestStackTraceStmtInfo(STMT_ID, __CPTR_FuncCallId);

/* Block end callback */
#define CPPTEST_STACK_TRACE_BLOCK_END_INFO(STMT_ID) \
    cpptestStackTraceStmtInfo(STMT_ID, __CPTR_FuncCallId);

/* Do while condition callback */
#define CPPTEST_STACK_TRACE_DO_WHILE_COND_INFO(STMT_ID) \
    cpptestStackTraceStmtInfo(STMT_ID, __CPTR_FuncCallId);

/* If condition callback */
#define CPPTEST_STACK_TRACE_IF_COND_INFO(STMT_ID) \
    cpptestStackTraceStmtInfo(STMT_ID, __CPTR_FuncCallId)


#endif /* __cplusplus */

#else   /* CPPTEST_COLLECT_STACK_TRACE */

/* Turn off stack trace support */

#define CPPTEST_STACK_TRACE_FUNC_START_INFO()
#define CPPTEST_STACK_TRACE_FUNC_NO_EXCEPT_START_INFO()
#define CPPTEST_STACK_TRACE_EXIT_ROUTINE()
#define CPPTEST_STACK_TRACE_EXIT_ROUTINE_NO_EXCEPT()
#define CPPTEST_STACK_TRACE_EXCEPTION_HANDLER_START_INFO()
#define CPPTEST_STACK_TRACE_EXIT_EXCEPTION_HANDLER()
#define CPPTEST_STACK_TRACE_STMT_INFO(STMT_ID)
#define CPPTEST_STACK_TRACE_VARIABLE_INFO(VAR_NAME, VAR_ID)
#define CPPTEST_STACK_TRACE_BLOCK_END_INFO(BLOCK_ID)
#define CPPTEST_STACK_TRACE_DO_WHILE_COND_INFO(EXPR_ID)
#define CPPTEST_STACK_TRACE_IF_COND_INFO(STMT_ID) 0

#endif  /* CPPTEST_COLLECT_STACK_TRACE */

#endif  /* __CppTest_Test_Framework_h__ */
