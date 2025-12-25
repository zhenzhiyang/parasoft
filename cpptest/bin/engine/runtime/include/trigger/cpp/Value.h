/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_cpp_Value_h__
#define __trigger_cpp_Value_h__

#include <trigger/c/value.h>

TRIGGER_NAMESPACE_START

struct Value : public tgr_value
{
  Value(tgr_type_ptr type_)
  {
    type = type_;
  }

  Value(const tgr_value& value)
  {
    *(tgr_value_ptr)this = value;
  }

  bool IsInteger()
  {
    return type->vtbl->is_integer(this) ? true : false;
  }

  bool IsFloating()
  {
    return type->vtbl->is_floating(this) ? true : false;
  }

  bool IsPointer()
  {
    return type->vtbl->is_pointer(this) ? true : false;
  }

  bool IsFuncPointer()
  {
    return type->vtbl->is_func_pointer(this) ? true : false;
  }

  bool IsObject()
  {
    return type->vtbl->is_object(this) ? true : false;
  }

  bool IsVoid()
  {
    return type->vtbl->is_void(this) ? true : false;
  }

  bool IsError()
  {
    return type->vtbl->is_error(this) ? true : false;
  }

  TRIGGER_INTEGER GetInteger()
  {
    return type->vtbl->get_integer(this);
  }

  bool GetBool()
  {
    return type->vtbl->get_bool(this) ? true : false;
  }

  TRIGGER_FLOATING GetFloating()
  {
    return type->vtbl->get_floating(this);
  }
  
  void* GetPointer()
  {
    return type->vtbl->get_pointer(this);
  }

  tgr_func_ptr GetFuncPointer()
  {
    return type->vtbl->get_func_pointer(this);
  }

  const char* GetString()
  {
    return type->vtbl->get_string(this);
  }

  Value GetBoolValue()
  {
    return type->vtbl->get_bool_value(this);
  }

  Value IsEqual(Value& right)
  {
    return type->vtbl->is_equal(this, &right);
  }

  Value IsNotEqual(Value& right)
  {
    return Value(type->vtbl->is_equal(this, &right)).DoNot();
  }

  Value IsGreater(Value& right)
  {
    return type->vtbl->is_greater(this, &right);
  }

  Value IsGreaterOrEqual(Value& right)
  {
    return type->vtbl->is_greater_or_equal(this, &right);
  }

  Value IsLess(Value& right)
  {
    return type->vtbl->is_greater_or_equal(&right, this);
  }

  Value IsLessOrEqual(Value& right)
  {
    return type->vtbl->is_greater(&right, this);
  }

  Value DoAssign(Value& right)
  {
    return type->vtbl->do_assign(this, &right);
  }

  Value DoRefAssign(Value& right)
  {
    return type->vtbl->do_ref_assign(this, &right);
  }

  Value DoNot()
  {
    return type->vtbl->do_not(this);
  }

  Value GetField(Value& fieldName)
  {
    return type->vtbl->get_field(this, &fieldName);
  }

  Value DoAt(Value& index)
  {
    return type->vtbl->do_at(this, &index);
  }


};

TRIGGER_NAMESPACE_END

#endif /* __trigger_cpp_Value_h__ */
