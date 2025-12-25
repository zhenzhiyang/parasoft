/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_common.h"

#include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */

#define cpptestWIsSpace(c) ((c) > 0 && (c) < 127 && cpptestIsSpace((int)(char)(c)))

/**
 * Initialize string
 * 
 * @param es CppTestExpandableString
 * @param initSize initial size of string buffer
 */ 
void CDECL_CALL cpptestExpandableStringInit(CppTestExpandableString* es, CppTest_SizeType initSize)
{
    es->size = initSize;

    if (initSize > 0U) {
        es->ptr = (char*)localInternalMalloc(es->size);
        es->ptr[0] = '\0';
    } else {
        es->ptr = 0;
    }
    
    es->len = 0U;
}

/**
 * Clearing string
 * 
 * @param es CppTestExpandableString
 */ 
void CDECL_CALL cpptestExpandableStringClear(CppTestExpandableString* es)
{
    if (es->ptr) {
        es->ptr[0] = '\0';
    }
    es->len = 0U;
}

/**
 * Increase size of string buffer. 
 * This function will double size of internal buffer.
 * 
 * @param es CppTestExpandableString
 */ 
void CDECL_CALL cpptestExpandableStringExpand(CppTestExpandableString* es)
{
    if (es->ptr == 0) {
        es->size = 16U;
        es->ptr = (char*)localInternalMalloc(es->size);
    } else {
        char* oldPtr = es->ptr;
        
        es->size = es->size * 2U;
        es->ptr = (char*)localInternalMalloc(es->size);

        cpptestMemCpy(es->ptr, oldPtr, es->len + 1U);
        
        localInternalFree(oldPtr);
    }
}

/**
 * Append to string
 * This function add 'str' to expandable string.
 * 
 * @param es CppTestExpandableString
 * @param str string to be appended
 * @param len size of str to add.
 */ 
void CDECL_CALL cpptestExpandableStringAppend(
        CppTestExpandableString* es, const char* str, CppTest_SizeType len)
{
    /* This >= is because of \0, which is not counted in any 'len' */
    while (es->len + len >= es->size) {
        cpptestExpandableStringExpand(es);
    }

    cpptestMemCpy(es->ptr + es->len, str, len);
    es->len += len;
    es->ptr[es->len] = '\0';
}

/**
 * Append character to string
 * This function add character to expandable string.
 * 
 * @param es CppTestExpandableString
 * @param c character to be appended
 */ 
void CDECL_CALL cpptestExpandableStringAppendChar(CppTestExpandableString* es, char c)
{
    char buf[2];
    buf[0] = c;
    buf[1] = '\0';

    cpptestExpandableStringAppend(es, buf, 1U);
}

/**
 * Dispose of the string
 * This function disposes of the expandable string.
 * 
 * @param es CppTestExpandableString
 */ 
void CDECL_CALL cpptestExpandableStringDispose(CppTestExpandableString* es)
{
    if (es->ptr) {
        localInternalFree(es->ptr);
    }
}

/**
 * Duplicates string passed as argument
 * 
 * @param src string to be copied
 * @return duplicated string
 */ 
char * CDECL_CALL cpptestStrDup(const char * str)
{
    CppTest_SizeType length = 0U;
    char* dest = 0;

    if (str) {
        /* cpptestStrLen does not count '\0', make room for it ! */
        length = cpptestStrLen(str) + 1U;
        dest = (char*) localInternalMalloc(length);

        cpptestMemCpy(dest, str, length);
    }

    return dest;
}

/**
 * Computes the length of the string pointed to by str just like strlen does.
 * This function exists to allow string length computing without including
 * proper header.
 */
unsigned int CDECL_CALL cpptestStrLen(const char * str)
{
    unsigned int length = 0U;
    if (str) {
        while (*str++) {
            ++length;
        }
    }
    return length;
}

/**
 * Checks whether c is a white-space character.
 */
int CDECL_CALL cpptestIsSpace(int c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' || c == '\r';
}

/**
 * Convert uppercase letter to lowercase
 */
