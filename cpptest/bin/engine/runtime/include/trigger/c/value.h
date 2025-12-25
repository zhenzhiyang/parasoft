/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_value_h__
#define __trigger_c_value_h__

#include <trigger/c/type.h>

TRIGGER_EXTERN_C_START

struct tgr_error_wrapper
{
  int kind;
  TRIGGER_BOOLEAN reported;
};

struct tgr_position_wrapper
{
  const char* file;
  unsigned line;
};

struct tgr_value_s
{
  union {
    TRIGGER_BOOLEAN b;
    char c;
    unsigned char uc;
    signed char sc;
    TRIGGER_WCHAR_T w;
    short s;
    unsigned short us;
    int i;
    unsigned int ui;
    long l;
    unsigned long ul;
    TRIGGER_INTEGER ll;
    TRIGGER_UINTEGER ull;
    float f;
    double d;
    TRIGGER_FLOATING ld;
    const volatile void* ptr;
    tgr_func_ptr func;
    struct tgr_error_wrapper err;
    struct tgr_position_wrapper pos;
  } value;

  tgr_type_ptr type;
};


TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_integer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_floating(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_pointer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_func_pointer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_object(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_void(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_error(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_value_get_integer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_get_bool(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_FLOATING TRIGGER_CDECL tgr_value_get_floating(tgr_value_ptr value);

TRIGGER_DECL
void* TRIGGER_CDECL tgr_value_get_pointer(tgr_value_ptr value);

TRIGGER_DECL
tgr_func_ptr TRIGGER_CDECL tgr_value_get_func_pointer(tgr_value_ptr value);

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_value_get_string(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_get_bool_value(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_not(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_inc(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_dec(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_is_equal(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_is_not_equal(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_is_greater(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_is_greater_or_equal(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_is_less(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_is_less_or_equal(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_multiply(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_divide(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_plus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_minus(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_get_field(tgr_value_ptr obj, tgr_value_ptr field_name);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_at(tgr_value_ptr arr, tgr_value_ptr index);

#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_integer(tgr_value_ptr value)
{
  return value->type->vtbl->is_integer(value);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_floating(tgr_value_ptr value)
{
  return value->type->vtbl->is_floating(value);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_pointer(tgr_value_ptr value)
{
  return value->type->vtbl->is_pointer(value);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_func_pointer(tgr_value_ptr value)
{
  return value->type->vtbl->is_func_pointer(value);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_object(tgr_value_ptr value)
{
  return value->type->vtbl->is_object(value);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_void(tgr_value_ptr value)
{
  return value->type->vtbl->is_void(value);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_is_error(tgr_value_ptr value)
{
  return value->type->vtbl->is_error(value);
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_value_get_integer(tgr_value_ptr value)
{
  return value->type->vtbl->get_integer(value);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_value_get_bool(tgr_value_ptr value)
{
  return value->type->vtbl->get_bool(value);
}

TRIGGER_DECL
TRIGGER_FLOATING TRIGGER_CDECL tgr_value_get_floating(tgr_value_ptr value)
{
  return value->type->vtbl->get_floating(value);
}

TRIGGER_DECL
void* TRIGGER_CDECL tgr_value_get_pointer(tgr_value_ptr value)
{
  return value->type->vtbl->get_pointer(value);
}

TRIGGER_DECL
tgr_func_ptr TRIGGER_CDECL tgr_value_get_func_pointer(tgr_value_ptr value)
{
  return value->type->vtbl->get_func_pointer(value);
}

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_value_get_string(tgr_value_ptr value)
{
  return value->type->vtbl->get_string(value);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_get_bool_value(tgr_value_ptr value)
{
  return value->type->vtbl->get_bool_value(value);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_not(tgr_value_ptr value)
{
  return value->type->vtbl->do_not(value);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_inc(tgr_value_ptr value)
{
  return value->type->vtbl->do_inc(value);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_dec(tgr_value_ptr value)
{
  return value->type->vtbl->do_dec(value);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_is_equal(tgr_value_ptr left, tgr_value_ptr right)
{
  return left->type->vtbl->is_equal(left, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_is_not_equal(tgr_value_ptr left, tgr_value_ptr right)
{
  tgr_value is_equal_result = left->type->vtbl->is_equal(left, right);
  return tgr_value_do_not(&is_equal_result);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_is_greater(tgr_value_ptr left, tgr_value_ptr right)
{
  return left->type->vtbl->is_greater(left, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_is_greater_or_equal(tgr_value_ptr left, tgr_value_ptr right)
{
  return left->type->vtbl->is_greater_or_equal(left, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_is_less(tgr_value_ptr left, tgr_value_ptr right)
{
  return tgr_value_is_greater(right, left);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_is_less_or_equal(tgr_value_ptr left, tgr_value_ptr right)
{
  return tgr_value_is_greater_or_equal(right, left);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_multiply(tgr_value_ptr left, tgr_value_ptr right)
{
  return left->type->vtbl->multiply(left, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_divide(tgr_value_ptr left, tgr_value_ptr right)
{
  return left->type->vtbl->divide(left, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_plus(tgr_value_ptr left, tgr_value_ptr right)
{
  return left->type->vtbl->plus(left, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_minus(tgr_value_ptr left, tgr_value_ptr right)
{
  return left->type->vtbl->minus(left, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  return left->type->vtbl->do_assign(left, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  return left->type->vtbl->do_ref_assign(left, right);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_get_field(tgr_value_ptr obj, tgr_value_ptr field_name)
{
  return obj->type->vtbl->get_field(obj, field_name);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_value_do_at(tgr_value_ptr arr, tgr_value_ptr index)
{
  return arr->type->vtbl->do_at(arr, index);
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_value_h__ */
