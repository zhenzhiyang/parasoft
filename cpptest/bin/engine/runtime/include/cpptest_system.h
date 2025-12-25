/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_System_h__
#define __CppTest_System_h__ 

#include "cpptest_stddef.h"

typedef struct {
    void * (CDECL_CALL *mallocFunc)(CppTest_SizeType size);
    void * (CDECL_CALL *callocFunc)(CppTest_SizeType elements, CppTest_SizeType elem_size);
    void * (CDECL_CALL *reallocFunc)(void* ptr, CppTest_SizeType new_size);
    void (CDECL_CALL *freeFunc)(void* ptr);
} CppTest_System;

#endif /* __CppTest_System_h__ */