int CDECL_CALL cpptestToLower(int c)
{
    if (c >= 'A' && c <= 'Z') {
        return (c - 'A') + 'a';
    } else {
        return c;
    }
}

/**
 * Compares the string pointed to by str1 to the string pointed to by str2
 * just like strcmp does.
 * This function exists to allow string comparing without including proper header.
 */
int CDECL_CALL cpptestStrCmp(const char * str1, const char * str2)
{
    if (str1 == str2) {
        return 0;

    } else if (str1 == 0) {
        return -1;

    } else if (str2 == 0) {
        return 1;

    } else {
        while (*str1 && *str2 && *str1 == *str2) {
            ++str1;
            ++str2;
        }
        return *str1 - *str2;
    }
}

/**
 * Compares not more than n characters (characters that follow a null 
 * character are not compared) from the array pointed to by str1 to the array 
 * pointed to by str2 just like strncmp does.
 * This function exists to allow string comparing without including proper header.
 */
int CDECL_CALL cpptestStrNCmp(const char * str1, const char * str2, unsigned int n)
{
    if (str1 == str2) {
        return 0;

    } else if (str1 == 0) {
        return -1;

    } else if (str2 == 0) {
        return 1;

    } else {
        while (n && *str1 && *str2 && *str1 == *str2) {
            ++str1;
            ++str2;
            --n;
        }
        return n ? *str1 - *str2 : 0;
    }
}

/**
 * Compares the string pointed to by str1 to the string pointed to by str2
 *
 * @param str1 - first string to be compared 
 * @param srt2 - second string to be compared
 * @return 0   - str1 equivalent to str2
 *         > 0 - str1 greater then str2
 *         < 0 - str1 less then str2
 */
int CDECL_CALL cpptestStrCaseCmp(const char * str1, const char * str2)
{
    if (str1 == str2) {
        return 0;

    } else if (str1 == 0) {
        return -1;

    } else if (str2 == 0) {
        return 1;
    }

    while (*str1 && *str2 && (cpptestToLower(*str1) == cpptestToLower(*str2))) {
        ++str1;
        ++str2;
    }
    return cpptestToLower(*str1) - cpptestToLower(*str2);
}

unsigned int CDECL_CALL cpptestCharToDigit(char c)
{
    int result = 256;
    if ((c >= '0') && (c <= '9')) {
        result = (c - '0');
    } else if ((c >= 'a') && (c <= 'z')) {
        result = ((c - 'a') + 10);
    } else if ((c >= 'A') && (c <= 'Z')) {
        result = ((c - 'A') + 10);
    }
    return (unsigned int)result;
}

const char * CDECL_CALL cpptestStrToInteger(const char * str, CPPTEST_INTEGER * integer)
{
    CPPTEST_INTEGER result = 1;
    CPPTEST_INTEGER base = 10;
    int digit = 0;
    int sign = 1;

    if (!str || !integer) {
        return 0;
    }
    /* Skip withe space. */
    while (cpptestIsSpace((int)*str)) {
        ++str;
    }

    /* Check sign. */
    if (*str == '-') {
        ++str;
        sign = -1;
    } else if (*str == '+') {
        ++str;
    }

    /* Check base. */
    if (*str == '0') {
        ++str;
        if (*str == 'x' || *str == 'X') {
            base = 16;
            ++str;
        } else if (*str == 'b' || *str == 'B') {
            base = 2;
            ++str;
        } else if (*str >= '0' && *str <= '7') {
            base = 8;
        } else {
            /* Simply zero. */
            *integer = 0;
            return str;
        }
    }

    /* Check first digit. */
    digit = (int)cpptestCharToDigit(*str);
    if (digit >= base) {
        /* Invalid string. */
        return 0;
    }
    result *= digit;
    ++str;

    /* Read rest of digits. */
    while (*str) {
        digit = (int)cpptestCharToDigit(*str);
        if (digit >= base) {
            break;
        } 
        result = result * base + digit;
        ++str;
    }
    *integer = sign * result;
    return str;
}

