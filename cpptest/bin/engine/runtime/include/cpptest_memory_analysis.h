/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Memory_Analysis_h__
#define __CppTest_Memory_Analysis_h__ 

#include "cpptest_portinfo.h"

typedef const volatile void * cv_void_ptr;

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_padd_subsc(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_padd_subsc_r(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_padd_subsc_w(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_padd_subsc_rw(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line);



CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_padd_dereference(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_padd_dereference_r(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_padd_dereference_w(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_padd_dereference_rw(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line);



CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_dereference(cv_void_ptr ptr, unsigned int elemSize, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_dereference_r(cv_void_ptr ptr, unsigned int elemSize, unsigned int elemCount, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_dereference_w(cv_void_ptr ptr, unsigned int elemSize, unsigned int elemCount, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_dereference_rw(cv_void_ptr ptr, unsigned int elemSize, unsigned int elemCount, const char* file, unsigned int line);


CPPTEST_RUNTIME_API
int CDECL_CALL cpptest_array_index(int index, int max_value, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptest_array_index_r(int index, int max_value, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptest_array_index_w(int index, int max_value, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptest_array_index_rw(int index, int max_value, const char* file, unsigned int line);



CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_malloc(unsigned int size, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_calloc(unsigned int elements, unsigned int elem_size, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_realloc(void* ptr, unsigned int new_size, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_memset(void* ptr, int value, unsigned int size, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptest_memcpy(void* destination, const void* source, unsigned int size, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
char* CDECL_CALL cpptest_strcpy(char *destination, const char *source, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptest_free(void* ptr, const char* file, unsigned int line);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptest_register_global_array(cv_void_ptr ptr, const char* var_name, unsigned int size, 
        const char* file, unsigned int line);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptest_enter_routine(void *stack_ptr);

#endif /* __CppTest_Memory_Analysis_h__ */
