/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Common_h__
#define __CppTest_Common_h__

#if defined(__GNUC__) && defined(__STDC_VERSION__) && \
    defined( __STRICT_ANSI__) && !defined(_XOPEN_SOURCE) && \
    !defined(__VXWORKS__) && !defined(__VXWORKS)
/* gcc -std=c99 - is a strict ANSI mode but we need some extensions
   sigjmp_buf structure and  siglongjmp function */
#  define _XOPEN_SOURCE 600
#endif

#include "cpptest_stddef.h"
#include "cpptest_limits.h"

#ifndef CPPTEST_INT32
#  if CPPTEST_UINT_MAX == 0xffffffff
#    define CPPTEST_INT32 int
#    define CPPTEST_UINT32 unsigned int
#  elif CPPTEST_USHRT_MAX == 0xffffffff
#    define CPPTEST_INT32 short
#    define CPPTEST_UINT32 unsigned short
#  elif CPPTEST_ULONG_MAX == 0xffffffff
#    define CPPTEST_INT32 long
#    define CPPTEST_UINT32 unsigned long
#  else
#    error 32-bit type required; you must define CPPTEST_INT32 and CPPTEST_UINT32
#  endif
#endif /* defined(CPPTEST_INT32) */

#ifndef CPPTEST_INT16
#  if CPPTEST_UINT_MAX == 0xffff
#    define CPPTEST_INT16 int
#    define CPPTEST_UINT16 unsigned int
#  elif CPPTEST_USHRT_MAX == 0xffff
#    define CPPTEST_INT16 short
#    define CPPTEST_UINT16 unsigned short
#  elif CPPTEST_ULONG_MAX == 0xffff
#    define CPPTEST_INT16 long
#    define CPPTEST_UINT16 unsigned long
#  else
#    error 16-bit type required; you must define CPPTEST_INT16 and CPPTEST_UINT16
#  endif
#endif /* defined(CPPTEST_INT16) */

#ifndef CPPTEST_INT8
#  define CPPTEST_INT8 signed char
#  define CPPTEST_UINT8 unsigned char
#endif /* defined(CPPTEST_INT8) */


#define CPPTEST_MALLOC_FAILED 119

/**
 * Structure representing expandable string.
 */
typedef struct {
    /* Pointer to character buffer */
    char* ptr;
    /* Length of string without '\0' at the end of string */
    CppTest_SizeType len;
    /* Size of character buffer in bytes */
    CppTest_SizeType size;
} CppTestExpandableString;

typedef struct CppTestListElement_s {
    /* Element data */
    char* data;
    /* Next element */
    struct CppTestListElement_s* next;
    /* Previous element */
    struct CppTestListElement_s* prev;
} CppTestListElement;

typedef struct {
    /* Head element */
    CppTestListElement* head;
    /* Tail element */
    CppTestListElement* tail;
} CppTestList;

typedef struct {
    /* Property name */
    const char* name;
    /* Property value */
    const char* value;
} CppTest_Property;


typedef CppTestListElement* CppTestListIterator;
typedef const CppTestListElement* CppTestListConstIterator;

typedef unsigned long CppTest_ULong;

#if CPPTEST_WCHAR_ENABLED
/* Portability wrapper for wchar_t type */
typedef CPPTEST_WCHAR_TYPE CppTest_wchar_t;
#endif

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestExpandableStringInit(
        CppTestExpandableString* es, CppTest_SizeType initSize);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestExpandableStringClear(
        CppTestExpandableString* es);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestExpandableStringExpand(
        CppTestExpandableString* es);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestExpandableStringAppend(
        CppTestExpandableString* es, const char* str, CppTest_SizeType len);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestExpandableStringAppendChar(
        CppTestExpandableString* es, char c);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestExpandableStringDispose(
        CppTestExpandableString* es);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestListInit(CppTestList* l);

EXTERN_C_LINKAGE_START
typedef void (CDECL_CALL * ListElementDestructor)(char* data, void* additionalParameter);
EXTERN_C_LINKAGE_END

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestListClear(CppTestList* l, ListElementDestructor destructor, void* additionalParameter);

