/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */
#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_runtime.h"

#include "CppTestInternal.h"

#if !CPPTEST_PRINTF_IMPL
#  include CPPTEST_stdio
#endif

#if CPPTEST_SYSTEM_ATOMIC_INCREMENT_ENABLED && CPPTEST_HAS_C11_STDATOMIC_HEADER
#  include <stdatomic.h>
#endif

/*--------------------------------------------------------------------------------------------
 * Functions from runtime API (cpptest*)
 *------------------------------------------------------------------------------------------*/

int CDECL_CALL cpptestCharPtrsEqual(const char* expected, const char* actual)
{
    return (0 == cpptestStrCmp(expected, actual));
}

int CDECL_CALL cpptestCharPtrsNEqual(const char* expected, const char* actual, unsigned int maxSize)
{
    return (0 == cpptestStrNCmp(expected, actual, maxSize));
}

#if CPPTEST_WCHAR_ENABLED
int cpptestWCharPtrsEqual(const void* expected, const void* actual)
{
    return (0 == cpptestWStrCmp((const wchar_t*)expected, (const wchar_t*)actual));
}

int cpptestWCharPtrsNEqual(const void* expected, const void* actual, unsigned int maxSize)
{
    return (0 == cpptestWStrNCmp((const wchar_t*)expected, (const wchar_t*)actual, maxSize));
}
#endif

int CDECL_CALL cpptestMemBuffersEqual(const void* expected, const void* actual, unsigned int size)
{
    const char* expectedStr = (const char*)expected;
    const char* actualStr = (const char*)actual;

    if (expectedStr == actualStr) {
        return 1;
    } else if ((0 == expectedStr) || (0 == actualStr)) {
        return 0;
    } else if (size == 0) {
        return 1;
    }
    while (*expectedStr == *actualStr) {
        if (--size == 0U) {
            break;
        }
        ++expectedStr;
        ++actualStr;
    }
    return size == 0U;
}

int CDECL_CALL cpptestFloatsFmtEqual(const char* expected, CPPTEST_FLOAT actual)
{
#if !CPPTEST_PRINTF_IMPL
    char buf[24];
    char* actualStr = buf;
    
    sprintf(buf, CPPTEST_PRINTF_FLOAT_FMT, (CPPTEST_PRINTF_FLOAT)actual);

    while (*actualStr && *expected && *actualStr == *expected) {
        int isExpSign =
            (*actualStr == '+' || *actualStr == '-') &&
            (actualStr != buf) &&
            (*(actualStr - 1) == 'e' || *(actualStr - 1) == 'E');

        ++actualStr;
        ++expected;

        /* 5e+01 is equal to 5e+001 */
        if (isExpSign) {
            while (*actualStr == '0') ++actualStr;
            while (*expected == '0') ++expected;
        }
    }

    return *actualStr == *expected;
#else
    /* Internal sprintf implementation doesnt support float types */
    return 0;
#endif
}



static char** cpptestCmdLineToArgvR(const char* cmdLine, int* readedArgs)
{
    int argNumber = *readedArgs;
    const char* beginArg = cmdLine;
    const char* endArg = cmdLine;
    int insideStr = 0;

    while (*beginArg == ' ' || *beginArg == '\t') {
        ++beginArg;
    }

    if (!*beginArg) {
        char** argv = (char**)localInternalMalloc(sizeof(char*) * (*readedArgs + 1));
        argv[*readedArgs] = 0;
        return argv;
    }

    endArg = beginArg;
    while (*endArg) {
        if (insideStr) {
            if (*endArg == '"') {
                ++endArg;
                insideStr = 0;
            } else {
                if (*endArg == '\\') {
                    endArg += 2;
                } else {
                    ++endArg;
                }
            }
        } else {
            if (*endArg == ' ' || *endArg == '\t') {
                break;
            } else if (*endArg == '\\') {
                endArg += 2;
            } else if (*endArg == '"') {
                insideStr = 1;
                ++endArg;
            } else {
                ++endArg;
            }
        }
    }

    {
    unsigned int argSize = (unsigned int)(endArg - beginArg);
    char* arg = 0;
    char** argv = 0;

    if ((*beginArg == '"') && (*(endArg - 1) == '"')) {
        ++beginArg;
        argSize -= 2U;
    }
    arg = (char*)localInternalMalloc(argSize + 1U);

    ++(*readedArgs);
    cpptestMemCpy(arg, beginArg, argSize);
    arg[argSize] = 0;

    argv = cpptestCmdLineToArgvR(endArg, readedArgs);
    argv[argNumber] = arg;
    return argv;
    }
}


