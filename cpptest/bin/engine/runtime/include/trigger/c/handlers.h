/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_handlers_h__
#define __trigger_c_handlers_h__

#ifndef TRIGGER_ERROR_HANDLER
#  define TRIGGER_ERROR_HANDLER tgr_default_error_handler
#  define TRIGGER_DEFAULT_ERROR_HANDLER
#endif /* TRIGGER_ERROR_HANDLER */

#ifndef TRIGGER_FAIL_HANDLER
#  define TRIGGER_FAIL_HANDLER tgr_default_fail_handler
#  define TRIGGER_DEFAULT_FAIL_HANDLER
#endif /* TRIGGER_FAIL_HANDLER */

#ifndef TRIGGER_REPORT_HANDLER
#  define TRIGGER_REPORT_HANDLER tgr_default_report_handler
#  define TRIGGER_DEFAULT_REPORT_HANDLER
#endif /* TRIGGER_REPORT_HANDLER */


#include <trigger/c/error_type.h>

#if TRIGGER_IMPLEMENTATION
#if defined(TRIGGER_DEFAULT_ERROR_HANDLER) || \
  defined(TRIGGER_DEFAULT_ASSERT_HANDLER) || \
  defined(TRIGGER_DEFAULT_REPORT_HANDLER)
#include <stdio.h>
#endif /* defined(TRIGGER_DEFAULT_ERROR_HANDLER) || ... */
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_START

typedef void (TRIGGER_CDECL *tgr_error_handler_func_ptr)(const char* trigger_name, 
                                                         unsigned int error_kind, 
                                                         const void* details, 
                                                         const char* def_file, 
                                                         unsigned int def_line);

typedef void (TRIGGER_CDECL *tgr_fail_handler_func_ptr)(const char* trigger_name, 
                                                          const char* message, 
                                                          const char* def_file, 
                                                          unsigned int def_line);

typedef void (TRIGGER_CDECL *tgr_report_handler_func_ptr)(const char* trigger_name, 
                                                          const char* message, 
                                                          const char* def_file, 
                                                          unsigned int def_line);



#ifdef TRIGGER_DEFAULT_ERROR_HANDLER
TRIGGER_DECL
void TRIGGER_CDECL tgr_default_error_handler(const char* trigger_name, 
                                             unsigned int error_kind, 
                                             const void* details, 
                                             const char* def_file, 
                                             unsigned def_line);
#endif /* TRIGGER_DEFAULT_ERROR_HANDLER */


#ifdef TRIGGER_DEFAULT_FAIL_HANDLER
TRIGGER_DECL
void TRIGGER_CDECL tgr_default_fail_handler(const char* trigger_name, 
                                            const char* message, 
                                            const char* def_file, 
                                            unsigned def_line);

#endif /* TRIGGER_DEFAULT_FAIL_HANDLER */

#ifdef TRIGGER_DEFAULT_REPORT_HANDLER
TRIGGER_DECL
void TRIGGER_CDECL tgr_default_report_handler(const char* trigger_name, 
                                              const char* message, 
                                              const char* def_file, 
                                              unsigned def_line);

#endif /* TRIGGER_DEFAULT_REPORT_HANDLER */

TRIGGER_DECL
tgr_error_handler_func_ptr* TRIGGER_CDECL tgr_get_error_handler(void); 

TRIGGER_DECL
tgr_fail_handler_func_ptr* TRIGGER_CDECL tgr_get_fail_handler(void);

TRIGGER_DECL
tgr_report_handler_func_ptr* TRIGGER_CDECL tgr_get_report_handler(void);

TRIGGER_DECL
void TRIGGER_CDECL tgr_handle_error(const char* trigger_name, 
                                    unsigned int error_kind, 
                                    const void* details, 
                                    const char* def_file, 
                                    unsigned int def_line);

TRIGGER_DECL
void TRIGGER_CDECL tgr_handle_fail(const char* trigger_name, 
                                   const char* message, 
                                   const char* def_file, 
                                   unsigned int def_line);

TRIGGER_DECL
void TRIGGER_CDECL tgr_handle_report(const char* trigger_name, 
                                     const char* message, 
                                     const char* def_file, 
                                     unsigned def_line);


#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

