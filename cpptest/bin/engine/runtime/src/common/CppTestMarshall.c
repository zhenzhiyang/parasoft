/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_common.h"

#if CPPTEST_MARSHALLING

char* cpptestMarshallWord(CPPTEST_INT16 data, char* buf)
{
    *buf++ = (char)(data & 0x00FF);
    *buf++ = (char)((data & 0xFF00) >> 8);
    return buf;
}

char* cpptestMarshallDWord(CPPTEST_INT32 data, char* buf)
{
    *buf++ = (char)(data & 0x000000FF);
    *buf++ = (char)((data & 0x0000FF00) >> 8);
    *buf++ = (char)((data & 0x00FF0000) >> 16);
    *buf++ = (char)(((CPPTEST_UINT32)data & 0xFF000000) >> 24);
    return buf;
}


#endif /* CPPTEST_MARSHALLING */