CPPTEST_RUNTIME_API
CppTestListIterator CDECL_CALL cpptestListRemove(CppTestList* l, CppTestListIterator it);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestListPushFront(CppTestList* l, char* data);

CPPTEST_RUNTIME_API
char* CDECL_CALL cpptestListFrontElement(const CppTestList* l);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestListPushBack(CppTestList* l, char* data);

CPPTEST_RUNTIME_API
CppTestListIterator CDECL_CALL cpptestListGetIterator(const CppTestList* l);

CPPTEST_RUNTIME_API
char* CDECL_CALL cpptestListIteratorElement(CppTestListConstIterator it);

CPPTEST_RUNTIME_API
CppTestListIterator CDECL_CALL cpptestListIteratorNext(CppTestListConstIterator it);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestListIteratorEnd(CppTestListConstIterator it);

CPPTEST_RUNTIME_API
char* CDECL_CALL cpptestStrDup(const char * str);

CPPTEST_RUNTIME_API
unsigned int CDECL_CALL cpptestStrLen(const char * str);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestIsSpace(int c);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestToLower(int c);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestStrCmp(const char * str1, const char* str2);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestStrNCmp(const char * str1, const char* str2, unsigned int n);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestStrCaseCmp(const char * str1, const char * str2);

CPPTEST_RUNTIME_API
unsigned int CDECL_CALL cpptestCharToDigit(char c);

CPPTEST_RUNTIME_API
const char * CDECL_CALL cpptestStrToInteger(const char * str, CPPTEST_INTEGER * integer);

CPPTEST_RUNTIME_API
const char * CDECL_CALL cpptestStrToUInteger(const char * str, CPPTEST_UINTEGER * uinteger);

CPPTEST_RUNTIME_API
const char * CDECL_CALL cpptestStrToBool(const char * str, int * result);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestIntToBitStrMask(char *bitString, unsigned int value, unsigned int mask);

#if CPPTEST_WCHAR_ENABLED
CPPTEST_RUNTIME_API
CppTest_wchar_t* CDECL_CALL cpptestWStrDup(const CppTest_wchar_t * str);

CPPTEST_RUNTIME_API
unsigned int CDECL_CALL cpptestWStrLen(const CppTest_wchar_t * str);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestWStrCmp(const CppTest_wchar_t * str1, const CppTest_wchar_t* str2);

CPPTEST_RUNTIME_API
int CDECL_CALL cpptestWStrNCmp(const CppTest_wchar_t * str1, const CppTest_wchar_t* str2, unsigned int n);

CPPTEST_RUNTIME_API
unsigned int CDECL_CALL cpptestWCharToDigit(CppTest_wchar_t c);

CPPTEST_RUNTIME_API
const CppTest_wchar_t * CDECL_CALL cpptestWStrToInteger(const CppTest_wchar_t * str, CPPTEST_INTEGER * integer);

CPPTEST_RUNTIME_API
const CppTest_wchar_t * CDECL_CALL cpptestWStrToUInteger(const CppTest_wchar_t * str, CPPTEST_UINTEGER * uinteger);

#endif  /* CPPTEST_WCHAR_ENABLED */


CPPTEST_RUNTIME_API
void* CDECL_CALL cpptestMalloc(CppTest_SizeType size);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptestAlloc(CppTest_SizeType size);

CPPTEST_RUNTIME_API
void CDECL_CALL cpptestFree(void* str);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptestMemCpy(void* dest, const void* src, CppTest_SizeType size);

CPPTEST_RUNTIME_API
void* CDECL_CALL cpptestMemset(void* ptr, int c, CppTest_SizeType num);

#if CPPTEST_MARSHALLING

CPPTEST_RUNTIME_API
char* CDECL_CALL cpptestMarshallWord(CPPTEST_INT16 data, char* buf);

CPPTEST_RUNTIME_API
char* CDECL_CALL cpptestMarshallDWord(CPPTEST_INT32 data, char* buf);

#else  /* CPPTEST_MARSHALLING */

