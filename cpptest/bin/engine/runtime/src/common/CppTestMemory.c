/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_common.h"

#include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */ 

#ifdef CPPTEST_EXIT_DECL
   CPPTEST_EXIT_DECL
#else
#  include CPPTEST_stdlib
#endif

/**
 * Alloc memory pointed by ptr. Used in auto generated testcases.
 */
void* CDECL_CALL cpptestMalloc(CppTest_SizeType size)
{
    void* ptr = localTargetMalloc(size);
    
    if (!ptr) {
	/** 
	 * Add platform dependent code here for handling malloc failure 
	 */
        CPPTEST_EXIT(CPPTEST_MALLOC_FAILED);
    }
    CPPTEST_TRACE_FMT(CPPTEST_FMT_2("cpptestMalloc: %x [%u]", ptr, size));
    return ptr;
}

/**
 * Allocates memory with malloc function and initializes all its bytes to zero.
 * Used in auto generated testcases.
 */
void* CDECL_CALL cpptestAlloc(CppTest_SizeType size)
{
    void* ptr = cpptestMalloc(size);
    cpptestMemset(ptr, 0, size);
    CPPTEST_TRACE_FMT(CPPTEST_FMT_2("cpptestAlloc: %x [%u]", ptr, size));
    return ptr;
}

/**
 * Free memory pointed by ptr. This function should be used for all pointers allocated
 * by cpptestMalloc or cpptestAlloc.
 */
void CDECL_CALL cpptestFree(void* ptr)
{
    CPPTEST_TRACE_FMT(CPPTEST_FMT_1("cpptestFree: %x", ptr));
    localTargetFree(ptr);
}

/**
 * Copies count bytes from the object pointed to by src to the object pointed to by dest 
 * as memcpy do.
 */
void* CDECL_CALL cpptestMemCpy(void* dest, const void* src, CppTest_SizeType size)
{
    char* cdest = (char*)dest;
    const char* csrc = (const char*)src;
    while (size--) {
        *cdest++ = *csrc++;
    }
    return dest;
}

/**
 * Sets the first num bytes of the block of memory pointed by ptr
 * to the specified value (interpreted as an unsigned char).
 *
 */
void* CDECL_CALL cpptestMemset(void* ptr, int c, CppTest_SizeType num)
{
    unsigned char* cptr = (unsigned char*)ptr;
    while (num--) {
        *cptr++ = (unsigned char)c;
    }
    return ptr;
}
