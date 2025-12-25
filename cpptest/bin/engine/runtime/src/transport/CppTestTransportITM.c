/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_ITM_COMMUNICATION

#include "cpptest_transport.h"
#include "../CppTestInternal.h"  /* parasoft-suppress PREPROC-06 "accepted" */ 

#include "CppTestTransportRS232Common.h"

/**
 * This typedef has no other function than to enable using generic core_cm3.h
 * header file included to assure unified access to ITM registers.
 **/
typedef enum IRQn
{
    NonMaskableInt_IRQn   = -14,  /*!< 2 Non Maskable Interrupt                */
    MemoryManagement_IRQn = -12,  /*!< 4 Cortex-M3 Memory Management Interrupt */
    BusFault_IRQn         = -11,  /*!< 5 Cortex-M3 Bus Fault Interrupt         */
    UsageFault_IRQn       = -10,  /*!< 6 Cortex-M3 Usage Fault Interrupt       */
    SVCall_IRQn           = -5,   /*!< 11 Cortex-M3 SV Call Interrupt          */
    DebugMonitor_IRQn     = -4,   /*!< 12 Cortex-M3 Debug Monitor Interrupt    */
    PendSV_IRQn           = -2,   /*!< 14 Cortex-M3 Pend SV Interrupt          */
    SysTick_IRQn          = -1,   /*!< 15 Cortex-M3 System Tick Interrupt      */
} IRQn_Type;

/* Use default device defines */
#define __CHECK_DEVICE_DEFINES
/* Only to provide CMSIS access to ITM registers */
#include "core_cm3.h"

#if (__CM3_CMSIS_VERSION >= (0x00010000U | 0x00000030U))
#  define CPPTEST_CoreDebug_DEMCR_TRCENA_Msk CoreDebug_DEMCR_TRCENA_Msk  /*!< CoreDebug DEMCR: TRCENA Mask */
#  define CPPTEST_ITM_TCR_ITMENA_Msk ITM_TCR_ITMENA_Msk  /*!< CoreDebug DEMCR: TRCENA Position */
#else
#  define CPPTEST_CoreDebug_DEMCR_TRCENA_Msk CoreDebug_DEMCR_TRCENA      /*!< DEMCR TRCENA enable */
#  define CPPTEST_ITM_TCR_ITMENA_Msk ITM_TCR_ITMENA              /*!< ITM enable */
#endif

int localRsInitInternalSerial(CppTestStreamParameters *par)
{
    return RS_OK;

} /* rsInitInternalSerial() */

int localRsUninitInternalSerial(CppTestStreamParameters *par)
{
    return RS_OK;
} /* rsUninitInternalSerial() */

int localRsSendInternalByte(CppTestStreamParameters *par, unsigned char byte, unsigned char *is_send)
{
    if ((CoreDebug->DEMCR & CPPTEST_CoreDebug_DEMCR_TRCENA_Msk)  &&
        (ITM->TCR & CPPTEST_ITM_TCR_ITMENA_Msk)                  &&
        (ITM->TER & (1UL << 8))  ) 
    {
        while (ITM->PORT[8].u32 == 0);	  
        {
            ITM->PORT[8].u8 = (uint8_t) byte;
        }  
    }
    return (RS_OK);
} /* rsSendInternalByte() */

int localRsSendInternalStr(CppTestStreamParameters *par, unsigned char *bytes, int *nBytes)
{
    int i = 0;
    unsigned char is_send;
    for (i = 0; i < *nBytes; i++) {
        localRsSendInternalByte(par, bytes[i], &is_send);
	/* No error handling here */
    }
    return (RS_OK);
} /* reSendInternalStr() */

int localRsRecvInternalByte(CppTestStreamParameters *par, unsigned char *pByte, unsigned char *is_recv)
{
    /* ITM does not support host to target communication */
    *is_recv = 1;
    return (RS_OK);

} /* rsRecvInternalByte() */

int localFlushInternalRS(CppTestStreamParameters *par)
{
    return 0;
} /* localFlushInternalRS */

void localSetStop(int *stop_bit, int input)
{
/* empty stub to satisfy common serial transmission framework */
}

void localSetParity(int *parity, char *input)
{
/* empty stub to satisfy common serial transmission framework */
}

#else /* !CPPTEST_USE_ITM_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void CppTestTransportITM_ExternalDeclaration(void);

#endif /* CPPTEST_USE_ITM_COMMUNICATION */
