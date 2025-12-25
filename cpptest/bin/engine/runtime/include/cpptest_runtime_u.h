/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Runtime_u_h__
#define __CppTest_Runtime_u_h__

#include "cpptest_common.h"
#include "cpptest_system.h"
#include "cpptest_limits.h"
#include "cpptest_float.h"

#if CPPTEST_SETJMP_ENABLED
#  if (defined (_MSC_VER) && defined (UNDER_CE))
#    include <setjmp.h>
#  else
#    ifndef setjmp /* setjmp might be a macro - prevent expansion in following \
                      line */
#       ifdef CPPTEST_GCCTRICORE /* GCCTRICORE bug workaround */
#         include CPPTEST_stdlib
#       endif
#       include CPPTEST_setjmp
#    endif
#  endif
#  if CPPTEST_USE_ANSI_SETJMP
#    undef siglongjmp
#    undef sigsetjmp
#    undef sigjmp_buf
#    define siglongjmp(buf, code) longjmp(buf, code)
#    define sigsetjmp(buf, savesig) setjmp(buf)
#    define sigjmp_buf jmp_buf
#  endif
#endif

/**
 * Value that indicates no line number.
 * An argument for eg. cpptestAssertException
 */
#define CPPTEST_NO_LINE CPPTEST_UINT_MAX
#define CPPTEST_NEW_RUNTIME_API CPPTEST_RUNTIME_API
/**
 * Type declarations
 * @{
 */


#define CPPTEST_FULL_MASK                                       0xFFFFU
#define CPPTEST_ERROR_MASK                                      0xC000U
#define CPPTEST_EXCEPTION_MASK                                  0xF800U


/* No error */
#define CPPTEST_NO_ERROR                                        0x0000U

/* Any error. */
#define CPPTEST_ANY_ERROR                                       0x8000U

/* Assertion failures */
#define CPPTEST_GENERAL_EQUAL_ASSERTION_FAILED                  0x8AA1U
#define CPPTEST_BOOL_EQUAL_ASSERTION_FAILED                     0x8AA2U
#define CPPTEST_INTEGER_EQUAL_ASSERTION_FAILED                  0x8AA3U
#define CPPTEST_UINTEGER_EQUAL_ASSERTION_FAILED                 0x8AA4U
#define CPPTEST_FLOAT_EQUAL_ASSERTION_FAILED                    0x8AA5U
#define CPPTEST_FLOAT_FMT_EQUAL_ASSERTION_FAILED                0x8AA6U
#define CPPTEST_CSTR_EQUAL_ASSERTION_FAILED                     0x8AA7U
#define CPPTEST_WCSTR_EQUAL_ASSERTION_FAILED                    0x8AA8U
#define CPPTEST_CSTRN_EQUAL_ASSERTION_FAILED                    0x8AA9U
#define CPPTEST_WCSTRN_EQUAL_ASSERTION_FAILED                   0x8AAAU
#define CPPTEST_MEM_EQUAL_ASSERTION_FAILED                      0x8AABU
#define CPPTEST_PTR_EQUAL_ASSERTION_FAILED                      0x8AACU
#define CPPTEST_BITS_ASSERTION_FAILED                           0x8AADU
#define CPPTEST_ENUM_EQUAL_ASSERTION_FAILED                     0x8AAEU
#define CPPTEST_GENERAL_EQUAL_FMT_ASSERTION_FAILED              0x8AAFU

#define CPPTEST_GENERAL_ASSERTION_FAILED                        0x8AF9U
#define CPPTEST_THROW_ASSERTION_FAILED                          0x8AFAU
#define CPPTEST_NOTHROW_ASSERTION_FAILED                        0x8AFBU
#define CPPTEST_MEMORY_LEAKS_ASSERTION_FAILED                   0x8AFCU

/* Expectations */
#define CPPTEST_CALL_EXPECTATION_FAILED                         0x8B01U
#define CPPTEST_NULL_CALL_SEQUENCE_EXPECTATION_FAILED           0x8B02U
#define CPPTEST_WRONG_CALL_SEQUENCE_EXPECTATION_FAILED          0x8B03U
#define CPPTEST_INCOMPLETE_CALL_SEQUENCE_EXPECTATION_FAILED     0x8B04U


/* Errors */
#define CPPTEST_ASSERT_CALLED                                   0x8BF1U

#define CPPTEST_MISSING_CPP_EXCEPTION                           0x8F20U
    
#define CPPTEST_EXCEPTION                                       0x9000U

/* C++ Exceptions */
#define CPPTEST_CPP_EXCEPTION                                   0x9100U
#define CPPTEST_STD_EXCEPTION                                   0x9120U

/* Windows structured exceptions */
#define CPPTEST_ACCESS_VIOLATION                                0x9201U
#define CPPTEST_ARRAY_BOUNDS_EXCEEDED                           0x9202U
#define CPPTEST_BREAKPOINT                                      0x9203U
#define CPPTEST_DATATYPE_MISALIGNMENT                           0x9204U
#define CPPTEST_FLT_DENORMAL_OPERAND                            0x9205U
#define CPPTEST_FLT_DIVIDE_BY_ZERO                              0x9206U
#define CPPTEST_FLT_INEXACT_RESULT                              0x9207U
#define CPPTEST_FLT_INVALID_OPERATION                           0x9208U
#define CPPTEST_FLT_OVERFLOW                                    0x9209U
#define CPPTEST_FLT_STACK_CHECK                                 0x920AU
#define CPPTEST_FLT_UNDERFLOW                                   0x920BU
#define CPPTEST_ILLEGAL_INSTRUCTION                             0x920CU
#define CPPTEST_IN_PAGE_ERROR                                   0x920DU
#define CPPTEST_INT_DIVIDE_BY_ZERO                              0x920EU
#define CPPTEST_INT_OVERFLOW                                    0x920FU
#define CPPTEST_INVALID_DISPOSITION                             0x9210U
#define CPPTEST_NONCONTINUABLE_EXCEPTION                        0x9211U
#define CPPTEST_PRIV_INSTRUCTION                                0x9212U
#define CPPTEST_SINGLE_STEP                                     0x9213U
#define CPPTEST_STACK_OVERFLOW                                  0x9214U
#define CPPTEST_UNKNOWN_EXCEPTION                               0x92FFU

