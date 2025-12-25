/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_integer_type_h__
#define __trigger_c_integer_type_h__

#include <trigger/c/error_type.h>
#include <trigger/c/boolean_type.h>

TRIGGER_EXTERN_C_START

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_integer_type_is_integer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_integer_type_get_bool(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_FLOATING TRIGGER_CDECL tgr_integer_type_get_floating(tgr_value_ptr value);

TRIGGER_DECL
void* TRIGGER_CDECL tgr_integer_type_get_pointer(tgr_value_ptr value);

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_integer_type_get_string(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_integer_type_get_bool_value(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_integer_type_is_equal(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_integer_type_is_greater(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_integer_type_is_greater_or_equal(tgr_value_ptr left,
                                                             tgr_value_ptr right);


TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_integer_type_do_not(tgr_value_ptr operand);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_char_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_char_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char(char c);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_schar_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_schar_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar(signed char sc);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_uchar_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_uchar_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar(unsigned char uc);


TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_wchar_t_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_wchar_t_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t(TRIGGER_WCHAR_T c);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_short_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_short_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short(short s);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_ushort_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_ushort_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort(unsigned short us);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_int_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_int_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int(int i);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_uint_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_uint_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint(unsigned int ui);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_long_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_long_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long(long l);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_ulong_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_ulong_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong(unsigned long ul);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_llong_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_llong_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong(TRIGGER_INTEGER ll);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_ullong_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_ullong_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong(TRIGGER_UINTEGER ull);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_integer_type(unsigned int size, TRIGGER_BOOLEAN sign);


#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_integer_type_is_integer(tgr_value_ptr value)
{
  return TRIGGER_TRUE;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_integer_type_get_bool(tgr_value_ptr value)
{
  return value->type->vtbl->get_integer(value) != 0;
}

TRIGGER_DECL
TRIGGER_FLOATING TRIGGER_CDECL tgr_integer_type_get_floating(tgr_value_ptr value)
{
  return (TRIGGER_FLOATING)value->type->vtbl->get_integer(value);
}

TRIGGER_DECL
void* TRIGGER_CDECL tgr_integer_type_get_pointer(tgr_value_ptr value)
{
  return (void*)value->type->vtbl->get_integer(value);
}

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_integer_type_get_string(tgr_value_ptr value)
{
  return "<integer>";
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_integer_type_get_bool_value(tgr_value_ptr value)
{
  return tgr_boolean(value->type->vtbl->get_integer(value) != 0);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_integer_type_is_equal(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right)) {
    return tgr_boolean(tgr_value_get_integer(left) == tgr_value_get_integer(right));
    
  } else if (tgr_value_is_floating(right) || tgr_value_is_pointer(right)) {
    return tgr_value_is_equal(right, left);

  } else {
    return tgr_is_equal_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_integer_type_is_greater(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right)) {
    return tgr_boolean(tgr_value_get_integer(left) > tgr_value_get_integer(right));
    
  } else if (tgr_value_is_floating(right) || tgr_value_is_pointer(right)) {
    tgr_value is_greater_or_equal_result = tgr_value_is_greater_or_equal(right, left);
    return tgr_value_do_not(&is_greater_or_equal_result);

  } else {
    return tgr_is_greater_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_integer_type_is_greater_or_equal(tgr_value_ptr left,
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
tgr_value TRIGGER_CDECL tgr_integer_type_do_not(tgr_value_ptr operand)
{
  return tgr_boolean(!operand->type->vtbl->get_bool(operand));
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_char_type_get_integer(tgr_value_ptr value)
{
  return value->value.c;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_char(left->value.c * (char)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_multiply_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_char(left->value.c / (char)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_divide_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_char(left->value.c + (char)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_plus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_char(left->value.c - (char)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_minus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    *(char*)(left->value.ptr) = (char)tgr_value_get_integer(right);
    return *left;
  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_char(*(char*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_char_type(void)
{
  static struct tgr_type_vtbl char_type_vtbl =
  {
    tgr_integer_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_char_type_get_integer,
    tgr_integer_type_get_bool,
    tgr_integer_type_get_floating,
    tgr_integer_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_integer_type_get_string,
    tgr_integer_type_get_bool_value,
    tgr_integer_type_is_equal,
    tgr_integer_type_is_greater,
    tgr_integer_type_is_greater_or_equal,
    tgr_char_type_do_multiply,
    tgr_char_type_do_divide,
    tgr_char_type_do_plus,
    tgr_char_type_do_minus,
    tgr_do_assign_error,
    tgr_char_type_do_ref_assign,
    tgr_integer_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_char_type_to_rvalue
  };

  static struct tgr_type char_type =
  {
    &char_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(char)
  };

  return &char_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char(char c)
{
  tgr_value value;

  value.type = tgr_char_type();
  value.value.c = c;
  return value;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_schar_type_get_integer(tgr_value_ptr value)
{
  return value->value.sc;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_schar(left->value.sc * (signed char)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_multiply_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_schar(left->value.sc / (signed char)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_divide_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_schar(left->value.sc + (signed char)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_plus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_schar(left->value.sc - (signed char)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_minus_error(left, right);
  }
}


TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    *(signed char*)(left->value.ptr) = (signed char)tgr_value_get_integer(right);
    return *left;
  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_schar(*(signed char*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_schar_type(void)
{
  static struct tgr_type_vtbl schar_type_vtbl =
  {
    tgr_integer_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_schar_type_get_integer,
    tgr_integer_type_get_bool,
    tgr_integer_type_get_floating,
    tgr_integer_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_integer_type_get_string,
    tgr_integer_type_get_bool_value,
    tgr_integer_type_is_equal,
    tgr_integer_type_is_greater,
    tgr_integer_type_is_greater_or_equal,
    tgr_schar_type_do_multiply,
    tgr_schar_type_do_divide,
    tgr_schar_type_do_plus,
    tgr_schar_type_do_minus,
    tgr_do_assign_error,
    tgr_schar_type_do_ref_assign,
    tgr_integer_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_schar_type_to_rvalue
  };

  static struct tgr_type schar_type =
  {
    &schar_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(signed char)
  };

  return &schar_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar(signed char sc)
{
  tgr_value value;

  value.type = tgr_schar_type();
  value.value.sc = sc;
  return value;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_uchar_type_get_integer(tgr_value_ptr value)
{
  return value->value.uc;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_uchar(left->value.uc * (unsigned char)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_multiply_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_uchar(left->value.uc / (unsigned char)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_divide_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_uchar(left->value.uc + (unsigned char)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_plus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_uchar(left->value.uc - (unsigned char)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_minus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    *(unsigned char*)(left->value.ptr) = (unsigned char)tgr_value_get_integer(right);
    return *left;
  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_uchar(*(unsigned char*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_uchar_type(void)
{
  static struct tgr_type_vtbl uchar_type_vtbl =
  {
    tgr_integer_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_uchar_type_get_integer,
    tgr_integer_type_get_bool,
    tgr_integer_type_get_floating,
    tgr_integer_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_integer_type_get_string,
    tgr_integer_type_get_bool_value,
    tgr_integer_type_is_equal,
    tgr_integer_type_is_greater,
    tgr_integer_type_is_greater_or_equal,
    tgr_uchar_type_do_multiply,
    tgr_uchar_type_do_divide,
    tgr_uchar_type_do_plus,
    tgr_uchar_type_do_minus,
    tgr_do_assign_error,
    tgr_uchar_type_do_ref_assign,
    tgr_integer_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_uchar_type_to_rvalue
  };

  static struct tgr_type uchar_type =
  {
    &uchar_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(unsigned char)
  };

  return &uchar_type;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_wchar_t_type_get_integer(tgr_value_ptr value)
{
  return (TRIGGER_INTEGER)value->value.w;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar(unsigned char uc)
{
  tgr_value value;

  value.type = tgr_uchar_type();
  value.value.uc = uc;
  return value;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_char(left->value.c * (TRIGGER_WCHAR_T)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_multiply_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_char(left->value.c / (TRIGGER_WCHAR_T)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_divide_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_char(left->value.c + (TRIGGER_WCHAR_T)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_plus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_char(left->value.c - (TRIGGER_WCHAR_T)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_minus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    *(TRIGGER_WCHAR_T*)(left->value.ptr) = (TRIGGER_WCHAR_T)tgr_value_get_integer(right);
    return *left;
  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_wchar_t(*(TRIGGER_WCHAR_T*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_wchar_t_type(void)
{
  static struct tgr_type_vtbl wchar_t_type_vtbl =
  {
    tgr_integer_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_wchar_t_type_get_integer,
    tgr_integer_type_get_bool,
    tgr_integer_type_get_floating,
    tgr_integer_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_integer_type_get_string,
    tgr_integer_type_get_bool_value,
    tgr_integer_type_is_equal,
    tgr_integer_type_is_greater,
    tgr_integer_type_is_greater_or_equal,
    tgr_wchar_t_type_do_multiply,
    tgr_wchar_t_type_do_divide,
    tgr_wchar_t_type_do_plus,
    tgr_wchar_t_type_do_minus,
    tgr_do_assign_error,
    tgr_wchar_t_type_do_ref_assign,
    tgr_integer_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_wchar_t_type_to_rvalue
  };

  static struct tgr_type wchar_t_type =
  {
    &wchar_t_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(TRIGGER_WCHAR_T)
  };

  return &wchar_t_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t(TRIGGER_WCHAR_T w)
{
  tgr_value value;

  value.type = tgr_wchar_t_type();
  value.value.w = w;
  return value;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_short_type_get_integer(tgr_value_ptr value)
{
  return value->value.s;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_short(left->value.s * (short)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_multiply_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_short(left->value.s / (short)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_divide_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_short(left->value.s + (short)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_plus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_short(left->value.s - (short)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_minus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    *(short*)(left->value.ptr) = (short)tgr_value_get_integer(right);
    return *left;
  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_short(*(short*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_short_type(void)
{
  static struct tgr_type_vtbl short_type_vtbl =
  {
    tgr_integer_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_short_type_get_integer,
    tgr_integer_type_get_bool,
    tgr_integer_type_get_floating,
    tgr_integer_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_integer_type_get_string,
    tgr_integer_type_get_bool_value,
    tgr_integer_type_is_equal,
    tgr_integer_type_is_greater,
    tgr_integer_type_is_greater_or_equal,
    tgr_short_type_do_multiply,
    tgr_short_type_do_divide,
    tgr_short_type_do_plus,
    tgr_short_type_do_minus,
    tgr_do_assign_error,
    tgr_short_type_do_ref_assign,
    tgr_integer_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_short_type_to_rvalue
  };

  static struct tgr_type short_type =
  {
    &short_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(short)
  };

  return &short_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short(short s)
{
  tgr_value value;
  
  value.type = tgr_short_type();
  value.value.s = s;
  return value;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_ushort_type_get_integer(tgr_value_ptr value)
{
  return value->value.us;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_ushort(left->value.us * (unsigned short)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_multiply_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_ushort(left->value.us / (unsigned short)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_divide_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_ushort(left->value.us + (unsigned short)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_plus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_ushort(left->value.us - (unsigned short)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_minus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    *(unsigned short*)(left->value.ptr) = (unsigned short)tgr_value_get_integer(right);
    return *left;
  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_ushort(*(unsigned short*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_ushort_type(void)
{
  static struct tgr_type_vtbl ushort_type_vtbl =
  {
    tgr_integer_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_ushort_type_get_integer,
    tgr_integer_type_get_bool,
    tgr_integer_type_get_floating,
    tgr_integer_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_integer_type_get_string,
    tgr_integer_type_get_bool_value,
    tgr_integer_type_is_equal,
    tgr_integer_type_is_greater,
    tgr_integer_type_is_greater_or_equal,
    tgr_ushort_type_do_multiply,
    tgr_ushort_type_do_divide,
    tgr_ushort_type_do_plus,
    tgr_ushort_type_do_minus,
    tgr_do_assign_error,
    tgr_ushort_type_do_ref_assign,
    tgr_integer_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_ushort_type_to_rvalue
  };

  static struct tgr_type ushort_type =
  {
    &ushort_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(unsigned short)
  };

  return &ushort_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort(unsigned short us)
{
  tgr_value value;

  value.type = tgr_ushort_type();
  value.value.us = us;
  return value;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_int_type_get_integer(tgr_value_ptr value)
{
  return value->value.i;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_int(left->value.i * (int)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_multiply_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_int(left->value.i / (int)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_divide_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_int(left->value.i + (int)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_plus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_int(left->value.i - (int)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_minus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    *(int*)(left->value.ptr) = (int)tgr_value_get_integer(right);
    return *left;
  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_int(*(int*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_int_type(void)
{
  static struct tgr_type_vtbl int_type_vtbl =
  {
    tgr_integer_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_int_type_get_integer,
    tgr_integer_type_get_bool,
    tgr_integer_type_get_floating,
    tgr_integer_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_integer_type_get_string,
    tgr_integer_type_get_bool_value,
    tgr_integer_type_is_equal,
    tgr_integer_type_is_greater,
    tgr_integer_type_is_greater_or_equal,
    tgr_int_type_do_multiply,
    tgr_int_type_do_divide,
    tgr_int_type_do_plus,
    tgr_int_type_do_minus,
    tgr_do_assign_error,
    tgr_int_type_do_ref_assign,
    tgr_integer_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_int_type_to_rvalue
  };

  static struct tgr_type int_type =
  {
    &int_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(int)
  };

  return &int_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int(int i)
{
  tgr_value value;

  value.type = tgr_int_type();
  value.value.i = i;
  return value;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_uint_type_get_integer(tgr_value_ptr value)
{
  return value->value.ui;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_uint(left->value.ui * (unsigned int)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_multiply_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_uint(left->value.ui / (unsigned int)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_divide_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_uint(left->value.ui + (unsigned int)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_plus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_uint(left->value.ui - (unsigned int)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_minus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    *(unsigned int*)(left->value.ptr) = (unsigned int)tgr_value_get_integer(right);
    return *left;
  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_uint(*(unsigned int*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_uint_type(void)
{
  static struct tgr_type_vtbl uint_type_vtbl =
  {
    tgr_integer_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_uint_type_get_integer,
    tgr_integer_type_get_bool,
    tgr_integer_type_get_floating,
    tgr_integer_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_integer_type_get_string,
    tgr_integer_type_get_bool_value,
    tgr_integer_type_is_equal,
    tgr_integer_type_is_greater,
    tgr_integer_type_is_greater_or_equal,
    tgr_uint_type_do_multiply,
    tgr_uint_type_do_divide,
    tgr_uint_type_do_plus,
    tgr_uint_type_do_minus,
    tgr_do_assign_error,
    tgr_uint_type_do_ref_assign,
    tgr_integer_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_uint_type_to_rvalue
  };

  static struct tgr_type uint_type =
  {
    &uint_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(unsigned int)
  };

  return &uint_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint(unsigned int ui)
{
  tgr_value value;

  value.type = tgr_uint_type();
  value.value.ui = ui;
  return value;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_long_type_get_integer(tgr_value_ptr value)
{
  return value->value.l;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_long(left->value.l * (long)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_multiply_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_long(left->value.l / (long)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_divide_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_long(left->value.l + (long)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_plus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_long(left->value.l - (long)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_minus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    *(long*)(left->value.ptr) = (long)tgr_value_get_integer(right);
    return *left;
  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_long(*(long*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_long_type(void)
{
  static struct tgr_type_vtbl long_type_vtbl =
  {
    tgr_integer_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_long_type_get_integer,
    tgr_integer_type_get_bool,
    tgr_integer_type_get_floating,
    tgr_integer_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_integer_type_get_string,
    tgr_integer_type_get_bool_value,
    tgr_integer_type_is_equal,
    tgr_integer_type_is_greater,
    tgr_integer_type_is_greater_or_equal,
    tgr_long_type_do_multiply,
    tgr_long_type_do_divide,
    tgr_long_type_do_plus,
    tgr_long_type_do_minus,
    tgr_do_assign_error,
    tgr_long_type_do_ref_assign,
    tgr_integer_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_long_type_to_rvalue
  };

  static struct tgr_type long_type =
  {
    &long_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(long)
  };

  return &long_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long(long l)
{
  tgr_value value;

  value.type = tgr_long_type();
  value.value.l = l;
  return value;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_ulong_type_get_integer(tgr_value_ptr value)
{
  return value->value.ul;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_ulong(left->value.ul * (unsigned long)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_multiply_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_ulong(left->value.ul / (unsigned long)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_divide_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_ulong(left->value.ul + (unsigned long)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_plus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_ulong(left->value.ul - (unsigned long)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_minus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    *(unsigned long*)(left->value.ptr) = (unsigned long)tgr_value_get_integer(right);
    return *left;
  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_ulong(*(unsigned long*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_ulong_type(void)
{
  static struct tgr_type_vtbl ulong_type_vtbl =
  {
    tgr_integer_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_ulong_type_get_integer,
    tgr_integer_type_get_bool,
    tgr_integer_type_get_floating,
    tgr_integer_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_integer_type_get_string,
    tgr_integer_type_get_bool_value,
    tgr_integer_type_is_equal,
    tgr_integer_type_is_greater,
    tgr_integer_type_is_greater_or_equal,
    tgr_ulong_type_do_multiply,
    tgr_ulong_type_do_divide,
    tgr_ulong_type_do_plus,
    tgr_ulong_type_do_minus,
    tgr_do_assign_error,
    tgr_ulong_type_do_ref_assign,
    tgr_integer_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_ulong_type_to_rvalue
  };

  static struct tgr_type ulong_type =
  {
    &ulong_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(unsigned long)
  };

  return &ulong_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong(unsigned long ul)
{
  tgr_value value;

  value.type = tgr_ulong_type();
  value.value.ul = ul;
  return value;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_llong_type_get_integer(tgr_value_ptr value)
{
  return value->value.ll;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_llong(left->value.ll * tgr_value_get_integer(right));
  } else {
    return tgr_do_multiply_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_llong(left->value.ll / tgr_value_get_integer(right));
  } else {
    return tgr_do_divide_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_llong(left->value.ll + tgr_value_get_integer(right));
  } else {
    return tgr_do_plus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_llong(left->value.ll - tgr_value_get_integer(right));
  } else {
    return tgr_do_minus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    *(TRIGGER_INTEGER*)(left->value.ptr) = tgr_value_get_integer(right);
    return *left;
  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_llong(*(TRIGGER_INTEGER*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_llong_type(void)
{
  static struct tgr_type_vtbl llong_type_vtbl =
  {
    tgr_integer_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_llong_type_get_integer,
    tgr_integer_type_get_bool,
    tgr_integer_type_get_floating,
    tgr_integer_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_integer_type_get_string,
    tgr_integer_type_get_bool_value,
    tgr_integer_type_is_equal,
    tgr_integer_type_is_greater,
    tgr_integer_type_is_greater_or_equal,
    tgr_llong_type_do_multiply,
    tgr_llong_type_do_divide,
    tgr_llong_type_do_plus,
    tgr_llong_type_do_minus,
    tgr_do_assign_error,
    tgr_llong_type_do_ref_assign,
    tgr_integer_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_llong_type_to_rvalue
  };

  static struct tgr_type llong_type =
  {
    &llong_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(TRIGGER_INTEGER)
  };

  return &llong_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong(TRIGGER_INTEGER ll)
{
  tgr_value value;

  value.type = tgr_llong_type();
  value.value.ll = ll;
  return value;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_ullong_type_get_integer(tgr_value_ptr value)
{
  return (TRIGGER_INTEGER)value->value.ull;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_ullong(left->value.ull * (TRIGGER_UINTEGER)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_multiply_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_ullong(left->value.ull / (TRIGGER_UINTEGER)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_divide_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_ullong(left->value.ull + (TRIGGER_UINTEGER)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_plus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    return tgr_ullong(left->value.ull - (TRIGGER_UINTEGER)(tgr_value_get_integer(right)));
  } else {
    return tgr_do_minus_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_integer(right) || tgr_value_is_floating(right)) {
    *(TRIGGER_UINTEGER*)(left->value.ptr) = (TRIGGER_UINTEGER)tgr_value_get_integer(right);
    return *left;
  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_ullong(*(TRIGGER_UINTEGER*)ref->value.ptr);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_ullong_type(void)
{
  static struct tgr_type_vtbl ullong_type_vtbl =
  {
    tgr_integer_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_ullong_type_get_integer,
    tgr_integer_type_get_bool,
    tgr_integer_type_get_floating,
    tgr_integer_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_integer_type_get_string,
    tgr_integer_type_get_bool_value,
    tgr_integer_type_is_equal,
    tgr_integer_type_is_greater,
    tgr_integer_type_is_greater_or_equal,
    tgr_ullong_type_do_multiply,
    tgr_ullong_type_do_divide,
    tgr_ullong_type_do_plus,
    tgr_ullong_type_do_minus,
    tgr_do_assign_error,
    tgr_ullong_type_do_ref_assign,
    tgr_integer_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_ullong_type_to_rvalue
  };

  static struct tgr_type ullong_type =
  {
    &ullong_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/(unsigned int)sizeof(TRIGGER_UINTEGER)
  };

  return &ullong_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong(TRIGGER_UINTEGER ull)
{
  tgr_value value;

  value.type = tgr_ullong_type();
  value.value.ull = ull;
  return value;
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_integer_type(unsigned int size, TRIGGER_BOOLEAN sign)
{
    if (size == tgr_char_type()->size) {
        return sign ? tgr_char_type() : tgr_uchar_type();
    } else if (size == tgr_short_type()->size) {
        return sign ? tgr_short_type() : tgr_ushort_type();
    } else if (size == tgr_int_type()->size) {
        return sign ? tgr_int_type() : tgr_uint_type();
    } else if (size == tgr_long_type()->size) {
        return sign ? tgr_long_type() : tgr_ulong_type();
    } else if (size == tgr_llong_type()->size) {
        return sign ? tgr_llong_type() : tgr_ullong_type();
    } else {
        return tgr_error_type();
    }
}


/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_integer_type_h__ */

