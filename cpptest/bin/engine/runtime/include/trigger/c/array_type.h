/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_array_type_h__
#define __trigger_c_array_type_h__

#include <trigger/c/error_type.h>
#include <trigger/c/boolean_type.h>
#include <trigger/c/void_type.h>
#include <trigger/c/ref_type.h>
#include <trigger/c/integer_type.h>
#include <trigger/c/floating_type.h>
#include <trigger/c/func_ptr_type.h>
#include <trigger/c/class_type.h>

TRIGGER_EXTERN_C_START

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_array_type_get_string(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_array_type_do_at(tgr_value_ptr arr, tgr_value_ptr idx);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_array_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_array_type(tgr_type_ptr sub_type, unsigned size);


#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_array_type_get_string(tgr_value_ptr value)
{
  return "<array>";
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_array_type_do_at(tgr_value_ptr arr, tgr_value_ptr idx)
{
  tgr_type_ptr element_type = arr->type->sub_type;
  if (!element_type->size) {
    return tgr_do_at_error(arr, idx);
  
  } else if (!tgr_value_is_integer(idx) && !tgr_value_is_floating(idx)) {
    return tgr_error(c_tgr_error_wrong_at_index_type);
  
  } else {
    void* new_ptr = (char*)(arr->value.ptr) + element_type->size * tgr_value_get_integer(idx);
    tgr_value value;

    value.type = tgr_ref_type(element_type);
    value.value.ptr = new_ptr;
    return value;
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_array_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_object(ref->value.ptr, ref->type->sub_type);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_array_type(tgr_type_ptr sub_type, unsigned size)
{
  static struct tgr_type_vtbl array_type_vtbl =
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
    tgr_array_type_get_string,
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
    tgr_array_type_do_at,
    tgr_array_type_to_rvalue
  };

  tgr_type_ptr array_type = sub_type->array_type;

  size = size * sub_type->size;
  while (array_type && array_type->size != size) {
    array_type = array_type->next_type;
  }

  if (!array_type) {
    array_type = tgr_type_create(&array_type_vtbl);
    array_type->size = size;

    array_type->sub_type = sub_type;
    array_type->next_type = sub_type->array_type;
    sub_type->array_type = array_type;
  }

  return array_type;
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#define tgr_object_ptr_ref tgr_ptr_ref

#endif /* __trigger_c_ptr_type_h__ */
