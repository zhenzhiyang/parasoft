/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#if CPPTEST_FORMAT_API_ENABLED

#include "CppTestInternal.h"

#if !CPPTEST_PRINTF_IMPL
#  include CPPTEST_stdio
#endif

#include CPPTEST_stdarg

/* SYNCHRONIZED: start */
    /* Access to following variables should be synchronized on formattedDataLock variable */
    CPPTEST_LOCK_DECLARE(static, formattedDataLock)
    /* Pointer to the last allocation made for formatted data */
    static char* formattedData = 0;
/* SYNCHRONIZED: end */

#if CPPTEST_PRINTF_IMPL

/**
 * Formats printf-like integer
 *
 * Formats the contents of a number buffer obtained with
 * localUL2NB to printf-like integer number format.
 *
 * @param op [inout] output buffer pptr
 * @param nb number buffer ptr
 * @param l number of ciphers (ul2nb return value)
 * @param ml minimal number of ciphers, if ml>l && j<>0 zeros are prepended
 * @param w width - no. of chars reserved for resulting string
 * @param s sign: 0 - absent, other - inserted as is
 * @param j justification: 0 - right/zeros, 1 - right/spaces, -1 - left
 */
static void printi(char** op, const char* nb, unsigned l, unsigned ml,
    unsigned w, char s, int j)
{
    const unsigned cl = (ml > l) ? ml : l; /* ciphers length */
    const unsigned tl = (j ? cl : l) + (s && 1); /* total length */
    const unsigned rw = (w > tl) ? (w - tl) : 0; /* rem. reserv. space */
    const unsigned tz = j ? (cl - l) : rw; /* total zeros */

    if (j > 0) {
        cpptestMemset(*op, ' ', rw);
        *op += rw;
    }

    if (s) {
        *(*op)++ = s;
    }

    cpptestMemset(*op, '0', tz);
    *op += tz;

    cpptestMemCpy(*op, nb, l);
    *op += l;

    if (j < 0) {
        cpptestMemset(*op, ' ', rw);
        *op += rw;
    }
}


/**
 * Formats printf-like string
 *
 * @param op [inout] output buffer pptr
 * @param s string to format
 * @param ml maximal number of s chars to print
 * @param w width - no. of chars reserved for resulting string
 * @param j justification: 0 - right/zeros, 1 - right/spaces, -1 - left
 */
static void prints(char** op, const char* s, unsigned ml, unsigned w, int j)
{
    const unsigned l = cpptestStrLen(s);
    const unsigned tl = (ml > l) ? l : ml; /* total length */
    const unsigned rw = (w > tl) ? (w - tl) : 0; /* rem. reserv. space */

    if (j >= 0) {
        cpptestMemset(*op, j ? ' ' : '0', rw);
        *op += rw;
    }

    cpptestMemCpy(*op, s, tl);
    *op += tl;

    if (j < 0) {
        cpptestMemset(*op, ' ', rw);
        *op += rw;
    }
}


/**
 * Converts unsigned decimal string to number
 *
 * @param s [inout] input string ptr
 *
 * @return the number
 */
static unsigned read_no(const char** s)
{
    unsigned r = 0U;

    for (; **s >= '0' && **s <= '9'; ++*s) {
        r *= 10U;
        r += (unsigned)(**s - '0');
    }

    return r;
}


/**
 * Scan printf-like format spec
 *
 * @param f [inout] the format spec pptr (to next char after '%')
 * @param w [out] width
 * @param p [out] precision
 * @param ps [out] precision specified? 0/1
 * @param j [out] justification: 0 - right/zeros, 1 - right/spaces, -1 - left
 * @param m [out] type modificator: like in format, except 'L' for ints means "ll"
 */
static void scan_fmt(const char** f, unsigned* w, unsigned* p, int* ps, /* parasoft-suppress METRICS-18 "Universal number<->string conversion algorithm." */ 
    int* j, char* m)
{
    *j = 1;

    switch (**f) {
        case 0:
        case '%': return;
        case '0': ++*f; *j = 0; break;
        case '-': ++*f; *j = -1; break;
        default: break;
    };

    *w = read_no(f);

    if (**f == '.') {
        ++*f;
        *ps = 1;
        *p = read_no(f);
    } else {
        *ps = 0;
    }

    *m = 0;

    switch (**f)
    {
        case 'h':
        case 'L':
            *m = *(*f)++;
            break;

        case 'l':
            if (*(*f + 1) == 'l') {
                *m = 'L';
                *f += 2;
                break;
            }
            *m = 'l';
            ++*f;
            break;

        case 'I':
            if ((*(*f + 1) == '6') && (*(*f + 2) == '4')) {
                *m = 'L';
                *f += 3;
            }
            break;

        default: break;
    };
}


/**
 * Unsigned value to number buffer.
 *
 * Converts unsigned number to string representation
 * (doesn't care of the terminating null).
 * !Function decrements the buffer pointer parameter!
 *
 * @param v the number
 * @param b [in] buffer mid-pptr or end-pptr, [out] pptr to 1st char
 * @param r radix
 * @param a base char for ciphers above 9
 */
static void valueToStr(CPPTEST_UINTEGER v, char** b, unsigned char r, char a)
{
    do {
        const unsigned char c = (unsigned char)(v % r); /* cipher */
        --(*b);
        **b = (c < 10U) ? ((unsigned char)'0' + c) : ((unsigned char)a + (c - 10U));
        v /= r;
    } while (v);
}