const char * CDECL_CALL cpptestStrToUInteger(const char * str, CPPTEST_UINTEGER * uinteger)
{
    CPPTEST_UINTEGER result = 1U;
    CPPTEST_UINTEGER base = 10U;
    unsigned int digit = 0U;

    if (!str || !uinteger) {
        return 0;
    }
    /* Skip withe space. */
    while (cpptestIsSpace((int)*str)) {
        ++str;
    }

    /* Check sign. */
    if (*str == '+') {
        ++str;
    }

    /* Check base. */
    if (*str == '0') {
        ++str;
        if (*str == 'x' || *str == 'X') {
            base = 16U;
            ++str;
        } else if (*str == 'b' || *str == 'B') {
            base = 2U;
            ++str;
        } else if (*str >= '0' && *str <= '7') {
            base = 8U;
        } else {
            /* Simply zero. */
            *uinteger = 0U;
            return str;
        }
    }

    /* Check first digit. */
    digit = cpptestCharToDigit(*str);
    if (digit >= base) {
        /* Invalid string. */
        return 0;
    }
    result = digit;
    ++str;

    /* Read rest of digits. */
    while (*str) {
        digit = cpptestCharToDigit(*str);
        if (digit >= base) {
            break;
        } 

        result = result * base + digit;
        ++str;
    }

    *uinteger = result;
    return str;
}

const char * CDECL_CALL cpptestStrToBool(const char * str, int * result)
{
    if (!str || !result) {
        return 0;
    }

    /* Skip withe space. */
    while (cpptestIsSpace((int)*str)) {
        ++str;
    }

    if (cpptestStrCaseCmp(str, "true") == 0) {
        *result = 1;
        return str + 4;

    } else if (cpptestStrCaseCmp(str, "false") == 0) {
        *result = 0;
        return str + 5;

    } else {
        CPPTEST_INTEGER integer = 0;
        const char * end = cpptestStrToInteger(str, &integer);
        *result = (integer ? 1 : 0);
        return end;
    }
}

void CDECL_CALL cpptestIntToBitStrMask(char *bitString, unsigned int value, unsigned int mask)
{
    const unsigned int size = sizeof(value) * CPPTEST_DEFAULT_SIZE_OF_CHAR;
    unsigned int idx;
    unsigned int posBit;

    for (idx = 0U; idx < size; idx++) {
        posBit = (unsigned int) 1 << (size - idx - 1U);
        if (posBit & mask) {
            if (posBit & value) {
                bitString[idx] = '1';
            } else {
                bitString[idx] = '0';
            }
        } else {
            bitString[idx] = 'X';
        }
    }

    if (!cpptestStrLen(bitString)) {
        bitString[size] = '0';
    }
}

#if CPPTEST_WCHAR_ENABLED

/**
 * Duplicates wide string passed as argument
 * 
 * @param src string to be copied
 * @return duplicated string
 */ 
wchar_t * CDECL_CALL cpptestWStrDup(const wchar_t * str)
{
    unsigned int length = 0U;
    wchar_t* dest = 0;

    if (str) {
        /* cpptestWStrLen does not count '\0', make room for it ! */
        length = cpptestWStrLen(str) + 1U;
        dest = (wchar_t*) localInternalMalloc(length * sizeof(wchar_t));

        if (dest) {
            cpptestMemCpy(dest, str, length * sizeof(wchar_t));
        }
    }

    return dest;
}

/**
 * Computes the length of the wide string pointed to by str.
 */
unsigned int CDECL_CALL cpptestWStrLen(const wchar_t * str)
{
    unsigned int length = 0U;
    if (str) {
        while (*str++) {
            ++length;
        }
    }
    return length;
}

/**
 * Compares the wide string pointed to by str1 to the string pointed to by str2.
 */
int CDECL_CALL cpptestWStrCmp(const wchar_t * str1, const wchar_t * str2)
{
    if (str1 == str2) {
        return 0;

    } else if (str1 == 0) {
        return -1;

    } else if (str2 == 0) {
        return 1;

    } else {
        while (*str1 && *str2 && *str1 == *str2) {
            ++str1;
            ++str2;
        }
        return (int)(*str1 - *str2);
    }
}

