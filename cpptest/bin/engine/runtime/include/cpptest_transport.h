/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Transport_h__
#define __CppTest_Transport_h__

#include "cpptest_portinfo.h"

typedef struct CppTestStreamImpl CppTestStream;

/*****************************************************************************
 *
 * Implementation dependent routines.
 *
 *****************************************************************************/

/**
 * Initializes testlog and coveragelog streams.
 * IMPLEMENTATION DEPENDENT.
 */
CPPTEST_RUNTIME_API void CDECL_CALL cpptestInitializeStreams(void);

/**
 * Finalizes testlog and coveragelog streams.
 * IMPLEMENTATION DEPENDENT.
 */
CPPTEST_RUNTIME_API void CDECL_CALL cpptestFinalizeStreams(void);

/**
 * Start RS232 transmission. Must be public for some devices
 * IMPLEMENTATION DEPENDENT.
 */
CPPTEST_RUNTIME_API int CDECL_CALL cpptestStartTransmission(void);

/**
 * End RS232 transmission. Must be public for some devices
 * IMPLEMENTATION DEPENDENT.
 */
CPPTEST_RUNTIME_API int CDECL_CALL cpptestEndTransmission(void);

/**
 * Sends one byte of data.
 * IMPLEMENTATION DEPENDENT.
 *
 * @param stream stream-descriptor of stream to send to
 * @param data byte to send
 * @return 1 - success, 0 - failure
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestSendByte(CppTestStream* stream, char data);

/**
 * Sends given pack of data.
 * IMPLEMENTATION DEPENDENT.
 *
 * @param stream stream-descriptor of stream to send to
 * @param data data to send
 * @param size size of data package
 * @return 1 - success, 0 - failure
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestSendData(CppTestStream* stream,
                               const char* data, unsigned size);


/**
 * Flush sended data.
 * IMPLEMENTATION DEPENDENT.
 *
 * @param stream stream-descriptor of stream to send to
 * @return 1 - success, 0 - failure
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestFlushData(CppTestStream* stream);

/*****************************************************************************
 *
 *  Routines related to the transport layer.
 *
 *****************************************************************************/

/**
 * Returns output stream for test log. Initialize streams if they are not yet
 * initialized.
 */
CPPTEST_RUNTIME_API
CppTestStream* CDECL_CALL cpptestGetTestLogStream(void);

/**
 * Set output stream for test log. 
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestSetTestLogStream(CppTestStream* stream);


/**
 * Returns output stream for coverage log. Initialize streams if they are not 
 * yet initialized.
 */
CPPTEST_RUNTIME_API
CppTestStream* CDECL_CALL cpptestGetCoverageLogStream(void);

/** 
 * Set output stream for coverage log. 
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestSetCoverageLogStream(CppTestStream* stream);


/**
 * Returns true if the test log is enabled. Initialize streams if they are not
 * yet initialized.
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestIsTestLogEnabled(void);


/**
 * Returns true if the coverage log is enabled. Initialize streams if they are
 * not yet initialized.
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestIsCoverageLogEnabled(void);

#endif
