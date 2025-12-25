/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_HEW_SIMIO_COMMUNICATION

#  include "cpptest_transport.h"

#  include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */ 

#  include <stdio.h>


#  if CPPTEST_FILE_IO_NOT_THREAD_SAFE
#    define CPPTEST_LOCK_DECLARE_FIELD_FILE(a) CPPTEST_LOCK_DECLARE_FIELD(a)
#    define CPPTEST_LOCK_INIT_FILE(a) CPPTEST_LOCK_INIT(a)
#    define CPPTEST_LOCK_DESTROY_FILE(a) CPPTEST_LOCK_DESTROY(a)
#    define CPPTEST_LOCK_FILE(a) CPPTEST_LOCK(a)
#    define CPPTEST_UNLOCK_FILE(a) CPPTEST_UNLOCK(a)
#  else
#    define CPPTEST_LOCK_DECLARE_FIELD_FILE(a)
#    define CPPTEST_LOCK_INIT_FILE(a)
#    define CPPTEST_LOCK_DESTROY_FILE(a)
#    define CPPTEST_LOCK_FILE(a)
#    define CPPTEST_UNLOCK_FILE(a)
#  endif


/*Number of I/O Stream*/
#define IOSTREAM 20

/* Only H8 includes no_float.h. */
#if   defined( __2000N__ ) || defined( __2600N__ ) || defined( __300HN__ ) || \
      defined( __2000A__ ) || defined( __2600A__ ) || defined( __300HA__ ) || \
      defined( __300__ ) || defined( __300L__ )
#include <no_float.h>
#endif

/* file number */
#define STDIN  0                    /* standard I/O(input) */
#define STDOUT 1                    /* standard I/O(output) */
#define STDERR 2                    /* standard error */

#define FLMIN  0                    /* The minimum file number */

/* File flag	*/
#define O_RDONLY  0x0001     /* Open file for reading. */
#define O_WRONLY  0x0002     /* Open file for writing. */
#define O_RDWR    0x0004     /* Open file for reading and writing. */
#define O_CREAT   0x0008     /* It is new creation when a file does not exist. */
#define O_TRUNC   0x0010     /* It is to 0 about file size, when a file exists. */
#define O_APPEND  0x0020     /* The position in the file which write is set up.	*/
#define	O_TEXT    0x4000     /* LF in memory becomes CR-LF in a file. */
#define	O_BINARY  0x8000     /* Input and output is not translated. */
#define	O_RAW     O_BINARY 


/* Character code */
#define CR 0x0d
#define LF 0x0a

/* Internal I/O functions */
static int CPPTEST_close(int);
static int CPPTEST_write(int, char *, int);
static int CPPTEST_open(char *, int); 
static void CPPTEST_INIT_IOLIB(void);
static void CPPTEST_CLOSEALL(void);

const int cpptest_nfiles = IOSTREAM;        /* The number of I/O files is specified. */
struct _iobuf cpptest_iob[IOSTREAM];

/****************************************************************************
 *
 * Definition of CppTestStreamImpl
 *
 ****************************************************************************/

struct CppTestStreamImpl
{
    int fileNo;
    /* Lock to synchronize file access access */
    CPPTEST_LOCK_DECLARE_FIELD_FILE(fileLock)
};

/****************************************************************************
 *
 * TestLog and CoverageLog streams
 *
 ****************************************************************************/

static CppTestStream _testLogStream;
static CppTestStream _coverageLogStream;

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

static int initializeFileStream(
                    CppTestStream* stream, const char* fileName, int append)
{
    if (fileName == 0) {
    	return 0;
    }
    stream->fileNo = CPPTEST_open((char *)fileName, O_WRONLY | O_CREAT | O_TRUNC | O_BINARY);

    if (stream->fileNo == -1) {
        return 0;
    }
    CPPTEST_LOCK_INIT_FILE(stream->fileLock)
    return 1;
}

