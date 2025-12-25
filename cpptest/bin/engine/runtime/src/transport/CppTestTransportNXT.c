/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#ifdef CPPTEST_USE_NXT_COMMUNICATION

#include "cpptest_transport.h"

#include "ecrobot_interface.h"

#include CPPTEST_string


#define PACKET_SIZE (BT_BUF_SIZE - 1) /* substract a byte for stream ID */

/****************************************************************************
 *
 * Definition of CppTestStreamImpl
 *
 ****************************************************************************/

#define STREAM_DESCRIPTOR U8

struct CppTestStreamImpl
{
    STREAM_DESCRIPTOR id;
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

/**
 * Initializes NXT communication stream.
 *
 * @param stream initialized stream.
 * @param streamId id of stream
 * @return 1 if success, otherwise 0
 */
static int initializeNXTStream(CppTestStream* stream, int streamId)
{
    stream->id = streamId;
    
    return 1;
}

void cpptestInitializeStreams(void)
{
    if (cpptestIsTestLogEnabled()) {
        if (initializeNXTStream(&_testLogStream, 1)) {
            cpptestSetTestLogStream(&_testLogStream);
        }
    }
    if (cpptestIsCoverageLogEnabled()) {
        if (initializeNXTStream(&_coverageLogStream, 2)) {
            cpptestSetCoverageLogStream(&_coverageLogStream);
        }
    }
}

/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/


static void finalizeNXTStream(CppTestStream* stream)
{
    stream->id = 0;
}

void cpptestFinalizeStreams(void)
{
    if (cpptestIsTestLogEnabled() && _testLogStream.id) {
        finalizeNXTStream(&_testLogStream);
        cpptestSetTestLogStream(0);
    }
    if (cpptestIsCoverageLogEnabled() && _coverageLogStream.id) {
        finalizeNXTStream(&_coverageLogStream);
        cpptestSetCoverageLogStream(0);
    }
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/

static int sendPacket(U8 streamId, const char* data, unsigned size)
{
    U8 buf[BT_BUF_SIZE] = { streamId };
    
    cpptestMemCpy(buf + 1, data, size);
    ++size;

    return (ecrobot_send_bt_packet(buf, size) == size);
}

static void waitDevReady(void)
{
    while (bt_pending() & 2);
}

int cpptestSendByte(CppTestStream* stream, char data)
{
    return cpptestSendData(stream, &data, 1);
}

int cpptestSendData(CppTestStream* stream, const char* data, unsigned size)
{
    const unsigned fullPacketsNo = size / PACKET_SIZE;
    const unsigned restPacketLen = size % PACKET_SIZE;
    
    unsigned i;
    unsigned status;

    for (i = 0; i < fullPacketsNo; ++i)
    {
        waitDevReady();
        
        if (!sendPacket(stream->id, data, PACKET_SIZE)) {
            return 0;
        }

        data += PACKET_SIZE;
    }
    
    waitDevReady();
    
    status = sendPacket(stream->id, data, restPacketLen);
    
    return status;
}

int cpptestFlushData(CppTestStream* stream)
{
    return 1;
}

#else /* !CPPTEST_USE_NXT_COMMUNICATION */

/* External declaration to avoid compilation warnings */

void  CppTestTransportNXT_ExternalDeclaration(void);

#endif /* CPPTEST_USE_NXT_COMMUNICATION */
