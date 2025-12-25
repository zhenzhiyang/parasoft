/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Internal_h__
#define __CppTest_Internal_h__

#include "cpptest_portinfo.h"
#include "cpptest_runtime.h"

#if CPPTEST_RUNTIME_LOG_ENABLED
#  include CPPTEST_stdio
#endif

#if CPPTEST_THREADS_ENABLED

#define CPPTEST_THREADS_VXWORKS_KERNELORKWORD \
    (CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KERNEL) || \
    (CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KWORD)

#define CPPTEST_THREADS_VXWORKS_RTPORSMP \
    (CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_RTP) || \
    (CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_SMP)

#define CPPTEST_THREADS_VXWORKS \
    CPPTEST_THREADS_VXWORKS_KERNELORKWORD || CPPTEST_THREADS_VXWORKS_RTPORSMP

# if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
#  include <windows.h>
# elif CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_POSIX
#  include <pthread.h>
# elif CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KERNEL
#  include <taskLib.h>
#  include <taskVarLib.h>
#  include <taskHookLib.h>
#  include <semLib.h>
# elif CPPTEST_THREADS_VXWORKS_RTPORSMP
#  include <taskLib.h>
#  include <semLib.h>
#  include <tlsLib.h>
# elif CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KWORD
#  include <taskLib.h>
#  include <semLib.h>
# else
#  error "Unknown kind of threads implementation"
# endif
#endif

#define INITIALIZED_RUNTIME_REQUIRED(RETURN_VALUE)                          \
    if (!localRuntimeInitialized) {                                         \
        if (localAutoInitializationAllowed()) {                             \
            cpptestInitializeRuntime(0, 0, 0, 0, 0);                        \
        } else {                                                            \
            return RETURN_VALUE;                                            \
        }                                                                   \
    }

#define INITIALIZED_COMMUNICATION_REQUIRED()                                \
    if (!localCommunicationInitialized) {                                   \
        localInitializeCommunication();                                     \
    }

#define NO_RETURN_VALUE

#ifndef CPPTEST_TEST_LOG_ENABLED
#define CPPTEST_TEST_LOG_ENABLED 1
#endif

#ifndef CPPTEST_TEST_LOG_FILE
#define CPPTEST_TEST_LOG_FILE "cpptest_results.tlog"
#endif

#ifndef CPPTEST_TEST_LOG_APPEND
#define CPPTEST_TEST_LOG_APPEND 1
#endif

#ifndef CPPTEST_COVERAGE_LOG_ENABLED
#define CPPTEST_COVERAGE_LOG_ENABLED 1
#endif

#ifndef CPPTEST_COVERAGE_LOG_FILE
#define CPPTEST_COVERAGE_LOG_FILE "cpptest_results.clog"
#endif

#ifndef CPPTEST_COVERAGE_LOG_HOST
#define CPPTEST_COVERAGE_LOG_HOST "localhost"
#endif

#ifndef CPPTEST_COVERAGE_LOG_PORT
#define CPPTEST_COVERAGE_LOG_PORT 2345
#endif

#ifndef CPPTEST_COVERAGE_LOG_APPEND
#define CPPTEST_COVERAGE_LOG_APPEND 1
#endif

#ifndef CPPTEST_COVERAGE_OPTIMIZED
#define CPPTEST_COVERAGE_OPTIMIZED 1
#endif

#ifndef CPPTEST_APPLICATION_MODE
#define CPPTEST_APPLICATION_MODE 1
#endif

#ifndef CPPTEST_MAX_ALLOWED_NUMBER_OF_BYTES_PER_FILE
#define CPPTEST_MAX_ALLOWED_NUMBER_OF_BYTES_PER_FILE 2000000000
#endif

/**
 * Represents test case result.
 */
typedef enum {
    CPPTEST_RESULT_UNKNOWN = 0,
    CPPTEST_RESULT_OK = 1,
    CPPTEST_RESULT_CANCELED = 2,
    CPPTEST_RESULT_FAILED = 3
} CppTest_TestCaseResult;

/* C++test info message id */

#define CPPTEST_MSG_TEST_HEADER             0x5448U  /* TH Test log header */

#define CPPTEST_MSG_TESTSUITE_BEGIN         0x5342U  /* SB Test suite begin */
#define CPPTEST_MSG_TESTSUITE_END           0x5345U  /* SE Test suite end */
#define CPPTEST_MSG_TESTCASE_BEGIN          0x4342U  /* CB Test case begin */
#define CPPTEST_MSG_TESTCASE_END            0x4345U  /* CE Test case end */
#define CPPTEST_MSG_DS_TESTCASE_BEGIN       0x4442U  /* DB Data source test case begin */
#define CPPTEST_MSG_DS_TESTCASE_END         0x4445U  /* DE Data source test case end */
#define CPPTEST_MSG_DS_ITERATION_BEGIN      0x4942U  /* IB Data source iteration begin */
#define CPPTEST_MSG_DS_ITERATION_END        0x4945U  /* IE Data source iteration end */
#define CPPTEST_MSG_EXIT_TEST               0x4554U  /* ET */
#define CPPTEST_MSG_TESTCASE_DISABLED       0x5444U  /* TD Test case execution disabled */
#define CPPTEST_MSG_TEST_END                0x5445U  /* TE End of test */
#define CPPTEST_MSG_STACK_TRACE_TABLE       0x5454U  /* TT StackTrace table */ 

#define CPPTEST_MSG_MEMORY_ALLOC            0x4D41U  /* MA Dynamic memory block allocation */
#define CPPTEST_MSG_MEMORY_REALLOC          0x4D52U  /* MR Dynamic memory block reallocation */
#define CPPTEST_MSG_MEMORY_FREE             0x4D46U  /* MF Dynamic memory block deallocation */
#define CPPTEST_MSG_MEMORY_OUT              0x4D4FU  /* MO Memory block is no longer monitored by C++test */
#define CPPTEST_MSG_GLOBAL_MEMORY_ALLOC     0x4741U  /* GA Global memory allocation */
#define CPPTEST_MSG_TRANSLATION_UNIT_INFO   0x5455U  /* TU Translation unit info */

/* C++test warning message id */

#define CPPTEST_MSG_TOO_MANY_MSGS           0x776DU  /* wm Messages limit (100) reached. */
#define CPPTEST_MSG_NOT_VALIDATED           0x7776U  /* wv Test case not validated */

/* C++test outcome id */

#define CPPTEST_MSG_POST_CONDITION_BOOL                 0x3142U  /* 1B CPPTEST_POST_CONDITION_BOOL call */
#define CPPTEST_MSG_POST_CONDITION_INTEGER              0x3143U  /* 1C CPPTEST_POST_CONDITION_INTEGER call */
#define CPPTEST_MSG_POST_CONDITION_UINTEGER             0x3144U  /* 1D CPPTEST_POST_CONDITION_UINTEGER call */
#define CPPTEST_MSG_POST_CONDITION_FLOAT                0x3145U  /* 1E CPPTEST_POST_CONDITION_FLOAT call */
#define CPPTEST_MSG_POST_CONDITION_CSTR                 0x3147U  /* 1G CPPTEST_POST_CONDITION_CSTR call */
#define CPPTEST_MSG_POST_CONDITION_CSTR_N               0x3149U  /* 1I CPPTEST_POST_CONDITION_CSTR_N call */
#define CPPTEST_MSG_POST_CONDITION_MEM_BUFFER           0x314BU  /* 1K CPPTEST_POST_CONDITION_MEM_BUFFER call */
#define CPPTEST_MSG_POST_CONDITION_PTR                  0x314CU  /* 1L CPPTEST_POST_CONDITION_PTR call */
#define CPPTEST_MSG_POST_CONDITION_EXTERNAL             0x3161U  /* 1a CPPTEST_POST_CONDITION_EXTERNAL call */
#define CPPTEST_MSG_POST_CONDITION_ENUM                 0x3162U  /* 1b CPPTEST_POST_CONDITION_ENUM call */

/* C++test report id */

#define CPPTEST_MSG_REPORT                              0x3190U
#define CPPTEST_MSG_REPORT_BOOL                         0x3192U
#define CPPTEST_MSG_REPORT_INTEGER                      0x3193U
#define CPPTEST_MSG_REPORT_UINTEGER                     0x3194U
#define CPPTEST_MSG_REPORT_FLOAT                        0x3195U
#define CPPTEST_MSG_REPORT_CSTR                         0x3197U
#define CPPTEST_MSG_REPORT_CSTR_N                       0x3199U
#define CPPTEST_MSG_REPORT_MEM_BUFFER                   0x319BU
#define CPPTEST_MSG_REPORT_PTR                          0x319CU
#define CPPTEST_MSG_REPORT_ENUM                         0x319DU

/* Passed assertion reports */
#define CPPTEST_GENERAL_EQUAL_ASSERTION                 0x32A1U
#define CPPTEST_BOOL_EQUAL_ASSERTION                    0x32A2U
#define CPPTEST_INTEGER_EQUAL_ASSERTION                 0x32A3U
#define CPPTEST_UINTEGER_EQUAL_ASSERTION                0x32A4U
#define CPPTEST_FLOAT_EQUAL_ASSERTION                   0x32A5U
#define CPPTEST_FLOAT_FMT_EQUAL_ASSERTION               0x32A6U
#define CPPTEST_CSTR_EQUAL_ASSERTION                    0x32A7U
#define CPPTEST_WCSTR_EQUAL_ASSERTION                   0x32A8U
#define CPPTEST_CSTRN_EQUAL_ASSERTION                   0x32A9U
#define CPPTEST_WCSTRN_EQUAL_ASSERTION                  0x32AAU
#define CPPTEST_MEM_EQUAL_ASSERTION                     0x32ABU
#define CPPTEST_PTR_EQUAL_ASSERTION                     0x32ACU
#define CPPTEST_BITS_ASSERTION                          0x32ADU
#define CPPTEST_ENUM_EQUAL_ASSERTION                    0x32AEU
#define CPPTEST_GENERAL_EQUAL_FMT_ASSERTION             0x32AFU

