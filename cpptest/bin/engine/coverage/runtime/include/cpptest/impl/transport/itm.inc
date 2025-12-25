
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

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

static int cpptestInitializeStream(void)
{
    return 1;

}

/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/

static void cpptestFinalizeStream(void)
{
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/

static int cpptestSendData(const char* data, unsigned size)
{
    int i = 0;

    for (i = 0; i < size; i++) {
        if ((CoreDebug->DEMCR & CPPTEST_CoreDebug_DEMCR_TRCENA_Msk)  &&
            (ITM->TCR & CPPTEST_ITM_TCR_ITMENA_Msk)                  &&
            (ITM->TER & (1UL << 8))  ) 
        {
            while (ITM->PORT[8].u32 == 0);
            ITM->PORT[8].u8 = (uint8_t)data[i];
        }
    }
    return 1;
}

/****************************************************************************
 *
 * Flushing data
 *
 ****************************************************************************/

static int cpptestFlushData(void)
{
    return 1;
}

