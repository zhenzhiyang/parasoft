/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_common_h__
#define __trigger_c_common_h__

#include <trigger/config.h>

#if TRIGGER_IMPLEMENTATION
#  include TRIGGER_ALLOCATION_HEADER
#endif /* TRIGGER_IMPLEMENTATION */

#define TRIGGER_MALLOC(TYPE) (TYPE*)tgr_malloc((unsigned int)sizeof(TYPE))
#define TRIGGER_FREE(PTR) tgr_free(PTR)

TRIGGER_EXTERN_C_START

typedef void (*tgr_func_ptr)();

typedef struct tgr_value_s tgr_value;

typedef struct tgr_type_vtbl* tgr_type_vtbl_ptr;
typedef struct tgr_type* tgr_type_ptr;
typedef struct tgr_value_s* tgr_value_ptr;
typedef struct tgr_code* tgr_code_ptr;
typedef struct tgr_code_helper* tgr_code_helper_ptr;
typedef struct tgr_trigger_list* tgr_trigger_list_ptr;
typedef struct tgr_arg* tgr_arg_ptr;
typedef struct tgr_args* tgr_args_ptr;
typedef struct tgr_runner* tgr_runner_ptr;
typedef struct tgr_running_data* tgr_running_data_ptr;
typedef struct tgr_runner_helper* tgr_runner_helper_ptr;
typedef struct tgr_trigger* tgr_trigger_ptr;
typedef struct tgr_class_definition* tgr_class_definition_ptr;

typedef unsigned int tgr_time;

TRIGGER_DECL 
void* TRIGGER_CDECL tgr_malloc(unsigned int size);

TRIGGER_DECL 
void TRIGGER_CDECL tgr_free(void* ptr);

TRIGGER_DECL
unsigned int TRIGGER_CDECL tgr_strlen(const char* str);

TRIGGER_DECL
int TRIGGER_CDECL tgr_strcmp(const char* str1, const char* str2);

TRIGGER_DECL
char* TRIGGER_CDECL tgr_strdup(const char* str);

TRIGGER_DECL
tgr_time TRIGGER_CDECL tgr_get_curr_time(void);



#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
void* TRIGGER_CDECL tgr_malloc(unsigned int size)
{
  return TRIGGER_MALLOC_FUNC(size);
}

TRIGGER_DECL 
void TRIGGER_CDECL tgr_free(void* ptr)
{
  TRIGGER_FREE_FUNC(ptr);
}

TRIGGER_DECL
unsigned int TRIGGER_CDECL tgr_strlen(const char* str)
{
  if (!str) {
    return 0;

  } else {
    unsigned int len = 0;

    while (*str) {
        ++len;
        ++str;
    }
    return len;
  }
}

TRIGGER_DECL
int TRIGGER_CDECL tgr_strcmp(const char* str1, const char* str2)
{
  if (!str1) str1 = "";
  if (!str2) str2 = "";

  while (*str1 && *str1 == *str2) {
    ++str1;
    ++str2;
  }
  return *str1 - *str2;
}

TRIGGER_DECL
char* TRIGGER_CDECL tgr_strdup(const char* str)
{
  char* dup;
  char* dup_it;

  if (!str) str = "";

  dup = dup_it = (char*)tgr_malloc(tgr_strlen(str) + 1);
  while (*dup_it = *str) {
    ++dup_it;
    ++str;
  }
  return dup;
}

TRIGGER_DECL
tgr_time TRIGGER_CDECL tgr_get_curr_time(void)
{
  static tgr_time curr_time = 0;
  return ++curr_time;
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_common_h__ */