#define CPPTEST_GENERAL_ASSERTION                       0x32F9U
#define CPPTEST_THROW_ASSERTION                         0x32FAU
#define CPPTEST_NOTHROW_ASSERTION                       0x32FBU

#define CPPTEST_CALL_EXPECTATION                        0x3301U
#define CPPTEST_CALL_SEQUENCE_EXPECTATION               0x3302U

/* C++test memory violation is */

#define CPPTEST_DANGLING_POINTER_R_VIOLATION            0xA511U
#define CPPTEST_DANGLING_POINTER_W_VIOLATION            0xA512U
#define CPPTEST_DANGLING_POINTER_RW_VIOLATION           0xA513U
#define CPPTEST_DANGLING_POINTER_A_VIOLATION            0xA514U
#define CPPTEST_DANGLING_POINTER_D_VIOLATION            0xA515U
    
#define CPPTEST_WILD_POINTER_R_VIOLATION                0xA521U
#define CPPTEST_WILD_POINTER_W_VIOLATION                0xA522U
#define CPPTEST_WILD_POINTER_RW_VIOLATION               0xA523U
    
#define CPPTEST_NULL_POINTER_R_VIOLATION                0xA531U
#define CPPTEST_NULL_POINTER_W_VIOLATION                0xA532U
#define CPPTEST_NULL_POINTER_RW_VIOLATION               0xA533U
#define CPPTEST_NULL_POINTER_A_VIOLATION                0xA534U
#define CPPTEST_NULL_POINTER_D_VIOLATION                0xA535U

#define CPPTEST_OUT_OF_RANGE_R_VIOLATION                0xA541U
#define CPPTEST_OUT_OF_RANGE_W_VIOLATION                0xA542U
#define CPPTEST_OUT_OF_RANGE_RW_VIOLATION               0xA543U
#define CPPTEST_OUT_OF_RANGE_D_VIOLATION                0xA545U
#define CPPTEST_OUT_OF_RANGE_RA_VIOLATION               0xA546U
#define CPPTEST_OUT_OF_RANGE_WA_VIOLATION               0xA547U
#define CPPTEST_OUT_OF_RANGE_RWA_VIOLATION              0xA548U
#define CPPTEST_OUT_OF_RANGE_AI_VIOLATION               0xA549U

#define CPPTEST_READING_UNINITIALIZED_MEMORY_VIOLATION  0xA550U

#define CPPTEST_FREEING_DANGLING_POINTER_VIOLATION      0xA611U
#define CPPTEST_FREEING_MEMORY_ILLEGALLY_VIOLATION      0xA612U
#define CPPTEST_FREEING_LOCAL_MEMORY_VIOLATION          0xA613U
#define CPPTEST_FREEING_NULL_POINTER_VIOLATION          0xA614U
#define CPPTEST_FREEING_CORRUPTED_MEMORY_VIOLATION      0xA615U
#define CPPTEST_FREEING_GLOBAL_MEMORY_VIOLATION         0xA616U

#define CPPTEST_MALLOC_SIZE_ZERO_VIOLATION              0xA621U

#define CPPTEST_CALLOC_ELEMENTS_ZERO_VIOLATION          0xA631U
#define CPPTEST_CALLOC_SIZE_ZERO_VIOLATION              0xA632U

#define CPPTEST_REALLOC_DANGLING_POINTER_VIOLATION      0xA641U
#define CPPTEST_REALLOC_ILLEGAL_POINTER_VIOLATION       0xA642U
#define CPPTEST_REALLOC_LOCAL_POINTER_VIOLATION         0xA643U
#define CPPTEST_REALLOC_GLOBAL_POINTER_VIOLATION        0xA644U
#define CPPTEST_REALLOC_SIZE_ZERO_VIOLATION             0xA648U

#define CPPTEST_MEMORY_LEAK_VIOLATION                   0xA701U


/* C++test message argument id */

#define CPPTEST_ARG_CONTROL                 0x00U

