/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_cpp_LValue_h__
#define __trigger_cpp_LValue_h__

#include <trigger/cpp/Value.h>
#include <trigger/cpp/BoolType.h>


TRIGGER_NAMESPACE_START

class LValue : public Value
{
public:
  LValue(const volatile bool* ptr) : Value(tgr_bool_ref(ptr))
  {
  }

  LValue(const volatile char* ptr) : Value(tgr_char_ref(ptr))
  {
  }

  LValue(const volatile unsigned char* ptr) : Value(tgr_uchar_ref(ptr))
  {
  }

  LValue(const volatile signed char* ptr) : Value(tgr_schar_ref(ptr))
  {
  }

  LValue(const volatile short* ptr) : Value(tgr_short_ref(ptr))
  {
  }

  LValue(const volatile unsigned short* ptr) : Value(tgr_ushort_ref(ptr))
  {
  }

  LValue(const volatile int* ptr) : Value(tgr_int_ref(ptr))
  {
  }

  LValue(const volatile unsigned int* ptr) : Value(tgr_uint_ref(ptr))
  {
  }

  LValue(const volatile long* ptr) : Value(tgr_long_ref(ptr))
  {
  }

  LValue(const unsigned long* ptr) : Value(tgr_ulong_ref(ptr))
  {
  }

#if TRIGGER_HAS_LONG_LONG
  LValue(const volatile long long* ptr) : Value(tgr_llong_ref(ptr))
  {
  }

  LValue(const volatile unsigned long long* ptr) : Value(tgr_ullong_ref(ptr))
  {
  }
#endif /* TRIGGER_HAS_LONG_LONG */

  LValue(const volatile float* ptr) : Value(tgr_float_ref(ptr))
  {
  }

#if TRIGGER_FLOAT_AND_DOUBLE_ARE_DISTINCT
  LValue(const volatile double* ptr) : Value(tgr_double_ref(ptr))
  {
  }
#endif /* TRIGGER_FLOAT_AND_DOUBLE_ARE_DISTINCT */

#if TRIGGER_HAS_LONG_DOUBLE
  LValue(const volatile long double* ptr) : Value(tgr_ldouble_ref(ptr))
  {
  }
#endif /* TRIGGER_HAS_LONG_DOUBLE */

  LValue(const volatile void* ptr) : Value(tgr_void_ptr_ref(ptr))
  {
  }
};


#define ByRef(VALUE) TRIGGER_NAMESPACE::LValue(&(VALUE))

TRIGGER_NAMESPACE_END

#endif /* __trigger_cpp_LValue_h__ */
