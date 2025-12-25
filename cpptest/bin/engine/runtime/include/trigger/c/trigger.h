/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_trigger_h__
#define __trigger_c_trigger_h__

#include <trigger/c/code.h>

TRIGGER_EXTERN_C_START


typedef enum tgr_run_mode
{
  c_tgr_run_before,
  c_tgr_run_instead_of,
  c_tgr_run_after
} tgr_run_mode;

struct tgr_trigger
{
  char*           name;
  tgr_run_mode    run_mode;
  unsigned int    number_of_runs;
  tgr_time        creation_time;
  tgr_trigger_ptr next;
  struct tgr_code code;
};

struct tgr_trigger_list
{
  tgr_trigger_ptr first;
  tgr_trigger_ptr last;
};


TRIGGER_DECL
tgr_trigger_ptr TRIGGER_CDECL tgr_trigger_construct(const char* name, tgr_run_mode run_mode);

TRIGGER_DECL
void TRIGGER_CDECL tgr_trigger_clear(tgr_trigger_ptr trigger);

TRIGGER_DECL
void TRIGGER_CDECL tgr_trigger_destroy(tgr_trigger_ptr trigger);

TRIGGER_DECL
void TRIGGER_CDECL tgr_trigger_list_initialize(tgr_trigger_list_ptr list);

TRIGGER_DECL
void TRIGGER_CDECL tgr_trigger_list_add(tgr_trigger_list_ptr list, tgr_trigger_ptr trigger);

TRIGGER_DECL
void TRIGGER_CDECL tgr_trigger_list_remove(tgr_trigger_list_ptr list, tgr_trigger_ptr to_remove);

TRIGGER_DECL
void TRIGGER_CDECL tgr_trigger_list_clear(tgr_trigger_list_ptr list);

#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
tgr_trigger_ptr TRIGGER_CDECL tgr_trigger_construct(const char* name, tgr_run_mode run_mode)
{
  tgr_trigger_ptr trigger = TRIGGER_MALLOC(struct tgr_trigger);

  trigger->name = tgr_strdup(name);
  trigger->run_mode = run_mode;
  trigger->number_of_runs = 0;
  trigger->creation_time = tgr_get_curr_time();
  trigger->next = 0;
  tgr_code_initialize(&trigger->code);
  return trigger;
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_trigger_clear(tgr_trigger_ptr trigger)
{
  trigger->number_of_runs = 0;
  tgr_code_clear(&trigger->code);
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_trigger_destroy(tgr_trigger_ptr trigger)
{
  tgr_trigger_clear(trigger);
  TRIGGER_FREE(trigger->name);
  TRIGGER_FREE(trigger);
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_trigger_list_initialize(tgr_trigger_list_ptr list)
{
  list->first = 0;
  list->last = 0;
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_trigger_list_add(tgr_trigger_list_ptr list, tgr_trigger_ptr trigger)
{
  if (!list->first) {
    list->first = list->last = trigger;
  } else {
    list->last->next = trigger;
    list->last = trigger;
  }
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_trigger_list_remove(tgr_trigger_list_ptr list, tgr_trigger_ptr to_remove)
{
  tgr_trigger_ptr* triggerIt;
  tgr_trigger_ptr prev = 0;

  for (triggerIt = &list->first; *triggerIt; triggerIt = &((*triggerIt)->next)) {
    if (to_remove == *triggerIt) {
      *triggerIt = to_remove->next;
      if (!list->first) {
        list->last = 0;
      }
      if (to_remove == list->last) {
        list->last = prev;
      }
      break;
    }
    prev = *triggerIt;
  }
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_trigger_list_clear(tgr_trigger_list_ptr list)
{
  while (list->first) {
    tgr_trigger_ptr next = list->first->next;
    tgr_trigger_destroy(list->first);
    list->first = next;
  }
  list->first = 0;
  list->last = 0;
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_trigger_h__ */