/* Unix signals */
#define CPPTEST_SIGHUP                                          0x9901U
#define CPPTEST_SIGINT                                          0x9902U
#define CPPTEST_SIGQUIT                                         0x9903U
#define CPPTEST_SIGILL                                          0x9904U
#define CPPTEST_SIGABRT                                         0x9905U
#define CPPTEST_SIGBUS                                          0x9906U
#define CPPTEST_SIGFPE                                          0x9907U
#define CPPTEST_SIGUSR1                                         0x9908U
#define CPPTEST_SIGSEGV                                         0x9909U
#define CPPTEST_SIGUSR2                                         0x990AU
#define CPPTEST_SIGPIPE                                         0x990BU
#define CPPTEST_SIGALRM                                         0x990CU
#define CPPTEST_SIGTERM                                         0x990DU             
#define CPPTEST_SIGSTKFLT                                       0x990EU
#define CPPTEST_SIGTSTP                                         0x990FU
#define CPPTEST_SIGTTIN                                         0x9910U
#define CPPTEST_SIGTTOU                                         0x9911U
#define CPPTEST_SIGXCPU                                         0x9912U
#define CPPTEST_SIGXFSZ                                         0x9913U
#define CPPTEST_SIGVTALRM                                       0x9914U
#define CPPTEST_SIGPROF                                         0x9915U
#define CPPTEST_SIGPOLL                                         0x9916U
#define CPPTEST_SIGTRAP                                         0x9917U
#define CPPTEST_SIGLOST                                         0x9918U
#define CPPTEST_SIGEMT                                          0x9919U
#define CPPTEST_SIGSYS                                          0x991AU
#define CPPTEST_UNKNOWN_SIGNAL                                  0x99FFU

/* Termination function calls */

/* Function void exit(int code) called */
#define CPPTEST_EXIT_CALLED                                     0x9A01U
/* Function void abort() called */
#define CPPTEST_ABORT_CALLED                                    0x9A02U
/* Function void raise(int sig) called */
#define CPPTEST_RAISE_CALLED                                    0x9A03U
/* Function void _exit(int code) called */
#define CPPTEST__EXIT_CALLED                                    0x9A04U
/* User-defined break called */
#define CPPTEST_USER_BREAK                                      0x9A10U

/* invalid_parameter handler called */
#define CPPTEST_INVALID_PARAM_CALLED                            0x9F11U

/* Timeout (%d seconds) reached. Test interrupted */
#define CPPTEST_TIMEOUT                                         0x9F20U
    
/* Execution failed */
#define CPPTEST_EXECUTION_FAILED                                0x9F30U

/* Too Large Stack Trace*/
#define CPPTEST_TOO_LARGE_STACK_TRACE                           0x9FF1U

/* Data source problems */
#define CPPTEST_DS_UNKNOWN_VALUE                                0xA881U
#define CPPTEST_DS_ERROR_IN_VALUE                               0xA882U
#define CPPTEST_DS_NOT_INITIALIZED                              0xA883U
#define CPPTEST_DS_METHOD_NOT_INITIALIZED                       0xA884U
#define CPPTEST_DS_CSV_ERROR_OPENING_FILE                       0xA891U
#define CPPTEST_DS_CSV_ERROR_READING_FILE                       0xA892U
#define CPPTEST_DS_CSV_NO_DATA_SOURCE                           0xA893U
#define CPPTEST_DS_CSV_UNMATCHED_QUOTE                          0xA894U
#define CPPTEST_DS_CSV_FORBIDDEN_CHAR                           0xA895U
#define CPPTEST_DS_CSV_INVALID_QUOTES                           0xA896U

/* External process calling problem. */
#define CPPTEST_EPC_CANNOT_CREATE_PIPE                          0xA901U
#define CPPTEST_EPC_CANNOT_CREATE_PROCESS                       0xA902U
#define CPPTEST_EPC_CANNOT_GET_PROCESS_EXIT_CODE                0xA903U
#define CPPTEST_EPC_WAITING_FOR_PROCESS_TO_FINISH_FAILED        0xA904U
#define CPPTEST_EPC_CANNOT_DUPLICATE_DESCRIPTOR                 0xA905U

/* Trigger errors: 0xA910U - ... */
#define CPPTEST_TRIGGER_ERROR_ID_START                          0xA911U

/* Enum conversion error */
#define CPPTEST_ECE_INVALID_ENUMERATOR_VALUE                    0xA9A1U
#define CPPTEST_ECE_INVALID_ENUMERATOR_NAME                     0xA9A2U
#define CPPTEST_ECE_INVALID_ENUM_TYPE_NAME                      0xA9A3U

/* Stub callback error */
#define CPPTEST_STUB_CALLBACK_ERROR_INVALID_STUB_ID             0xA9B1U
#define CPPTEST_STUB_CALLBACK_ERROR_DUPLICATED_STUB_ID          0xA9B2U
#define CPPTEST_STUB_CALLBACK_GENERATOR_ERROR_MISSING_STUB_INFO 0xA9B3U
#define CPPTEST_STUB_CALLBACK_ERROR_REMOVED_STUB_ID             0xA9B4U
#define CPPTEST_STUB_CALLBACK_ERROR_MISSING_STUB_CALLBACK_MACRO 0xA9B5U
#define CPPTEST_STUB_CALLBACK_ERROR_MISSING_STUB_TRIGGER_MACRO  0xA9B6U

/* Message format error */
#define CPPTEST_SNPRINTF_BUFFER_TOO_SMALL                       0xA9C1U

typedef unsigned int CppTest_ErrorCode;


/* Runtime commands */
#define CPPTEST_CMD_INITIALIZE_RUNTIME  1U
#define CPPTEST_CMD_FINALIZE_RUNTIME    2U
#define CPPTEST_CMD_TESTSUITE_BEGIN     3U
#define CPPTEST_CMD_TESTSUITE_END       4U
#define CPPTEST_CMD_TESTCASE_BEGIN      5U
#define CPPTEST_CMD_TESTCASE_END        6U
#define CPPTEST_CMD_INITIALIZE_TESTCASE 7U
#define CPPTEST_CMD_FINALIZE_TESTCASE   8U

/* Stub info flags */
#define CPPTEST_STUB_FLAG_HAS_BEEN_REMOVED          1U
#define CPPTEST_STUB_FLAG_HAS_CALLBACK              2U
#define CPPTEST_STUB_FLAG_HAS_TRIGGER               4U
#define CPPTEST_STUB_FLAG_ORIGINAL_DEF_AVAILABLE    8U

#define CPPTEST_GET_STUB_INFO_CONTEXT_CALLBACK      1U
#define CPPTEST_GET_STUB_INFO_CONTEXT_TRIGGER       2U
#define CPPTEST_GET_STUB_INFO_CONTEXT_EXPECTATION   3U
#define CPPTEST_GET_STUB_INFO_CONTEXT_HAS_CALLBACK  4U

