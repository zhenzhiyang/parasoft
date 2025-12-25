/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Insure_Coverage_h__
#define __CppTest_Insure_Coverage_h__

#define _insure_cov_lock_acquire() cpptestCoverageLockAcquire() 

#define _insure_cov_lock_release() cpptestCoverageLockRelease()

#define _insure_cov_functop(fileId, index, table) cpptestCoverageFuncTop(fileId, index, table)

#define _insure_cov_stmt(id, funcId) cpptestCoverageStmt(id, funcId) 

#define _insure_cov_block(id, funcId) cpptestCoverageBlock(id, funcId)

#define _insure_cov_cond(val, id, decnId, funcId) cpptestCoverageCond(val, id, decnId, funcId)

#define _insure_cov_dend(val, id, funcId) cpptestCoverageDend(val, id, funcId)

#define _insure_decl_string_table(table) cpptestCoverageDeclStringTable(table)

#define _insure_decl_file(dp, rp) cpptestCoverageDeclFile(dp, rp)

#define _insure_file_top(dp, rp, nameIndex, maxIndex, signature, sp, table) cpptestCoverageFileTop(dp, rp, nameIndex, maxIndex, signature, sp, table) 

#define _insure_func_end(delayLeaks) cpptestCoverageFuncEnd(delayLeaks)

#define _insure_init_all() cpptestCoverageInitAll()

#define _insure_version() cpptestCoverageVersion()

#endif
