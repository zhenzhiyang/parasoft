/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __trigger_c_code_h__
#define __trigger_c_code_h__

#include <trigger/c/instruction.h>
#include <trigger/c/pos_type.h>
#include <trigger/c/ptr_type.h>
#include <trigger/c/array_type.h>

TRIGGER_EXTERN_C_START

typedef tgr_value (TRIGGER_CDECL *tgr_external_func_ptr)(tgr_running_data_ptr running_data, 
                                                         tgr_args_ptr args);

struct tgr_code
{
  struct tgr_instruction_list instructions;
};

TRIGGER_DECL
void TRIGGER_CDECL tgr_code_initialize(tgr_code_ptr code);

TRIGGER_DECL
void TRIGGER_CDECL tgr_code_clear(tgr_code_ptr code);

TRIGGER_DECL
void TRIGGER_CDECL tgr_code_add_instruction(tgr_code_ptr code, tgr_instruction_kind kind);

TRIGGER_DECL
void TRIGGER_CDECL tgr_code_add_instruction_with_arg(tgr_code_ptr code, 
                                                     tgr_instruction_kind kind, 
                                                     tgr_value arg);

#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
void TRIGGER_CDECL tgr_code_initialize(tgr_code_ptr code)
{
  tgr_instruction_list_initialize(&code->instructions);
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_code_clear(tgr_code_ptr code)
{
  tgr_instruction_list_clear(&code->instructions);
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_code_add_instruction(tgr_code_ptr code, tgr_instruction_kind kind)
{
  tgr_instruction_list_add(&code->instructions, tgr_create_instruction(kind));
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_code_add_instruction_with_arg(tgr_code_ptr code, 
                                                     tgr_instruction_kind kind, 
                                                     tgr_value arg)
{
  tgr_instruction_list_add(&code->instructions, tgr_create_instruction_with_arg(kind, arg));
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_code_h__ */

