/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_type_h__
#define __trigger_c_type_h__

#include <trigger/c/common.h>

TRIGGER_EXTERN_C_START

struct tgr_type_vtbl
{
  TRIGGER_BOOLEAN (TRIGGER_CDECL *is_integer)(tgr_value_ptr value);

  TRIGGER_BOOLEAN (TRIGGER_CDECL *is_floating)(tgr_value_ptr value);

  TRIGGER_BOOLEAN (TRIGGER_CDECL *is_pointer)(tgr_value_ptr value);

  TRIGGER_BOOLEAN (TRIGGER_CDECL *is_func_pointer)(tgr_value_ptr value);

  TRIGGER_BOOLEAN (TRIGGER_CDECL *is_object)(tgr_value_ptr value);

  TRIGGER_BOOLEAN (TRIGGER_CDECL *is_void)(tgr_value_ptr value);

  TRIGGER_BOOLEAN (TRIGGER_CDECL *is_error)(tgr_value_ptr value);

  TRIGGER_INTEGER (TRIGGER_CDECL *get_integer)(tgr_value_ptr value);

  TRIGGER_BOOLEAN (TRIGGER_CDECL *get_bool)(tgr_value_ptr value);

  TRIGGER_FLOATING (TRIGGER_CDECL *get_floating)(tgr_value_ptr value);

  void* (TRIGGER_CDECL *get_pointer)(tgr_value_ptr value);

  tgr_func_ptr (TRIGGER_CDECL *get_func_pointer)(tgr_value_ptr value);

  const char* (TRIGGER_CDECL *get_string)(tgr_value_ptr value);

  tgr_value (TRIGGER_CDECL *get_bool_value)(tgr_value_ptr value);

  tgr_value (TRIGGER_CDECL *is_equal)(tgr_value_ptr left, tgr_value_ptr right);

  tgr_value (TRIGGER_CDECL *is_greater)(tgr_value_ptr left, tgr_value_ptr right);

  tgr_value (TRIGGER_CDECL *is_greater_or_equal)(tgr_value_ptr left, tgr_value_ptr right);

  tgr_value (TRIGGER_CDECL *multiply)(tgr_value_ptr left, tgr_value_ptr right);

  tgr_value (TRIGGER_CDECL *divide)(tgr_value_ptr left, tgr_value_ptr right);

  tgr_value (TRIGGER_CDECL *plus)(tgr_value_ptr left, tgr_value_ptr right);

  tgr_value (TRIGGER_CDECL *minus)(tgr_value_ptr left, tgr_value_ptr right);

  tgr_value (TRIGGER_CDECL *do_assign)(tgr_value_ptr left, tgr_value_ptr right);

  tgr_value (TRIGGER_CDECL *do_ref_assign)(tgr_value_ptr left, tgr_value_ptr right);

  tgr_value (TRIGGER_CDECL *do_not)(tgr_value_ptr operand);

  tgr_value (TRIGGER_CDECL *do_inc)(tgr_value_ptr operand);

  tgr_value (TRIGGER_CDECL *do_dec)(tgr_value_ptr operand);

  tgr_value (TRIGGER_CDECL *get_field)(tgr_value_ptr obj, tgr_value_ptr field_name);

  tgr_value (TRIGGER_CDECL *do_at)(tgr_value_ptr arr, tgr_value_ptr idx);

  tgr_value (TRIGGER_CDECL *to_rvalue)(tgr_value_ptr ref);
};

struct tgr_type
{
  tgr_type_vtbl_ptr vtbl;
  tgr_type_ptr sub_type;
  tgr_type_ptr ref_type;
  tgr_type_ptr ptr_type;
  tgr_type_ptr array_type;
  tgr_type_ptr next_type;
  unsigned size;
};

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_type_create(tgr_type_vtbl_ptr vtbl);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_integer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_floating(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_pointer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_func_pointer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_object(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_void(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_error(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_type_get_integer(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_get_bool(tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_FLOATING TRIGGER_CDECL tgr_type_get_floating(tgr_value_ptr value);

TRIGGER_DECL
void* TRIGGER_CDECL tgr_type_get_pointer(tgr_value_ptr value);

TRIGGER_DECL
tgr_func_ptr TRIGGER_CDECL tgr_type_get_func_pointer(tgr_value_ptr value);

#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
tgr_type_ptr TRIGGER_CDECL tgr_type_create(tgr_type_vtbl_ptr vtbl)
{
  tgr_type_ptr type = TRIGGER_MALLOC(struct tgr_type);

  type->vtbl = vtbl;
  type->sub_type = 0;
  type->ptr_type = 0;
  type->ref_type = 0;
  type->array_type = 0;
  type->next_type = 0;
  type->size = 0;

  return type;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_integer(tgr_value_ptr value)
{
  return TRIGGER_FALSE;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_floating(tgr_value_ptr value)
{
  return TRIGGER_FALSE;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_pointer(tgr_value_ptr value)
{
  return TRIGGER_FALSE;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_func_pointer(tgr_value_ptr value)
{
  return TRIGGER_FALSE;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_object(tgr_value_ptr value)
{
  return TRIGGER_FALSE;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_void(tgr_value_ptr value)
{
  return TRIGGER_FALSE;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_is_error(tgr_value_ptr value)
{
  return TRIGGER_FALSE;
}

TRIGGER_DECL
TRIGGER_INTEGER TRIGGER_CDECL tgr_type_get_integer(tgr_value_ptr value)
{
  return 0;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_type_get_bool(tgr_value_ptr value)
{
  return TRIGGER_FALSE;
}

TRIGGER_DECL
TRIGGER_FLOATING TRIGGER_CDECL tgr_type_get_floating(tgr_value_ptr value)
{
  return 0.0;
}

TRIGGER_DECL
void* TRIGGER_CDECL tgr_type_get_pointer(tgr_value_ptr value)
{
  return 0;
}

TRIGGER_DECL
tgr_func_ptr TRIGGER_CDECL tgr_type_get_func_pointer(tgr_value_ptr value)
{
  return 0;
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_type_h__ */
