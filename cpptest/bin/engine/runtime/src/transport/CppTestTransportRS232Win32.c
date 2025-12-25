/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_RS232_WIN_COMMUNICATION

#include "cpptest_transport.h"

#include "../CppTestInternal.h" 

#include CPPTEST_stdio
#include CPPTEST_stdlib
#include CPPTEST_string
#include CPPTEST_math

#include <windows.h>

#include "CppTestTransportRS232Common.h"

/* speed */

#define S200000 200000
#define S150000 150000
#define S115200 115200
#define S57600  57600
#define S38400  38400
#define S28800  28800
#define S19200  19200
#define S14400  14400
#define S12800  12800
#define S9600   9600
#define S6400   6400
#define S4800   4800
#define S2400   2400
#define S1200   1200
#define S600    600
#define S300    300

/* to hold the original port timeout value */
static COMMTIMEOUTS origtimeouts;
static DWORD mask = 0;

// Handle to port
static HANDLE handle_port = INVALID_HANDLE_VALUE;

static int comRXNotEmpty(CppTestStreamParameters *par);

/*****************************************************************************
*  
*  RS232 specific function
*
*****************************************************************************/

void localRsSleep(unsigned int msec)
{
    Sleep(msec);
}

void localSetStop(int *stop_bit, int input) 
{
    switch (input) {
        case 1:
            *stop_bit = ONESTOPBIT;
            break;
        case 15:
            *stop_bit = ONE5STOPBITS;
            break;
        case 2:
            *stop_bit = TWOSTOPBITS;
            break;
        default:
            *stop_bit = ONESTOPBIT;
            break;
    }
}

void localSetParity(int *parity, char *input)
{
    switch (input[0]) {
        case 'N':
            *parity = NOPARITY;
            break;
        case 'O':
            *parity = ODDPARITY;
            break;
        case 'E':
            *parity = EVENPARITY;
            break;
        case 'M':
            *parity = MARKPARITY;
            break;
        case 'S':
            *parity = SPACEPARITY;
            break;
        default:
            *parity = NOPARITY;
            break;
    }
}

int localRsInitInternalSerial(CppTestStreamParameters *par)
{
    /* serial port parameters */
    DCB portDCB;
    COMMTIMEOUTS timeouts;


    if (handle_port != INVALID_HANDLE_VALUE) {
        return 0;
    }


    /* open the serial device */
    handle_port = CreateFile(par->serial_device,
                               GENERIC_READ | GENERIC_WRITE,
                               0,               /* share mode - do not share */
                               0,               /* security attribute */
                               OPEN_EXISTING,   /* must use OPEN_EXISTING */
                               0,               /* port attributes */
                               0);              /* template file handle */
    if (handle_port == INVALID_HANDLE_VALUE) {
        DWORD err = GetLastError();
        _snprintf(localGetErrorText(), LEN_ERROR_TEXT, "Cannot open port, error number %d", err);
        return (RS_ERROR);
    }

    /* set up the connection parameters - first get the current settings... */
    cpptestMemset(& portDCB, 0, sizeof(portDCB));
    portDCB.DCBlength = sizeof(portDCB);
    GetCommState(handle_port, &portDCB);

    /* ... set the baud rate if properly specified... */
    portDCB.BaudRate = par->baud_rate;

    portDCB.fBinary = TRUE;               /* must be in binary mode */
    portDCB.fParity = FALSE;              /* parity checking */
    portDCB.fOutxCtsFlow = TRUE;          /* CTS output flow control */
    portDCB.fOutxDsrFlow = TRUE;          /* DSR output flow control */
    portDCB.fDtrControl = DTR_CONTROL_ENABLE;
    /* ... DTR flow control type... */
    portDCB.fDsrSensitivity = FALSE;      /* DSR sensitivity */
    portDCB.fTXContinueOnXoff = TRUE;     /* XOFF continues Tx */
    portDCB.fOutX = FALSE;                /* no XON/XOFF out flow control */
    portDCB.fInX = FALSE;                 /* no XON/XOFF in flow control */
    portDCB.fErrorChar = FALSE;           /* do not replace chars on error */
    portDCB.fNull = FALSE;                /* do not strip null char */
    portDCB.fRtsControl = RTS_CONTROL_ENABLE;
    /* ... RTS flow control... */
    portDCB.fAbortOnError = FALSE;        /* no abort on read/write error */
    portDCB.ByteSize = (BYTE)par->byte_size;                 /* 8 bits per char */
    portDCB.Parity = (BYTE)par->parity;            /* 0-4=no,odd,even,mark,space */
    portDCB.StopBits = (BYTE)par->stop_bit;        /* 1 stop bit */

    if (FALSE == SetCommState(handle_port, & portDCB)) {
        return (RS_ERROR);
    }

    if (FALSE == PurgeComm(handle_port,
                           PURGE_TXABORT |
                           PURGE_RXABORT |
                           PURGE_TXCLEAR |
                           PURGE_RXCLEAR)) {
        return (RS_ERROR);
    }

    /* set timeout */
    timeouts.ReadIntervalTimeout = 2;
    timeouts.ReadTotalTimeoutMultiplier = 1;
    timeouts.ReadTotalTimeoutConstant = 1;
    timeouts.WriteTotalTimeoutMultiplier = 1;
    timeouts.WriteTotalTimeoutConstant = 1;
    GetCommTimeouts(handle_port, &origtimeouts);
    if (!SetCommTimeouts(handle_port, &timeouts)) {
        return (RS_ERROR);
    }
    GetCommMask(handle_port,&mask);
    SetCommMask(handle_port,mask|EV_TXEMPTY) ;

    /* Start transmision */

    return RS_OK;
} /* localRsInitInternalSerial() */

