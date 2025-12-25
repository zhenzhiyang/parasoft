/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __Parasoft_CppTest_Data_Source_h__
#define __Parasoft_CppTest_Data_Source_h__

#include "cpptest_runtime_u.h"

#if CPPTEST_DATA_SOURCES_ENABLED

EXTERN_C_LINKAGE_START

typedef struct CppTest_DataSource
{
    const char* (CDECL_CALL *getMemBuffer)(struct CppTest_DataSource*, const char* name, unsigned int* size);
    const char* (CDECL_CALL *getCStr)(struct CppTest_DataSource*, const char* name);
#if CPPTEST_WCHAR_ENABLED
    const CppTest_wchar_t* (CDECL_CALL *getWCStr)(struct CppTest_DataSource*, const char* name);
#endif
    CPPTEST_INTEGER (CDECL_CALL *getInteger)(struct CppTest_DataSource*, const char* name);
    CPPTEST_UINTEGER (CDECL_CALL *getUInteger)(struct CppTest_DataSource*, const char* name);
    CPPTEST_FLOAT (CDECL_CALL *getFloat)(struct CppTest_DataSource*, const char* name);
    int (CDECL_CALL *getBool)(struct CppTest_DataSource*, const char* name);
    char (CDECL_CALL *getChar)(struct CppTest_DataSource*, const char* name);
    
    int (CDECL_CALL *hasColumn)(struct CppTest_DataSource*, const char* name);
    
    int (CDECL_CALL *loadNextData)(struct CppTest_DataSource*);
    int (CDECL_CALL *hasMoreData)(struct CppTest_DataSource*);
    unsigned int  (CDECL_CALL *getIteration)(struct CppTest_DataSource*);
#if CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE
    const char* (CDECL_CALL *getDataSignature)(struct CppTest_DataSource*);
#endif
    
    void (CDECL_CALL *finalize)(struct CppTest_DataSource*);
    
    void* data;
} CppTest_DataSource;

typedef CppTest_DataSource* (CDECL_CALL *CppTest_GetDataSourceFPtr) (const char* dataSource, const char* testSuite);

EXTERN_C_LINKAGE_END