void cpptestInitializeStreams(void)
{
    CPPTEST_INIT_IOLIB();

    if (cpptestIsTestLogEnabled()) {
        const char* fileName = cpptestGetPropertyEx("testlog.file", CPPTEST_TEST_LOG_FILE);
        int append = cpptestGetBoolPropertyEx("testlog.append", CPPTEST_TEST_LOG_APPEND);
        if (initializeFileStream(&_testLogStream, fileName, append)) {
            cpptestSetTestLogStream(&_testLogStream);
        }
    }
    if (cpptestIsCoverageLogEnabled()) {
        const char* fileName = cpptestGetPropertyEx("covlog.file", CPPTEST_COVERAGE_LOG_FILE);
        int append = cpptestGetBoolPropertyEx("covlog.append", CPPTEST_COVERAGE_LOG_APPEND);
        if (initializeFileStream(&_coverageLogStream, fileName, append)) {
            cpptestSetCoverageLogStream(&_coverageLogStream);
        }
    }
}

/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/

static void finalizeFileStream(CppTestStream* stream)
{
    CPPTEST_LOCK_FILE(stream->fileLock)

    CPPTEST_close(stream->fileNo);
    stream->fileNo = 0;

    CPPTEST_UNLOCK_FILE(stream->fileLock)
    CPPTEST_LOCK_DESTROY_FILE(stream->fileLock)
}

