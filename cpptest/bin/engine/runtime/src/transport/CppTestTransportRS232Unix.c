/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_RS232_UNIX_COMMUNICATION

#include "cpptest_transport.h"

#include "../CppTestInternal.h"

#include CPPTEST_stdio
#include CPPTEST_stdlib
#include CPPTEST_string
#include CPPTEST_math
#include CPPTEST_errno

#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/termios.h>

#ifdef CPPTEST_SOLARIS
#include <sys/stropts.h>
#endif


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

 /* data */
#define DATA5   0x00U
#define DATA6   0x01U
#define DATA7   0x02U
#define DATA8   0x03U

/* stop */
#define STOP1   0x00U
#define STOP2   0x04U

/* Parity */
#define NOPAR   0x00U
#define ODDPAR  0x08U
#define EVNPAR  0x18U
#define STKPAR  0x28U
#define ZROPAR	0x38U

// Handle to port
static int handle_port = -1;

/*****************************************************************************
*  
*  RS232 specific function
*
*****************************************************************************/

static int comRXNotEmpty(CppTestStreamParameters *par);
static int comTXEmpty(CppTestStreamParameters *par);

void localRsSleep(unsigned int msec)
{
    if(msec > MS_FACTOR) {
        sleep((unsigned int)msec*MSD_FACTOR);
    }
    else {
        usleep(msec*MS_FACTOR);
    }
}

void localSetStop(int *stop_bit, int input) 
{
    switch (input) {
        case 1:
            *stop_bit = STOP1;
            break;
        case 2:
            *stop_bit = STOP2;
            break;
        default:
            *stop_bit = STOP1;
            break;
    }
}

void localSetParity(int *parity, char *input)
{
    switch (input[0]) {
        case 'N':
            *parity = NOPAR;
            break;
        case 'O':
            *parity = ODDPAR;
            break;
        case 'E':
            *parity = EVNPAR;
            break;
        case 'M':
            *parity = STKPAR;
            break;
        case 'S':
            *parity = ZROPAR;
            break;
        default:
            *parity = NOPAR;
            break;
    }
}

static int getSpeedFlag(int speed)
{
   switch ( speed ) {
      case S300:
         return B300;
      case S600:
         return B600;
      case S1200:
         return B1200;
      case S2400:
         return B2400;
      case S4800:
         return B4800;
      case S9600:
         return B9600;
      case S19200:
         return B19200;
      case S28800:
         return B19200;
      case S38400:
         return B38400 ;
#ifndef SunOS         
      case S57600:
         return B57600;
      case S115200:
         return B115200;
#endif
      default:
         return B9600;
   }
}/* getSpeedFlag */

int localFlushInternalRS(CppTestStreamParameters *par)
{
    if(tcflush(handle_port, TCIFLUSH) < 0) {
        snprintf(localGetErrorText(), LEN_ERROR_TEXT, "flushRS(%d): %s\n", __LINE__, strerror(errno));
        close(handle_port);
        return RS_ERROR;
    } 
    if(tcflush(handle_port, TCOFLUSH) < 0) {
        snprintf(localGetErrorText(), LEN_ERROR_TEXT, "flushRS(%d): %s\n", __LINE__, strerror(errno));
        close(handle_port);
        return RS_ERROR;
    }
    return RS_OK;
}