/* Pointer to the test case function. */
typedef void (*__CPTR_TestCasePtr)(void);

/* Pointer to the test case break function */
typedef void (CDECL_CALL *__CPTR_TestCaseBreakFuncPtr)(void);

struct _CONTEXT;
struct _EXCEPTION_RECORD;

struct CppTest_DataSource;
struct CppTest_DsCsvData;

typedef struct CppTestEnumeratorStruct CppTestEnumerator;
struct CppTestEnumeratorStruct
{
    const char*     name;
    CPPTEST_INTEGER value;
};

typedef struct CppTestEnumInfoStruct CppTestEnumInfo;
struct CppTestEnumInfoStruct
{
    const char*         name;
    const char*         scope;
    int                 scoped;
    CppTestEnumerator*  enumerators;
};

typedef struct CppTestEnumTypeStringStruct CppTestEnumTypeString;
struct CppTestEnumTypeStringStruct
{
    const char*         str;
    CppTestEnumInfo*    enumInfo;
};

typedef struct CppTest_CheckerStruct CppTest_Checker;
typedef struct CppTest_StubInfoStruct CppTest_StubInfo;
typedef struct CppTest_StubCallInfoStruct CppTest_StubCallInfo;

EXTERN_C_LINKAGE_START
typedef void (CDECL_CALL *CppTest_Checker_Callback)(CppTest_StubInfo* stubInfo, void* data);
typedef void (*CppTest_Stub_Callback)(void);
EXTERN_C_LINKAGE_END

struct CppTest_CheckerStruct
{
    CppTest_Checker* next;
    CppTest_Checker_Callback checker;
    void* data;
};

struct CppTest_StubInfoStruct
{
    const char* userId;
    CppTest_Stub_Callback callbackPtr;
    int lastCallNo;
    unsigned flags;
    CppTest_Checker* firstChecker;
    CppTest_Checker* lastChecker;
};

struct CppTest_StubCallInfoStruct
{
    CppTest_StubInfo* stubInfo;
    int callNo;
};

EXTERN_C_LINKAGE_START
extern CppTest_StubCallInfo *stubCallInfo;
EXTERN_C_LINKAGE_END

#if defined(__cplusplus) && CPPTEST_HAS_RVALUE_REFERENCES

template <class T> class CppTest_StubReturnValue;

template <class T>
class CppTest_StubReturnValue<T&&>
{
public:
    CppTest_StubReturnValue(T&& t) { _ptr = &t; }
    
    CppTest_StubReturnValue(T& t) { _ptr = &t; }

    CppTest_StubReturnValue<T&&>& operator=(T&& t) { _ptr = &t; return *this; }

    CppTest_StubReturnValue<T&&>& operator=(T& t) { _ptr = &t; return *this; }

    operator T&&() { return static_cast<T&&>(*_ptr); }

    T* getPtr() { return _ptr; }

private:
    T* _ptr;
};

#endif /* defined(__cplusplus) && CPPTEST_HAS_RVALUE_REFERENCES */

/**
 * @}
 */


/**
 * Functions defined in CppTestRuntime.c
 * @{
 */

/**
 * Returns name of current test case.
 */
CPPTEST_RUNTIME_API
const char* CDECL_CALL cpptestGetCurrentTestCaseName(void);

/**
 * Returns name of current test suite.
 */
CPPTEST_RUNTIME_API
const char* CDECL_CALL cpptestGetCurrentTestSuiteName(void);

/**
 * Returns current test case iteration number
 */ 
CPPTEST_RUNTIME_API
unsigned int CDECL_CALL cpptestGetCurrentTestCaseIteration(void);

#if CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE
/**
 * Returns parameters of current test case (may be null)
 */ 
CPPTEST_RUNTIME_API
const char* CDECL_CALL cpptestGetCurrentTestCaseParameters(void);
#endif /* CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE */

/**
 * Returns test case souce file
 */ 
CPPTEST_RUNTIME_API
const char* CDECL_CALL cpptestGetCurrentTestCaseFile(void);

/**
 * Returns test case souce file line number
 */ 
CPPTEST_RUNTIME_API
unsigned int CDECL_CALL cpptestGetCurrentTestCaseLine(void);

/**
 * Builds 
 */

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestCommunicationBegin(void);

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestCommunicationEnd(void);

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestTestRunnerBegin(void);

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestTestRunnerEnd(void);

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestTestSuiteBegin(
        const char* name, const char* file, unsigned int line);

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestTestSuiteEnd(void);

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestTestCaseBegin(
        const char* name, CppTest_ErrorCode expectedErrorCode, unsigned int expectedErrorCodeMask, 
        int isCpp, const char* file, unsigned int line);

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestTestCaseEnd(void);

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestDsForCurrentTestCaseInitialized(struct CppTest_DataSource* dataSource);

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestDsTestCaseBegin(const char* name, CppTest_ErrorCode expectedErrorCode, unsigned int expectedErrorCodeMask, int isCpp, const char* file, unsigned int line);

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestDsTestCaseEnd(void);

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestDsTestCaseIterationBegin(unsigned int iteration, const char* signature);

CPPTEST_NEW_RUNTIME_API
void CDECL_CALL cpptestDsTestCaseIterationEnd(void);

#if CPPTEST_FORMAT_API_ENABLED

/**
 * Method used to format text in a printf-like way.
 *
 * @param format text format
 */
#define cpptestFormat CppTest_Format

/**
 * Method used to format text in a printf-like way.
 *
 * @param buffer output buffer
 * @param format text format
 */
CPPTEST_RUNTIME_API
const char* CDECL_CALL cpptestFormatBuffer(char* buffer, const char* format, ...);

/**
 * Method used to format text in a printf-like way.
 *
 * @param format text format
 */
CPPTEST_RUNTIME_API
const char* CDECL_CALL CppTest_Format(const char* format, ...);

#endif /* CPPTEST_FORMAT_API_ENABLED */

/**
 * Checks equality of two C-strings.
 *
 * @param expected expected string
 * @param actual actual string
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestCharPtrsEqual(
        const char* expected, const char* actual);

#if CPPTEST_WCHAR_ENABLED
/**
 * Checks equality of two wide-character C-strings.
 *
 * @param expected expected string
 * @param actual actual string
 */
CPPTEST_RUNTIME_API
int cpptestWCharPtrsEqual(
        const void* expected, const void* actual);

CPPTEST_RUNTIME_API
int cpptestWCharPtrsNEqual(const void* expected, const void* actual, unsigned int maxSize);

