/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_cpp_RValue_h__
#define __trigger_cpp_RValue_h__

#include <trigger/cpp/LValue.h>

TRIGGER_NAMESPACE_START

class RValue : public Value
{
public:
  RValue(Value value) : Value(value)
  {
  }

  RValue(tgr_value value) : Value(value)
  {
  }

  RValue(bool value) : Value(tgr_bool(value))
  {
  }

  RValue(char value) : Value(tgr_char(value))
  {
  }

  RValue(unsigned char value) : Value(tgr_uchar(value))
  {
  }

  RValue(signed char value) :Value(tgr_schar(value))
  {
  }

  RValue(short value) : Value(tgr_short(value))
  {
  }

  RValue(unsigned short value) : Value(tgr_ushort(value))
  {
  }

  RValue(int value) : Value(tgr_int(value))
  {
  }

  RValue(unsigned int value) : Value(tgr_uint(value))
  {
  }

  RValue(long value) : Value(tgr_long(value))
  {
  }

  RValue(unsigned long value) : Value(tgr_ulong(value))
  {
  }

#if TRIGGER_HAS_LONG_LONG
  RValue(long long value) : Value(tgr_llong(value))
  {
  }

  RValue(unsigned long long value) : Value(tgr_ullong(value))
  {
  }
#endif /* TRIGGER_HAS_LONG_LONG */

  RValue(float value) : Value(tgr_float(value))
  {
  }

#if TRIGGER_FLOAT_AND_DOUBLE_ARE_DISTINCT
  RValue(double value) : Value(tgr_double(value))
  {
  }
#endif /* TRIGGER_FLOAT_AND_DOUBLE_ARE_DISTINCT */

#if TRIGGER_HAS_LONG_DOUBLE
  RValue(long double value) : Value(tgr_ldouble(value))
  {
  }
#endif /* TRIGGER_HAS_LONG_DOUBLE */

  RValue(const volatile void* value) : Value(tgr_void_ptr(value))
  {
  }

  RValue(const volatile bool* value) : Value(tgr_bool_ptr(value))
  {
  }
  
  RValue(const volatile char* value) : Value(tgr_char_ptr(value))
  {
  }

  RValue(const volatile unsigned char* value) : Value(tgr_uchar_ptr(value))
  {
  }

  RValue(const volatile signed char* value) : Value(tgr_schar_ptr(value))
  {
  }

  RValue(const volatile short* value) : Value(tgr_short_ptr(value))
  {
  }

  RValue(const volatile unsigned short* value) : Value(tgr_ushort_ptr(value))
  {
  }

  RValue(const volatile int* value) : Value(tgr_int_ptr(value))
  {
  }

  RValue(const volatile unsigned int* value) : Value(tgr_uint_ptr(value))
  {
  }

  RValue(const volatile long* value) : Value(tgr_long_ptr(value))
  {
  }

  RValue(const volatile unsigned long* value) : Value(tgr_ulong_ptr(value))
  {
  }

#if TRIGGER_HAS_LONG_LONG
  RValue(const volatile long long* value) : Value(tgr_llong_ptr(value))
  {
  }

  RValue(const volatile unsigned long long* value) : Value(tgr_ullong_ptr(value))
  {
  }
#endif /* TRIGGER_HAS_LONG_LONG */

  RValue(const volatile float* value) : Value(tgr_float_ptr(value))
  {
  }

#if TRIGGER_FLOAT_AND_DOUBLE_ARE_DISTINCT
  RValue(const volatile double* value) : Value(tgr_double_ptr(value))
  {
  }
#endif /* TRIGGER_FLOAT_AND_DOUBLE_ARE_DISTINCT */

#if TRIGGER_HAS_LONG_DOUBLE
  RValue(const volatile long double* value) : Value(tgr_ldouble_ptr(value))
  {
  }
#endif /* TRIGGER_HAS_LONG_DOUBLE */

  RValue(tgr_func_ptr func) : Value(tgr_func(func))
  {
  }

  RValue(const volatile void* obj, tgr_type_ptr type) : Value(tgr_object(obj, type))
  {
  }

  RValue(LValue& value) : Value(value)
  {
  }
};

#define TgrFunc(VALUE) ((TRIGGER_NAMESPACE::FuncPtr)VALUE)

TRIGGER_NAMESPACE_END

#endif /* __trigger_cpp_RValue_h__ */

