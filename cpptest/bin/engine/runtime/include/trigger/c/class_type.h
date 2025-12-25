/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __trigger_c_class_type_h__
#define __trigger_c_class_type_h__

#include <trigger/c/error_type.h>
#include <trigger/c/boolean_type.h>

TRIGGER_EXTERN_C_START


TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_class_type_is_object(tgr_value_ptr value);

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_class_type_get_string(tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_class_type_to_rvalue(tgr_value_ptr ref);

TRIGGER_DECL
tgr_type_vtbl_ptr TRIGGER_CDECL tgr_class_type_default_vtbl(void);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_object(const volatile void* obj_ptr, tgr_type_ptr class_type);

struct tgr_class_definition
{
  TRIGGER_BOOLEAN initialized;
  struct tgr_type_vtbl vtbl;
  struct tgr_type type;
};


TRIGGER_DECL
void TRIGGER_CDECL tgr_initialize_class_definition(tgr_class_definition_ptr class_definition,
                                                   unsigned int class_size);


#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_class_type_is_object(tgr_value_ptr value)
{
  return TRIGGER_TRUE;
}

TRIGGER_DECL
const char* TRIGGER_CDECL tgr_class_type_get_string(tgr_value_ptr value)
{
  return "<class>";
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_class_type_to_rvalue(tgr_value_ptr ref)
{
  return tgr_object(ref->value.ptr, ref->type->sub_type);
}

TRIGGER_DECL
tgr_type_vtbl_ptr TRIGGER_CDECL tgr_class_type_default_vtbl(void)
{
  static struct tgr_type_vtbl default_class_type_vtbl =
  {
    tgr_type_is_integer,
    tgr_type_is_floating,
    tgr_type_is_pointer,
    tgr_type_is_func_pointer,
    tgr_class_type_is_object,
    tgr_type_is_void,
    tgr_type_is_error,
    tgr_type_get_integer,
    tgr_type_get_bool,
    tgr_type_get_floating,
    tgr_type_get_pointer,
    tgr_type_get_func_pointer,
    tgr_class_type_get_string,
    tgr_get_bool_value_error,
    tgr_is_equal_error,
    tgr_is_greater_error,
    tgr_is_greater_or_equal_error,
    tgr_do_multiply_error,
    tgr_do_divide_error,
    tgr_do_plus_error,
    tgr_do_minus_error,
    tgr_do_assign_error,
    tgr_do_ref_assign_error,
    tgr_do_not_error,
    tgr_do_inc_error,
    tgr_do_dec_error,
    tgr_get_field_error,
    tgr_do_at_error,
    tgr_class_type_to_rvalue
  };
  
  return &default_class_type_vtbl;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_object(const volatile void* obj_ptr, tgr_type_ptr class_type)
{
  tgr_value v;

  v.type = class_type;
  v.value.ptr = obj_ptr;
  return v;
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_initialize_class_definition(tgr_class_definition_ptr class_definition, 
                                                   unsigned int class_size)
{
  class_definition->initialized = 0;
  class_definition->vtbl = *tgr_class_type_default_vtbl();
  class_definition->type.vtbl = &class_definition->vtbl;
  class_definition->type.sub_type = 0;
  class_definition->type.ptr_type = 0;
  class_definition->type.ref_type = 0;
  class_definition->type.array_type = 0;
  class_definition->type.next_type = 0;
  class_definition->type.size = class_size;
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_class_type_h__ */

