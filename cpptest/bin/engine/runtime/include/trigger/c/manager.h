/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_manager_h__
#define __trigger_c_manager_h__

#include <trigger/c/trigger.h>
#include <trigger/c/code.h>

TRIGGER_EXTERN_C_START

TRIGGER_DECL
tgr_trigger_list_ptr TRIGGER_CDECL tgr_get_triggers(void);

TRIGGER_DECL
tgr_trigger_ptr TRIGGER_CDECL tgr_add(const char* name, tgr_run_mode run_mode);

TRIGGER_DECL
void TRIGGER_CDECL tgr_remove(const char* name);

TRIGGER_DECL
void TRIGGER_CDECL tgr_remove_all_with_creation_time(tgr_time start, tgr_time stop);

TRIGGER_DECL
void TRIGGER_CDECL tgr_remove_all(void);


#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
tgr_trigger_list_ptr TRIGGER_CDECL tgr_get_triggers(void)
{
  static struct tgr_trigger_list triggers;
  static TRIGGER_BOOLEAN initialized = TRIGGER_FALSE;

  if (!initialized) {
    tgr_trigger_list_initialize(&triggers);
    initialized = TRIGGER_TRUE;
  }
  return &triggers;
}

TRIGGER_DECL
tgr_trigger_ptr TRIGGER_CDECL tgr_add(const char* name, tgr_run_mode run_mode)
{
  tgr_trigger_ptr trigger = tgr_trigger_construct(name, run_mode);
  tgr_trigger_list_add(tgr_get_triggers(), trigger);
  return trigger;
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_remove(const char* name)
{
  tgr_trigger_ptr trigger = tgr_get_triggers()->first;

  while (trigger) {
    tgr_trigger_ptr next_trigger = trigger->next;
    
    if (tgr_strcmp(name, trigger->name) == 0) {
      tgr_trigger_list_remove(tgr_get_triggers(), trigger);
      tgr_trigger_destroy(trigger);
    }
    trigger = next_trigger;
  }
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_remove_all_with_creation_time(tgr_time start, tgr_time stop)
{
  tgr_trigger_ptr trigger = tgr_get_triggers()->first;

  while (trigger) {
    tgr_trigger_ptr next_trigger = trigger->next;
    
    if (trigger->creation_time >= start && trigger->creation_time <= stop) {
      tgr_trigger_list_remove(tgr_get_triggers(), trigger);
      tgr_trigger_destroy(trigger);
    }
    trigger = next_trigger;
  }
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_remove_all(void)
{
  tgr_trigger_list_clear(tgr_get_triggers());
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_manager_h__ */
