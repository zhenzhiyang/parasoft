/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_common.h"
#include "cpptest_runtime_u.h"

#include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */

#if CPPTEST_HAS_GETENV
#  include CPPTEST_stdlib
#endif

static CppTestTree _properties = 0;
static CppTest_Property* _globalProperties = 0;
static char* _cpptestRuntimeEnvProperties = 0;

static void readPropertiesFromEnvironment(void)
{
#if CPPTEST_HAS_GETENV
    const char* propertiesEnvVariable = 
                    cpptestGetPropertyEx("properties.env_variable", 
                                         "CPPTEST_RUNTIME_PROPERTIES");
    const char* propertiesEnv = getenv(propertiesEnvVariable);

    if (propertiesEnv && *propertiesEnv) {
        _cpptestRuntimeEnvProperties = cpptestStrDup(propertiesEnv);
        cpptestParseAndAddProperties(_cpptestRuntimeEnvProperties);
    }

    /* For compatibility: */
    {
        const char* covLogFile = getenv("CPPTEST_COVERAGE_LOG_FILE");
        if (covLogFile && *covLogFile) {
            cpptestAddProperty("covlog.file", cpptestStrDup(covLogFile));
            cpptestAddProperty("covlog.enabled", "true");
            cpptestAddProperty("covlog.append", "true");
        }
    }
#endif  /* CPPTEST_HAS_GETENV */
}

static char *parsePropertyValue(char *iterator, const char **value)
{
    int quoted = 0;
    char stopChar = '\0';

    if (*iterator == '"') {
        ++iterator;
        quoted = 1;
        stopChar = '"';
    } else {
        quoted = 0;
        stopChar = ';';
    }
    *value = iterator;
    while (*iterator && *iterator != stopChar) {
        if (quoted) {
            if ((*iterator == '\\') && *(iterator + 1) == '"' && *(iterator + 2) != ';') {
                ++iterator;
            }
        }
        ++iterator;
    }
    if (quoted && *iterator == '"') {
        *iterator = 0;
        ++iterator;
    }
    if (*iterator && *iterator != ';') {
        *value = 0;
        /* ;name="value"value2; */
        CPPTEST_FATAL("Invalid property.");
    }
    if (*iterator == ';') {
        *iterator = 0;
        ++iterator;
    }
    return iterator;
}
void localInitializeProperties(CppTest_Property* properties)
{
    cpptestTreeInit(&_properties);
    _globalProperties = properties;

    readPropertiesFromEnvironment();
}

void localFinalizeProperties(void)
{
    cpptestTreeClear(&_properties);
    if (_cpptestRuntimeEnvProperties) {
        localInternalFree(_cpptestRuntimeEnvProperties);
    }
    _globalProperties = 0;
}

void CDECL_CALL cpptestAddProperty(const char* name, const char* value)
{
    cpptestTreeAdd(&_properties, name, (void*)value); 
}

void CDECL_CALL cpptestParseAndAddProperties(char* properties)
{
    char* iterator = properties;

    while (*iterator) {
        const char* name = 0;
        const char* value = 0;
        /* Skip white space and empty properties */
        while (*iterator && ((*iterator == ' ') || (*iterator == ';'))) {
            ++iterator;
        }
        /* Read property name */
        name = iterator;
        while (*iterator && (*iterator != '=') && (*iterator != ';')) {
            ++iterator;
        }
        /* Skip '=' char */
        if (*iterator != '=' || (*name == '=')) {
            /* ";name;" or ";=value;" */
            CPPTEST_FATAL("Invalid property.");
            name = 0;
        } else {
            *iterator = 0;
            ++iterator;
        }
        /* Read property value */
        if (name) {
            iterator = parsePropertyValue(iterator, &value);
        }

        if (name && value) {
            cpptestAddProperty(name, value);
        } else {
            /* Skip invalid property */
            while (*iterator && *iterator != ';') {
                ++iterator;
            }
        }
    }
}

int CDECL_CALL cpptestHasProperty(const char* name)
{
    return cpptestGetProperty(name) != 0;
}

const char* CDECL_CALL cpptestGetProperty(const char* name)
{
    return cpptestGetPropertyEx(name, 0);
}

const char* CDECL_CALL cpptestGetPropertyEx(const char* name, const char* defaultValue)
{
    void* result = 0;

    cpptestTreeFind(&_properties, name, &result);
    
    if (!result && _globalProperties) {
        CppTest_Property* propIt = _globalProperties;
        while (propIt->name && cpptestStrCmp(propIt->name, name) != 0) {
            ++propIt;
        }
        if (propIt->name) {
            result = (void*)propIt->value;
        }
    }

    if (result) {
        return (const char*)result;
    } else {
        return defaultValue;
    }
}

CPPTEST_INTEGER CDECL_CALL cpptestGetIntProperty(const char* name)
{
    return cpptestGetIntPropertyEx(name, 0);
}

CPPTEST_INTEGER CDECL_CALL cpptestGetIntPropertyEx(const char* name, CPPTEST_INTEGER defaultValue)
{
    CPPTEST_INTEGER result = 0;
    const char* value = 0;

    value = cpptestGetProperty(name);
    if (value && *value) {
        cpptestStrToInteger(value, &result);
    }
    if (value) {
        return result;
    } else {
        return defaultValue;
    }
}

CPPTEST_UINTEGER CDECL_CALL cpptestGetUIntProperty(const char* name)
{
    return cpptestGetUIntPropertyEx(name, 0U);
}

CPPTEST_UINTEGER CDECL_CALL cpptestGetUIntPropertyEx(const char* name, CPPTEST_UINTEGER defaultValue)
{
    CPPTEST_UINTEGER result = 0U;
    const char* value = 0;

    value = cpptestGetProperty(name);

    if (value && *value) {
        cpptestStrToUInteger(value, &result);
    }
    if (value) {
        return result;
    } else {
        return defaultValue;
    }
}

int CDECL_CALL cpptestGetBoolProperty(const char* name)
{
    return cpptestGetBoolPropertyEx(name, 0);
}

int CDECL_CALL cpptestGetBoolPropertyEx(const char* name, int defaultValue)
{
    int result = 0;
    const char* value = 0;

    value = cpptestGetProperty(name);

    if (value && *value) {
        cpptestStrToBool(value, &result);
    }
    if (value) {
        return result;
    } else {
        return defaultValue;
    }
}
