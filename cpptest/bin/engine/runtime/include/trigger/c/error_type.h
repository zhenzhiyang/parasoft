/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_error_type_h__
#define __trigger_c_error_type_h__

#include <trigger/c/value.h>
#include <trigger/c/type.h>

TRIGGER_EXTERN_C_START

typedef enum tgr_error_kind
{
  c_tgr_error_unknown,
  c_tgr_error_missing_right_paren,
  c_tgr_error_expected_bool_expression,
  c_tgr_error_wrong_equal_arguments,
  c_tgr_error_wrong_relational_arguments,
  c_tgr_error_wrong_multiply_arguments,
  c_tgr_error_wrong_divide_arguments,
  c_tgr_error_wrong_plus_arguments,
  c_tgr_error_wrong_minus_arguments,
  c_tgr_error_assign_to_rvalue,
  c_tgr_error_wrong_get_field_argument,
  c_tgr_error_wrong_at_argument,
  c_tgr_error_wrong_at_index_type,
  c_tgr_error_assign_incompatible_types,
  c_tgr_error_wrong_not_argument,
  c_tgr_error_wrong_inc_argument,
  c_tgr_error_wrong_dec_argument,
  c_tgr_error_unexpected_end_of_tokens,
  c_tgr_error_expected_an_expression,
  c_tgr_error_wrong_arg_name,
  c_tgr_error_null_func_ptr,
  c_tgr_error_deprecated_assert
} tgr_error_kind;


TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_error_type_is_error(tgr_value_ptr value);

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_error_type_get_string(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_get_bool_value(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_is_equal(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_is_greater(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_is_greater_or_equal(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_not( tgr_value_ptr operand);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_inc(tgr_value_ptr operand);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_dec(tgr_value_ptr operand);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_get_field(tgr_value_ptr obj, tgr_value_ptr field_name);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_at(tgr_value_ptr arr, tgr_value_ptr idx);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_error_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error(tgr_error_kind kind);



TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_get_bool_value_error(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_is_equal_error(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_is_greater_error(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_is_greater_or_equal_error(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_multiply_error(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_divide_error(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_plus_error(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_minus_error(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_assign_error(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_ref_assign_error(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_not_error(tgr_value_ptr operand);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_inc_error(tgr_value_ptr operand);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_dec_error(tgr_value_ptr operand);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_get_field_error(tgr_value_ptr obj, tgr_value_ptr field_name);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_at_error(tgr_value_ptr arr, tgr_value_ptr idx);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_to_rvalue_error(tgr_value_ptr ref);

#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_error_type_is_error(tgr_value_ptr value)
{ 
  return TRIGGER_TRUE;
}

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_error_type_get_string(tgr_value_ptr value)
{
  return "<error>";
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_get_bool_value(tgr_value_ptr value)
{
  return *value;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_is_equal(tgr_value_ptr left, tgr_value_ptr right)
{
  return *left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_is_greater(tgr_value_ptr left, tgr_value_ptr right)
{
  return *left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_is_greater_or_equal(tgr_value_ptr left, tgr_value_ptr right)
{
  return *left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  return *left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  return *left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  return *left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  return *left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  return *left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  return *left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_not( tgr_value_ptr operand)
{
  return *operand;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_inc(tgr_value_ptr operand)
{
  return *operand;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_dec(tgr_value_ptr operand)
{
  return *operand;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_get_field(tgr_value_ptr obj, tgr_value_ptr field_name)
{
  return *obj;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_do_at(tgr_value_ptr arr, tgr_value_ptr idx)
{
  return *arr;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_to_rvalue_error(ref);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_error_type(void)
{
  static struct tgr_type_vtbl error_type_vtbl =
  {
    tgr_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_error_type_is_error,
    tgr_type_get_integer,
    tgr_type_get_bool,
    tgr_type_get_floating,
    tgr_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_error_type_get_string,
    tgr_error_type_get_bool_value,
    tgr_error_type_is_equal,
    tgr_error_type_is_greater,
    tgr_error_type_is_greater_or_equal,
    tgr_error_type_do_multiply,
    tgr_error_type_do_divide,
    tgr_error_type_do_plus,
    tgr_error_type_do_minus,
    tgr_error_type_do_assign,
    tgr_error_type_do_ref_assign,
    tgr_error_type_do_not,
    tgr_error_type_do_inc,
    tgr_error_type_do_dec,
    tgr_error_type_get_field,
    tgr_error_type_do_at,
    tgr_error_type_to_rvalue
  };

  static struct tgr_type error_type =
  {
    &error_type_vtbl,
    /*sub_type=*/0,
    /*ptr_type=*/0,
    /*ref_type=*/0,
    /*array_type=*/0,
    /*next_type=*/0,
    /*size=*/0
  };

  return &error_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_error(tgr_error_kind kind)
{
  tgr_value value;

  value.type = tgr_error_type();
  value.value.err.kind = (int)kind;
  value.value.err.reported = TRIGGER_FALSE;
  return value;
}


TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_get_bool_value_error(tgr_value_ptr value)
{
  return tgr_error(c_tgr_error_expected_bool_expression);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_is_equal_error(tgr_value_ptr left, tgr_value_ptr right)
{
  return tgr_error(c_tgr_error_wrong_equal_arguments);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_is_greater_error(tgr_value_ptr left, tgr_value_ptr right)
{
  return tgr_error(c_tgr_error_wrong_relational_arguments);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_is_greater_or_equal_error(tgr_value_ptr left, tgr_value_ptr right)
{
  return tgr_error(c_tgr_error_wrong_relational_arguments);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_multiply_error(tgr_value_ptr left, tgr_value_ptr right)
{
  return tgr_error(c_tgr_error_wrong_multiply_arguments);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_divide_error(tgr_value_ptr left, tgr_value_ptr right)
{
  return tgr_error(c_tgr_error_wrong_divide_arguments);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_plus_error(tgr_value_ptr left, tgr_value_ptr right)
{
  return tgr_error(c_tgr_error_wrong_plus_arguments);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_minus_error(tgr_value_ptr left, tgr_value_ptr right)
{
  return tgr_error(c_tgr_error_wrong_minus_arguments);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_assign_error(tgr_value_ptr left, tgr_value_ptr right)
{
  return tgr_error(c_tgr_error_assign_to_rvalue);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_ref_assign_error(tgr_value_ptr left, tgr_value_ptr right)
{
  return tgr_error(c_tgr_error_assign_incompatible_types);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_not_error(tgr_value_ptr operand)
{
  return tgr_error(c_tgr_error_wrong_not_argument);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_inc_error(tgr_value_ptr operand)
{
  return tgr_error(c_tgr_error_wrong_inc_argument);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_dec_error(tgr_value_ptr operand)
{
  return tgr_error(c_tgr_error_wrong_dec_argument);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_get_field_error(tgr_value_ptr obj, tgr_value_ptr field_name)
{
  return tgr_error(c_tgr_error_wrong_get_field_argument);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_do_at_error(tgr_value_ptr arr, tgr_value_ptr idx)
{
  return tgr_error(c_tgr_error_wrong_at_argument);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_to_rvalue_error(tgr_value_ptr ref)
{
  return tgr_error(c_tgr_error_unknown);
}


/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_error_type_h__ */
