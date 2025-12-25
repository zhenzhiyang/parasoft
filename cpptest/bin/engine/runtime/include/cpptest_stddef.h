/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Stddef_h__
#define __CppTest_Stddef_h__

#include "cpptest_portinfo.h"

#ifndef CPPTEST_STDDEF_H_NEEDED
#  if CPPTEST_WCHAR_ENABLED
#    define CPPTEST_STDDEF_H_NEEDED
#  endif
#endif

#ifndef CPPTEST_STDDEF_H_NEEDED
#  if defined(__SIZE_TYPE__)
#    define CPPTEST_SIZE_TYPE __SIZE_TYPE__
#  else
#    define CPPTEST_STDDEF_H_NEEDED
#  endif
#endif

#if defined(CPPTEST_STDDEF_H_NEEDED)
#  include CPPTEST_stddef
#  define CPPTEST_SIZE_TYPE CPPTEST_C_std size_t
#endif /* defined(CPPTEST_STDDEF_H_NEEDED) */


typedef CPPTEST_SIZE_TYPE CppTest_SizeType;


#endif /* __CppTest_Stddef_h__ */ 
