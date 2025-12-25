/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Runtime_i_h__
#define __CppTest_Runtime_i_h__

#include "cpptest_portinfo.h"

typedef struct CppTestTranslationUnitInfoStruct
{
    unsigned int id;
    const char *ildb_file;
} CppTestTranslationUnitInfo;

/**
 * Functions defined in CppTestRuntime.c
 * @{
 */

/**
 * Stores information about function start.
 *
 * @param tui translation unit info
 *
 * @return function call identifier
 */
CPPTEST_RUNTIME_API
unsigned int CDECL_CALL cpptestStackTraceFuncStartInfo(CppTestTranslationUnitInfo* tui);

/**
 * Stores information about executed statement.
 *
 * @param stmtId statement id
 * @param funcCallId function call identifier
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestStackTraceStmtInfo(unsigned int stmtId, unsigned int funcCallId);

/**
 * Updates stack info at the exit from a routine.
 * @param funcCallId function call identifier
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestStackTraceExitRoutine(unsigned int funcCallId);

/**
 * Updates stack info at the exit from a routine.
 * @param funcCallId function call identifier
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestStackTraceExitCppRoutine(unsigned int funcCallId, int uncaughtException);

/**
 * Stores information about exception handler start.
 *
 * @param tui translation unit info
 *
 * @return exception handler call identifier
 */
CPPTEST_RUNTIME_API
unsigned int CDECL_CALL cpptestStackTraceExceptionHandlerStartInfo(CppTestTranslationUnitInfo* tui);

/**
 * Updates stack info at the exit from an exception handler.
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestStackTraceExitExceptionHandler(unsigned int funcCallId, int uncaughtException);


/**
 * @}
 */

/**
 * Chckes if exception handling is in progress.
 * This function is declared in runtime but should be defined in testdriver.
 * It must be compiled by native compiler.
 */
EXTERN_C_LINKAGE int CDECL_CALL CppTest_uncaughtException(void);


typedef void (CDECL_CALL *CppTestAtExitCallback)(void);
/**
 * Used before unexpected process exit. 
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestAtExit(CppTestAtExitCallback callback);


EXTERN_C_LINKAGE
void CDECL_CALL cpptestAutoInitializeRuntime(void);

EXTERN_C_LINKAGE
void CDECL_CALL cpptestAutoFinalizerConstructor(void);

EXTERN_C_LINKAGE
void CDECL_CALL cpptestAutoFinalizerDestructor(void);

EXTERN_C_LINKAGE
void CDECL_CALL cpptestAutoFinalizeRuntime(void);

#endif
