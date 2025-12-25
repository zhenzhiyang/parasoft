/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_GHS 1


#ifndef CPPTEST_EXPORT
#  define CPPTEST_EXPORT
#endif

#ifndef CPPTEST_IMPORT
#  define CPPTEST_IMPORT
#endif

#ifndef CDECL_CALL
#  define CDECL_CALL
#endif


#if defined(__V800__) || defined(__V850) || defined(__V850E)
#  define CPPTEST_GHS_V800 1
#  include "./cpptest_ghs_emb.h"
#elif defined(__ppc__) || defined(__ppc) || defined(__PowerPC)
#  define CPPTEST_GHS_PPC 1
#  include "./cpptest_ghs_emb.h"
#elif defined(__arm__) || defined(__arm)
#  define CPPTEST_GHS_ARM 1
#  include "./cpptest_ghs_emb.h"
#elif defined(__ARM64__)
#  define CPPTEST_GHS_ARM64 1
#  include "./cpptest_ghs_emb.h"
#elif defined(_MSC_VER)
#  define CPPTEST_GHS_MSVC 1
#  include "./cpptest_ghs_msvc.h"
#elif defined(__GNUC__)
#  define CPPTEST_GHS_GNU 1
#  include "./cpptest_ghs_gnu.h"
#else
/* follow GNU-mode settings */
#  include "./cpptest_ghs_gnu.h"
#endif


#ifndef __NAMESPACES
# ifndef CPPTEST_NAMESPACES_ALLOWED
#  define CPPTEST_NAMESPACES_ALLOWED 0
# endif
#endif