/**
 * Compares not more than n characters (characters that follow a null 
 * character are not compared) from the array pointed to by str1 to the array 
 * pointed to by str2.
 */
int CDECL_CALL cpptestWStrNCmp(const wchar_t * str1, const wchar_t * str2, unsigned int n)
{
    if (str1 == str2) {
        return 0;

    } else if (str1 == 0) {
        return -1;

    } else if (str2 == 0) {
        return 1;

    } else {
        while (n && *str1 && *str2 && *str1 == *str2) {
            ++str1;
            ++str2;
            --n;
        }
        return n ? (int)(*str1 - *str2) : 0;
    }
}

unsigned int CDECL_CALL cpptestWCharToDigit(wchar_t c)
{
    int result = 256;
    if ((c >= L'0') && (c <= L'9')) {
        result = (int)(c - L'0');
    } else if ((c >= L'a') && (c <= L'z')) {
        result = ((int)(c - L'a') + 10);
    } else if ((c >= L'A') && (c <= L'Z')) {
        result = ((int)(c - L'A') + 10);
    }
    return (unsigned int)result;
}

const wchar_t * CDECL_CALL cpptestWStrToInteger(const wchar_t * str, CPPTEST_INTEGER * integer)
{
    CPPTEST_INTEGER result = 1;
    CPPTEST_INTEGER base = 10;
    int digit = 0;
    int sign = 1;

    if (!str || !integer) {
        return 0;
    }
    /* Skip withe space. */
    while (cpptestWIsSpace(*str)) {
        ++str;
    }

    /* Check sign. */
    if (*str == L'-') {
        ++str;
        sign = -1;
    } else if (*str == L'+') {
        ++str;
    }

    /* Check base. */
    if (*str == L'0') {
        ++str;
        if (*str == L'x' || *str == L'X') {
            base = 16;
            ++str;
        } else if (*str == L'b' || *str == L'B') {
            base = 2;
            ++str;
        } else if (*str >= L'0' && *str <= L'7') {
            base = 8;
        } else {
            /* Simply zero. */
            *integer = 0;
            return str;
        }
    }

    /* Check first digit. */
    digit = (int)cpptestWCharToDigit(*str);
    if (digit >= base) {
        /* Invalid string. */
        return 0;
    }
    result *= digit;
    ++str;

    /* Read rest of digits. */
    while (*str) {
        digit = (int)cpptestWCharToDigit(*str);
        if (digit >= base) {
            break;
        } 
        
        result = result * base + digit;
        ++str;
    }
    *integer = sign * result;
    return str;
}

const wchar_t * CDECL_CALL cpptestWStrToUInteger(const wchar_t * str, CPPTEST_UINTEGER * uinteger)
{
    CPPTEST_UINTEGER result = 1U;
    CPPTEST_UINTEGER base = 10U;
    unsigned int digit = 0U;

    if (!str || !uinteger) {
        return 0;
    }
    /* Skip withe space. */
    while (cpptestWIsSpace(*str)) {
        ++str;
    }

    /* Check sign. */
    if (*str == L'+') {
        ++str;
    }

    /* Check base. */
    if (*str == L'0') {
        ++str;
        if (*str == L'x' || *str == L'X') {
            base = 16U;
            ++str;
        } else if (*str == L'b' || *str == L'B') {
            base = 2U;
            ++str;
        } else if (*str >= L'0' && *str <= L'7') {
            base = 8U;
        } else {
            /* Simply zero. */
            *uinteger = 0U;
            return str;
        }
    }

    /* Check first digit. */
    digit = cpptestWCharToDigit(*str);
    if (digit >= base) {
        /* Invalid string. */
        return 0;
    }
    result = digit;
    ++str;

    /* Read rest of digits. */
    while (*str) {
        digit = cpptestWCharToDigit(*str);
        if (digit >= base) {
            break;
        } 
        
        result = result * base + digit;
        ++str;
    }

    *uinteger = result;
    return str;
}


#endif  /* CPPTEST_WCHAR_ENABLED */
