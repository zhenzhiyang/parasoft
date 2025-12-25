/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

/**
 * This file is not a part of official C++test distribution.
 * It is provided as an example to facilitate implementation of rs232
 * communication hardware specific functions
 * 
 * The content of this file should be compiled with uVision3 C compiler.
 * Use target/ARM_armcc3_1_uV3.mk runtime build configuration
 **/

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_RS232_STM32F103ZE_COMMUNICATION

#include "cpptest_transport.h"

#include "../CppTestInternal.h"  /* parasoft-suppress PREPROC-06 "accepted" */ 

#include CPPTEST_stdio
#include CPPTEST_stdlib
#include CPPTEST_string

#include "CppTestTransportRS232Common.h"

#include "../../INC/ST/STM32F10x/stm32f10x.h" /* parasoft-suppress PREPROC-06 "accepted" */

#define USART_FLAG_TXE                       ((u16)0x0080)
#define USART_FLAG_RXNE                      ((u16)0x0020)

/*****************************************************************************
*  
*  RS232 specific function
*
*****************************************************************************/

#define USARTx   USART2                           // USART2 is used

int localRsInitInternalSerial(CppTestStreamParameters *par)
{
    /**
     * No implementation - USART will be initialized at board setup. 
     * If your board specific initialization code does not handle USART
     * initialization add here the code for USART initialization
     **/
    return RS_OK;

} /* rsInitInternalSerial() */

int localRsUninitInternalSerial(CppTestStreamParameters *par)
{
	/**
     * No implementation - USART will be uninitialized at board tear down.
     * Add specific implementation if needed 
     **/
    return RS_OK;
} /* rsUninitInternalSerial() */

int localRsSendInternalByte(CppTestStreamParameters *par, unsigned char byte, unsigned char *is_send)
{
    while (!(USARTx->SR & USART_FLAG_TXE));
    USARTx->DR = (byte & 0x1FFU); 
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
    while (!(USARTx->SR & USART_FLAG_RXNE));
    /* Possibly unsafe */
    *pByte = ((unsigned char)(USARTx->DR & 0x1FFU));
    *is_recv = 1;
    return (RS_OK);
} /* rsRecvInternalByte() */


int localFlushInternalRS(CppTestStreamParameters *par)
{
    return 0;
}

void localSetStop(int *stop_bit, int input)
{
}

void localSetParity(int *parity, char *input)
{
}

#else /* !CPPTEST_USE_RS232_STM32F103ZE_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void CppTestTransportRS232_STM32F103ZE_ExternalDeclaration(void);

#endif /* CPPTEST_USE_RS232_STM32F103ZE_COMMUNICATION */