#if CPPTEST_WCHAR_ENABLED

static wchar_t** cpptestCmdLineToArgvWR(const wchar_t* cmdLine, int* readedArgs)
{
    int argNumber = *readedArgs;
    const wchar_t* beginArg = cmdLine;
    const wchar_t* endArg = cmdLine;
    int insideStr = 0;

    while (*beginArg == L' ' || *beginArg == L'\t') {
        ++beginArg;
    }

    if (!*beginArg) {
        wchar_t** argv = (wchar_t**)localInternalMalloc(sizeof(wchar_t*) * (*readedArgs + 1));
        argv[*readedArgs] = 0;
        return argv;
    }

    endArg = beginArg;
    while (*endArg) {
        if (insideStr) {
            if (*endArg == L'"') {
                ++endArg;
                insideStr = 0;
            } else {
                if (*endArg == L'\\') {
                    endArg += 2;
                } else {
                    ++endArg;
                }
            }
        } else {
            if (*endArg == L' ' || *endArg == L'\t') {
                break;
            } else if (*endArg == L'\\') {
                endArg += 2;
            } else if (*endArg == L'"') {
                insideStr = 1;
                ++endArg;
            } else {
                ++endArg;
            }
        }
    }

    {
    unsigned int argSize = (unsigned int)(endArg - beginArg);
    wchar_t* arg = 0;
    wchar_t** argv = 0;

    if ((*beginArg == L'"') && (*(endArg - 1) == L'"')) {
        ++beginArg;
        argSize -= 2U;
    }
    arg = (wchar_t*)localInternalMalloc(sizeof(wchar_t) * (argSize + 1U));

    ++(*readedArgs);
    cpptestMemCpy(arg, beginArg, sizeof(wchar_t) * argSize);
    arg[argSize] = 0U;

    argv = cpptestCmdLineToArgvWR(endArg, readedArgs);
    argv[argNumber] = arg;
    return argv;
    }
}

#endif /* CPPTEST_WCHAR_ENABLED */

const char* CDECL_CALL cpptestStringPool(int id, const char* str) 
{
    return str;
}

/*--------------------------------------------------------------------------------------------
 * Functions from C++Test Runtime API (CppTest_*)
 *------------------------------------------------------------------------------------------*/

char** CDECL_CALL CppTest_CmdLineToArgv(const char* cmdLine, int* argc)
{
    int readedArgs = 0;
    char** argv = cpptestCmdLineToArgvR(cmdLine, &readedArgs);
    *argc = readedArgs;
    return argv;
}

void CDECL_CALL CppTest_FreeArgv(int argc, char* argv[])
{
    int i;
    for (i = 0; i < argc; i++) {
        localInternalFree(argv[i]);
    }
    localInternalFree(argv);
}

#if CPPTEST_WCHAR_ENABLED

wchar_t** CDECL_CALL CppTest_CmdLineToArgvW(const wchar_t* cmdLine, int* argc)
{
    int readedArgs = 0;
    wchar_t** argv = cpptestCmdLineToArgvWR(cmdLine, &readedArgs);
    *argc = readedArgs;
    return argv;
}

void CDECL_CALL CppTest_FreeArgvW(int argc, wchar_t* argv[])
{
    int i;
    for (i = 0; i < argc; i++) {
        localInternalFree(argv[i]);
    }
    localInternalFree(argv);
}

#endif  /* CPPTEST_WCHAR_ENABLED */

int CDECL_CALL CppTest_AtomicIncrement(int* value)
{
#if CPPTEST_SYSTEM_ATOMIC_INCREMENT_ENABLED && defined(CPPTEST_ATOMIC_FETCH_ADD_FUNC)
#  if defined(CPPTEST_ATOMIC_FETCH_ADD_FUNC_MEMORY_MODEL)
    return CPPTEST_ATOMIC_FETCH_ADD_FUNC(value, 1, CPPTEST_ATOMIC_FETCH_ADD_FUNC_MEMORY_MODEL) + 1;
#  else
    return CPPTEST_ATOMIC_FETCH_ADD_FUNC(value, 1) + 1;
#  endif
#elif CPPTEST_SYSTEM_ATOMIC_INCREMENT_ENABLED && CPPTEST_HAS_INTERLOCKED_INCREMENT
    return InterlockedIncrement((LONG*)value);
#else 
    CPPTEST_LOCK_DECLARE(static, atomicLock)
    int result = 0;
    CPPTEST_LOCK(atomicLock)
    result = ++*value;
    CPPTEST_UNLOCK(atomicLock)
    return result;
#endif
}
