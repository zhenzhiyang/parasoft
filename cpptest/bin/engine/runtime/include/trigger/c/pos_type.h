/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_pos_type_h__
#define __trigger_c_pos_type_h__

#include <trigger/c/error_type.h>

TRIGGER_EXTERN_C_START

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_pos_type_get_string(tgr_value_ptr value);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_pos_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_pos(const char* file, unsigned int line);


#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_pos_type_get_string(tgr_value_ptr value)
{
  return "<position>";
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_pos_type(void)
{
  static struct tgr_type_vtbl pos_type_vtbl =
  {
    tgr_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_type_get_integer,
    tgr_type_get_bool,
    tgr_type_get_floating,
    tgr_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_pos_type_get_string,
    tgr_get_bool_value_error,
    tgr_is_equal_error,
    tgr_is_greater_error,
    tgr_is_greater_or_equal_error,
    tgr_do_multiply_error,
    tgr_do_divide_error,
    tgr_do_plus_error,
    tgr_do_minus_error,
    tgr_do_assign_error,
    tgr_do_ref_assign_error,
    tgr_do_not_error,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_to_rvalue_error
  };

  static struct tgr_type pos_type =
  {
    &pos_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/0
  };

  return &pos_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_pos(const char* file, unsigned int line)
{
  tgr_value value;
  
  value.type = tgr_pos_type();
  value.value.pos.file = file;
  value.value.pos.line = line;
  return value;
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_pos_type_h__ */
