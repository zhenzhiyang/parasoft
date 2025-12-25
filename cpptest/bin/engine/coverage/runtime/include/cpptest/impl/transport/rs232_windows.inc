
#include CPPTEST_stdio
#include CPPTEST_stdlib
#include CPPTEST_string
#include CPPTEST_math

#include <windows.h>

/****************************************************************************
 *
 * Stream data
 *
 ****************************************************************************/

/* to hold the original port timeout value */
static COMMTIMEOUTS _origTimeouts;

// Handle to port
static HANDLE _stream = INVALID_HANDLE_VALUE;

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

static int cpptestInitializeStream(void)
{
    /* serial port parameters */
    DCB portDCB;
    COMMTIMEOUTS timeouts;
    DWORD mask = 0;

    if (_stream != INVALID_HANDLE_VALUE) {
        return 0;
    }


    /* open the serial device */
    _stream = CreateFile(CPPTEST_RS232_DEVICE_NAME,
                         GENERIC_READ | GENERIC_WRITE,
                         0,               /* share mode - do not share */
                         0,               /* security attribute */
                         OPEN_EXISTING,   /* must use OPEN_EXISTING */
                         0,               /* port attributes */
                         0);              /* template file handle */
    if (_stream == INVALID_HANDLE_VALUE) {
        DWORD err = GetLastError();
        CPPTEST_ERROR_FMT(CPPTEST_FMT_1("Cannot open port, error number %d", err));
        return 0;
    }

    /* set up the connection parameters - first get the current settings... */
    memset(& portDCB, 0, sizeof(portDCB));
    portDCB.DCBlength = sizeof(portDCB);
    GetCommState(_stream, &portDCB);

    /* ... set the baud rate if properly specified... */
    portDCB.BaudRate = CPPTEST_RS232_BAUD_RATE;

    portDCB.fBinary = TRUE;                     /* must be in binary mode */
    portDCB.fParity = FALSE;                    /* parity checking */
    portDCB.fOutxCtsFlow = TRUE;                /* CTS output flow control */
    portDCB.fOutxDsrFlow = TRUE;                /* DSR output flow control */
    portDCB.fDtrControl = DTR_CONTROL_ENABLE;
    /* ... DTR flow control type... */
    portDCB.fDsrSensitivity = FALSE;            /* DSR sensitivity */
    portDCB.fTXContinueOnXoff = TRUE;           /* XOFF continues Tx */
    portDCB.fOutX = FALSE;                      /* no XON/XOFF out flow control */
    portDCB.fInX = FALSE;                       /* no XON/XOFF in flow control */
    portDCB.fErrorChar = FALSE;                 /* do not replace chars on error */
    portDCB.fNull = FALSE;                      /* do not strip null char */
    portDCB.fRtsControl = RTS_CONTROL_ENABLE;
    /* ... RTS flow control... */
    portDCB.fAbortOnError = FALSE;              /* no abort on read/write error */
    portDCB.ByteSize = CPPTEST_RS232_BYTE_SIZE; /* 8 bits per char */
    portDCB.Parity = CPPTEST_RS232_PARITY;      /* 0-4=no,odd,even,mark,space */
    portDCB.StopBits = CPPTEST_RS232_STOP_BIT;  /* 1 stop bit */

    if (FALSE == SetCommState(_stream, & portDCB)) {
        return 0;
    }

    if (FALSE == PurgeComm(_stream,
                           PURGE_TXABORT |
                           PURGE_RXABORT |
                           PURGE_TXCLEAR |
                           PURGE_RXCLEAR)) {
        return 0;
    }

    /* set timeout */
    timeouts.ReadIntervalTimeout = 2;
    timeouts.ReadTotalTimeoutMultiplier = 1;
    timeouts.ReadTotalTimeoutConstant = 1;
    timeouts.WriteTotalTimeoutMultiplier = 1;
    timeouts.WriteTotalTimeoutConstant = 1;
    GetCommTimeouts(_stream, &_origTimeouts);
    if (!SetCommTimeouts(_stream, &timeouts)) {
        return 0;
    }
    GetCommMask(_stream, &mask);
    SetCommMask(_stream, mask | EV_TXEMPTY) ;

    /* Start transmision */

    return 1;
}

/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/

static void cpptestFinalizeStream(void)
{
    /* close if necessary */
    if (_stream != INVALID_HANDLE_VALUE) {
        /* End transmision */
        /* reset old timeouts */
        SetCommTimeouts(_stream, &_origTimeouts);
        CloseHandle(_stream);
        _stream = INVALID_HANDLE_VALUE;
    }
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/

static int cpptestSendData(const char* data, unsigned size)
{
    DWORD n = 0;
    DWORD mask = 0;

    if (!WriteFile(_stream, data, size, &n, 0)) {
        return 0;
    }
    WaitCommEvent(_stream, &mask, NULL);

    return 1;
}

/****************************************************************************
 *
 * Flushing data
 *
 ****************************************************************************/

static int cpptestFlushData(void)
{
    if (!PurgeComm(_stream,
                   PURGE_TXABORT |
                   PURGE_RXABORT |
                   PURGE_TXCLEAR |
                   PURGE_RXCLEAR))
    {
        return 0;
    }
    return 1;
}