void cpptestFinalizeStreams(void)
{
    if (cpptestIsTestLogEnabled() && _testLogStream.fileNo) {
        finalizeFileStream(&_testLogStream);
        cpptestSetTestLogStream(0);
    }
    if (cpptestIsCoverageLogEnabled() && _coverageLogStream.fileNo) {
        finalizeFileStream(&_coverageLogStream);
        cpptestSetCoverageLogStream(0);
    }
    CPPTEST_CLOSEALL();
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/

int cpptestSendByte(CppTestStream* stream, char data)
{
    int ret = 0;
    if (stream) {
        CPPTEST_LOCK_FILE(stream->fileLock)
        ret = (CPPTEST_write(stream->fileNo, &data, 1) == 1);
        CPPTEST_UNLOCK_FILE(stream->fileLock)
    }
    return ret;
}

int cpptestSendData(CppTestStream* stream, const char* data, unsigned size)
{
    int ret = 0;
    if (stream) {
        CPPTEST_LOCK_FILE(stream->fileLock)
        ret = (CPPTEST_write(stream->fileNo, (char *)data, size) == size);
        CPPTEST_UNLOCK_FILE(stream->fileLock)
    }
    return ret;
}

int cpptestFlushData(CppTestStream* stream)
{
    return 1;
}

/* SH */
#if   defined( _SH )
#define FCODE_SET(code) (0x01000000 | (code << 16))
#else /* H8 */
#define FCODE_SET(code) (0x0100 | code)
#endif

/* SH */
#if defined( _SH )
#define FCODE_GETC   0x21 /* Inputs byte from standard input.           */
#define FCODE_PUTC   0x22 /* Outputs byte to standard output.           */
#define FCODE_GETS   0x23 /* Inputs a string from the standard input.   */
#define FCODE_PUTS   0x24 /* Outputs a string to the standard output.   */
#define FCODE_FOPEN  0x25 /* File open.                                 */
#define FCODE_FCLOSE 0x06 /* File close.                                */
#define FCODE_FGETC  0x27 /* Inputs byte from a file.                   */
#define FCODE_FPUTC  0x28 /* Outputs byte to a file.                    */
#define FCODE_FGETS  0x29 /* Inputs a string from a file.               */
#define FCODE_FPUTS  0x2A /* Outputs a string to a file.                */
#define FCODE_FEOF   0x0B /* Tests for the end of a file.               */
#define FCODE_FSEEK  0x0C /* Shifts the file pointer.                   */
#define FCODE_FTELL  0x0D /* Obtains the current file pointer position. */

/* H8 advanced mode */
#elif defined( __2000A__ ) || defined( __2600A__ ) || defined( __300HA__ )
#define FCODE_GETC   0x11 /* Inputs byte from standard input.           */
#define FCODE_PUTC   0x12 /* Outputs byte to standard output.           */
#define FCODE_GETS   0x13 /* Inputs a string from the standard input.   */
#define FCODE_PUTS   0x14 /* Outputs a string to the standard output.   */
#define FCODE_FOPEN  0x15 /* File open.                                 */
#define FCODE_FCLOSE 0x06 /* File close.                                */
#define FCODE_FGETC  0x17 /* Inputs byte from a file.                   */
#define FCODE_FPUTC  0x18 /* Outputs byte to a file.                    */
#define FCODE_FGETS  0x19 /* Inputs a string from a file.               */
#define FCODE_FPUTS  0x1A /* Outputs a string to a file.                */
#define FCODE_FEOF   0x0B /* Tests for the end of a file.               */
#define FCODE_FSEEK  0x0C /* Shifts the file pointer.                   */
#define FCODE_FTELL  0x0D /* Obtains the current file pointer position. */

/* H8 nomal mode,H8300,H8300L */
#elif defined( __2000N__ ) || defined( __2600N__ ) || \
      defined( __300HN__ ) || defined( __300__ ) || defined( __300L__ )
#define FCODE_GETC   0x01 /* Inputs byte from standard input.           */
#define FCODE_PUTC   0x02 /* Outputs byte to standard output.           */
#define FCODE_GETS   0x03 /* Inputs a string from the standard input.   */
#define FCODE_PUTS   0x04 /* Outputs a string to the standard output.   */
#define FCODE_FOPEN  0x05 /* File open.                                 */
#define FCODE_FCLOSE 0x06 /* File close.                                */
#define FCODE_FGETC  0x07 /* Inputs byte from a file.                   */
#define FCODE_FPUTC  0x08 /* Outputs byte to a file.                    */
#define FCODE_FGETS  0x09 /* Inputs a string from a file.               */
#define FCODE_FPUTS  0x0A /* Outputs a string to a file.                */
#define FCODE_FEOF   0x0B /* Tests for the end of a file.               */
#define FCODE_FSEEK  0x0C /* Shifts the file pointer.                   */
#define FCODE_FTELL  0x0D /* Obtains the current file pointer position. */

#endif

/* Parameter block to R1 before I/O simulation system call. */
typedef union _Parameter_Block_ {
    struct {
        char          *buffer;   /* Buffer start address */
    } getc;

    struct {
        char          *buffer;   /* Buffer start address */
    } putc;

    struct {
        char          result;    /* Result                       */
        unsigned char f_no;      /* File number                  */
        unsigned char mode;      /* Open mode                    */
        unsigned char dummy;     /* Not use                      */
        char          *filename; /* Start address of a file name */
    } fopen;

    struct {
        char          result;    /* Result                       */
        unsigned char f_no;      /* File number                  */
    } fclose;

    struct {
        char          result;    /* Result                       */
        unsigned char f_no;      /* File number                  */
#ifdef _SH
        unsigned char dummy;     /* Not use                      */
#endif /* _SH */
        char          *buffer;   /* Buffer start address         */
    } fgetc;

    struct {
        char          result;    /* Result                       */
        unsigned char f_no;      /* File number                  */
#ifdef _SH
        unsigned char dummy;     /* Not use                      */
#endif /* _SH */
        char          *buffer;   /* Buffer start address         */
    } fputc;

    struct {
        char          result;    /* Result                       */
        unsigned char f_no;      /* File number                  */
        unsigned char direction; /* Direction                    */
        unsigned char dummy;     /* Not use                      */
        long          offset;    /* Offset                       */
    } fseek;

    struct {
        char          result;    /* Result                       */
        unsigned char f_no;      /* File number                  */
#ifdef _SH
        short         dummy;     /* Not use                      */
#endif /* _SH */
        long          offset;    /* Offset                       */
    } ftell;
} Parameter_Block;

EXTERN_C_LINKAGE void cpptest_i_o_simulation(unsigned int func_code, Parameter_Block *param_block); 

char cpptest_flmod[IOSTREAM];

static int CPPTEST_open(char *name, int  mode) {
    Parameter_Block  param;
    unsigned char    fileno;
    param.fopen.result = 0;
    param.fopen.f_no   = 0;
    param.fopen.mode   = 0;

    /*  The open mode given by the parameter is changed for simulators. */
    if (mode == O_RDONLY) {                                          /*  "r"   */
        param.fopen.mode = 0x00;
    } else if (mode == (O_WRONLY | O_CREAT | O_TRUNC)) {             /*  "w"   */
        param.fopen.mode = 0x01;
    } else if (mode == (O_WRONLY | O_CREAT | O_APPEND)) {            /*  "a"   */
        param.fopen.mode = 0x02;
    } else if (mode == O_RDWR) {                                     /*  "r+"  */
        param.fopen.mode = 0x03;
    } else if (mode == (O_RDWR | O_CREAT | O_TRUNC)) {               /*  "w+"  */
        param.fopen.mode = 0x04;
    } else if (mode == (O_RDWR | O_CREAT | O_APPEND)) {              /*  "a+"  */
        param.fopen.mode = 0x05;
    } else if (mode == (O_RDONLY | O_BINARY)) {                      /*  "rb"   */
        param.fopen.mode = 0x10;
    } else if (mode == (O_WRONLY | O_CREAT | O_TRUNC | O_BINARY)) {  /*  "wb"   */
        param.fopen.mode = 0x11; 
    } else if ( mode == (O_WRONLY | O_CREAT | O_APPEND | O_BINARY)) {/*  "ab"   */
        param.fopen.mode = 0x12;
    } else if (mode == (O_RDWR  | O_BINARY)) {                       /*  "r+b"  */
        param.fopen.mode = 0x13;
    } else if (mode == (O_RDWR | O_CREAT | O_TRUNC | O_BINARY)) {    /*  "w+b"  */
        param.fopen.mode = 0x14; 
    } else if (mode == (O_RDWR | O_CREAT | O_APPEND | O_BINARY)) {   /*  "a+b"  */
        param.fopen.mode = 0x15;
    } else {
        return -1;
    }

    param.fopen.filename = name;
    cpptest_i_o_simulation( FCODE_SET(FCODE_FOPEN), &param );
    if(param.fopen.result == 0) {
        fileno = param.fopen.f_no; 
        if (IOSTREAM <= fileno) {
            param.fclose.f_no = fileno;
            cpptest_i_o_simulation( FCODE_SET(FCODE_FCLOSE), &param);
            return -1;
        } else {
            cpptest_flmod[fileno] = mode; 
            if( fileno == 0 ) {
                cpptest_flmod[fileno] = O_RDONLY;
            }
            return fileno;
        }
    } else {
        return -1;
    }
}

static int CPPTEST_close(int fileno) 
{
    Parameter_Block  param; 
    if((fileno < FLMIN) || (IOSTREAM <= fileno)) {
        return -1;
    } else {
        if(cpptest_flmod[fileno] != 0) {
            param.fclose.f_no = fileno;
            cpptest_i_o_simulation( FCODE_SET(FCODE_FCLOSE), &param );
            if( param.fclose.result == 0 ) {
                cpptest_flmod[fileno] = 0; 
                return 0;
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    }
}

static int CPPTEST_write(int  fileno, char *buf, int  count)                   
{
    Parameter_Block  param;           
    unsigned int i;
    int datanum = 0;
    if(cpptest_flmod[fileno]&O_WRONLY || cpptest_flmod[fileno]&O_RDWR) {
        for( i = count; i > 0; --i ) {
            param.fputc.buffer = buf++;
            param.fputc.f_no = fileno;
            cpptest_i_o_simulation( FCODE_SET(FCODE_FPUTC), &param );
            if( param.fputc.result != 0 ) {
                return -1;
            }
            datanum++;
        }
        return datanum;
    } else {
        return -1;
    }
}


static void CPPTEST_INIT_IOLIB(void)
{
    FILE *fp;
    int fileNo = 0;
    char fileName[10];
    
    for(fp = cpptest_iob; fp < cpptest_iob + cpptest_nfiles; fp++) {
        fp->_bufptr = NULL;       
        fp->_bufcnt = 0; 
        fp->_buflen = 0;
        fp->_bufbase = NULL;
        fp->_ioflag1 = 0;
        fp->_ioflag2 = 0;
        fp->_iofd = 0;  
    }
   
    do {
        sprintf(fileName, "cpptest%d", fileNo);
        fileNo = CPPTEST_open(fileName, O_WRONLY | O_CREAT | O_APPEND);
        if (fileNo > 2) {
            CPPTEST_close(fileNo);
        }
    } while (fileNo < 2); /* 0-2 reserved for stdin, stdout and stderr */
}

static void CPPTEST_CLOSEALL(void)
{
    int i;
    for(i = 0; i < cpptest_nfiles; ++i) {
        if(cpptest_iob[i]._ioflag1 & (_IOREAD | _IOWRITE | _IORW)) {
            CPPTEST_close(i);
        }
    }
}

#else /* !CPPTEST_USE_HEW_SIMIO_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void CppTestTransportFileBuffered_ExternalDeclaration(void);

#endif /* CPPTEST_USE_HEW_SIMIO_COMMUNICATION */
