
/**
 * This file is not a part of official C++test distribution.
 * It is provided as an example to facilitate implementation of rs232
 * communication hardware specific functions
 * 
 * The content of this file should be compiled with uVision3 C compiler.
 * Use target/ARM_armcc3_1_uV3.mk runtime build configuration
 **/

#include CPPTEST_stdio
#include CPPTEST_stdlib
#include CPPTEST_string

#include "../../INC/ST/STM32F10x/stm32f10x.h"

#define USART_FLAG_TXE                       ((u16)0x0080)
#define USART_FLAG_RXNE                      ((u16)0x0020)

/*****************************************************************************
*  
*  RS232 specific function
*
*****************************************************************************/

#define USARTx   USART2                           // USART2 is used

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

static int cpptestInitializeStream(void)
{
    /**
     * No implementation - USART will be initialized at board setup. 
     * If your board specific initialization code does not handle USART
     * initialization add here the code for USART initialization
     **/
    return 1;

}

/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/

static void cpptestFinalizeStream(void)
{
	/**
     * No implementation - USART will be uninitialized at board tear down.
     * Add specific implementation if needed 
     **/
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
        while (!(USARTx->SR & USART_FLAG_TXE));
        USARTx->DR = (bytes[i] & 0x1FFU); 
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
