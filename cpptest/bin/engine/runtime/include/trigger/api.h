/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __trigger_api_h__
#define __trigger_api_h__

#ifdef LP
  #error "Conflicting symbol detected (LP). Please review your configuration or disable Stubs API (-DCPPTEST_TRIGGER_ENABLED=0)."
#endif /* LP */

#ifdef RP
  #error "Conflicting symbol detected (RP). Please review your configuration or disable Stubs API (-DCPPTEST_TRIGGER_ENABLED=0)."
#endif /* RP */

#ifdef LB
  #error "Conflicting symbol detected (LB). Please review your configuration or disable Stubs API (-DCPPTEST_TRIGGER_ENABLED=0)."
#endif /* LB */

#ifdef RB
  #error "Conflicting symbol detected (RB). Please review your configuration or disable Stubs API (-DCPPTEST_TRIGGER_ENABLED=0)."
#endif /* RB */

#include <trigger/c/code_helper.h>
#include <trigger/c/runner_helper.h>

#define CREATE_TRIGGER_C(NAME, MODE) tgr_create_full(NAME, MODE, __FILE__, __LINE__)

#define REMOVE_TRIGGER_C(NAME) tgr_remove(NAME)

#define REMOVE_ALL_TRIGGERS_C() tgr_remove_all()

#define RUN_TRIGGER_C(NAME, MODE) tgr_run(NAME, MODE)


#ifdef __cplusplus

#include <trigger/cpp/Code.h>
#include <trigger/cpp/Runner.h>

#define CREATE_TRIGGER(NAME, MODE) \
    TRIGGER_NAMESPACE::Manager::CreateTrigger(NAME, MODE, __FILE__, __LINE__)

#define REMOVE_TRIGGER(NAME) tgr_remove(NAME)

#define REMOVE_ALL_TRIGGERS() tgr_remove_all()

#define RUN_TRIGGER(NAME, MODE) TRIGGER_NAMESPACE::Runner::RunTrigger(NAME, MODE)

#endif /* __cplusplus */

#endif /* __trigger_api_h__ */
