/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"


#ifdef CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION

#include "../CppTestInternal.h"  /* parasoft-suppress PREPROC-06 "accepted" */ 
#include "CppTestTransportRS232Common.h"

#include CPPTEST_stdio
#include CPPTEST_stdlib
#include CPPTEST_string

#if defined(CPPTEST_FDX_TC)
  #include "LauterbachFDX/tricore/t32fdx.h" /* parasoft-suppress PREPROC-06 "accepted" */
#elif defined(CPPTEST_FDX_PPC)
  #include "LauterbachFDX/ppc/t32fdx.h" /* parasoft-suppress PREPROC-06 "accepted" */
#elif defined(CPPTEST_FDX_ARM)
  #include "LauterbachFDX/arm/t32fdx.h" /* parasoft-suppress PREPROC-06 "accepted" */
#else
  #error "No FDX target implementation selected, please define CPPTEST_FDX_XXX"
#endif

#define FDX_BUFFER_SIZE 1024
T32_Fdx_DefineChannel(TestsSendChannel,FDX_BUFFER_SIZE);

int localRsInitInternalSerial(CppTestStreamParameters *par)
{
    T32_Fdx_InitChannel(TestsSendChannel);
    T32_Fdx_EnableChannel(TestsSendChannel);
    return RS_OK;
} /* rsInitInternalSerial() */

int localRsUninitInternalSerial(CppTestStreamParameters *par)
{
    return RS_OK;
} /* rsUninitInternalSerial() */

int localRsSendInternalByte(CppTestStreamParameters *par, unsigned char byte, unsigned char *is_send)
{
    if (T32_Fdx_Send(&TestsSendChannel, &byte, 1) != 1) {
    	return (RS_ERROR);
    }
    return (RS_OK);
} /* rsSendInternalByte() */

int localRsSendInternalStr(CppTestStreamParameters *par, unsigned char *bytes, int *nBytes)
{
    if (T32_Fdx_Send(&TestsSendChannel, bytes, *nBytes) != *nBytes) {
    	return (RS_ERROR);
    }
    return (RS_OK);
} /* reSendInternalStr() */

int localRsRecvInternalByte(CppTestStreamParameters *par, unsigned char *pByte, unsigned char *is_recv)
{
    return (RS_OK);
} /* rsRecvInternalByte() */

int localFlushInternalRS(CppTestStreamParameters *par)
{
    while (T32_Fdx_Pending(&TestsSendChannel)) {
        T32_Fdx_Poll();
    }
    return 0;
}

void localSetStop(int *stop_bit, int input)
{
/* empty stub to satisfy common serial transmission framework */
}

void localSetParity(int *parity, char *input)
{
/* empty stub to satisfy common serial transmission framework */
}

/* Include target-dependent implementation */
#if defined(CPPTEST_FDX_TC)
  #include "LauterbachFDX/tricore/t32fdx.c" /* parasoft-suppress PREPROC-06 "accepted" */
#elif defined(CPPTEST_FDX_PPC)
  #include "LauterbachFDX/ppc/t32fdx.c" /* parasoft-suppress PREPROC-06 "accepted" */
#elif defined(CPPTEST_FDX_ARM)
  #include "LauterbachFDX/arm/t32fdx.c" /* parasoft-suppress PREPROC-06 "accepted" */
#endif

#else /* !CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void CppTestTransportRS232_Lauterbach_fdx_ExternalDeclaration(void);

#endif /* CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION */
