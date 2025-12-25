/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_instruction_h__
#define __trigger_c_instruction_h__

#include <trigger/c/value.h>
#include <trigger/c/void_type.h>

TRIGGER_EXTERN_C_START

typedef enum tgr_instruction_kind 
{
  c_tgr_instruction_assert,
  c_tgr_instruction_fail,
  c_tgr_instruction_report,
  c_tgr_instruction_arg,
  c_tgr_instruction_field,
  c_tgr_instruction_if,
  c_tgr_instruction_else,
  c_tgr_instruction_assign,
  c_tgr_instruction_or,
  c_tgr_instruction_and,
  c_tgr_instruction_equal,
  c_tgr_instruction_not_equal,
  c_tgr_instruction_greater,
  c_tgr_instruction_greater_or_equal,
  c_tgr_instruction_less,
  c_tgr_instruction_less_or_equal,
  c_tgr_instruction_multiply,
  c_tgr_instruction_divide,
  c_tgr_instruction_plus,
  c_tgr_instruction_minus,
  c_tgr_instruction_not,
  c_tgr_instruction_at,
  c_tgr_instruction_inc,
  c_tgr_instruction_dec,
  c_tgr_instruction_value,
  c_tgr_instruction_left_paren,
  c_tgr_instruction_right_paren,
  c_tgr_instruction_run_id,
  c_tgr_instruction_execute,
  c_tgr_instruction_with_arg,
  c_tgr_instruction_return,
  c_tgr_instruction_left_brace,
  c_tgr_instruction_right_brace,
  c_tgr_instruction_line_directive
} tgr_instruction_kind;

typedef struct tgr_instruction* tgr_instruction_ptr;

struct tgr_instruction
{

  tgr_instruction_kind kind;
  tgr_value            arg;
  tgr_instruction_ptr  next;
};


typedef struct tgr_instruction_list* tgr_instruction_list_ptr;

struct tgr_instruction_list
{
  tgr_instruction_ptr first;
  tgr_instruction_ptr last;
};

TRIGGER_DECL
tgr_instruction_ptr TRIGGER_CDECL tgr_create_instruction(tgr_instruction_kind kind);

TRIGGER_DECL
tgr_instruction_ptr TRIGGER_CDECL tgr_create_instruction_with_arg(tgr_instruction_kind kind, 
                                                                  tgr_value arg);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_instruction_has_arg(tgr_instruction_ptr instruction);

TRIGGER_DECL
void TRIGGER_CDECL tgr_instruction_list_initialize(tgr_instruction_list_ptr list);

TRIGGER_DECL
void TRIGGER_CDECL tgr_instruction_list_add(tgr_instruction_list_ptr list, 
                                            tgr_instruction_ptr instruction);

TRIGGER_DECL
void TRIGGER_CDECL tgr_instruction_list_clear(tgr_instruction_list_ptr list);

TRIGGER_DECL
void TRIGGER_CDECL tgr_instruction_list_destroy(tgr_instruction_list_ptr list);

#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
tgr_instruction_ptr TRIGGER_CDECL tgr_create_instruction(tgr_instruction_kind kind)
{
  tgr_instruction_ptr instruction = TRIGGER_MALLOC(struct tgr_instruction);

  instruction->kind = kind;
  instruction->arg = tgr_void();
  instruction->next = 0;
  return instruction;
}

TRIGGER_DECL
tgr_instruction_ptr TRIGGER_CDECL tgr_create_instruction_with_arg(tgr_instruction_kind kind, 
                                                                  tgr_value arg)
{
  tgr_instruction_ptr instruction = TRIGGER_MALLOC(struct tgr_instruction);

  instruction->kind = kind;
  instruction->arg = arg;
  instruction->next = 0;
  return instruction;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_instruction_has_arg(tgr_instruction_ptr instruction)
{
  return !tgr_value_is_void(&instruction->arg);
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_instruction_list_initialize(tgr_instruction_list_ptr list)
{
  list->first = 0;
  list->last = 0;
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_instruction_list_add(tgr_instruction_list_ptr list, 
                                            tgr_instruction_ptr instruction)
{
  if (!list->first) {
    list->first = list->last = instruction;
  } else {
    list->last->next = instruction;
    list->last = instruction;
  }
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_instruction_list_clear(tgr_instruction_list_ptr list)
{
  while (list->first) {
    tgr_instruction_ptr next = list->first->next;
    TRIGGER_FREE(list->first);
    list->first = next;
  }
  list->first = 0;
  list->last = 0;
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_instruction_list_destroy(tgr_instruction_list_ptr list)
{
  tgr_instruction_list_clear(list);
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_instruction_h__ */
