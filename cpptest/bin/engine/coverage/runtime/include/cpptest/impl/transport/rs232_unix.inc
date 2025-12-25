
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

/****************************************************************************
 *
 * Stream data
 *
 ****************************************************************************/

/* Handle to port */
static int _stream = -1;

/****************************************************************************
 *
 * Flushing data
 *
 ****************************************************************************/

static int cpptestFlushData(void)
{
    if(tcflush(_stream, TCIFLUSH) < 0) {
        CPPTEST_ERROR_FMT(CPPTEST_FMT_1("%s\n", strerror(errno)));
        close(_stream);
        return 0;
    }
    if(tcflush(_stream, TCOFLUSH) < 0) {
        CPPTEST_ERROR_FMT(CPPTEST_FMT_1("%s\n", strerror(errno)));
        close(_stream);
        return 0;
    }
    return 1;
}

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

static int cpptestInitializeStream(void)
{
    struct termios dev_info;
    int result = 0;

    if(_stream != -1) {
        return 1;
    }

    _stream = open(CPPTEST_RS232_DEVICE_NAME, O_RDWR|O_SYNC|O_NDELAY);
    if(_stream < 0) {
        CPPTEST_ERROR_FMT(CPPTEST_FMT_1("%s\n", strerror(errno)));
        return 0;
    }

    if(tcgetattr(_stream, &dev_info) < 0) {
        CPPTEST_ERROR_FMT(CPPTEST_FMT_1("%s\n", strerror(errno)));
        close(_stream);
        return 0;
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
    if(cfsetospeed(&dev_info, CPPTEST_RS232_BAUD_RATE) < 0) {
        CPPTEST_ERROR_FMT(CPPTEST_FMT_1("%s\n", strerror(errno)));
        close(_stream);
        return 0;
    }
    if(cfsetispeed(&dev_info, CPPTEST_RS232_BAUD_RATE) < 0) {
        CPPTEST_ERROR_FMT(CPPTEST_FMT_1("%s\n", strerror(errno)));
        close(_stream);
        return 0;
    }

/* byte size */    
    switch(CPPTEST_RS232_BYTE_SIZE) {
        case 5:
            dev_info.c_cflag |= CS5;
            break;
        case 6:
            dev_info.c_cflag |= CS6;
            break;
        case 7:
            dev_info.c_cflag |= CS7;
            break;
        default:
            dev_info.c_cflag |= CS8;
            break;
    }
    
/* Parity */
    if ((CPPTEST_RS232_PARITY) == PARODD) {
        dev_info.c_cflag |= PARENB | PARODD;
    
    } else if ((CPPTEST_RS232_PARITY) == PARENB) {
        dev_info.c_cflag |= PARENB;
    }
    
/* Stop bits */
    if (CPPTEST_RS232_STOP_BIT == 2) {
        dev_info.c_cflag |= CSTOPB;
    }

/* Save */    
    if(tcsetattr(_stream, TCSANOW, &dev_info) < 0) {
        CPPTEST_ERROR_FMT(CPPTEST_FMT_1("%s\n", strerror(errno)));
        close(_stream);
        return 0;
    }

/* Set RTS-DTR */    
    result = TIOCM_RTS|TIOCM_DTR;
    if (ioctl(_stream, TIOCMBIS, &result) < 0) {
        CPPTEST_ERROR_FMT(CPPTEST_FMT_1("%s\n", strerror(errno)));
        close(_stream);
        return 0;
    }

/* Flush*/
    return cpptestFlushData();
}

/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/

static void cpptestFinalizeStream(void)
{
    /* close if necessary */
    if (_stream >= 0) {
        /* End transmision */
        // Send EOT
        close(_stream);
        _stream = -1;
    }
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/

static int waitForSendingData(void)
{
#if !defined(CPPTEST_SOLARIS)
    int n = 0;
    long timeout = CPPTEST_RS232_TIMEOUT;

    for (;;) {
        if (ioctl(_stream , TIOCOUTQ , &n) < 0) {
            return 0;
        }
        if (n) {
            if (_stream != 0 && timeout < 0) {
                CPPTEST_ERROR("Timeout exceded...");
                return 0;
            }
            usleep(50 * 1000);
            timeout -= 50;
        } else {
            break;
        }
    }
#endif    
    return 1;
}

static int cpptestSendData(const char* data, unsigned size)
{
    if (write(_stream, data, size) != size) {
        return 0;
    }
    return waitForSendingData();
}