#endif

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestUnhandledStructuredExceptionInThread(unsigned int code);
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestUnhandledStructuredExceptionInTestCase(unsigned int code);
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestUnhandledCppExceptionInThread(void);
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestNoExpectedCppExceptionInTestCase(const char *e);
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestUnhandledStdExceptionInTestCase(const char *what);
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestUnhandledCppExceptionInTestCase(void);

/**
 * Informs about Unix signal found.
 *
 * @param code signal/exception code
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestSignalFound(int sigNo);

CPPTEST_RUNTIME_API
__CPTR_TestCaseBreakFuncPtr CDECL_CALL cpptestGetTestCaseBreakFuncPtr(void);

CPPTEST_RUNTIME_API
__CPTR_TestCaseBreakFuncPtr CDECL_CALL cpptestSetTestCaseBreakFuncPtr(__CPTR_TestCaseBreakFuncPtr funcpPtr);


/**
 * @}
 */


/**
 * Macros related to type limits
 * @{
 */

/**
 * Returns maximum value of char type.
 */
#define cpptestLimitsGetMaxChar() (CPPTEST_CHAR_MAX)

/**
 * Returns minimum value of char type.
 */
#define cpptestLimitsGetMinChar() (CPPTEST_CHAR_MIN)

/**
 * Returns maximum value of signed char type.
 */
#define cpptestLimitsGetMaxSignedChar() (CPPTEST_SCHAR_MAX)

/**
 * Returns minimum value of signed char type.
 */
#define cpptestLimitsGetMinSignedChar() (CPPTEST_SCHAR_MIN)

/**
 * Returns maximum value of unsigned char type.
 */
#define cpptestLimitsGetMaxUnsignedChar() (CPPTEST_UCHAR_MAX)


/**
 * Returns maximum value of short type.
 */
#define cpptestLimitsGetMaxShort() (CPPTEST_SHRT_MAX)

/**
 * Returns minimum value of short type.
 */
#define cpptestLimitsGetMinShort() (CPPTEST_SHRT_MIN)

/**
 * Returns maximum value of unsigned short type.
 */
#define cpptestLimitsGetMaxUnsignedShort() (CPPTEST_USHRT_MAX)

/**
 * Returns maximum value of int type.
 */
#define cpptestLimitsGetMaxInt() (CPPTEST_INT_MAX)

/**
 * Returns minimum value of int type.
 */
#define cpptestLimitsGetMinInt() (CPPTEST_INT_MIN)

/**
 * Returns maximum value of unsigned int type.
 */
#define cpptestLimitsGetMaxUnsignedInt() (CPPTEST_UINT_MAX)

/**
 * Returns maximum value of long type.
 */
#define cpptestLimitsGetMaxLong() (CPPTEST_LONG_MAX)

/**
 * Returns minimum value of long type.
 */
#define cpptestLimitsGetMinLong() (CPPTEST_LONG_MIN)

/**
 * Returns maximum value of unsigned long type.
 */
#define cpptestLimitsGetMaxUnsignedLong() (CPPTEST_ULONG_MAX)


/**
 * Returns maximum positive value of float type.
 */
#define cpptestLimitsGetMaxPosFloat() (CPPTEST_FLT_MAX)

/**
 * Returns maximum negative value of float type.
 */
#define cpptestLimitsGetMinNegFloat() (- CPPTEST_FLT_MAX)

/**
 * Returns maximum negative value of float type.
 */
#define cpptestLimitsGetMaxNegFloat() (- CPPTEST_FLT_MIN)

/**
 * Returns maximum positive value of float type.
 */
#define cpptestLimitsGetMinPosFloat() (CPPTEST_FLT_MIN)


/**
 * Returns maximum positive value of double type.
 */
#define cpptestLimitsGetMaxPosDouble() (CPPTEST_DBL_MAX)

/**
 * Returns maximum negative value of double type.
 */
#define cpptestLimitsGetMinNegDouble() (- CPPTEST_DBL_MAX)

/**
 * Returns maximum negative value of double type.
 */
#define cpptestLimitsGetMaxNegDouble() (- CPPTEST_DBL_MIN)

/**
 * Returns maximum positive value of double type.
 */
#define cpptestLimitsGetMinPosDouble() (CPPTEST_DBL_MIN)


/**
 * Returns maximum positive value of long double type.
 */
#define cpptestLimitsGetMaxPosLongDouble() (CPPTEST_LDBL_MAX)

/**
 * Returns maximum negative value of long double type.
 */
#define cpptestLimitsGetMinNegLongDouble() (- CPPTEST_LDBL_MAX)

/**
 * Returns maximum negative value of long double type.
 */
#define cpptestLimitsGetMaxNegLongDouble() (- CPPTEST_LDBL_MIN)

/**
 * Returns maximum positive value of long double type.
 */
#define cpptestLimitsGetMinPosLongDouble() (CPPTEST_LDBL_MIN)

/**
 * @}
 */

/**
 * Functions defined in CppTestApi.c
 * @{
 */

/**
 * Checks current test case's name.
 *
 * @param id test case name
 */
CPPTEST_RUNTIME_API
int CDECL_CALL CppTest_IsCurrentTestCase(const char* id);

/**
 * Returns the name of the currently executed test case.
 */
CPPTEST_RUNTIME_API
const char* CDECL_CALL CppTest_GetCurrentTestCaseName(void);

/**
 * Returns the name of the currently executed test suite.
 */
CPPTEST_RUNTIME_API
const char* CDECL_CALL CppTest_GetCurrentTestSuiteName(void);

/**
 * @}
 */

typedef struct CppTest_StreamRedirectStruct CppTest_StreamRedirect;
typedef void (CDECL_CALL *CppTest_ClearFlush)(void);
typedef int (CDECL_CALL *CppTest_StreamDup)(long, int);

/**
 * Flushes standard output stream (also stdout, std::cout and std::wcout).
 * This function is declared in runtime but should be defined in testdriver.
 * It must be compiled by native compiler.
 */
void CDECL_CALL CppTest_flushStdOutput(void);

/**
 * Flushes standard error output stream (also stderr, std::cerr, std::werr,
 * std::clog and std::wclog).
 * This function is declared in runtime but should be defined in testdriver.
 * It must be compiled by native compiler.
 */
void CDECL_CALL CppTest_flushStdError(void);
 
/**
 * Clears values from standard input.
 * This function is declared in runtime but should be defined in testdriver.
 * It must be compiled by native compiler.
 */ 
void CDECL_CALL CppTest_clearStdInput(void);