#define CPPTEST_DS_METHOD(DS, METHOD) \
    ((DS || cpptestDsNotInitialized()), \
     (DS->METHOD || cpptestDsMethodNotInitialized(#METHOD)), \
     DS->METHOD)

EXTERN_C CppTest_DataSource* CDECL_CALL CppTest_DsArray(const char** data, int rows, int columns);
EXTERN_C CppTest_DataSource* CDECL_CALL CppTest_DsRepeat(int count);
EXTERN_C CppTest_DataSource* CDECL_CALL CppTest_Ds(const char* dataSourceName);

#if CPPTEST_CSV_DATA_SOURCE_ENABLED
EXTERN_C CppTest_DataSource* CDECL_CALL CppTest_DsCsv(const char* fileName, char separator, int useCollumns, int trimValues);
#endif

EXTERN_C void CDECL_CALL CppTest_DsFinalize(struct CppTest_DataSource* ds);

EXTERN_C void CDECL_CALL CppTest_DsDumpInt(CppTestExpandableString* es, int i);

EXTERN_C const char* CDECL_CALL CppTest_DsGetMemBuffer(struct CppTest_DataSource* ds, const char* name, unsigned int* size);

EXTERN_C CPPTEST_INTEGER CDECL_CALL CppTest_DsGetInteger(struct CppTest_DataSource* ds, const char* name);

EXTERN_C CPPTEST_UINTEGER CDECL_CALL CppTest_DsGetUInteger(struct CppTest_DataSource* ds, const char* name);

EXTERN_C CPPTEST_FLOAT CDECL_CALL CppTest_DsGetFloat(struct CppTest_DataSource* ds, const char* name);

EXTERN_C int CDECL_CALL CppTest_DsGetBool(struct CppTest_DataSource* ds, const char* name);

EXTERN_C char CDECL_CALL CppTest_DsGetChar(struct CppTest_DataSource* ds, const char* name);

EXTERN_C int CDECL_CALL CppTest_DsErrorHasMoreData(struct CppTest_DataSource* ds);

EXTERN_C const char* CDECL_CALL CppTest_DsErrorGetDataSignature(struct CppTest_DataSource* ds);

EXTERN_C unsigned int CDECL_CALL CppTest_DsErrorGetIteration(struct CppTest_DataSource* ds);

EXTERN_C int CDECL_CALL CppTest_DsRepeatLoadNextData(struct CppTest_DataSource* ds);

EXTERN_C unsigned int CDECL_CALL CppTest_DsRepeatGetIteration(struct CppTest_DataSource* ds);

EXTERN_C int CDECL_CALL CppTest_DsRepeatHasMoreData(struct CppTest_DataSource* ds);

#if CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE

EXTERN_C const char* CDECL_CALL CppTest_DsRepeatGetDataSignature(struct CppTest_DataSource* ds);

#endif /* CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE */

EXTERN_C void CDECL_CALL CppTest_DsRepeatFinalize(struct CppTest_DataSource* ds);

EXTERN_C struct CppTest_DataSource* CDECL_CALL CppTest_DsRepeat(int count);

EXTERN_C int CDECL_CALL CppTest_DsArrayLoadNextData(struct CppTest_DataSource* ds);

EXTERN_C unsigned int CDECL_CALL CppTest_DsArrayGetIteration(struct CppTest_DataSource* ds);

EXTERN_C int CDECL_CALL CppTest_DsArrayHasMoreData(struct CppTest_DataSource* ds);

EXTERN_C int CDECL_CALL CppTest_DsArrayGetColumn(struct CppTest_DataSource* ds, const char* name);

EXTERN_C int CDECL_CALL CppTest_DsArrayHasColumn(struct CppTest_DataSource* ds, const char* name);

EXTERN_C const char* CDECL_CALL CppTest_DsArrayGetCStr(struct CppTest_DataSource* ds, const char* name);

#if CPPTEST_WCHAR_ENABLED
EXTERN_C const CppTest_wchar_t* CDECL_CALL CppTest_DsArrayGetWCStr(struct CppTest_DataSource* ds, const char* name);
#endif

#if CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE
EXTERN_C const char* CDECL_CALL CppTest_DsArrayGetDataSignature(struct CppTest_DataSource* ds);
#endif

EXTERN_C void CDECL_CALL CppTest_DsArrayFinalize(struct CppTest_DataSource* ds);

EXTERN_C struct CppTest_DataSource* CDECL_CALL CppTest_DsArray(const char** data, int rows, int columns);

#if CPPTEST_CSV_DATA_SOURCE_ENABLED

EXTERN_C int CDECL_CALL CppTest_DsCsvPeekChar(struct CppTest_DsCsvData* dsCsv);

EXTERN_C int CDECL_CALL CppTest_DsCsvReadChar(struct CppTest_DsCsvData* dsCsv);

EXTERN_C void CDECL_CALL CppTest_DsCsvGetSkipWS(struct CppTest_DsCsvData* dsCsv);

EXTERN_C int CDECL_CALL CppTest_DsCsvIsEndOfField(struct CppTest_DsCsvData* dsCsv, int* pC);

EXTERN_C int CDECL_CALL CppTest_DsCsvLoadQuotedField(struct CppTest_DsCsvData* dsCsv, CppTestExpandableString* pEs, int* pC);
 
EXTERN_C int CDECL_CALL CppTest_DsCsvLoadField(struct CppTest_DsCsvData* dsCsv, CppTestExpandableString* pEs, int* pC);

#if CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE
EXTERN_C char* CDECL_CALL dsCsvCreateDataSignature(struct CppTest_DsCsvData* dsCsv);
#endif /* CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE */

EXTERN_C int CDECL_CALL CppTest_DsCsvLoadNextData(struct CppTest_DataSource* ds);

EXTERN_C unsigned int CDECL_CALL CppTest_DsCsvGetIteration(struct CppTest_DataSource* ds);

EXTERN_C int CDECL_CALL CppTest_DsCsvHasMoreData(struct CppTest_DataSource* ds);

EXTERN_C CppTestListIterator CDECL_CALL CppTest_DsCsvGetColumn(struct CppTest_DataSource* ds, const char* name);

EXTERN_C int CDECL_CALL CppTest_DsCsvHasColumn(struct CppTest_DataSource* ds, const char* name);

EXTERN_C const char* CDECL_CALL CppTest_DsCsvGetCStr(struct CppTest_DataSource* ds, const char* name);

#if CPPTEST_WCHAR_ENABLED
EXTERN_C const CppTest_wchar_t* CDECL_CALL CppTest_DsCsvGetWCStr(struct CppTest_DataSource* ds, const char* name);
#endif /* CPPTEST_WCHAR_ENABLED */

EXTERN_C const char* CDECL_CALL CppTest_DsCsvGetMemBuffer(struct CppTest_DataSource* ds, const char* name, unsigned int* size);

#if CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE
EXTERN_C const char* CDECL_CALL CppTest_DsCsvGetDataSignature(struct CppTest_DataSource* ds);
#endif /* CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE */

EXTERN_C void CDECL_CALL CppTest_DsCsvFinalize(struct CppTest_DataSource* ds);

EXTERN_C struct CppTest_DataSource* CDECL_CALL CppTest_DsCsv(const char* fileName, 
        char separator, int useCollumns, int trimValues);

#endif /* CPPTEST_CSV_DATA_SOURCE_ENABLED */

EXTERN_C struct CppTest_DataSource* CDECL_CALL CppTest_Ds(const char* dataSourceName);


#define CPPTEST_DS_HAS_MORE_DATA() CPPTEST_DS_METHOD(cpptestGetCurrentDataSource(), hasMoreData)(cpptestGetCurrentDataSource())
#define CPPTEST_DS_LOAD_NEXT_DATA() CPPTEST_DS_METHOD(cpptestGetCurrentDataSource(), loadNextData)(cpptestGetCurrentDataSource())
#define CPPTEST_DS_FINALIZE() CPPTEST_DS_METHOD(cpptestGetCurrentDataSource(), finalize)(cpptestGetCurrentDataSource())
#if CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE
#define CPPTEST_DS_GET_DATA_SIGNATURE() CPPTEST_DS_METHOD(cpptestGetCurrentDataSource(), getDataSignature)(cpptestGetCurrentDataSource())
#else
#define CPPTEST_DS_GET_DATA_SIGNATURE() ((const char*)0)
#endif

#else

#define CPPTEST_DS_GET_DATA_SIGNATURE() ((const char*)0)

#endif

#endif
