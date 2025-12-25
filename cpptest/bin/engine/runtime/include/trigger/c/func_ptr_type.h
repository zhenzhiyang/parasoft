/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_func_ptr_type_h__
#define __trigger_c_func_ptr_type_h__

#include <trigger/c/error_type.h>
#include <trigger/c/boolean_type.h>
#include <trigger/c/void_type.h>
#include <trigger/c/ref_type.h>

TRIGGER_EXTERN_C_START

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_func_ptr_type_is_func_pointer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_func_ptr_type_get_bool(tgr_value_ptr value);

TRIGGER_DECL
tgr_func_ptr TRIGGER_CDECL tgr_func_ptr_type_get_func_pointer(tgr_value_ptr value);

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_func_ptr_type_get_string(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func_ptr_type_get_bool_value(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func_ptr_type_is_equal(tgr_value_ptr left,  tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func_ptr_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func_ptr_type_do_not(tgr_value_ptr operand);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func_ptr_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_func_ptr_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func(tgr_func_ptr func);


#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_func_ptr_type_is_func_pointer(tgr_value_ptr value)
{ 
  return TRIGGER_TRUE; 
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_func_ptr_type_get_bool(tgr_value_ptr value)
{
  return value->value.func != 0;
}

TRIGGER_DECL
tgr_func_ptr TRIGGER_CDECL tgr_func_ptr_type_get_func_pointer(tgr_value_ptr value)
{
  return value->value.func; 
}

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_func_ptr_type_get_string(tgr_value_ptr value)
{
  return "<func>";
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func_ptr_type_get_bool_value(tgr_value_ptr value)
{
  return tgr_boolean(value->value.func != 0);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func_ptr_type_is_equal(tgr_value_ptr left,  tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) && tgr_value_get_integer(right) == 0) {
    return tgr_boolean(left->value.func == 0);
  
  } else if (tgr_value_is_func_pointer(right)) {
    return tgr_boolean(left->value.func == tgr_value_get_func_pointer(right));
    
  } else {
    return tgr_is_equal_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func_ptr_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) && tgr_value_get_integer(right) == 0) {
    *(tgr_func_ptr*)(left->value.ptr) = 0;
    return *left;
  
  } else if (tgr_value_is_func_pointer(right)) {
    *(tgr_func_ptr*)(left->value.ptr) = tgr_value_get_func_pointer(right);
    return *left;

  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func_ptr_type_do_not(tgr_value_ptr operand)
{
  return tgr_boolean(!operand->value.func);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func_ptr_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_func(*(tgr_func_ptr*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_func_ptr_type(void)
{
  static struct tgr_type_vtbl func_ptr_type_vtbl =
  {
    tgr_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_func_ptr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_type_get_integer,
    tgr_func_ptr_type_get_bool,
    tgr_type_get_floating,
    tgr_type_get_pointer,
    tgr_func_ptr_type_get_func_pointer,
    tgr_func_ptr_type_get_string,
    tgr_func_ptr_type_get_bool_value,
    tgr_func_ptr_type_is_equal,
    tgr_is_greater_error,
    tgr_is_greater_or_equal_error,
    tgr_do_assign_error,
    tgr_func_ptr_type_do_ref_assign,
    tgr_do_multiply_error,
    tgr_do_divide_error,
    tgr_do_plus_error,
    tgr_do_minus_error,
    tgr_func_ptr_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_func_ptr_type_to_rvalue
  };

  static struct tgr_type func_ptr_type =
  {
    &func_ptr_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(tgr_func_ptr)
  };

  return &func_ptr_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func(tgr_func_ptr func)
{
  tgr_value v;

  v.type = tgr_func_ptr_type();
  v.value.func = func;
  return v;
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#define Func_c(VALUE) (tgr_func((tgr_func_ptr)VALUE))

#endif /* __trigger_c_func_ptr_type_h__ */
