/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __trigger_cpp_Code_h__
#define __trigger_cpp_Code_h__

#include <trigger/c/code.h>
#include <trigger/c/manager.h>

#include <trigger/cpp/RValue.h>

TRIGGER_NAMESPACE_START

class CodeHelper
{
public:

  CodeHelper(tgr_code_ptr code)
    : mCode(code)
  {
  }

  CodeHelper& Assert(const char* message)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_assert, tgr_char_ptr(message));
    return *this;
  }

  CodeHelper& Fail(const char* message)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_fail, tgr_char_ptr(message));
    return *this;
  }

  CodeHelper& Report(const char* message)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_report, tgr_char_ptr(message));
    return *this;
  }

  CodeHelper& ArgByExpr()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_arg);
    return *this;
  }

  CodeHelper& Arg(const char *argName)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_arg, tgr_char_ptr(argName));
    return *this;
  }

  CodeHelper& FieldByExpr()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_field);
    return *this;
   }

  CodeHelper& Field(const char *fieldName)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_field, tgr_char_ptr(fieldName));
    return *this;
  }
  
  CodeHelper& If()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_if);
    return *this;
  }

  CodeHelper& Else()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_else);
    return *this;
  }

  CodeHelper& Assign()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_assign);
    return *this;
  }

  CodeHelper& Assign(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_assign, value);
    return *this;
  }

  CodeHelper& Or()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_or);
    return *this;
  }

  CodeHelper& Or(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_or, value);
    return *this;
  }

  CodeHelper& And()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_and);
    return *this;
  }
  
  CodeHelper& And(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_and, value);
    return *this;
  }

  CodeHelper& Equal()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_equal);
    return *this;
  }
  
  CodeHelper& Equal(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_equal, value);
    return *this;
  }

  CodeHelper& NotEqual()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_not_equal);
    return *this;
  }
   
  CodeHelper& NotEqual(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_not_equal, value);
    return *this;
  }

  CodeHelper& Greater()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_greater);

    return *this;
  }
  
  CodeHelper& Greater(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_greater, value);
    return *this;
  }

  CodeHelper& GreaterOrEqual()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_greater_or_equal);
    return *this;
  }
  
  CodeHelper& GreaterOrEqual(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_greater_or_equal, value);
    return *this;
  }

  CodeHelper& Less()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_less);
    return *this;
  }
  
  CodeHelper& Less(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_less, value);
    return *this;
  }

  CodeHelper& LessOrEqual()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_less_or_equal);
    return *this;
  }
  
  CodeHelper& LessOrEqual(RValue value)  
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_less_or_equal, value);
    return *this;
  }

  CodeHelper& Multiply()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_multiply);
    return *this;
  }
  
  CodeHelper& Multiply(RValue value)  
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_multiply, value);
    return *this;
  }

  CodeHelper& Divide()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_divide);
    return *this;
  }
  
  CodeHelper& Divide(RValue value)  
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_divide, value);
    return *this;
  }

  CodeHelper& Plus()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_plus);
    return *this;
  }
  
  CodeHelper& Plus(RValue value)  
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_plus, value);
    return *this;
  }

  CodeHelper& Minus()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_minus);
    return *this;
  }
  
  CodeHelper& Minus(RValue value)  
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_minus, value);
    return *this;
  }

  CodeHelper& Not()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_not);
    return *this;
  }

  CodeHelper& At()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_at);
    return *this;
  }
   
  CodeHelper& At(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_at, value);
    return *this;
  }

  CodeHelper& Inc()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_inc);
    return *this;
  }
   
  CodeHelper& Inc(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_inc, value);
    return *this;
  }

  CodeHelper& Dec()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_dec);
    return *this;
  }
   
  CodeHelper& Dec(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_dec, value);
    return *this;
  }

  CodeHelper& Value(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, value);
    return *this;
  }

  CodeHelper& LP()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_left_paren);
    return *this;
  }
  
  CodeHelper& RP()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_right_paren);
    return *this;
  }
 
  CodeHelper& RunId()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_run_id);
    return *this;
  }


  CodeHelper& Execute(tgr_external_func_ptr function)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_execute, Func_c(function));
    return *this;
  }

  CodeHelper& WithArg(const char* name)
  { 
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_with_arg, tgr_char_ptr(name));
    return *this;
  }

  CodeHelper& WithArg(const char* name, RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_with_arg, tgr_char_ptr(name));
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, value);
    return *this;
  }
  
  CodeHelper& Return()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_return);
    return *this;
  }
   
  CodeHelper& Return(RValue value)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_return, value);
    return *this;
  }

  CodeHelper& LB()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_left_brace);
    return *this;
  }
  
  CodeHelper& RB()
  {
    tgr_code_add_instruction(mCode, c_tgr_instruction_right_brace);
    return *this;
  }
  
  CodeHelper& FileLine(const char* file, unsigned line)
  { 
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_line_directive, tgr_pos(file, line));
    return *this;
  }
  
  CodeHelper& Line(unsigned line)
  {
    return FileLine(0, line);
  }

  CodeHelper& Char(char c)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_char(c));
    return *this;
  }

  CodeHelper& SChar(signed char sc)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_schar(sc));
    return *this;
  }

  CodeHelper& UChar(unsigned char uc)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_uchar(uc));
    return *this;
  }

  CodeHelper& WChar(TRIGGER_WCHAR_T w)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_wchar_t(w));
    return *this;
  }

  CodeHelper& Short(short s)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_short(s));
    return *this;
  }

  CodeHelper& UShort(unsigned short us)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_ushort(us));
    return *this;
  }

  CodeHelper& Int(int i)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_int(i));
    return *this;
  }

  CodeHelper& UInt(unsigned int ui)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_uint(ui));
    return *this;
  }

  CodeHelper& Long(long l)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_long(l));
    return *this;
  }

  CodeHelper& ULong(unsigned long ul)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_ulong(ul));
    return *this;
  }

  CodeHelper& LLong(TRIGGER_INTEGER ll)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_llong(ll));
    return *this;
  }

  CodeHelper& ULLong(TRIGGER_UINTEGER ull)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_ullong(ull));
    return *this;
  }

  CodeHelper& Float(float f)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_float(f));
    return *this;
  }

  CodeHelper& Double(double d)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_double(d));
    return *this;
  }

  CodeHelper& LDouble(TRIGGER_FLOATING ld)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_ldouble(ld));
    return *this;
  }
  
  CodeHelper& Func(tgr_func_ptr func)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_func(func));
    return *this;
  }

  CodeHelper& VoidPtr(const void* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_void_ptr(ptr));
    return *this;
  }

  CodeHelper& CharPtr(const volatile char* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_char_ptr(ptr));
    return *this;
  }

  CodeHelper& SCharPtr(const volatile signed char* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_schar_ptr(ptr));
    return *this;
  }
 
  CodeHelper& UCharPtr(const volatile unsigned char* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_uchar_ptr(ptr));
    return *this;
  }

  CodeHelper& WCharPtr(const volatile TRIGGER_WCHAR_T* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_wchar_t_ptr(ptr));
    return *this;
  }

  CodeHelper& ShortPtr(const volatile short* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_short_ptr(ptr));
    return *this;
  }

  CodeHelper& UShortPtr(const volatile unsigned short* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_ushort_ptr(ptr));
    return *this;
  }

  CodeHelper& IntPtr(const volatile int* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_int_ptr(ptr));
    return *this;
  }

  CodeHelper& UIntPtr(const volatile unsigned int* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_uint_ptr(ptr));
    return *this;
  }

  CodeHelper& LongPtr(const volatile long* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_long_ptr(ptr));
    return *this;
  }

  CodeHelper& ULongPtr(const volatile unsigned long* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_ulong_ptr(ptr));
    return *this;
  }

  CodeHelper& LLongPtr(const volatile TRIGGER_INTEGER* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_llong_ptr(ptr));
    return *this;
  }

  CodeHelper& ULLongPtr(const volatile TRIGGER_UINTEGER* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_ullong_ptr(ptr));
    return *this;
  }

  CodeHelper& FloatPtr(const volatile float* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_float_ptr(ptr));
    return *this;
  }

  CodeHelper& DoublePtr(const volatile double* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_double_ptr(ptr));
    return *this;
  }

  CodeHelper& LDoublePtr(const volatile TRIGGER_FLOATING* ptr)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_ldouble_ptr(ptr));
    return *this;
  }

  CodeHelper& CharRef(const volatile char* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_char_ref(ref));
    return *this;
  }

  CodeHelper& SCharRef(const volatile signed char* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_schar_ref(ref));
    return *this;
  }
 
  CodeHelper& UCharRef(const volatile unsigned char* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_uchar_ref(ref));
    return *this;
  }

  CodeHelper& WCharRef(const volatile TRIGGER_WCHAR_T* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_wchar_t_ref(ref));
    return *this;
  }

  CodeHelper& ShortRef(const volatile short* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_short_ref(ref));
    return *this;
  }

  CodeHelper& UShortRef(const volatile unsigned short* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_ushort_ref(ref));
    return *this;
  }

  CodeHelper& IntRef(const volatile int* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_int_ref(ref));
    return *this;
  }

  CodeHelper& UIntRef(const volatile unsigned int* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_uint_ref(ref));
    return *this;
  }

  CodeHelper& LongRef(const volatile long* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_long_ref(ref));
    return *this;
  }

  CodeHelper& ULongRef(const volatile unsigned long* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_ulong_ref(ref));
    return *this;
  }

  CodeHelper& LLongRef(const volatile TRIGGER_INTEGER* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_llong_ref(ref));
    return *this;
  }

  CodeHelper& ULLongRef(const volatile TRIGGER_UINTEGER* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_ullong_ref(ref));
    return *this;
  }

  CodeHelper& FloatRef(const volatile float* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_float_ref(ref));
    return *this;
  }

  CodeHelper& DoubleRef(const volatile double* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_double_ref(ref));
    return *this;
  }

  CodeHelper& LDoubleRef(const volatile TRIGGER_FLOATING* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_ldouble_ref(ref));
    return *this;
  }

  CodeHelper& VoidPtrRef(const volatile void* ref)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_void_ptr_ref(ref));
    return *this;
  }

  CodeHelper& Object(const volatile void* obj, tgr_type_ptr class_type)
  {
    tgr_code_add_instruction_with_arg(mCode, c_tgr_instruction_value, tgr_object(obj, class_type));
    return *this;
  }

  CodeHelper& Ptr(const volatile void* value, tgr_type_ptr element_type)
  {
    tgr_code_add_instruction_with_arg(mCode, 
                                      c_tgr_instruction_value,
                                      tgr_object(value, tgr_ptr_type(element_type)));
    return *this;
  }

  CodeHelper& Ref(const volatile void* value, tgr_type_ptr element_type)
  {
    tgr_code_add_instruction_with_arg(mCode, 
                                      c_tgr_instruction_value, 
                                      tgr_object(value, tgr_ref_type(element_type)));
    return *this;
  }

  CodeHelper* operator->()
  {
    return this;
  }

private:

  tgr_code_ptr mCode;
};


class Manager
{
public:

  static CodeHelper CreateTrigger(const char* name, 
                                  tgr_run_mode run_mode, 
                                  const char* file, 
                                  unsigned line)
  {
    tgr_trigger_ptr trigger = tgr_add(name, run_mode);
    CodeHelper codeHelper(&trigger->code);
    if (file) {
      codeHelper.FileLine(file, line);
    }
    return codeHelper;
  }
  
  static CodeHelper CreateTrigger(const char* name, tgr_run_mode run_mode)
  {
    return CreateTrigger(name, run_mode, 0, 0);
  }

};


TRIGGER_NAMESPACE_END

#endif /* __trigger_cpp_Code_h__ */