#define CPPTEST_ARG_TEST_NAME               0x10U
#define CPPTEST_ARG_TESTSUITE_NAME          0x11U
#define CPPTEST_ARG_TESTCASE_NAME           0x12U
#define CPPTEST_ARG_TESTCASE_PARAMETERS     0x13U
#define CPPTEST_ARG_TESTCASE_RESULT         0x14U
#define CPPTEST_ARG_EVENT_FILE              0x15U
#define CPPTEST_ARG_EVENT_LINE              0x16U
#define CPPTEST_ARG_EVENT_TIME_STAMP        0x17U
#define CPPTEST_ARG_EVENT_THREAD_ID         0x18U
#define CPPTEST_ARG_EXPECTED_ERROR          0x19U
#define CPPTEST_ARG_TIMEOUT_VALUE           0x1AU
#define CPPTEST_ARG_USER_MESSAGE            0x1BU
#define CPPTEST_ARG_TC_MAX_MESSAGES         0x1CU
#define CPPTEST_ARG_EXCEPTION_NAME          0x1DU
#define CPPTEST_ARG_EXCEPTION_WHAT          0x1EU
#define CPPTEST_ARG_CONDITION               0x1FU
#define CPPTEST_ARG_EXPECTED_STR            0x20U
#define CPPTEST_ARG_ACTUAL_STR              0x21U
#define CPPTEST_ARG_EXPECTED                0x22U
#define CPPTEST_ARG_ACTUAL                  0x23U
#define CPPTEST_ARG_STRERROR                0x24U
#define CPPTEST_ARG_ASSERT_MESSAGE          0x25U
#define CPPTEST_ARG_EXECUTABLE              0x26U
#define CPPTEST_ARG_EXIT_CODE               0x27U
#define CPPTEST_ARG_POST_CONDITION_EXPR     0x28U
#define CPPTEST_ARG_POST_CONDITION_VALUE    0x29U
#define CPPTEST_ARG_FULL_STACK_TRACE        0x2AU
#define CPPTEST_ARG_DS_VALUE                0x2BU
#define CPPTEST_ARG_DS_COLUMN_NAME          0x2CU
#define CPPTEST_ARG_DS_FILE                 0x2DU
#define CPPTEST_ARG_DS_LINE                 0x2EU
#define CPPTEST_ARG_DS_COLUMN               0x2FU
#define CPPTEST_ARG_DS_NAME                 0x30U
#define CPPTEST_ARG_DS_METHOD_NAME          0x31U
#define CPPTEST_ARG_ALLOCATION_ID           0x32U
#define CPPTEST_ARG_OLD_ALLOCATION_ID       0x33U
#define CPPTEST_ARG_ELEMENT_SIZE            0x34U
#define CPPTEST_ARG_NUMBER_OF_ELEMENTS      0x35U
#define CPPTEST_ARG_MEMORY_ACCESS_INFO      0x36U
#define CPPTEST_ARG_VARIABLE_FULL_NAME      0x37U
#define CPPTEST_ARG_DECL_FILE               0x38U
#define CPPTEST_ARG_DECL_LINE               0x39U
#define CPPTEST_ARG_THREAD_ID               0x3AU
#define CPPTEST_ARG_STACK_TRACE_ELEMENT     0x3BU  
#define CPPTEST_ARG_MAX_STACK_TRACE_DEPTH   0x3CU
#define CPPTEST_ARG_MEM_BUFF_OFFSET         0x3DU
#define CPPTEST_ARG_ILDB_FILE_NAME          0x3EU
#define CPPTEST_ARG_ARRAY_INDEX             0x3FU
#define CPPTEST_ARG_REPORT_EXPR             0x40U
#define CPPTEST_ARG_REPORT_VALUE            0x41U
#define CPPTEST_ARG_REPORT_ST_PRESENT       0x42U
#define CPPTEST_ARG_DELTA                   0x43U
#define CPPTEST_ARG_TESTCASE_ITERATION_ID   0x44U
#define CPPTEST_ARG_EXPECTED_MASKED_STR     0x45U
#define CPPTEST_ARG_ACTUAL_MASKED_STR       0x46U
#define CPPTEST_ARG_TRIGGER_NAME            0x47U
#define CPPTEST_ARG_FUNC_ID                 0x48U
#define CPPTEST_ARG_MIN_CALLS               0x49U
#define CPPTEST_ARG_MAX_CALLS               0x4AU
#define CPPTEST_ARG_CALLS                   0x4BU
#define CPPTEST_ARG_EXPECTED_FUNC_ID        0x4CU
#define CPPTEST_ARG_CALL_SEQUENCE_ELEMENT   0x4DU
#define CPPTEST_ARG_ENUM_SCOPE              0x4EU
#define CPPTEST_ARG_ENUM_NAME               0x4FU
#define CPPTEST_ARG_ENUMERATOR_NAME         0x50U
#define CPPTEST_ARG_ENUMERATOR_VALUE        0x51U
#define CPPTEST_ARG_ENUM_TYPE_NAME          0x52U
#define CPPTEST_ARG_ENUM_SCOPED             0x53U
#define CPPTEST_ARG_STUB_ID                 0x54U
#define CPPTEST_ARG_BUFFER_SIZE             0x55U
#define CPPTEST_ARG_REQUIRD_BUFFER_SIZE     0x56U
#define CPPTEST_ARG_BUFFER_TYPE             0x57U
#define CPPTEST_ARG_BUFFER                  0x58U
#define CPPTEST_ARG_CALL_ID                 0x59U
#define CPPTEST_ARG_STUB_CONTEXT_ID         0x5AU
#define CPPTEST_ARG_EVENT_TIME_SEC          0x5BU
#define CPPTEST_ARG_EVENT_TIME_NANO         0x5CU