int CDECL_CALL CppTest_streamDup(long, int);

#if defined (__CYGWIN__) 
#define CPPTEST_STREAMDUP &CppTest_streamDup
#else
#define CPPTEST_STREAMDUP 0
#endif

/**
 * Functions defined in CppTestStreams.c
 * @{
 */

/**
 * Redirect standard input stream. It should be called before test case 
 * execution. 
 *
 * @param fd Input stream file descriptor
 * @param value NULL terminated string, new input stream value.
 *
 * @return Pointer to CppTest_StreamRedirect structure or NULL in case of error
 */
#define CppTest_RedirectStdInput(value) CppTest_StreamRedirectInput(0, value, &CppTest_clearStdInput, CPPTEST_STREAMDUP)

/**
 * Redirect standard input stream. It should be called before test case 
 * execution. 
 *
 * @param fd Input stream file descriptor
 * @param value data buffer, new input stream value.
 * @param size Size of data buffer
 *
 * @return Pointer to CppTest_StreamRedirect structure or NULL in case of error
 */
#define CppTest_RedirectNStdInput(value, size) CppTest_StreamRedirectNInput(0, value, size,\
    &CppTest_clearStdInput, CPPTEST_STREAMDUP)

/**
 * Redirect standard output stream. It should be called before test case 
 * execution. 
 *
 * @return Pointer to CppTest_StreamRedirect structure or NULL in case of
 *         error
 */
#define CppTest_RedirectStdOutput() CppTest_StreamRedirectOutput(1, &CppTest_flushStdOutput)


/**
 * Redirect standard error stream. It should be called before test case
 * execution. 
 *
 * @return Pointer to CppTest_StreamRedirect structure or NULL in case of 
 *         error
 */
#define CppTest_RedirectStdError() CppTest_StreamRedirectOutput(2, &CppTest_flushStdError)

/**
 * Redirect input stream. It should be called before test case execution.
 *
 * @param fd Input stream file descriptor
 * @param value NULL terminated string, new input stream value.
 * @param ptr Pointer to buffer flushing function (can be NULL)
 * @param ptr1 Pointer to file descriptor duplication function
 *
 * @return Pointer to CppTest_StreamRedirect structure or NULL in case of error
 */
CPPTEST_RUNTIME_API
CppTest_StreamRedirect* CDECL_CALL CppTest_StreamRedirectInput(int fd,
        const char* value, CppTest_ClearFlush ptr, CppTest_StreamDup ptr1);

/**
 * Redirect input stream. It should be called before test case execution. 
 *
 * @param fd Input stream file descriptor
 * @param value data buffer, new input stream value.
 * @param size Size of data buffer
 * @param ptr Pointer to buffer flushing function (can be NULL)
 * @param ptr1 Pointer to file descriptor duplication function
 *
 * @return Pointer to CppTest_StreamRedirect structure or NULL in case of error
 */
CPPTEST_RUNTIME_API
CppTest_StreamRedirect* CDECL_CALL CppTest_StreamRedirectNInput(int fd,
        const char* value, unsigned int size, CppTest_ClearFlush ptr, CppTest_StreamDup ptr1);

/**
 * Redirect output stream. It should be called before test case execution. 
 *
 * @param fd Input stream file descriptor
 * @param ptr Pointer to buffer flushing function (can be NULL)
 *
 * @return Pointer to CppTest_StreamRedirect structure or NULL in case of error
 */
CPPTEST_RUNTIME_API
CppTest_StreamRedirect* CDECL_CALL CppTest_StreamRedirectOutput(int fd,
        CppTest_ClearFlush ptr);

/**
 * Check contents of redirected output stream. Behavior of this function
 * matches execution of strcmp(value, <output stream>).
 * It should be called after test case execution. 
 *
 * @param redirect Stream redirect pointer
 * @param value NULL terminated string to check
 *
 * @return 0 if values match. It returns an integer less than zero if value
 *         is less than stream value or integer greater than zero otherwise.
 */
CPPTEST_RUNTIME_API
int CDECL_CALL CppTest_StreamCompare(CppTest_StreamRedirect* redirect,
        const char* value);

/**
 * Check contents of redirected output stream. Behavior of this function 
 * matches memcmp(value, <output stream>, min(size, size(<output stream>)).
 * If memcmp returns 0 and size of input buffer is less than size of value
 * buffer function returns positive value. If input buffer is greater negative 
 * value is returned. 
 *
 * @param redirect Stream redirect pointer
 * @param value Data buffer
 * @param size Size of data buffer
 *
 * @return 0 if values match. It returns an integer less than zero if value
 *         is less than stream value or integer greater than zero otherwise.
 */
CPPTEST_RUNTIME_API
int CDECL_CALL CppTest_StreamNCompare(CppTest_StreamRedirect* redirect, 
        const char* value, unsigned int size);

/**
 * Search for string pattern in redirected output stream.
 * It should be called after test case execution. 
 *
 * @param redirect Stream redirect pointer
 * @param patter NULL terminated patter to search for
 *
 * @return index if pattern in output stream or -1 if pattern wasn't found.
 */
CPPTEST_RUNTIME_API
int CDECL_CALL CppTest_StreamSearch(CppTest_StreamRedirect* redirect,
        const char* pattern);

/**
 * Search for string pattern in redirected output stream.
 * It should be called after test case execution. 
 *
 * @param redirect Stream redirect pointer
 * @param patter NULL terminated patter to search for
 *
 * @return index if pattern in output stream or -1 if pattern wasn't found.
 */
CPPTEST_RUNTIME_API
int CDECL_CALL CppTest_StreamNSearch(CppTest_StreamRedirect* redirect,
        const char* pattern, unsigned int size);

/**
 * Return data from redirected output stream. It should be called after test
 * case execution. Data buffer is allocated with 'malloc' routine. Caller is
 * responsible for deallocating it.
 *
 * @param redirect Stream redirect pointer 
 * @param len Pointer to value where size of returned buffer is stored
 *
 * @return Data buffer or NULL on failure.
 */
CPPTEST_RUNTIME_API
char* CDECL_CALL CppTest_StreamReadData(CppTest_StreamRedirect* redirect,
        unsigned int* len);
 
/**
 * Reset stream to its original state. Any further access to 
 * the CppTest_StreamRedirect structure results in undefined behavior.
 *
 * @param redirect Stream redirect pointer 
 */
CPPTEST_RUNTIME_API
void CDECL_CALL CppTest_StreamReset(CppTest_StreamRedirect* redirect);

