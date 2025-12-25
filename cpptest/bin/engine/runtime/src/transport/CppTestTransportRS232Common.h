/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Transport_RS232_Common_h__
#define __CppTest_Transport_RS232_Common_h__

/* Base declarations */

#define RS_EOT      1
#define RS_OK       0
#define RS_ERROR   -1
#define RS_TIMEOUT -2
#define RS_NOSTX   -3    

#define STX 0x02
#define ETX 0x03
#define EOT 0x04
#define ENQ 0x05
#define ACK 0x06
#define NAK 0x15


typedef struct {
    char serial_device[16];
    int baud_rate;
    int byte_size;
    int parity;
    int stop_bit;
    int timeout;
    long max_timeout;
}CppTestStreamParameters;

#define MAX_BUF_SIZE 256
#define MAX_PACKET_SIZE 250
#define MAX_SEND_ATTEMPTS 10
#define LEN_ERROR_TEXT 255
#define MS_FACTOR    1000 /* convert milisecond -> second */
#define MSD_FACTOR   0.001 /* convert second ->milisecond */   

int localFlushInternalRS(CppTestStreamParameters *par);
int localRsInitInternalSerial(CppTestStreamParameters *par);
int localRsSendInternalByte(CppTestStreamParameters *par, unsigned char byte, unsigned char *is_send);
int localRsSendInternalStr(CppTestStreamParameters *par, unsigned char *bytes, int *nBytes);
int localRsRecvInternalByte(CppTestStreamParameters *par, unsigned char *pByte, unsigned char *is_recv);
int localRsUninitInternalSerial(CppTestStreamParameters *par);


void localSetStop(int *stop_bit, int input);
void localSetParity(int *parity, char *input);
char *localGetErrorText(void);
void localRsSleep(unsigned int msec); /* Sleep in milisecond */

#endif