#ifdef TRIGGER_DEFAULT_ERROR_HANDLER
TRIGGER_DECL
void TRIGGER_CDECL tgr_default_error_handler(const char* trigger_name, 
                                             unsigned int error_kind, 
                                             const void* details, 
                                             const char* def_file, 
                                             unsigned def_line)
{
  const char* errMessage = "";
  const char* detailsStr = "";
  switch (error_kind) {
    case c_tgr_error_unknown:
      errMessage = "Unknown error"; 
      break;
    case c_tgr_error_missing_right_paren:
      errMessage = "Missing closing parenthesis"; 
      break;
    case c_tgr_error_expected_bool_expression:
      errMessage = "Expected bool expression"; 
      break;
    case c_tgr_error_wrong_equal_arguments:
      errMessage = "Incompatible types of equal operation arguments"; 
      break;
    case c_tgr_error_wrong_relational_arguments:
      errMessage = "Incompatible types of relational operation arguments"; 
      break;
    case c_tgr_error_wrong_multiply_arguments:
      errMessage = "Incompatible types of multiply operation arguments"; 
      break;
    case c_tgr_error_wrong_divide_arguments:
      errMessage = "Incompatible types of divide operation arguments"; 
      break;
    case c_tgr_error_wrong_plus_arguments:
      errMessage = "Incompatible types of plus operation arguments"; 
      break;
    case c_tgr_error_wrong_minus_arguments:
      errMessage = "Incompatible types of minus operation arguments"; 
      break;
    case c_tgr_error_assign_to_rvalue:
      errMessage = "Assign to not modifiable value"; 
      break;
    case c_tgr_error_wrong_get_field_argument:
      errMessage = "get_field used on non class type value"; 
      break;
    case c_tgr_error_wrong_at_argument:
      errMessage = "At used on non array type value"; 
      break;
    case c_tgr_error_wrong_at_index_type:
      errMessage = "Index of At operation has wrong type"; 
      break;
    case c_tgr_error_assign_incompatible_types:
      errMessage = "Incompatible types of assign operation arguments"; 
      break;
    case c_tgr_error_wrong_not_argument:
      errMessage = "Unexpected type of Not operation argument"; 
      break;
    case c_tgr_error_wrong_inc_argument:
      errMessage = "Unexpected type of Inc operation argument";
      break;
    case c_tgr_error_wrong_dec_argument:
      errMessage = "Unexpected type of Dec operation argument";
      break;
    case c_tgr_error_unexpected_end_of_tokens:
      errMessage = "Unexpected end of tokens"; 
      break;
    case c_tgr_error_expected_an_expression:
      errMessage = "Expected an expression but got something else"; 
      break;
    case c_tgr_error_wrong_arg_name:
      errMessage = "Invalid name of argument"; 
      break;
    case c_tgr_error_null_func_ptr:
      errMessage = "Null function pointer passed to an Execute command";
      break;
    case c_tgr_error_deprecated_assert:
      errMessage = "Deprecated Assert() function used in stub configuration. Please consider changing it to Fail()";
      break;
  }
  if (def_file) {
    printf("%s (%d) : ", def_file, def_line);
  }
  printf("%s Error: %s %s\n", trigger_name, errMessage, detailsStr);
}
#endif /* TRIGGER_DEFAULT_ERROR_HANDLER */


#ifdef TRIGGER_DEFAULT_FAIL_HANDLER
TRIGGER_DECL
void TRIGGER_CDECL tgr_default_fail_handler(const char* trigger_name, 
                                            const char* message, 
                                            const char* def_file, 
                                            unsigned def_line)
{
  if (def_file) {
    printf("%s (%d) : ", def_file, def_line);
  }
  printf("%s Assert: %s\n", trigger_name, message);
}

#endif /* TRIGGER_DEFAULT_FAIL_HANDLER */

#ifdef TRIGGER_DEFAULT_REPORT_HANDLER
TRIGGER_DECL
void TRIGGER_CDECL tgr_default_report_handler(const char* trigger_name, 
                                              const char* message, 
                                              const char* def_file, 
                                              unsigned def_line)
{
  if (def_file) {
    printf("%s (%d) : ", def_file, def_line);
  }
  printf("%s Report: %s\n", trigger_name, message);
}

#endif /* TRIGGER_DEFAULT_REPORT_HANDLER */

TRIGGER_DECL
tgr_error_handler_func_ptr* TRIGGER_CDECL tgr_get_error_handler(void)
{
  static tgr_error_handler_func_ptr error_handler = TRIGGER_ERROR_HANDLER;
  return &error_handler;
} 

TRIGGER_DECL
tgr_fail_handler_func_ptr* TRIGGER_CDECL tgr_get_fail_handler(void)
{
  static tgr_fail_handler_func_ptr fail_handler = TRIGGER_FAIL_HANDLER;
  return &fail_handler;
} 

TRIGGER_DECL
tgr_report_handler_func_ptr* TRIGGER_CDECL tgr_get_report_handler(void)
{
  static tgr_report_handler_func_ptr report_handler = TRIGGER_REPORT_HANDLER;
  return &report_handler;
} 

TRIGGER_DECL
void TRIGGER_CDECL tgr_handle_error(const char* trigger_name, 
                                    unsigned int error_kind, 
                                    const void* details, 
                                    const char* def_file, 
                                    unsigned int def_line)
{
  tgr_error_handler_func_ptr error_handler = *tgr_get_error_handler();
  if (error_handler) {
    error_handler(trigger_name, error_kind, details, def_file, def_line);
  }
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_handle_fail(const char* trigger_name, 
                                   const char* message, 
                                   const char* def_file, 
                                   unsigned int def_line)
{
  tgr_fail_handler_func_ptr fail_handler = *tgr_get_fail_handler();
  if (fail_handler) {
    fail_handler(trigger_name, message, def_file, def_line);
  }
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_handle_report(const char* trigger_name, 
                                     const char* message, 
                                     const char* def_file, 
                                     unsigned def_line)
{
  tgr_report_handler_func_ptr report_handler = *tgr_get_report_handler();
  if (report_handler) {
    report_handler(trigger_name, message, def_file, def_line);
  }
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_handlers_h__ */