/* C++test subargument id. */
#define CPPTEST_SUB_ARG_THREAD_ID           0x80U
#define CPPTEST_SUB_ARG_ALLOCATION_ID       0x81U
#define CPPTEST_SUB_ARG_PTR_OFFSET          0x82U
#define CPPTEST_SUB_ARG_OFFSET              0x83U
#define CPPTEST_SUB_ARG_ELEMENT_SIZE        0x84U
#define CPPTEST_SUB_ARG_STMT_ID             0x85U
#define CPPTEST_SUB_ARG_VALUE               0x86U
#define CPPTEST_SUB_ARG_FLAGS               0x87U
#define CPPTEST_SUB_ARG_TRANSLATION_UNIT_ID 0x88U
#define CPPTEST_SUB_ARG_FUNC_ID             0x89U
#define CPPTEST_SUB_ARG_FUNC_TIMES          0x8AU

#define CPPTEST_DEFAULT_THREAD_ID           1U


#define CPPTEST_IGNORED_THREAD_FLAG         0x01U
#define CPPTEST_MAIN_THREAD_FLAG            0x02U
#define CPPTEST_TESTRUNNER_THREAD_FLAG      0x04U
#define CPPTEST_SELFDESTRUCT_THREAD_FLAG    0x08U

#define CPPTEST_IS_IGNORED_THREAD(data) ((data)->flags & CPPTEST_IGNORED_THREAD_FLAG)
#define CPPTEST_IS_IGNORED_CURR_THREAD() (localCurrentData()->flags & CPPTEST_IGNORED_THREAD_FLAG)
#define CPPTEST_SET_IS_IGNORED_THREAD(data) ((data)->flags |= CPPTEST_IGNORED_THREAD_FLAG)
#define CPPTEST_SET_IS_IGNORED_CURR_THREAD() (localCurrentData()->flags |= CPPTEST_IGNORED_THREAD_FLAG)
#define CPPTEST_CLEAR_IS_IGNORED_THREAD(data) ((data)->flags &= ~CPPTEST_IGNORED_THREAD_FLAG)
#define CPPTEST_CLEAR_IS_IGNORED_CURR_THREAD() (localCurrentData()->flags &= ~CPPTEST_IGNORED_THREAD_FLAG)

#define CPPTEST_IS_MAIN_THREAD(data) ((data)->flags & CPPTEST_MAIN_THREAD_FLAG)
#define CPPTEST_IS_MAIN_CURR_THREAD() (localCurrentData()->flags & CPPTEST_MAIN_THREAD_FLAG)

#define CPPTEST_IS_TESTRUNNER_THREAD(data) ((data)->flags & CPPTEST_TESTRUNNER_THREAD_FLAG)
#define CPPTEST_IS_TESTRUNNER_CURR_THREAD() (localCurrentData()->flags & CPPTEST_TESTRUNNER_THREAD_FLAG)
#define CPPTEST_SET_IS_TESTRUNNER_THREAD(data) ((data)->flags |= CPPTEST_TESTRUNNER_THREAD_FLAG)
#define CPPTEST_SET_IS_TESTRUNNER_CURR_THREAD() (localCurrentData()->flags |= CPPTEST_TESTRUNNER_THREAD_FLAG)

#define CPPTEST_IS_SELF_DESTRUCT_THREAD(data) ((data)->flags & CPPTEST_SELFDESTRUCT_THREAD_FLAG)
#define CPPTEST_IS_SELF_DESTRUCT_CURR_THREAD() (localCurrentData()->flags & CPPTEST_SELFDESTRUCT_THREAD_FLAG)

typedef struct CppTestStoredStackTraceElementStruct CppTestStoredStackTraceElement;
typedef struct CppTestStoredStackTraceStruct CppTestStoredStackTrace;
typedef struct CppTestStackTraceElementStruct CppTestStackTraceElement;
typedef struct CppTestStackTraceDataStruct CppTestStackTraceData;


extern int localRuntimeInitialized;
extern int localCommunicationInitialized;

/* Alloc impl */
extern void* localAllocImpl(CppTest_SizeType size);
extern int localFreeImpl(void* p);

/* Target allocation */
extern void* localTargetMalloc(CppTest_SizeType size);
extern void* localTargetCalloc(CppTest_SizeType elements, CppTest_SizeType elemSize);
extern void* localTargetRealloc(void* ptr, CppTest_SizeType newSize);
extern void localTargetFree(void* ptr);

/* Internal allocation */
extern void* localInternalMalloc(CppTest_SizeType size);
extern void* localInternalAlloc(CppTest_SizeType size);
extern void* localInternalRealloc(void* ptr, CppTest_SizeType newSize);
extern void localInternalFree(void* ptr);

extern void localRuntimeThreadInit(void);
extern int localAutoInitializationAllowed(void);
extern int localIsInsideRuntime(void);
extern void localInitializeTranslationUnit(CppTestTranslationUnitInfo* tui);

/* Error Message */
#if CPPTEST_SEH_EXCEPTIONS_ENABLED && defined(CPPTEST_WIN32)
extern CppTest_ErrorCode localGetHandledWin32ExceptionErrorCode(unsigned int code);
#endif

