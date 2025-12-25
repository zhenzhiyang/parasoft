/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_cpp_BoolType_h__
#define __trigger_cpp_BoolType_h__

#include <trigger/c/value.h>
#include <trigger/c/integer_type.h>
#include <trigger/c/ptr_type.h>
#include <trigger/c/ref_type.h>

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_bool_type(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_bool(bool b);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_bool_ptr(const volatile bool* ptr);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_bool_ref(const volatile bool* ptr);

#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_bool_type(void)
{
  if (sizeof(bool) == sizeof(int)) {
    return tgr_int_type();
      
  } else if (sizeof(bool) == sizeof(short)) {
    return tgr_short_type();
      
  } else {
    return tgr_char_type();
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_bool(bool b) 
{
  if (sizeof(bool) == sizeof(int)) {
    return tgr_int((int)b);
      
  } else if (sizeof(bool) == sizeof(short)) {
    return tgr_short((short)b);
      
  } else {
    return tgr_char((char)b);
  }
}


TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_bool_ptr(const volatile bool* ptr)
{
  tgr_value v;

  v.type = tgr_ptr_type(tgr_bool_type());
  v.value.ptr = ptr;
  return v;
}


TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_bool_ref(const volatile bool* ptr)
{
  tgr_value v;

  v.type = tgr_ref_type(tgr_bool_type());
  v.value.ptr = ptr;
  return v;
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

#endif /* __trigger_cpp_BoolType_h__ */