/**
 * Reset all currently redirected streams. After this function finishes any
 * CppTest_StreamRedirect* pointer is invalid.
 *
 */
CPPTEST_RUNTIME_API
void CDECL_CALL CppTest_ClearRedirects(void);

/**
 * @}
 */

/**
 * Returns current data source
 */
CPPTEST_RUNTIME_API struct CppTest_DataSource* CDECL_CALL cpptestGetCurrentDataSource(void);

/**
 * Tells C++test runtime to ignore current stack element in report.
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestIgnoreCurrStackElement(void);


typedef void (CDECL_CALL *CppTestThreadInitCallback)(void);

/**
 * Set callback to the testrunner that make needed initialization for each thread.
 */ 
CPPTEST_RUNTIME_API void CDECL_CALL cpptestSetThreadInitCallback(CppTestThreadInitCallback callback);

/**
 * Initialize runtime.
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestInitializeRuntime(
                        CppTestThreadInitCallback threadInitCallback,
                        CppTest_Property* properties,
                        CppTestEnumTypeString* enumTypeStrings,
                        CppTest_StubInfo** stubInfos,
                        CppTest_System* system);

/**
 * Finalize runtime.
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestFinalizeRuntime(void);

#if CPPTEST_MEMORY_ANALYSIS_ENABLED

/**
 * Check and report memory leaks
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestCheckMemoryLeaks(const char* file, unsigned int line, int isAssert);

#endif /* CPPTEST_MEMORY_ANALYSIS_ENABLED */

typedef struct {
    CPPTEST_INTEGER seconds;
    CPPTEST_INTEGER nanoseconds; /* betwen -999999999 and 999999999, same sign as seconds */
} CppTest_Time;



/**
 *
 * Check and report testcase timeout
 */
CPPTEST_RUNTIME_API void CDECL_CALL cpptestCheckTimeout(void);

/**
 *
 * Inits CppTest_Time structure with given values
 */
CPPTEST_RUNTIME_API CppTest_Time CDECL_CALL CppTest_TimeInit(CPPTEST_INTEGER seconds, CPPTEST_INTEGER nanoseconds);

/**
 * Inits CppTest_Time structure with current time. Time is stored as number of seconds (and
nanoseconds)
 * sine 00:00:00 UTC, January 1, 1970
 */
CPPTEST_RUNTIME_API CppTest_Time CDECL_CALL CppTest_TimeCurrent(void);

/**
 * Returns difference between t1 and t2
 */
CPPTEST_RUNTIME_API CppTest_Time CDECL_CALL CppTest_TimeDiff(CppTest_Time t1, CppTest_Time  t2);

/**
 * Compares two CppTest_Time structures.
 * Returns:
 *   < 0 : If t1 is smaller/earlier than t2
 *  == 0 : If t1 and t2 are equal
 *   > 0 : If t1 is bigger/later than t2
 */
CPPTEST_RUNTIME_API int CDECL_CALL CppTest_TimeCompare(CppTest_Time t1, CppTest_Time t2);

/**
 * Calls 'program' with three parameters: (param1, param2, param3). Program return value is passed in pResult
 * and standard output is returned
 */
EXTERN_C_LINKAGE const char* CDECL_CALL CppTestCallProgramWrapper(const char* program, int* pResult,
        const char* param1, const char* param2, const char* param3);

/**
 * Unhandled exception handler
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestUnhandledExceptionTerminate(void);


/**
 * Exception handle
 */ 
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestAssertException(const char* file, unsigned int line, const char* message,
        const char* arg1, const char* arg2, const char* arg3, const char* arg4, int kind);

EXTERN_C_LINKAGE void CppTest_InitializeRuntime(void);

EXTERN_C_LINKAGE void CppTest_FinalizeRuntime(void);

EXTERN_C_LINKAGE void CppTest_Initialize(void);

EXTERN_C_LINKAGE void CppTest_Finalize(void);

CPPTEST_RUNTIME_API char** CDECL_CALL CppTest_CmdLineToArgv(const char* cmdLine, int* argc);

CPPTEST_RUNTIME_API void CDECL_CALL CppTest_FreeArgv(int argc, char* argv[]);

#if CPPTEST_WCHAR_ENABLED

CPPTEST_RUNTIME_API CppTest_wchar_t** CDECL_CALL CppTest_CmdLineToArgvW(const CppTest_wchar_t* cmdLine, int* argc);

CPPTEST_RUNTIME_API void CDECL_CALL CppTest_FreeArgvW(int argc, CppTest_wchar_t* argv[]);

#endif  /* CPPTEST_WCHAR_ENABLED */

EXTERN_C_LINKAGE int CppTest_Main(int argc, char* argv[]);

#if CPPTEST_WCHAR_ENABLED

EXTERN_C_LINKAGE int CppTest_MainW(int argc, CppTest_wchar_t* argv[]);

#endif  /* CPPTEST_WCHAR_ENABLED */

EXTERN_C_LINKAGE void CppTest_ModuleMain(int startAfter);

CPPTEST_RUNTIME_API const char* CDECL_CALL cpptestStringPool(int id, const char* str);

CPPTEST_RUNTIME_API void CDECL_CALL cpptestValidateTriggerName(const char* triggerName, const char* file, unsigned int line);

CPPTEST_RUNTIME_API CppTest_StubInfo* CDECL_CALL cpptestGetStubInfo(const char* userId, unsigned context, const char* file, unsigned int line);

CPPTEST_RUNTIME_API void CDECL_CALL cpptestRegisterStubCallback(const char* userId, CppTest_Stub_Callback callbackPtr, const char* file, unsigned int line);

CPPTEST_RUNTIME_API void CDECL_CALL cpptestUnregisterStubCallback(const char* userId, const char* file, unsigned int line);

CPPTEST_RUNTIME_API void CDECL_CALL cpptestUnregisterAllStubCallbacks(void);

CPPTEST_RUNTIME_API int CDECL_CALL cpptestCallStubCallback(const char* userId, ...);

CPPTEST_RUNTIME_API void CDECL_CALL cpptestCallTriggerCallback(const char* userId);

CPPTEST_RUNTIME_API int CDECL_CALL cpptestIsOriginalDefinitionAvailable(void);

CPPTEST_RUNTIME_API int CDECL_CALL cpptestHasStubCallback(const char* userId, const char* file, unsigned int line);

CPPTEST_RUNTIME_API CppTest_StubInfo* CDECL_CALL cpptestStubCalled(CppTest_StubInfo* stubInfo);

CPPTEST_RUNTIME_API CppTest_Stub_Callback CDECL_CALL cpptestStubInvokeCallback(CppTest_StubCallInfo* sci);