#if CPPTEST_SIGNALS_HANDLING_ENABLED
extern CppTest_ErrorCode localGetHandledSignalErrorCode(unsigned int code);
#endif

/* Message */

extern unsigned int cpptestSendString(const char* str);
extern void cpptestSendStringArgument(unsigned int kind, const char* str);
extern void cpptestSendCStringArgument(unsigned int kind, const char* str);
extern void cpptestSendCStringMaxArgument(unsigned int kind, const char* str, unsigned int maxSize);
extern void cpptestSendDataArgument(unsigned int kind, const void* data, unsigned int size);
extern void cpptestSendPointerArgument(unsigned int kind, const void* ptr);
extern void cpptestSendIntArgument(unsigned int kind, int value);
extern void cpptestSendIntegerArgument(unsigned int kind, CPPTEST_INTEGER value);
extern void cpptestSendUIntArgument(unsigned int kind, unsigned int value);
extern void cpptestSendUIntArgumentWithNestedArgs(unsigned int kind, unsigned int value);
extern void cpptestSendUIntegerArgument(unsigned int kind, CPPTEST_UINTEGER value);
extern void cpptestSendArgumentWithNestedArgs(unsigned int kind);
extern void cpptestSendBoolArgument(unsigned int kind, int value);
extern void cpptestSendFloatArgument(unsigned int kind, CPPTEST_FLOAT value);
extern void cpptestSendEventPositionArgument(const char* defaultFile, const char* file, unsigned int line);
extern void cpptestDsPositionArgument(const char* file, unsigned int line, unsigned int column);
extern void cpptestSendStackTraceTable(CppTestStackTraceData* sData, unsigned int threadId);
extern void cpptestSendLastArgument(void);
extern void cpptestSendLastNestedArgument(void);

extern void cpptestSendEmptyChunkWithArgs(unsigned int kind);
extern void cpptestSendChunk(unsigned int kind, int hasArguments);
extern void localInitializeMessages(void);
extern void localFinalizeMessages(void);

#if CPPTEST_FORMAT_API_ENABLED
extern void localFreeFormattedData(void);
#endif

/* Time */
extern void localSetTimeout(CPPTEST_UINTEGER timeout);
extern void localTestCaseStartTime(void);
extern void localTestCaseEndTime(void);

/* Heap analysis */
# if CPPTEST_ANALYZE_HEAP

void cpptestAnalyzeMalloc(const void* ptr, CppTest_SizeType size);
void cpptestAnalyzeRealloc(const void* ptr, const void* newPtr, CppTest_SizeType size);
void cpptestAnalyzeFree(const void* ptr);

# define CPPTEST_ANALYZE_MALLOC(ptr, size) cpptestAnalyzeMalloc(ptr, size)
# define CPPTEST_ANALYZE_REALLOC(ptr, newPtr, size) cpptestAnalyzeRealloc(ptr, newPtr, size)
# define CPPTEST_ANALYZE_FREE(ptr) cpptestAnalyzeFree(ptr)
#else
# define CPPTEST_ANALYZE_MALLOC(ptr, size)
# define CPPTEST_ANALYZE_REALLOC(ptr, newPtr, size)
# define CPPTEST_ANALYZE_FREE(ptr)
#endif

# define CPPTEST_FATAL(msg) 
# define CPPTEST_FATAL_FMT(fmt)

# define CPPTEST_ERROR(msg) 
# define CPPTEST_ERROR_FMT(fmt)

# define CPPTEST_WARN(msg) 
# define CPPTEST_WARN_FMT(fmt)

# define CPPTEST_LOG(msg) 
# define CPPTEST_LOG_FMT(fmt)

# define CPPTEST_TRACE(msg) 
# define CPPTEST_TRACE_FMT(fmt)

# define CPPTEST_FMT_1(msg, arg1) cpptestFormatBuffer(_localBuf_, msg, arg1)
# define CPPTEST_FMT_2(msg, arg1, arg2) cpptestFormatBuffer(_localBuf_, msg, arg1, arg2)
# define CPPTEST_FMT_3(msg, arg1, arg2, arg3) cpptestFormatBuffer(_localBuf_, msg, arg1, arg2, arg3)
# define CPPTEST_FMT_4(msg, arg1, arg2, arg3, arg4) cpptestFormatBuffer(_localBuf_, msg, arg1, arg2, arg3, arg4)
# define CPPTEST_FMT_5(msg, arg1, arg2, arg3, arg4, arg5) cpptestFormatBuffer(_localBuf_, msg, arg1, arg2, arg3, arg4, arg5)

#if CPPTEST_RUNTIME_LOG_ENABLED
#  undef CPPTEST_FATAL
#  if CPPTEST_RUNTIME_LOG_ENABLED > 1
#    define CPPTEST_FATAL(msg) { fprintf(stdout, "%s:%d: %s\n", __FILE__, __LINE__, msg); fflush(stdout); }
#  else
#    define CPPTEST_FATAL(msg) { fprintf(stdout, "%s\n", msg); fflush(stdout); }
#  endif

