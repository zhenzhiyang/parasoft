/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_ref_type_h__
#define __trigger_ref_type_h__

#include <trigger/c/error_type.h>
#include <trigger/c/boolean_type.h>
#include <trigger/c/integer_type.h>

TRIGGER_EXTERN_C_START


TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_get_referenced_value(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ref_type_is_integer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ref_type_is_floating(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ref_type_is_pointer( tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ref_type_is_func_pointer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_ref_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ref_type_get_bool(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_FLOATING TRIGGER_CDECL tgr_ref_type_get_floating(tgr_value_ptr value);

TRIGGER_DECL
void* TRIGGER_CDECL tgr_ref_type_get_pointer(tgr_value_ptr value);

TRIGGER_DECL
tgr_func_ptr TRIGGER_CDECL tgr_ref_type_get_func_pointer(tgr_value_ptr value);

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_ref_type_get_string(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_get_bool_value(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_is_equal(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_is_greater(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_is_greater_or_equal(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_not(tgr_value_ptr operand);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_inc(tgr_value_ptr operand);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_dec(tgr_value_ptr operand);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_get_field(tgr_value_ptr obj, tgr_value_ptr field_name);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_at(tgr_value_ptr arr, tgr_value_ptr idx);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_ref_type(tgr_type_ptr sub_type);

#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_get_referenced_value(tgr_value_ptr value)
{
  return value->type->sub_type->vtbl->to_rvalue(value);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ref_type_is_integer(tgr_value_ptr value)
{
  tgr_value referenced = tgr_get_referenced_value(value);
  return tgr_value_is_integer(&referenced);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ref_type_is_floating(tgr_value_ptr value)
{
  tgr_value referenced = tgr_get_referenced_value(value);
  return tgr_value_is_floating(&referenced);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ref_type_is_pointer( tgr_value_ptr value)
{
  tgr_value referenced = tgr_get_referenced_value(value);
  return tgr_value_is_pointer(&referenced);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ref_type_is_func_pointer(tgr_value_ptr value)
{
  tgr_value referenced = tgr_get_referenced_value(value);
  return tgr_value_is_func_pointer(&referenced);
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_ref_type_get_integer(tgr_value_ptr value)
{
  tgr_value referenced = tgr_get_referenced_value(value);
  return tgr_value_get_integer(&referenced);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ref_type_get_bool(tgr_value_ptr value)
{
  tgr_value referenced = tgr_get_referenced_value(value);
  return tgr_value_get_bool(&referenced);
}

TRIGGER_DECL
TRIGGER_FLOATING TRIGGER_CDECL tgr_ref_type_get_floating(tgr_value_ptr value)
{
  tgr_value referenced = tgr_get_referenced_value(value);
  return tgr_value_get_floating(&referenced);
}

TRIGGER_DECL
void* TRIGGER_CDECL tgr_ref_type_get_pointer(tgr_value_ptr value)
{
  tgr_value referenced = tgr_get_referenced_value(value);
  return tgr_value_get_pointer(&referenced);
}

TRIGGER_DECL
tgr_func_ptr TRIGGER_CDECL tgr_ref_type_get_func_pointer(tgr_value_ptr value)
{
  tgr_value referenced = tgr_get_referenced_value(value);
  return tgr_value_get_func_pointer(&referenced);
}

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_ref_type_get_string(tgr_value_ptr value)
{
  tgr_value referenced = tgr_get_referenced_value(value);
  return tgr_value_get_string(&referenced);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_get_bool_value(tgr_value_ptr value)
{
  tgr_value referenced = tgr_get_referenced_value(value);
  return tgr_value_get_bool_value(&referenced);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_is_equal(tgr_value_ptr left, tgr_value_ptr right)
{
  tgr_value referenced = tgr_get_referenced_value(left);
  return tgr_value_is_equal(&referenced, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_is_greater(tgr_value_ptr left, tgr_value_ptr right)
{
  tgr_value referenced = tgr_get_referenced_value(left);
  return tgr_value_is_greater(&referenced, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_is_greater_or_equal(tgr_value_ptr left, tgr_value_ptr right)
{
  tgr_value referenced = tgr_get_referenced_value(left);
  return tgr_value_is_greater_or_equal(&referenced, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  tgr_value referenced = tgr_get_referenced_value(left);
  return tgr_value_do_multiply(&referenced, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  tgr_value referenced = tgr_get_referenced_value(left);
  return tgr_value_do_divide(&referenced, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  tgr_value referenced = tgr_get_referenced_value(left);
  return tgr_value_do_plus(&referenced, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  tgr_value referenced = tgr_get_referenced_value(left);
  return tgr_value_do_minus(&referenced, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  tgr_type_ptr element_type = left->type->sub_type;
  return element_type->vtbl->do_ref_assign(left, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  return tgr_do_ref_assign_error(left, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_not(tgr_value_ptr operand)
{
  tgr_value referenced = tgr_get_referenced_value(operand);
  return tgr_value_do_not(&referenced);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_inc(tgr_value_ptr operand)
{
  tgr_value referenced = tgr_get_referenced_value(operand);
  if (tgr_value_is_integer(&referenced) || tgr_value_is_floating(&referenced)) {
    tgr_value one = tgr_int(1);
    tgr_value incremented = tgr_value_do_plus(&referenced, &one);
    return tgr_value_do_assign(operand, &incremented);
  } else {
    return tgr_do_inc_error(operand);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_dec(tgr_value_ptr operand)
{
  tgr_value referenced = tgr_get_referenced_value(operand);
  if (tgr_value_is_integer(&referenced) || tgr_value_is_floating(&referenced)) {
    tgr_value one = tgr_int(1);
    tgr_value incremented = tgr_value_do_minus(&referenced, &one);
    return tgr_value_do_assign(operand, &incremented);
  } else {
    return tgr_do_dec_error(operand);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_get_field(tgr_value_ptr obj, tgr_value_ptr field_name)
{
  tgr_value referenced = tgr_get_referenced_value(obj);
  return tgr_value_get_field(&referenced, field_name);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_do_at(tgr_value_ptr arr, tgr_value_ptr idx)
{
  tgr_value referenced = tgr_get_referenced_value(arr);
  return tgr_value_do_at(&referenced, idx);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ref_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_to_rvalue_error(ref);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_ref_type(tgr_type_ptr sub_type)
{
  static struct tgr_type_vtbl ref_type_vtbl =
  {
    tgr_ref_type_is_integer,
    tgr_ref_type_is_floating,
    tgr_ref_type_is_pointer,
    tgr_ref_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_ref_type_get_integer,
    tgr_ref_type_get_bool,
    tgr_ref_type_get_floating,
    tgr_ref_type_get_pointer,
    tgr_ref_type_get_func_pointer,
    tgr_ref_type_get_string,
    tgr_ref_type_get_bool_value,
    tgr_ref_type_is_equal,
    tgr_ref_type_is_greater,
    tgr_ref_type_is_greater_or_equal,
    tgr_ref_type_do_multiply,
    tgr_ref_type_do_divide,
    tgr_ref_type_do_plus,
    tgr_ref_type_do_minus,
    tgr_ref_type_do_assign,
    tgr_ref_type_do_ref_assign,
    tgr_ref_type_do_not,
    tgr_ref_type_do_inc,
    tgr_ref_type_do_dec,
    tgr_ref_type_get_field,
    tgr_ref_type_do_at,
    tgr_ref_type_to_rvalue
  };


  if (!sub_type->ref_type) {
    tgr_type_ptr ref_type =  tgr_type_create(&ref_type_vtbl);
    ref_type->size = 0;

    ref_type->sub_type = sub_type;
    sub_type->ref_type = ref_type;
  }

  return sub_type->ref_type;
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_ref_type_h__ */
