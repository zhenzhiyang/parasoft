/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_ptr_type_h__
#define __trigger_c_ptr_type_h__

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
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ptr_type_is_pointer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ptr_type_get_bool(tgr_value_ptr value);

TRIGGER_DECL
void* TRIGGER_CDECL tgr_ptr_type_get_pointer(tgr_value_ptr value);

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_ptr_type_get_string(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_get_bool_value(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_is_equal(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_is_greater(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_is_greater_or_equal(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_do_not(tgr_value_ptr operand);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_get_field(tgr_value_ptr obj, tgr_value_ptr field_name);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_do_at(tgr_value_ptr arr, tgr_value_ptr idx);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_ptr_type(tgr_type_ptr sub_type);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_void_ptr(const volatile void* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_ptr(const volatile char* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_ptr(const volatile signed char* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_ptr(const volatile unsigned char* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_ptr(const volatile TRIGGER_WCHAR_T* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_ptr(const volatile short* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_ptr(const volatile unsigned short* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_ptr(const volatile int* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_ptr(const volatile unsigned int* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_ptr(const volatile long* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_ptr(const volatile unsigned long* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_ptr(const volatile TRIGGER_INTEGER* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_ptr(const volatile TRIGGER_UINTEGER* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_float_ptr(const volatile float* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_double_ptr(const volatile double* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ldouble_ptr(const volatile TRIGGER_FLOATING* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_function_ptr(const volatile tgr_func_ptr* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_ref(const volatile char* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_ref(const volatile signed char* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_ref(const volatile unsigned char* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_ref(const volatile TRIGGER_WCHAR_T* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_ref(const volatile short* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_ref(const volatile unsigned short* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_ref(const volatile int* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_ref(const volatile unsigned int* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_ref(const volatile long* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_ref(const volatile unsigned long* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_ref(const volatile TRIGGER_INTEGER* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_ref(const volatile TRIGGER_UINTEGER* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_float_ref(const volatile float* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_double_ref(const volatile double* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ldouble_ref(const volatile TRIGGER_FLOATING* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_void_ptr_ref(const volatile void* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func_ptr_ref(const volatile void* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_ref(const volatile void* ptr, tgr_type_ptr pointed_type);

#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ptr_type_is_pointer(tgr_value_ptr value)
{ 
  return TRIGGER_TRUE; 
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_ptr_type_get_bool(tgr_value_ptr value)
{
  return value->value.ptr != 0;
}

TRIGGER_DECL
void* TRIGGER_CDECL tgr_ptr_type_get_pointer(tgr_value_ptr value)
{
  return (void*)value->value.ptr; 
}

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_ptr_type_get_string(tgr_value_ptr value)
{
  if (value->type->sub_type == tgr_char_type()) {
    return (const char*)value->value.ptr;
  } else {
    return "<ptr>";
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_get_bool_value(tgr_value_ptr value)
{
  return tgr_boolean(value->value.ptr != 0);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_is_equal(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_pointer(right) || 
      tgr_value_is_integer(right) ||
      tgr_value_is_func_pointer(right))
  {
    return tgr_boolean(left->value.ptr == tgr_value_get_pointer(right));
    
  } else {
    return tgr_is_equal_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_is_greater(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_pointer(right) || 
      tgr_value_is_integer(right) ||
      tgr_value_is_func_pointer(right))
  {
    return tgr_boolean(left->value.ptr > tgr_value_get_pointer(right));
    
  } else {
    return tgr_is_greater_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_is_greater_or_equal(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_pointer(right) || 
      tgr_value_is_integer(right) ||
      tgr_value_is_func_pointer(right))
  {
    return tgr_boolean(left->value.ptr >= tgr_value_get_pointer(right));

  } else {
    return tgr_is_greater_or_equal_error(left, right);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_do_ref_assign(tgr_value_ptr left, tgr_value_ptr right)
{
  if (tgr_value_is_pointer(right) || 
      tgr_value_is_integer(right) ||
      tgr_value_is_func_pointer(right))
  {
    *(void**)(left->value.ptr) = tgr_value_get_pointer(right);
    return *left;

  } else {
    return tgr_do_ref_assign_error(left, right);
  }
}
TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_do_not(tgr_value_ptr operand)
{
  return tgr_boolean(!operand->value.ptr);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_get_field(tgr_value_ptr obj, tgr_value_ptr field_name)
{
  if (obj->type->sub_type->size) {
    tgr_value zero = tgr_int(0);
    tgr_value pointed = tgr_value_do_at(obj, &zero);
  
    return tgr_value_get_field(&pointed, field_name);
  
  } else {
    return tgr_get_field_error(obj, field_name);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_type_do_at(tgr_value_ptr arr, tgr_value_ptr idx)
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
tgr_value TRIGGER_CDECL tgr_ptr_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_object(*(void**)ref->value.ptr, ref->type->sub_type);
}

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_ptr_type(tgr_type_ptr sub_type)
{
  static struct tgr_type_vtbl ptr_type_vtbl =
  {
    tgr_type_is_integer,
    tgr_type_is_floating,
    tgr_ptr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_type_get_integer,
    tgr_ptr_type_get_bool,
    tgr_type_get_floating,
    tgr_ptr_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_ptr_type_get_string,
    tgr_ptr_type_get_bool_value,
    tgr_ptr_type_is_equal,
    tgr_ptr_type_is_greater,
    tgr_ptr_type_is_greater_or_equal,
    tgr_do_multiply_error,
    tgr_do_divide_error,
    tgr_do_plus_error,
    tgr_do_minus_error,
    tgr_do_assign_error,
    tgr_ptr_type_do_ref_assign,
    tgr_ptr_type_do_not,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_ptr_type_get_field,
    tgr_ptr_type_do_at,
    tgr_ptr_type_to_rvalue
  };

  if (!sub_type->ptr_type) {
    tgr_type_ptr ptr_type = tgr_type_create(&ptr_type_vtbl);
    ptr_type->size = (unsigned int)sizeof(void*);
    
    ptr_type->sub_type = sub_type;
    sub_type->ptr_type = ptr_type;
  }

  return sub_type->ptr_type;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_void_ptr(const volatile void* ptr)
{
  tgr_value value;
  
  value.type = tgr_ptr_type(tgr_void_type());
  value.value.ptr = ptr;
  return value;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_ptr(const volatile char* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_char_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_ptr(const volatile signed char* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_schar_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_ptr(const volatile unsigned char* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_uchar_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_ptr(const volatile TRIGGER_WCHAR_T* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_wchar_t_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_ptr(const volatile short* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_short_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_ptr(const volatile unsigned short* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_ushort_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_ptr(const volatile int* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_int_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_ptr(const volatile unsigned int* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_uint_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_ptr(const volatile long* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_long_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_ptr(const volatile unsigned long* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_ulong_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_ptr(const volatile TRIGGER_INTEGER* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_llong_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_ptr(const volatile TRIGGER_UINTEGER* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_ullong_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_float_ptr(const volatile float* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_float_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_double_ptr(const volatile double* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_double_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ldouble_ptr(const volatile TRIGGER_FLOATING* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_ldouble_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_function_ptr(const volatile tgr_func_ptr* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_func_ptr_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_char_ref(const volatile char* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_char_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_schar_ref(const volatile signed char* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_schar_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uchar_ref(const volatile unsigned char* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_uchar_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_wchar_t_ref(const volatile TRIGGER_WCHAR_T* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_wchar_t_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_short_ref(const volatile short* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_short_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ushort_ref(const volatile unsigned short* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_ushort_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_int_ref(const volatile int* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_int_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_uint_ref(const volatile unsigned int* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_uint_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_long_ref(const volatile long* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_long_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ulong_ref(const volatile unsigned long* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_ulong_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_llong_ref(const volatile TRIGGER_INTEGER* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_llong_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ullong_ref(const volatile TRIGGER_UINTEGER* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_ullong_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_float_ref(const volatile float* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_float_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_double_ref(const volatile double* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_double_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ldouble_ref(const volatile TRIGGER_FLOATING* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_ldouble_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_void_ptr_ref(const volatile void* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_ptr_type(tgr_void_type()));
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_func_ptr_ref(const volatile void* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_func_ptr_type());
  v.value.ptr = ptr;
  return v;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_ptr_ref(const volatile void* ptr, tgr_type_ptr pointed_type)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_ptr_type(pointed_type));
  v.value.ptr = ptr;
  return v;
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#define tgr_object_ptr_ref tgr_ptr_ref

#endif /* __trigger_c_ptr_type_h__ */