int localRsInitInternalSerial(CppTestStreamParameters *par)
{
    struct termios dev_info;
    int result = 0;

    if(handle_port != -1) {
        return RS_OK;
    }

    handle_port = open(par->serial_device, O_RDWR|O_SYNC|O_NDELAY);
    if(handle_port < 0) {
        snprintf(localGetErrorText(), LEN_ERROR_TEXT, "rsInitSerial(%d): %s\n", __LINE__, strerror(errno));
        return RS_ERROR;
    }

    if(tcgetattr(handle_port, &dev_info) < 0) {
        snprintf(localGetErrorText(), LEN_ERROR_TEXT, "rsInitSerial(%d): %s\n", __LINE__, strerror(errno));
        close(handle_port);
        return RS_ERROR;
    }

/* Clear */
    dev_info.c_lflag = 0 ;
    dev_info.c_iflag &= (~IXON) & (~ICRNL) & (~IGNCR) & (~INLCR);
    dev_info.c_oflag = 0;
    dev_info.c_cflag &= ~(CS5|CS6|CS7|CS8) ;
    dev_info.c_cflag &= ~(PARENB|PARODD) ;
    dev_info.c_cflag &= ~CSTOPB;

/* Must set VMIN to 1 */
   dev_info.c_cc[VMIN] = 1;    

/* Speed */
    if(cfsetospeed(&dev_info, getSpeedFlag(par->baud_rate)) < 0) {
        snprintf(localGetErrorText(), LEN_ERROR_TEXT, "rsInitSerial(%d): %s\n", __LINE__, strerror(errno));
        close(handle_port);
        return RS_ERROR;
    }
    if(cfsetispeed(&dev_info, getSpeedFlag(par->baud_rate)) < 0) {
        snprintf(localGetErrorText(), LEN_ERROR_TEXT, "rsInitSerial(%d): %s\n", __LINE__, strerror(errno));
        close(handle_port);
        return RS_ERROR;
    }

/* byte size */    
    switch(par->byte_size) {
        case DATA5:
            dev_info.c_cflag |= CS5;
            break;
        case DATA6:
            dev_info.c_cflag |= CS6;
            break;
        case DATA7:
            dev_info.c_cflag |= CS7;
            break;
        default:
            dev_info.c_cflag |= CS8;
            break;
    }
    
/* Parity */
    if (par->parity == ODDPAR) {
        dev_info.c_cflag |= PARENB | PARODD;
    }
    if (par->parity == EVNPAR) {
        dev_info.c_cflag |= PARENB;
    }
    
/* Stop bits */
    if (par->stop_bit == STOP2) {
        dev_info.c_cflag |= CSTOPB; 
    }

/* Save */    
    if(tcsetattr(handle_port, TCSANOW, &dev_info) < 0) {
        snprintf(localGetErrorText(), LEN_ERROR_TEXT, "rsInitSerial(%d): %s\n", __LINE__, strerror(errno));
        close(handle_port);
        return RS_ERROR;
    }

/* Set RTS-DTR */    
    result = TIOCM_RTS|TIOCM_DTR;
    if (ioctl(handle_port, TIOCMBIS, &result) < 0) {
        snprintf(localGetErrorText(), LEN_ERROR_TEXT, "rsInitSerial(%d): %s\n", __LINE__, strerror(errno));
        close(handle_port);
        return RS_ERROR;
    }

/* Flush*/

    result = localFlushInternalRS(par);
    if(result != RS_OK) {
        return result;
    }

    return RS_OK;
} /* localRsInitInternalSerial() */


int localRsUninitInternalSerial(CppTestStreamParameters *par)
{
    /* close if necessary */
    if (handle_port >= 0) {
        /* End transmision */
        // Send EOT
        close(handle_port);
        handle_port = -1;
    }

    return (RS_OK);
} /* localRsUninitInternalSerial() */


int localRsSendInternalByte(CppTestStreamParameters *par, unsigned char byte, unsigned char *is_send)
{
    int result = write(handle_port, &byte, 1);
    *is_send = (unsigned char)result;
    result = comTXEmpty(par);
    return result;
} /* localRsSendInternalByte() */

int localRsSendInternalStr(CppTestStreamParameters *par, unsigned char *bytes, int *nBytes)
{
    int result = write(handle_port, bytes, *nBytes);
    *nBytes = result;
    result = comTXEmpty(par);
    return result;
} /* reSendInternalStr() */

int localRsRecvInternalByte(CppTestStreamParameters *par, unsigned char *pByte, unsigned char *is_recv)
{
    int result = 0;

    result = comRXNotEmpty(par);
    if(result < 0) {
        return result;
    }
    *pByte = 0;
    result = read(handle_port, pByte, 1);
    if(result < 0) {
        return RS_ERROR;
    }
    *is_recv = (unsigned char)result;
    return RS_OK;
} /* localRsRecvByte() */


static int comRXNotEmpty(CppTestStreamParameters *par)
{
    int n = 0;
    int interval = 50000;

    for(;;) {
#ifdef FIONREAD
        if(ioctl(handle_port, FIONREAD, &n) < 0) {
            return -1 ;
        }
#else  /* FIORDCHK (e.g. Solaris) */
        n = ioctl(handle_port, FIORDCHK, NULL);
#endif
        if(!n) {
            usleep(interval);
            par->timeout += interval/1000;
            if(par->timeout > par->max_timeout) {
                return RS_TIMEOUT;
            }
        }
        else {
            break;
        }
    }
    return n;
}

static int comTXEmpty(CppTestStreamParameters *par)
{
#ifndef CPPTEST_SOLARIS
    int n = 0;
    int interval = 50000;

    for(;;) {
        if(ioctl(handle_port , TIOCOUTQ , &n) < 0) {
            return RS_ERROR;
        }
        if(n) {
            usleep(interval);
            par->timeout += interval/1000;
            if(par->timeout > par->max_timeout) {
                return RS_TIMEOUT;
            }
            continue;
        }
        else {
            break;
        }
    }
#endif    
    return RS_OK;
}


#else /* !CPPTEST_USE_RS232_UNIX_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void  CppTestTransportRS232_UNIX_ExternalDeclaration(void);

#endif /* CPPTEST_USE_RS232_UNIX_COMMUNICATION */