CPPTEST_RUNTIME_API CppTest_StubInfo* cpptestStubInfo(const char* userId);

int CDECL_CALL CppTest_IsCurrentContext(const char* context);

#if defined(CPPTEST_WIN32) && CPPTEST_SEH_EXCEPTIONS_ENABLED != 0
# if !defined(CPPTEST_MSVC)

EXTERN_C_LINKAGE int CDECL_CALL cpptestUnhandledStructuredExceptionInTestCaseHandler(
        struct _EXCEPTION_RECORD* exception, void* b , struct _CONTEXT* c, void* d);

# endif /* !defined(CPPTEST_MSVC) */
#endif /* defined(CPPTEST_WIN32) && CPPTEST_SEH_EXCEPTIONS_ENABLED != 0 */

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptestDsMalloc(CppTest_SizeType size);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestDsFree(void* str);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestDsCsvError(CppTest_ErrorCode errorCode, const char * err, 
        const char * file, unsigned int line, unsigned int column);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestDsCsvErrorOpeningFile(const char * err, const char * file);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestNoDsError(const char* dataSourceName);
    
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestDsErrorInValue(const char* value);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestDsUnknownValue(const char* name);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestDsNotInitialized(void);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestDsMethodNotInitialized(const char* method);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestAssertCall(const char *message, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestExitCall(int exitCode);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestAbortCall(void);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestRiseCall(int exitCode);

#if CPPTEST_WCHAR_ENABLED && defined(_MSC_VER)
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestInvalidParamCalled(const CppTest_wchar_t * expression, const CppTest_wchar_t * function, 
        const CppTest_wchar_t * file, unsigned int line);
#endif

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestTooLargeStackTrace(unsigned int maxAllowedStackTraceDepth);


CPPTEST_RUNTIME_API
void CDECL_CALL cpptestTestCaseNotValidated(const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestTriggerError(const char *triggerName, unsigned int errorCode, const void* details, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestReport(const char* txt, CppTest_StubCallInfo* stubCallInfo, const char *file, unsigned line, int reportStackTrace);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestReportBool(const char* txt, int value, CppTest_StubCallInfo* stubCallInfo, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestReportInteger(const char* txt, CPPTEST_INTEGER value, CppTest_StubCallInfo* stubCallInfo, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestReportUInteger(const char* txt, CPPTEST_UINTEGER value, CppTest_StubCallInfo* stubCallInfo, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestReportFloat(const char* txt, CPPTEST_FLOAT value, CppTest_StubCallInfo* stubCallInfo, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestReportCStr(const char* txt, const char* value, CppTest_StubCallInfo* stubCallInfo, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestReportCStrN(const char* txt, const char* value, unsigned int maxSize, CppTest_StubCallInfo* stubCallInfo, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestReportMemBuffer(const char* txt, const void* value, unsigned int size, CppTest_StubCallInfo* stubCallInfo, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestReportPtr(const char* txt, int isNull, CppTest_StubCallInfo* stubCallInfo, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestReportEnum(const char* txt, CppTestEnumInfo* enumInfo, CPPTEST_INTEGER value, 
        CppTest_StubCallInfo* stubCallInfo, int isCpp, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestTriggerReport(const char* triggerName, const char* txt, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestPostConditionBool(const char* valueString, int value, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestPostConditionInteger(const char* valueString, CPPTEST_INTEGER value, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestPostConditionUInteger(const char* valueString, CPPTEST_UINTEGER value, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestPostConditionFloat(const char* valueString, CPPTEST_FLOAT value, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestPostConditionCStr(const char* valueString, const char* value, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestPostConditionCStrN(const char* valueString, const char* value, unsigned int maxSize, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestPostConditionMemBuffer(const char* valueString, const void* value, unsigned int size, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestPostConditionPtr(const char* valueString, int isNull, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestPostConditionExternal(const char* userMessage, const char* ret, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestPostConditionEnum(CppTestEnumInfo* enumInfo, const char* valueString, CPPTEST_INTEGER value, 
        int isCpp, const char *file, unsigned line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestExternalProcessError(CppTest_ErrorCode errorCode, const char * err);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestExternalProcessErrorFull(CppTest_ErrorCode errorCode, const char * err, 
        const char* program, const char* param1, const char* param2, const char* param3);



CPPTEST_RUNTIME_API
int CDECL_CALL cpptestAssertion(int value, const char* userMessage, const char* conditionStr, 
        CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestBitAssertion(int value, unsigned int mask, unsigned int expected, unsigned int actual, const char* userMessage, const char* actualStr,
        CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestEqualAssertion(int value, const char* userMessage, const char* expectedStr, const char* actualStr, 
         CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestBoolEqualAssertion(int value, int expected, int actual, const char* userMessage, const char* expectedStr, const char* actualStr,
         CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestIntegerEqualAssertion(int value, CPPTEST_INTEGER expected, CPPTEST_INTEGER actual,
        int hasDelta, CPPTEST_INTEGER delta, unsigned int* arrayIndex,
        const char* userMessage, const char* expectedStr, const char* actualStr, 
        CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestUIntegerEqualAssertion(int value, CPPTEST_UINTEGER expected, CPPTEST_UINTEGER actual,
        int hasDelta, CPPTEST_UINTEGER delta, unsigned int* arrayIndex,
        const char* userMessage, const char* expectedStr, const char* actualStr, 
        CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestFloatEqualAssertion(int value, CPPTEST_FLOAT expected, CPPTEST_FLOAT actual,
        int hasDelta, CPPTEST_FLOAT delta, unsigned int* arrayIndex,
        const char* userMessage, const char* expectedStr, const char* actualStr, 
        CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestFloatFmtEqualAssertion(int value, CPPTEST_FLOAT actual, const char* userMessage, 
        const char* expectedStr, const char* actualStr, 
        CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestCstrEqualAssertion(int value, const char* expected, const char* actual, unsigned int* arrayIndex,
        const char* userMessage, const char* expectedStr, const char* actualStr, 
        CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestCstrNEqualAssertion(int value, const char* expected, const char* actual, unsigned int maxSize, const char* userMessage, 
        const char* expectedStr, const char* actualStr, 
        CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestMemBufferEqualAssertion(int value, const void* expected, const void* actual, 
        unsigned int size, const char* userMessage, 
        const char* expectedStr, const char* actualStr, 
        CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestPtrEqualAssertion(int value, const void* expected, const void* actual, unsigned int* arrayIndex,
        const char* userMessage, const char* expectedStr, const char* actualStr, 
        CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

#if CPPTEST_WCHAR_ENABLED

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestWCstrEqualAssertion(int value, const CppTest_wchar_t* expected, const CppTest_wchar_t* actual, unsigned int* arrayIndex,
        const char* userMessage, const char* expectedStr, const char* actualStr, 
        CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

#endif  /* CPPTEST_WCHAR_ENABLED */

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestEnumEqualAssertion(int value, CppTestEnumInfo* enumInfo, CPPTEST_INTEGER expected, CPPTEST_INTEGER actual,
        const char* userMessage, const char* expectedStr, const char* actualStr,
        CppTest_StubCallInfo* stubCallInfo, int isCpp, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestEqualAssertionFmt(int value, int hasDelta, unsigned int* arrayIndex,
        const char* expectedStr, const char* actualStr, 
        char* expectedFmt, char* actualFmt, char* deltaFmt,
        int size, int* snprintfResults, 
        CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestThrowAssertion(int value, const char* userMessage, const char* exceptionTypeStr, 
         CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestNoThrowAssertion(int value, const char* userMessage, 
         CppTest_StubCallInfo* stubCallInfo, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestTriggerAssertion(const char* triggerName, const char* userMessage, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestNoExpectedExceptionInTestCase(const char *e);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestStdExceptionInTestCase(const char *what);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestExceptionInTestCase(void);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestTestCaseDisabled(const char* name, const char* file, unsigned int line);


CPPTEST_RUNTIME_API
int CDECL_CALL cpptestCharPtrsNEqual(const char* expected, const char* actual, unsigned int maxSize);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestMemBuffersEqual(const void* expected, const void* actual, unsigned int size);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestFloatsFmtEqual(const char* expected, CPPTEST_FLOAT actual);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestTimeout(CPPTEST_UINTEGER timeout);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestUserBreak(const char* file, unsigned int line);

#if CPPTEST_SETJMP_ENABLED

CPPTEST_RUNTIME_API
CPPTEST_C_std sigjmp_buf* CDECL_CALL cpptestGetJmpBuf(void);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestSetJmpCalled(int jmpCalled);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestGetJmpCalled(void);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestSetJmpReturn(int jmpReturn);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestGetJmpReturn(void);

#endif /* CPPTEST_SETJMP_ENABLED */

typedef struct CppTestRuntimeCommandHandlerNodeStruct CppTestRuntimeCommandHandlerNode;

struct CppTestRuntimeCommandHandlerNodeStruct {
    /* Previous runtime command handler */
    CppTestRuntimeCommandHandlerNode* prev;
    /* runtime command handler */
    void (CDECL_CALL *handler)(unsigned int commandId);
};

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestAddRuntimeCommandHandler(CppTestRuntimeCommandHandlerNode* handler);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestExecuteRuntimeCommand(unsigned int commandId); 


EXTERN_C_LINKAGE void CDECL_CALL cpptestTestCaseSlave(__CPTR_TestCasePtr tc);


typedef struct CppTestExpectationStruct CppTestExpectation;
typedef struct CppTestCallSequenceNodeStruct CppTestCallSequenceNode;

struct CppTestCallSequenceNodeStruct
{
    CppTest_StubInfo* stubInfo;
    int times;
    unsigned int calls;
    CppTestCallSequenceNode* prev;
    CppTestCallSequenceNode* next;
    CppTestExpectation* expectation;
};


struct CppTestExpectationStruct
{
    CppTestExpectation* next;
    const char*         file;
    unsigned int        line;
    unsigned int        reported;
    unsigned int        passed;

    void (CDECL_CALL *endOfCheckExpectation)(CppTestExpectation* expectation);

    union {
        struct {
            int min;
            int max;
            CppTest_StubInfo* stubInfo;
            int calls;
        } expectedCalls;
      
        struct {
            CppTestCallSequenceNode* first;
            CppTestCallSequenceNode* last;
            CppTestCallSequenceNode* it;
            int isLoop;
            int repeat;
            int inside;
        } sequence;
      
    } variant;
};


EXTERN_C_LINKAGE void CDECL_CALL cpptestCreateCallExpectation(const char* funcId, int min, int max, const char* file, unsigned int line);


typedef struct CppTestCallSequenceExpectationStruct CppTestCallSequenceExpectation;
struct CppTestCallSequenceExpectationStruct
{
    CppTestCallSequenceExpectation* (CDECL_CALL *Add)(const char* funcId);
    CppTestCallSequenceExpectation* (CDECL_CALL *AddNTimes)(const char* funcId, int times);
    CppTestCallSequenceExpectation* (CDECL_CALL *AddAnyTimes)(const char* funcId);
};

EXTERN_C_LINKAGE CppTestCallSequenceExpectation* CDECL_CALL cpptestCreateCallSequenceExpectation(int isLoop, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestCallExpectationAssertion(CppTestExpectation* expectation);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestNullCallSequenceExpectationAssertion(CppTestExpectation* expectation, const char* funcId);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestWrongCallSequenceExpectationAssertion(CppTestExpectation* expectation, const char* funcId, const char* expectedFuncId);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestIncompleteCallSequenceExpectationAssertion(CppTestExpectation* expectation);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestCallSequenceExpectationPassed(CppTestExpectation* expectation);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestAddChecker(CppTest_StubInfo* stubInfo, CppTest_Checker* checker);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestRemoveAllCheckers(void);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestCallCheckers(CppTest_StubInfo* stubInfo);

CPPTEST_RUNTIME_API
int CDECL_CALL CppTest_AtomicIncrement(int* value);

CPPTEST_RUNTIME_API
CppTestEnumInfo* CDECL_CALL cpptestGetEnumInfo(int dummy, const char* enumTypeStr, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
CPPTEST_INTEGER CDECL_CALL cpptestGetEnumeratorValueFromTable(CppTestEnumInfo* enumInfo, const char* enumeratorStr, 
                                                              int isCpp, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
const char* CDECL_CALL cpptestGetEnumeratorStrFromTable(CppTestEnumInfo* enumInfo, CPPTEST_INTEGER value, 
                                                        int isCpp, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
CPPTEST_INTEGER CDECL_CALL cpptestGetEnumeratorValue(int dummy, const char* enumTypeStr, const char* enumeratorNameStr, 
                                                     int isCpp, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
const char* CDECL_CALL cpptestGetEnumeratorStr(int dummy, const char* enumTypeStr, CPPTEST_INTEGER value, 
                                               int isCpp, const char* file, unsigned int line);

#endif  /* __CppTest_Runtime_u_h__ */
