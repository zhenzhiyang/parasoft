/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_TEMPLATE_COMMUNICATION


/****************************************************************************
 *
 * TestLog and CoverageLog streams
 *
 ****************************************************************************/

    //


/****************************************************************************
 *
 * Configuration
 *
 ****************************************************************************/

    //


void cpptestSetFileStreamConfig(int streamId, const char* fileName, int append)
{
    //
}


/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

int cpptestInitializeStream(int streamId)
{
    //
}

void cpptestInitializeStreams(void)
{
    //
}

/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/

void cpptestFinalizeStream(int streamId)
{
    //
}

void cpptestFinalizeStreams(void)
{
    //
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/

int cpptestSendData(int streamId, const char* data, unsigned size)
{
    return 1;
}

/****************************************************************************
 *
 * Flushing data
 *
 ****************************************************************************/

int cpptestFlushData(int streamId)
{
    return 1;
}

#else /* !CPPTEST_USE_TEMPLATE_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void CppTestTransportTemplate_ExternalDeclaration(void);

#endif /* CPPTEST_USE_TEMPLATE_COMMUNICATION */