/**
 * Local implementation of vsprintf
 *
 * @param ob output buffer
 * @param f format string
 * @param vl arguments
 *
 * @return number of chars stored
*/
static unsigned internalVSPrintF(char* ob, const char* f, va_list vl) /* parasoft-suppress METRICS-18 "Universal number<->string conversion algorithm." */ 
{
    const char* const obs = ob; /* output buffer start */
    while (*f) {
        const char* const fs = f; /* saved format position */
        unsigned l; /* format-spec-less string length */

        for (; *f && (*f != '%'); ++f);
        l = f - fs;

        cpptestMemCpy(ob, fs, l);
        ob += l;

        if (*f) {
            /* format-spec parameters: */
            unsigned w, p; /* width, precision */
            int ps, j; /* precision_specified, justification */
            char t, m; /* type, modificator */

            ++f;

            scan_fmt(&f, &w, &p, &ps, &j, &m);

            t = *f;

            switch (t)
            {
                case '%':
                    *ob++ = '%';
                    break;

                case 'c':
                    {
                        /* one-char string */
                        char b[2];
                        b[0] = (char) va_arg(vl, int);
                        b[1] = 0;

                        prints(&ob, b, 1U, w, j);
                    }
                    break;

                case 's':
                    {
                        const char* const s = va_arg(vl, char*);

                        prints(&ob, s ? s : "(null)", ps ? p : CPPTEST_UINT_MAX,
                            w, j);
                    }
                    break;

                case 'd':
                case 'i':
                    {
                        CPPTEST_INTEGER v = 0;
                        char b[19]; /* buffer - max unsigned long long decimal has 19 chars */
                        char* const be = b + 19; /* buffer end */
                        char* bp = be; /* buffer ptr */
                        int n; /* is number negative */
                        char hp; /* help variable */


                        switch (m)
                        {
                            case 0:
                                v = va_arg(vl, int);
                                break;

                            case 'h':
                                v = (short) va_arg(vl, int);
                                break;

                            case 'l':
                                v = va_arg(vl, long);
                                break;

                            case 'L':
                                v = va_arg(vl, CPPTEST_INTEGER);
                                break;

                            default: break;
                        };

                        n = v < 0;

                        valueToStr(n ? -v : v, &bp, 10U, 0);
                        hp = n ? '-' : 0;
                        printi(&ob, bp, be - bp, ps ? p : 0U, w,
                            hp, j);
                    }
                    break;

                case 'o':
                case 'u':
                case 'x':
                case 'X':
                    {
                        CPPTEST_UINTEGER v = 0U;
                        char b[22]; /* buffer - max unsigned long long octal has 22 chars*/
                        char* const be = b + 22; /* buffer end */
                        char* bp = be; /* buffer ptr */
                        unsigned rx = 10U; /* radix */
                        char bc = 'a'; /* base char digit */

                        switch (m)
                        {
                            case 0:
                                v = va_arg(vl, unsigned);
                                break;

                            case 'h':
                                v = (unsigned short) va_arg(vl, unsigned);
                                break;

                            case 'l':
                                v = va_arg(vl, unsigned long);
                                break;

                            case 'L':
                                v = va_arg(vl, CPPTEST_UINTEGER);
                                break;

                            default: break;
                        };

                        switch (t)
                        {
                            case 'o':
                                rx = 8U;
                                break;

                            case 'u':
                                rx = 10U;
                                break;

                            case 'x':
                                rx = 16U;
                                bc = 'a';
                                break;

                            case 'X':
                                rx = 16U;
                                bc = 'A';
                                break;

                            default: break;
                        };

                        valueToStr(v, &bp, (unsigned char)rx, bc);
                        printi(&ob, bp, be - bp, ps ? p : 0U, w, 0, j);
                    }
                    break;

                    default: break;
            };

            if (t) {
                ++f;
            }
        }
    }

    *ob = 0;

    return (unsigned)(ob - obs);
}

#endif /* CPPTEST_PRINTF_IMPL */

/*--------------------------------------------------------------------------------------------
 * Internal runtime API (function used in other runtime source files, local*)
 *------------------------------------------------------------------------------------------*/

void localFreeFormattedData(void)
{
    CPPTEST_LOCK(formattedDataLock);
    while (formattedData) {
        char* formattedDataPref = *(char**)formattedData;
        localInternalFree(formattedData);
        formattedData = formattedDataPref;
    }
    CPPTEST_UNLOCK(formattedDataLock);
}

static const char* vFormatSlave(const char* format, va_list args)
{
    char formattedTextBuf[CPPTEST_MAX_MESSAGE_SIZE];
    char* formattedText = 0;
    CppTest_SizeType length = 0U;

#if CPPTEST_PRINTF_IMPL
	internalVSPrintF(formattedTextBuf, format, args);
#else
	vsprintf(formattedTextBuf, format, args);
#endif

    length = cpptestStrLen(formattedTextBuf) + 1U;
    formattedText = (char*)localInternalMalloc(sizeof(char*) + length);

    CPPTEST_LOCK(formattedDataLock);
    *(char**)formattedText = formattedData;
    formattedData = formattedText;
    CPPTEST_UNLOCK(formattedDataLock);

    formattedText += sizeof(char*);
    cpptestMemCpy(formattedText, formattedTextBuf, length);

    return formattedText;
}

/*--------------------------------------------------------------------------------------------
 * Functions from C++Test Runtime API (CppTest_*)
 *------------------------------------------------------------------------------------------*/

const char* cpptestFormatBuffer(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
#if CPPTEST_PRINTF_IMPL
    internalVSPrintF(buffer, format, args);
#else
    vsprintf(buffer, format, args);
#endif
    va_end(args);
    return buffer;
}

const char* CppTest_Format(const char* format, ...)
{
    const char* formattedText = 0;
	va_list args;

	va_start(args, format);
	formattedText = vFormatSlave(format, args);
	va_end(args);

    return formattedText;
}

#endif /* CPPTEST_FORMAT_API_ENABLED */