#  undef CPPTEST_FATAL_FMT
#  define CPPTEST_FATAL_FMT(fmt) { char _localBuf_[1024]; fmt; CPPTEST_FATAL(_localBuf_); }

# if CPPTEST_RUNTIME_LOG_ENABLED > 1
#  undef CPPTEST_ERROR
# define CPPTEST_ERROR(msg) CPPTEST_FATAL(msg)
#  undef CPPTEST_ERROR_FMT
# define CPPTEST_ERROR_FMT(fmt) CPPTEST_FATAL_FMT(fmt)
# endif

# if CPPTEST_RUNTIME_LOG_ENABLED > 2
#   undef CPPTEST_WARN
#  define CPPTEST_WARN(msg) CPPTEST_FATAL(msg)
#   undef CPPTEST_WARN_FMT
#  define CPPTEST_WARN_FMT(fmt) CPPTEST_FATAL_FMT(fmt)
# endif

# if CPPTEST_RUNTIME_LOG_ENABLED > 3
#   undef CPPTEST_LOG
#  define CPPTEST_LOG(msg) CPPTEST_FATAL(msg)
#   undef CPPTEST_LOG_FMT
#  define CPPTEST_LOG_FMT(fmt) CPPTEST_FATAL_FMT(fmt)
# endif

# if CPPTEST_RUNTIME_LOG_ENABLED > 4
#   undef CPPTEST_TRACE
#  define CPPTEST_TRACE(msg) CPPTEST_FATAL(msg)
#   undef CPPTEST_TRACE_FMT
#  define CPPTEST_TRACE_FMT(fmt) CPPTEST_FATAL_FMT(fmt)
# endif

#endif

struct CppTestThreadDataStruct;
typedef struct CppTestThreadDataStruct CppTestThreadData;

#if CPPTEST_THREADS_ENABLED
/* Thread */

typedef struct CppTestThreadStruct {
# if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
    HANDLE thread;
# elif CPPTEST_THREADS_VXWORKS
    int thread;
# else    
    pthread_t thread;
# endif
    int finished; /* posix only */
} CppTestThread;

# if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
typedef DWORD CppTestThreadKey;
# elif CPPTEST_THREADS_VXWORKS_KERNELORKWORD
typedef unsigned int CppTestThreadKey;
# elif CPPTEST_THREADS_VXWORKS_RTPORSMP
typedef TLS_KEY CppTestThreadKey;
# else    
typedef pthread_key_t CppTestThreadKey;
# endif

extern void localThreadInit(CppTestThread* thread);
extern void localThreadDestroy(CppTestThread* thread);

/**
 * Creates key for thread local storage data
 * Returns 0 on success
 */
extern int localThreadKeyCreate(CppTestThreadKey* key);

/**
 * Deletes key for thread local storage data
 * Returns 0 on success
 */
extern int localThreadKeyDelete(CppTestThreadKey key);

/**
 * Returns a thread specific value associate with a key
 */
extern void* localThreadGetSpecific(CppTestThreadKey key);

/**
 * Associate a thread specific value with a key
 * Returns 0 on success
 */
extern int localThreadSetSpecific(CppTestThreadKey key, void* value);

# if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS

typedef struct {
    HANDLE event;
    LONG flag;
} CppTestThreadMutex;

#define CPPTEST_THREADS_MUTEX_STATIC_INIT = { 0, 0 }

# elif CPPTEST_THREADS_VXWORKS

typedef struct {
    SEM_ID mutex;
    int initialized;
} CppTestThreadMutex;

#define CPPTEST_THREADS_MUTEX_STATIC_INIT = { 0, 0 }

# else    

typedef pthread_mutex_t CppTestThreadMutex;
#define CPPTEST_THREADS_MUTEX_STATIC_INIT = PTHREAD_MUTEX_INITIALIZER

# endif

extern int localThreadMutexInit(CppTestThreadMutex* mutex);
extern int localThreadMutexDestroy(CppTestThreadMutex* mutex);
extern int localThreadMutexLock(CppTestThreadMutex* mutex);
extern int localThreadMutexUnlock(CppTestThreadMutex* mutex);

extern void localThreadExit(void);
extern int localThreadFinished(CppTestThread* thread);

extern int localThreadsSupported(void);

# define CPPTEST_LOCK_DECLARE(storage, mutex) storage CppTestThreadMutex mutex CPPTEST_THREADS_MUTEX_STATIC_INIT;
# define CPPTEST_LOCK_DECLARE_FIELD(mutex) CppTestThreadMutex mutex;
# define CPPTEST_LOCK_INIT(mutex) localThreadMutexInit(&mutex);
# define CPPTEST_LOCK_DESTROY(mutex) localThreadMutexDestroy(&mutex);
# define CPPTEST_LOCK(mutex) if (localAreThreadsInUse()) { localThreadMutexLock(&mutex); }
# define CPPTEST_UNLOCK(mutex) if (localAreThreadsInUse()) { localThreadMutexUnlock(&mutex); }

#else /* no threads */

