/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Pre_h__
#define __CppTest_Pre_h__

/* Helper types by xharness. */
struct CppTest_Dummy_Type {
    char nonEmpty;
};

struct CppTest_Safe_Dummy_Type {
    char nonEmpty;
};

struct CppTest_Auto_Dummy_Type {
    char nonEmpty;
};

#ifdef __cplusplus

typedef CppTest_Dummy_Type& CppTest_Dummy;
static CppTest_Dummy_Type CppTest_Dummy_InstanceT;
static CppTest_Dummy CppTest_Dummy_Instance = CppTest_Dummy_InstanceT;

typedef CppTest_Safe_Dummy_Type& CppTest_Safe_Dummy;
static CppTest_Safe_Dummy_Type CppTest_Safe_Dummy_InstanceT;
static CppTest_Safe_Dummy CppTest_Safe_Dummy_Instance = CppTest_Safe_Dummy_InstanceT;

typedef CppTest_Auto_Dummy_Type& CppTest_Auto_Dummy;
static CppTest_Auto_Dummy_Type CppTest_Auto_Dummy_InstanceT;
static CppTest_Auto_Dummy CppTest_Auto_Dummy_Instance = CppTest_Auto_Dummy_InstanceT;

#else

typedef struct CppTest_Dummy_Type CppTest_Dummy;
typedef struct CppTest_Safe_Dummy_Type CppTest_Safe_Dummy;
typedef struct CppTest_Auto_Dummy_Type CppTest_Auto_Dummy;

#endif

#ifdef CPPTEST_FEATURES_TEMPLATE_STUBS
#define CPPTEST_FEATURES_TEMPLATE_STUBS_CHECK()
#else
#define CPPTEST_FEATURES_TEMPLATE_STUBS_CHECK() _ps_static_assert(false, "Required instrumentation feature not enabled: \"Stubs for C++ Templates\".")
#endif

#ifdef CPPTEST_FEATURES_STUBS

#define CPPTEST_STUB_CALLBACK_PARAMS(...) \
    typedef void (*__CPTR_callback_signature)(CppTest_StubCallInfo* stubCallInfo , ##__VA_ARGS__)

#define CPPTEST_STUB_INVOKE_CALLBACK(...) \
    do { \
        CppTest_StubCallInfo __CPTR_sci; \
        __CPTR_sci.stubInfo = __CPTR_si; \
        __CPTR_sci.callNo = 0; \
        ((__CPTR_callback_signature)cpptestStubInvokeCallback(&__CPTR_sci))(&__CPTR_sci , ##__VA_ARGS__); \
    } while (0)

#endif /* CPPTEST_FEATURES_STUBS */

#endif  /* __CppTest_Pre_h__ */