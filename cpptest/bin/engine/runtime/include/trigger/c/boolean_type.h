/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_boolean_type_h__
#define __trigger_c_boolean_type_h__

#include <trigger/c/value.h>
#include <trigger/c/error_type.h>

TRIGGER_EXTERN_C_START

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_boolean_type_is_integer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_boolean_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_boolean_type_get_bool(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_FLOATING TRIGGER_CDECL tgr_boolean_type_get_floating(tgr_value_ptr value);

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_boolean_type_get_string(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_get_bool_value(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_is_equal(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_is_greater(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_is_greater_or_equal(tgr_value_ptr left, 
                                                             tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_do_not(tgr_value_ptr operand);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_boolean_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean(TRIGGER_BOOLEAN v);


#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_boolean_type_is_integer(tgr_value_ptr value)
{
  return TRIGGER_TRUE;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_boolean_type_get_integer(tgr_value_ptr value)
{
  return value->value.b;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_boolean_type_get_bool(tgr_value_ptr value)
{
  return value->value.b;
}

TRIGGER_DECL
TRIGGER_FLOATING TRIGGER_CDECL tgr_boolean_type_get_floating(tgr_value_ptr value)
{
  return value->value.b;
}

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_boolean_type_get_string(tgr_value_ptr value)
{
  return "<tgr_boolean>";
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_get_bool_value(tgr_value_ptr value)
{
  return *value;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_is_equal(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right)) {
    return tgr_boolean(tgr_value_get_integer(left) == tgr_value_get_integer(right));
    
  } else if (tgr_value_is_floating(right)) {
    return tgr_value_is_equal(right, left);

  } else {
    return tgr_is_equal_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_is_greater(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right)) {
    return tgr_boolean(tgr_value_get_integer(left) > tgr_value_get_integer(right));
    
  } else if (tgr_value_is_floating(right)) {
    tgr_value is_greater_or_equal_result = tgr_value_is_greater_or_equal(right, left);
    return tgr_value_do_not(&is_greater_or_equal_result);

  } else {
    return tgr_is_greater_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_is_greater_or_equal(tgr_value_ptr left, 
                                                             tgr_value_ptr right)
{
  if (tgr_value_is_integer(right)) {
    return tgr_boolean(tgr_value_get_integer(left) >= tgr_value_get_integer(right));
    
  } else if (tgr_value_is_floating(right)) {
    tgr_value is_greater_result = tgr_value_is_greater(right, left);
    return tgr_value_do_not(&is_greater_result);

  } else {
    return tgr_is_greater_or_equal_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  tgr_value bool_value = tgr_value_get_bool_value(right);
  if (tgr_value_is_error(&bool_value)) {
    return bool_value;
  } else {
    *(TRIGGER_BOOLEAN*)(left->value.ptr) = tgr_value_get_bool(&bool_value);
    return *left;
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_do_not(tgr_value_ptr operand)
{
  return tgr_boolean(!operand->type->vtbl->get_integer(operand));
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_boolean(*(TRIGGER_BOOLEAN*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_boolean_type(void)
{
  static struct tgr_type_vtbl boolean_type_vtbl =
  {
    tgr_boolean_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_boolean_type_get_integer,
    tgr_boolean_type_get_bool,
    tgr_boolean_type_get_floating,
    tgr_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_boolean_type_get_string,
    tgr_boolean_type_get_bool_value,
    tgr_boolean_type_is_equal,
    tgr_boolean_type_is_greater,
    tgr_boolean_type_is_greater_or_equal,
    tgr_do_multiply_error,
    tgr_do_divide_error,
    tgr_do_plus_error,
    tgr_do_minus_error,
    tgr_do_assign_error,
    tgr_boolean_type_do_ref_assign,
    tgr_boolean_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_boolean_type_to_rvalue
  };

  static struct tgr_type boolean_type =
  {
    &boolean_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(TRIGGER_BOOLEAN)
  };

  return &boolean_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_boolean(TRIGGER_BOOLEAN v) 
{
  tgr_value value;
  
  value.type = tgr_boolean_type();
  value.value.b =  v;
  return value;
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_boolean_type_h__ */