# define localThreadFinished(data) 0

# define CPPTEST_LOCK_DECLARE(storage, mutex)
# define CPPTEST_LOCK_DECLARE_FIELD(mutex)
# define CPPTEST_LOCK_INIT(mutex)
# define CPPTEST_LOCK_DESTROY(mutex)
# define CPPTEST_LOCK(mutex)
# define CPPTEST_UNLOCK(mutex)

#endif

extern unsigned int localThreadCurrentId(void);
extern void localThreadTestCaseStart(void);
extern int localAreThreadsInUse(void);

/* Test cases */
extern void localInitializeTestCases(void);
extern void localFinalizeTestCases(void);
extern unsigned int localGetCurrentTestCaseIteration(void);
extern int localGetCurrentTestCaseIsCpp(void);

/* Coverage */
extern void localInitializeCoverage(void);
extern void localFinalizeCoverage(void);
extern void localSendCoverageLogHeader(void);
extern void localCoverageTestCaseStart(void);
extern void localCoverageTestCaseEnd(void);

/* Stack Trace */
extern void localInitializeStackTrace(void);
extern void localFinalizeStackTrace(void);

extern void localStackTraceDataConstructor(CppTestStackTraceData* sData);
extern void localStackTraceDataDestructor(CppTestStackTraceData* sData, unsigned int threadId);
extern void localStackTraceTestCaseStart(void);
extern void localStackTraceTestCaseEnd(void);
extern void localSendAllStackTraces(void);
extern void localSendCurrentThreadStackTrace(void);

/* Thread Data */
extern CppTestStackTraceData* localCurrentStackTraceData(void);
extern CppTestThreadData* localCurrentData(void);

typedef void (*CppTestThreadDataCallBack)(CppTestThreadData*, void*);

void localForEachThread(CppTestThreadDataCallBack callback, void* parameter);

/* Properties */
extern void localInitializeProperties(CppTest_Property* properties);
extern void localFinalizeProperties(void);

/* Transport */
extern void localInitializeCommunication(void);
extern void localFinalizeCommunication(void);

/* Memory analysis */
#if CPPTEST_MEMORY_ANALYSIS_ENABLED
extern void localMemoryAnalysisTestCaseStart(void);
extern void localMemoryAnalysisTestCaseEnd(void);
extern void localInitializeMemoryAnalysis(void);
extern void localFinalizeMemoryAnalysis(void);

extern void cpptestViolation(int vid, const char* file, unsigned int line, int doBreak);
extern void cpptestAccessViolation(int vid, const char* file, unsigned int line, 
        unsigned int aid, CPPTEST_INTEGER ptr_offset, CPPTEST_INTEGER offset, unsigned int elemSize, int doBreak);
extern void cpptestMemoryLeak(unsigned int aid);
extern void cpptestMemoryAllocCall(const char* file, unsigned int line, unsigned int aid, 
        unsigned int elements, unsigned int elemSize);
extern void cpptestMemoryReallocCall(const char* file, unsigned int line, unsigned int oldAid,
        unsigned int newAid, unsigned int elements, unsigned int elemSize);
extern void cpptestMemoryFreeCall(const char* file, unsigned int line, unsigned int aid);
extern void cpptestMonitoredMemoryOut(unsigned int aid);
extern int cpptestMemoryLeakAssertionFailed(const char* file, unsigned int line);
#endif /* CPPTEST_MEMORY_ANALYSIS_ENABLED */

#define CPPTEST_STACKTRACE_IGNORED_FLAG             0x0001U
#define CPPTEST_STACKTRACE_DESTROY_FLAG             0x0002U
#define CPPTEST_STACKTRACE_POP_ELEMENT_FLAG         0x0004U

/**
 * Describes stack trace element.
 */
struct CppTestStackTraceElementStruct {
    /* Translation unit id */
    unsigned int tuId;
    /* Statement id */
    unsigned int stmtId;
    /* Function call identifier */
    unsigned int funcCallId;
    /* Tells whether we should ignore this frame when reporting stack trace */
    unsigned int flags;
};


struct CppTestStackTraceDataStruct {
    /* Number of not ignored elements in stack trace */
    unsigned int numberOfElements;
    /* Stack trace elements */
    CppTestStackTraceElement elements[CPPTEST_STACKTRACE_BLOCK_SIZE];
    /* Number of sent elements */
    unsigned int numberOfSentElements;
    /* Current approximate stack trace depth */
    unsigned int depth;
    /* Lock to synchronize stackTrace access */
    CPPTEST_LOCK_DECLARE_FIELD(stackTraceLock)
};


struct CppTestThreadDataStruct {
    /* Stack trace data */
    CppTestStackTraceData stackTraceData;
#if CPPTEST_THREADS_ENABLED
    /* Thread handle */
    CppTestThread thread;
#endif
    /* Previous thread data. */
    CppTestThreadData* prev;
    /* Thread flags */
    unsigned int flags;
    /* Thread id */
    unsigned int threadId;
};


#endif /* __CppTest_Internal_h__ */
