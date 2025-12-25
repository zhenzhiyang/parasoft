/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */
#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_transport.h"

#include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */ 

static int _testLogEnabled = 0;

static int _coverageLogEnabled = 0;

static CppTestStream* _testLogStreamPtr = 0;

static CppTestStream* _coverageLogStreamPtr = 0;

void localInitializeCommunication(void)
{
    if (localCommunicationInitialized) {
        return;
    }
    localCommunicationInitialized = 1;

    _testLogEnabled = cpptestGetBoolPropertyEx("testlog.enabled", CPPTEST_TEST_LOG_ENABLED);
    _coverageLogEnabled = cpptestGetBoolPropertyEx("covlog.enabled", CPPTEST_COVERAGE_LOG_ENABLED);
 
    cpptestInitializeStreams();

    if (_testLogEnabled) {
        cpptestCommunicationBegin();
    }
    if (_coverageLogEnabled) {
        localSendCoverageLogHeader();
    }
}

void localFinalizeCommunication(void)
{
    if (localCommunicationInitialized) {
        if (_testLogEnabled) {
            cpptestCommunicationEnd();
        }
        cpptestFinalizeStreams();
        localCommunicationInitialized = 0;
    }
}

int CDECL_CALL cpptestIsTestLogEnabled(void)
{
    return _testLogEnabled;
}

CppTestStream* CDECL_CALL cpptestGetTestLogStream(void)
{
    return _testLogStreamPtr;
}

void CDECL_CALL cpptestSetTestLogStream(CppTestStream* stream)
{
    if (cpptestIsTestLogEnabled()) {
        _testLogStreamPtr = stream;
    }
}

int CDECL_CALL cpptestIsCoverageLogEnabled(void)
{
    return _coverageLogEnabled;
}

CppTestStream* CDECL_CALL cpptestGetCoverageLogStream(void)
{
    return _coverageLogStreamPtr;
}

void CDECL_CALL cpptestSetCoverageLogStream(CppTestStream* stream)
{
    if (cpptestIsCoverageLogEnabled()) {
        _coverageLogStreamPtr = stream;
    }
}