/* ptr-incrementing macros provided not to tamper with marshalling code */
#define cpptestMarshallWord(data, buf) (*((CPPTEST_INT16*)(buf)) = (data), (buf) + 2)
#define cpptestMarshallDWord(data, buf) (*((CPPTEST_INT32*)(buf)) = (data), (buf) + 4)

#endif  /* CPPTEST_MARSHALLING */

typedef struct CppTestTreeNode* CppTestTree;

/**
 * Initialize tree
 */ 
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestTreeInit(CppTestTree* tree);

/**
 * Clears tree
 */ 
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestTreeClear(CppTestTree* tree);

/**
 * Search tree for given key. If key is found function returns 1 and 0 otherwise.
 * Found value is returned in 'ret' argument.
 */ 
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestTreeFind(CppTestTree* tree, const char* key, void** ret);

/**
 * Adds new key and value to tree. If key already exists its value is replaced with new one.
 */ 
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestTreeAdd(CppTestTree* tree, const char* key, void* value);

typedef void CDECL_CALL CppTestTreeCallBackRoutine(const char* key, void* value);
typedef CppTestTreeCallBackRoutine* CppTestTreeCallBack;

/**
 * Travers tree using inorder (sorted) algorithm.
 */ 
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestTreeTraverseInorder(const CppTestTree* tree, const CppTestTreeCallBack callback);

/**
 * Add property to the global property set. If the property with given name
 * exists the value of property is changed. The strings pointed by 'name' and
 * 'value' parameters is not copied.
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestAddProperty(const char* name, const char* value);

/**
 * Parse the string 'properties' and add parsed properties to the global 
 * property set. This function doesnt allocate new strings. It changes
 * characters '=' and ';' to '\0' and use rest of characters as names and
 * values of properties.
 * Format of input:
 * <properties> = <property> [; <property>]*
 * <property> = <white-space> <name> = <value>
 * Note: value may be quoted or not.
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestParseAndAddProperties(char* properties);

/**
 * Returns 1 if there is a property with given name, otherwise returns 0.
 */ 
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestHasProperty(const char* name);

/**
 * Gets property value from the global property set. If there is no property
 * with name 'name' the 0 is returned.
 */ 
CPPTEST_RUNTIME_API
const char* CDECL_CALL cpptestGetProperty(const char* name);

/**
 * Gets property value from the global property set. If there is no property
 * with name 'name' the default value is returned.
 */ 
CPPTEST_RUNTIME_API
const char* CDECL_CALL cpptestGetPropertyEx(const char* name, const char* defaultValue);

/**
 * Gets property value from the global property set. If there is no property
 * with name 'name' the 0 is returned.
 */ 
CPPTEST_RUNTIME_API
CPPTEST_INTEGER CDECL_CALL cpptestGetIntProperty(const char* name);

/**
 * Gets property value from the global property set. If there is no property
 * with name 'name' the default value is returned.
 */ 
CPPTEST_RUNTIME_API
CPPTEST_INTEGER CDECL_CALL cpptestGetIntPropertyEx(const char* name, CPPTEST_INTEGER defaultValue);

/**
 * Gets property value from the global property set. If there is no property
 * with name 'name' the 0 is returned.
 */ 
CPPTEST_RUNTIME_API
CPPTEST_UINTEGER CDECL_CALL cpptestGetUIntProperty(const char* name);

/**
 * Gets property value from the global property set. If there is no property
 * with name 'name' the default is returned.
 */ 
CPPTEST_RUNTIME_API
CPPTEST_UINTEGER CDECL_CALL cpptestGetUIntPropertyEx(const char* name, CPPTEST_UINTEGER defaultValue);

/**
 * Gets property value from the global property set. If there is no property
 * with name 'name' the 0 is returned.
 */ 
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestGetBoolProperty(const char* name);

/**
 * Gets property value from the global property set. If there is no property
 * with name 'name' the default value is returned.
 */ 
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestGetBoolPropertyEx(const char* name, int defaultValue);

/**
 * Convert relative path to absolute
 */
CPPTEST_RUNTIME_API
const char* CDECL_CALL cpptestPathRelativeToAbsolute(const char* relPath, const char* relToFileName);

#endif /* __CppTest_Common_h__ */