int localFlushInternalRS(CppTestStreamParameters *par)
{
    if (FALSE == PurgeComm(handle_port,
                           PURGE_TXABORT |
                           PURGE_RXABORT |
                           PURGE_TXCLEAR |
                           PURGE_RXCLEAR)) {
        return RS_ERROR;
    }
    return RS_OK;
}


int localRsUninitInternalSerial(CppTestStreamParameters *par)
{
    /* close if necessary */
    if (handle_port != INVALID_HANDLE_VALUE) {
        /* End transmision */
        /* reset old timeouts */
        SetCommTimeouts(handle_port, &origtimeouts);
        if (TRUE != CloseHandle(handle_port)) {
            /* do not invalidate the descriptor if close failed */
            return RS_ERROR;
        }
        handle_port = INVALID_HANDLE_VALUE;
    }


    return RS_OK;
} /* localRsUninitInternalSerial() */


int localRsSendInternalByte(CppTestStreamParameters *par, unsigned char byte, unsigned char *is_send)
{
    DWORD n = 0;
    DWORD mask = 0;


    if (FALSE == WriteFile(handle_port,
                &byte,
                1,
                &n,
                0)) {
        return (RS_ERROR);
    }
    *is_send = (unsigned char)n;
    WaitCommEvent(handle_port,&mask,NULL);

    return (RS_OK);
} /* localRsSendInternalByte() */

int localRsSendInternalStr(CppTestStreamParameters *par, unsigned char *bytes, int *nBytes)
{
    DWORD n = 0;

    if (FALSE == WriteFile(handle_port,
                bytes,
                *nBytes,
                &n,
                0)) {
        return (RS_ERROR);
    }
    *nBytes = n;
    WaitCommEvent(handle_port,&mask,NULL);

    return (RS_OK);
} /* reSendInternalStr() */

int localRsRecvInternalByte(CppTestStreamParameters *par, unsigned char *pByte, unsigned char *is_recv)
{
    DWORD n = 0;
    COMSTAT Stat ;
    DWORD Error = 0;

    for(;;) {
        ClearCommError(handle_port,&Error,&Stat);
        if(Stat.cbInQue > 0) {
            if (FALSE == ReadFile(handle_port,
                        pByte,
                        1, /* read one character at a time */
                        &n,
                        0)) {
                return (RS_ERROR);
            }
            *is_recv = (unsigned char)n;
        }
        if(n) {
            break;
        }
        if(comRXNotEmpty(par) < 0) {
            return RS_ERROR;
        }
    }

    return (RS_OK);
} /* localRsRecvInternalByte() */


static int comRXNotEmpty(CppTestStreamParameters *par)
{
    DWORD n = 0;
    BOOL ret = FALSE;

    for(;;) {
        ret = (int)(GetCommModemStatus(handle_port, &n));
        if(ret && (n & MS_RLSD_ON)) {
            return RS_OK;
        }
        Sleep(20);
        par->timeout += 20;
        if(par->timeout > par->max_timeout) {
            return RS_TIMEOUT;
        }
    }
}

#else /* !CPPTEST_USE_RS232_WIN_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void  CppTestTransportRS232_WIN_ExternalDeclaration(void);

#endif /* CPPTEST_USE_RS232_WIN_COMMUNICATION */
