/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_c_runner_h__
#define __trigger_c_runner_h__

#include <trigger/c/trigger.h>
#include <trigger/c/handlers.h>
#include <trigger/c/manager.h>

TRIGGER_EXTERN_C_START

struct tgr_arg
{
  char*       name;
  tgr_value   value;
  tgr_arg_ptr next;
};

struct tgr_args
{
  tgr_arg_ptr first_arg;
  tgr_arg_ptr last_arg;
  unsigned    number_of_args;
};

struct tgr_running_data
{
  tgr_trigger_ptr trigger;
  unsigned int    run_id;
  struct tgr_args args;
};


struct tgr_runner
{
  struct tgr_running_data running_data;
  char*                   triggerable_name;
  tgr_run_mode            run_mode;
  tgr_instruction_ptr     prev_instruction;
  tgr_instruction_ptr     curr_instruction;
  int                     in_false_block;
  tgr_value               return_value;
  tgr_runner_ptr          prev_runner;
};


TRIGGER_DECL
tgr_arg_ptr TRIGGER_CDECL tgr_arg_alloc(const char* name, tgr_value value);

TRIGGER_DECL
void TRIGGER_CDECL tgr_arg_destroy(tgr_arg_ptr arg);

TRIGGER_DECL
void TRIGGER_CDECL tgr_args_initialize(tgr_args_ptr args);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_args_get_arg(tgr_args_ptr args, const char* name);

TRIGGER_DECL
void TRIGGER_CDECL tgr_args_clear(tgr_args_ptr args);

TRIGGER_DECL
void TRIGGER_CDECL tgr_args_add(tgr_args_ptr args, const char* name, const tgr_value value);

TRIGGER_DECL
tgr_runner_ptr tgr_runner_alloc(const char* triggerable_name, 
                                tgr_run_mode run_mode, 
                                tgr_runner_ptr prev_runner);

TRIGGER_DECL
void TRIGGER_CDECL tgr_runner_destroy(tgr_runner_ptr runner);

TRIGGER_DECL
void TRIGGER_CDECL tgr_runner_skip_directives(tgr_runner_ptr runner);

TRIGGER_DECL
void TRIGGER_CDECL tgr_runner_go_to_next_instruction(tgr_runner_ptr runner);

TRIGGER_DECL
void TRIGGER_CDECL tgr_runner_get_position_for(tgr_runner_ptr runner, 
                                               tgr_instruction_ptr instruction, 
                                               const char** file, 
                                               unsigned int* line);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_check_for_error_full(tgr_runner_ptr runner, 
                                                              tgr_value_ptr value, 
                                                              const void* details);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_check_for_error(tgr_runner_ptr runner, 
                                                         tgr_value_ptr value);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_make_error_full(tgr_runner_ptr runner, 
                                                tgr_error_kind kind,
                                                const void* details);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_make_error(tgr_runner_ptr runner, tgr_error_kind kind);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_execute_binary_expression(tgr_runner_ptr runner, 
                                                                   tgr_value_ptr left, 
                                                                   tgr_value_ptr right, 
                                                                   tgr_instruction_ptr instruction);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_execute_unary_expression(tgr_runner_ptr runner, 
                                                                  tgr_value_ptr operand, 
                                                                  tgr_instruction_ptr instruction);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_execute_built_in_function(tgr_runner_ptr runner, 
                                                                   tgr_value_ptr arg, 
                                                                   tgr_instruction_ptr instruction);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_execute_bool_cast(tgr_runner_ptr runner,
                                                           tgr_value_ptr value);

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_parse_args(tgr_runner_ptr runner, tgr_args_ptr args);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_primary_expression(tgr_runner_ptr runner);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_postfix_expression(tgr_runner_ptr runner);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_unary_expression(tgr_runner_ptr runner);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_multiplicative_expression(tgr_runner_ptr runner);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_additive_expression(tgr_runner_ptr runner);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_relational_expression(tgr_runner_ptr runner);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_equality_expression(tgr_runner_ptr runner);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_logical_and_expression(tgr_runner_ptr runner);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_logical_or_expression(tgr_runner_ptr runner);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_assignment_expression(tgr_runner_ptr runner);

TRIGGER_DECL
void TRIGGER_CDECL tgr_runner_parse_statement(tgr_runner_ptr runner);

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_run(tgr_runner_ptr runner);

TRIGGER_DECL
void TRIGGER_CDECL tgr_runner_add_arg(tgr_runner_ptr runner, const char* name, const tgr_value arg);

#if TRIGGER_IMPLEMENTATION
/**************************************************************************************************/
/*                                       IMPLEMENTATION                                           */
/**************************************************************************************************/

TRIGGER_DECL
tgr_arg_ptr TRIGGER_CDECL tgr_arg_alloc(const char* name, tgr_value value)
{
  tgr_arg_ptr arg = TRIGGER_MALLOC(struct tgr_arg);

  arg->name = tgr_strdup(name);
  arg->value = value;
  arg->next = 0;
  return arg;
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_arg_destroy(tgr_arg_ptr arg)
{
  TRIGGER_FREE(arg->name);
  TRIGGER_FREE(arg);
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_args_initialize(tgr_args_ptr args)
{
  args->first_arg = 0;
  args->last_arg = 0;
  args->number_of_args = 0;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_args_get_arg(tgr_args_ptr args, const char* name)
{
  tgr_arg_ptr arg = args->first_arg;
  for (; arg; arg = arg->next) {
    if (tgr_strcmp(name, arg->name) == 0) {
      break;
    }
  }
  if (!arg) {
    return tgr_error(c_tgr_error_wrong_arg_name);
  } else {
    return arg->value;
  }
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_args_clear(tgr_args_ptr args)
{
  while (args->first_arg) {
    tgr_arg_ptr next_arg = args->first_arg->next;
    tgr_arg_destroy(args->first_arg);
    args->first_arg = next_arg;
  }
  args->number_of_args = 0;
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_args_add(tgr_args_ptr args, const char* name, const tgr_value value)
{
  tgr_arg_ptr arg = tgr_arg_alloc(name, value);

  if (args->last_arg) {
    args->last_arg->next = arg;
    args->last_arg = arg;
  } else {
    args->first_arg = args->last_arg = arg;
  }
  ++args->number_of_args;
}

TRIGGER_DECL
tgr_runner_ptr tgr_runner_alloc(const char* triggerable_name, 
                                tgr_run_mode run_mode, 
                                tgr_runner_ptr prev_runner)
{
  tgr_runner_ptr runner = TRIGGER_MALLOC(struct tgr_runner);

  runner->running_data.trigger = 0;
  runner->running_data.run_id = 0;
  tgr_args_initialize(&runner->running_data.args);
  runner->triggerable_name = tgr_strdup(triggerable_name);
  runner->run_mode = run_mode;
  runner->prev_instruction = 0;
  runner->curr_instruction = 0;
  runner->in_false_block = 0;
  runner->return_value = tgr_void();
  runner->prev_runner = prev_runner;
  return runner;
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_runner_destroy(tgr_runner_ptr runner)
{
  tgr_args_clear(&runner->running_data.args);
  TRIGGER_FREE(runner->triggerable_name);
  TRIGGER_FREE(runner);
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_runner_skip_directives(tgr_runner_ptr runner)
{
  while (runner->curr_instruction && 
         runner->curr_instruction->kind == c_tgr_instruction_line_directive)
  {
    runner->curr_instruction = runner->curr_instruction->next;
  }
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_runner_go_to_next_instruction(tgr_runner_ptr runner)
{
  runner->prev_instruction = runner->curr_instruction;
  runner->curr_instruction = runner->curr_instruction->next;
  tgr_runner_skip_directives(runner);
}


TRIGGER_DECL
void TRIGGER_CDECL tgr_runner_get_position_for(tgr_runner_ptr runner, 
                                               tgr_instruction_ptr instruction, 
                                               const char** file, 
                                               unsigned int* line)
{
  tgr_instruction_ptr it = runner->running_data.trigger->code.instructions.first;
  for (; it && it != instruction; it = it->next) {
    if (it->kind == c_tgr_instruction_line_directive) {
      if (it->arg.value.pos.file) {
        *file = it->arg.value.pos.file;
      }
      *line = it->arg.value.pos.line;
    }
  }
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_check_for_error_full(tgr_runner_ptr runner, 
                                                              tgr_value_ptr value, 
                                                              const void* details)
{
  if (!tgr_value_is_error(value)) {
    return TRIGGER_FALSE;
  }
  if (!value->value.err.reported) {
    const char* error_file = 0;
    unsigned int error_line = 0;
    tgr_runner_get_position_for(runner, runner->prev_instruction, &error_file, &error_line);
    tgr_handle_error(runner->running_data.trigger->name, 
                     value->value.err.kind, 
                     details, 
                     error_file, 
                     error_line);
    value->value.err.reported = TRIGGER_TRUE;
    runner->return_value = *value;
  }

  runner->prev_instruction = 0;
  runner->curr_instruction = 0;
  return TRIGGER_TRUE;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_check_for_error(tgr_runner_ptr runner, tgr_value_ptr value)
{
  return tgr_runner_check_for_error_full(runner, value, /*details=*/0);
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_make_error_full(tgr_runner_ptr runner, 
                                                tgr_error_kind kind,
                                                const void* details)
{
  tgr_value errorValue = tgr_error(kind);
  tgr_runner_check_for_error_full(runner, &errorValue, details);
  return errorValue;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_make_error(tgr_runner_ptr runner, tgr_error_kind kind)
{
  return tgr_runner_make_error_full(runner, kind, /*details=*/0);
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_execute_binary_expression(tgr_runner_ptr runner, 
                                                                   tgr_value_ptr left, 
                                                                   tgr_value_ptr right, 
                                                                   tgr_instruction_ptr instruction)
{
  if (tgr_runner_check_for_error(runner, left)) {
    return TRIGGER_FALSE;
  }
  if (tgr_runner_check_for_error(runner, right)) {
    left = right;
    return TRIGGER_FALSE;
  }
  if (runner->in_false_block) {
    return TRIGGER_TRUE;
  }

  switch (instruction->kind) {
    case c_tgr_instruction_assign:
      *left = tgr_value_do_assign(left, right);
      break;
    case c_tgr_instruction_equal:
      *left = tgr_value_is_equal(left, right);
      break;
    case c_tgr_instruction_not_equal:
      *left = tgr_value_is_not_equal(left, right);
      break;
    case c_tgr_instruction_greater:
      *left = tgr_value_is_greater(left, right);
      break;
    case c_tgr_instruction_greater_or_equal:
      *left = tgr_value_is_greater_or_equal(left, right);
      break;
    case c_tgr_instruction_less:
      *left = tgr_value_is_less(left, right);
      break;
    case c_tgr_instruction_less_or_equal:
      *left = tgr_value_is_less_or_equal(left, right);
      break;
    case c_tgr_instruction_multiply:
      *left = tgr_value_do_multiply(left, right);
      break;
    case c_tgr_instruction_divide:
      *left = tgr_value_do_divide(left, right);
      break;
    case c_tgr_instruction_plus:
      *left = tgr_value_do_plus(left, right);
      break;
    case c_tgr_instruction_minus:
      *left = tgr_value_do_minus(left, right);
      break;
    case c_tgr_instruction_at:
      *left = tgr_value_do_at(left, right);
      break;
    case c_tgr_instruction_field:
      *left = tgr_value_get_field(left, right);
      break;
  }
  if (tgr_runner_check_for_error(runner, left)) {
    return TRIGGER_FALSE;
  }
  return TRIGGER_TRUE;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_execute_unary_expression(tgr_runner_ptr runner, 
                                                                  tgr_value_ptr operand, 
                                                                  tgr_instruction_ptr instruction)
{
  if (tgr_runner_check_for_error(runner, operand)) {
    return TRIGGER_FALSE;
  }

  if (runner->in_false_block) {
    return TRIGGER_TRUE;
  }

  switch (instruction->kind) {
    case c_tgr_instruction_not:
      *operand = tgr_value_do_not(operand);
      break;
    case c_tgr_instruction_inc:
      *operand = tgr_value_do_inc(operand);
      break;
    case c_tgr_instruction_dec:
      *operand = tgr_value_do_dec(operand);
      break;
  }

  if (tgr_runner_check_for_error(runner, operand)) {
    return TRIGGER_FALSE;
  }
  return TRIGGER_TRUE;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_execute_built_in_function(tgr_runner_ptr runner, 
                                                                   tgr_value_ptr arg, 
                                                                   tgr_instruction_ptr instruction)
{
  if (tgr_runner_check_for_error(runner, arg)) {
    return TRIGGER_FALSE;
  
  } else if (runner->in_false_block) {
    return TRIGGER_TRUE;
  
  } else {
    const char* func_file = 0;
    unsigned int func_line = 0;
    tgr_runner_get_position_for(runner, runner->prev_instruction, &func_file, &func_line);

    switch (instruction->kind) {
      case c_tgr_instruction_report: 
        tgr_handle_report(runner->running_data.trigger->name, 
                          tgr_value_get_string(arg), 
                          func_file, 
                          func_line);
        *arg = tgr_void();
        break;
      case c_tgr_instruction_assert: 
        *arg = tgr_runner_make_error(runner, c_tgr_error_deprecated_assert);
        break;
      case c_tgr_instruction_fail:
        tgr_handle_fail(runner->running_data.trigger->name,
                          tgr_value_get_string(arg),
                          func_file,
                          func_line);
        *arg = tgr_void();
        break;
    }
    return TRIGGER_TRUE;
  }
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_execute_bool_cast(tgr_runner_ptr runner, 
                                                           tgr_value_ptr value)
{
  if (tgr_runner_check_for_error(runner, value)) {
    return TRIGGER_FALSE;
  }

  if (runner->in_false_block) {
    return TRIGGER_TRUE;
  }

  *value = tgr_value_get_bool_value(value);

  if (tgr_runner_check_for_error(runner, value)) {
    return TRIGGER_FALSE;
  }
  return TRIGGER_TRUE;
}

TRIGGER_DECL
TRIGGER_BOOLEAN TRIGGER_CDECL tgr_runner_parse_args(tgr_runner_ptr runner, tgr_args_ptr args)
{
  while (runner->curr_instruction && runner->curr_instruction->kind == c_tgr_instruction_with_arg) {
    const char* name = tgr_value_get_string(&runner->curr_instruction->arg);
    tgr_value arg;

    tgr_runner_go_to_next_instruction(runner);
    arg = tgr_runner_parse_primary_expression(runner);
    tgr_args_add(args, name, arg);
    if (tgr_runner_check_for_error(runner, &arg)) {
      return TRIGGER_FALSE;
    }

  }
  return TRIGGER_TRUE;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_primary_expression(tgr_runner_ptr runner)
{
  tgr_value result = tgr_void();

  if (!runner->curr_instruction) {
    return tgr_runner_make_error(runner, c_tgr_error_unexpected_end_of_tokens);
  }

  tgr_runner_go_to_next_instruction(runner);
  if (runner->prev_instruction->kind == c_tgr_instruction_arg) {
    tgr_value index = tgr_instruction_has_arg(runner->prev_instruction) ? 
                        runner->prev_instruction->arg : tgr_runner_parse_primary_expression(runner);
    if (tgr_runner_check_for_error(runner, &index)) {
      result = index;
    
    } else if (!runner->in_false_block) {
      result = tgr_args_get_arg(&runner->running_data.args, tgr_value_get_string(&index));
      tgr_runner_check_for_error(runner, &result);
    }
    
  } else if (runner->prev_instruction->kind == c_tgr_instruction_value) {
    result = runner->prev_instruction->arg;

  } else if (runner->prev_instruction->kind == c_tgr_instruction_left_paren) {
    result = tgr_runner_parse_assignment_expression(runner);
    if (runner->curr_instruction && 
        runner->curr_instruction->kind == c_tgr_instruction_right_paren)
    {
      tgr_runner_go_to_next_instruction(runner);
    } else {
      result = tgr_runner_make_error(runner, c_tgr_error_missing_right_paren);
    }
    
  } else if (runner->prev_instruction->kind == c_tgr_instruction_assert ||
             runner->prev_instruction->kind == c_tgr_instruction_fail   ||
             runner->prev_instruction->kind == c_tgr_instruction_report)
  {
    tgr_instruction_ptr operation = runner->prev_instruction;

    result = tgr_instruction_has_arg(runner->prev_instruction) ? 
                        runner->prev_instruction->arg : tgr_runner_parse_primary_expression(runner);
    tgr_runner_execute_built_in_function(runner, &result, operation);
    
  } else if (runner->prev_instruction->kind == c_tgr_instruction_execute) {
    tgr_value arg = runner->prev_instruction->arg;
    if (tgr_value_get_func_pointer(&arg) == 0) {
      result = tgr_runner_make_error(runner, c_tgr_error_null_func_ptr);
    
    } else {
      tgr_external_func_ptr funcPtr = (tgr_external_func_ptr)tgr_value_get_func_pointer(&arg);

      struct tgr_args args;
      tgr_args_initialize(&args);
      if (!tgr_runner_parse_args(runner, &args)) {
        result = args.last_arg->value;
      
      } else if (!runner->in_false_block) {
        result = funcPtr(&runner->running_data, &args);
        tgr_runner_check_for_error(runner, &result);
      }
      tgr_args_clear(&args);
    }
  
  } else if (runner->prev_instruction->kind == c_tgr_instruction_run_id) {
    result = tgr_uint(runner->running_data.run_id);

  } else {
    result = tgr_runner_make_error(runner, c_tgr_error_expected_an_expression);
  }
  return result;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_postfix_expression(tgr_runner_ptr runner)
{
  tgr_value value = tgr_runner_parse_primary_expression(runner);
  while (runner->curr_instruction &&
         (runner->curr_instruction->kind == c_tgr_instruction_at ||
          runner->curr_instruction->kind == c_tgr_instruction_field))
  {
    tgr_instruction_ptr operation = runner->curr_instruction;
    tgr_value operand;

    tgr_runner_go_to_next_instruction(runner);
    operand = tgr_instruction_has_arg(runner->prev_instruction) ? 
                        runner->prev_instruction->arg : tgr_runner_parse_primary_expression(runner);
    if (!tgr_runner_execute_binary_expression(runner, &value, &operand, operation)) {
      return value;
    }
  }
  return value;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_unary_expression(tgr_runner_ptr runner)
{
  if (!runner->curr_instruction) {
    return tgr_runner_make_error(runner, c_tgr_error_unexpected_end_of_tokens);
  }

  if (runner->curr_instruction->kind == c_tgr_instruction_not ||
      runner->curr_instruction->kind == c_tgr_instruction_inc ||
      runner->curr_instruction->kind == c_tgr_instruction_dec)
  {
    tgr_instruction_ptr operation = runner->curr_instruction;
    tgr_value value;

    tgr_runner_go_to_next_instruction(runner);
    value = tgr_instruction_has_arg(runner->prev_instruction) ?
                         runner->prev_instruction->arg : tgr_runner_parse_unary_expression(runner);
    tgr_runner_execute_unary_expression(runner, &value, operation);
    return value;
  
  } else {
    return tgr_runner_parse_postfix_expression(runner);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_multiplicative_expression(tgr_runner_ptr runner)
{
  tgr_value left = tgr_runner_parse_unary_expression(runner);
  while (runner->curr_instruction && 
         (runner->curr_instruction->kind == c_tgr_instruction_multiply ||
          runner->curr_instruction->kind == c_tgr_instruction_divide))
  {
    tgr_instruction_ptr operation = runner->curr_instruction;
    tgr_value right;

    tgr_runner_go_to_next_instruction(runner);
    right = tgr_instruction_has_arg(runner->prev_instruction) ?
                         runner->prev_instruction->arg : tgr_runner_parse_unary_expression(runner);
    if (!tgr_runner_execute_binary_expression(runner, &left, &right, operation)) {
      return left;
    }
  }
  return left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_additive_expression(tgr_runner_ptr runner)
{
  tgr_value left = tgr_runner_parse_multiplicative_expression(runner);
  while (runner->curr_instruction && 
         (runner->curr_instruction->kind == c_tgr_instruction_plus ||
          runner->curr_instruction->kind == c_tgr_instruction_minus))
  {
    tgr_instruction_ptr operation = runner->curr_instruction;
    tgr_value right;

    tgr_runner_go_to_next_instruction(runner);
    right = tgr_instruction_has_arg(runner->prev_instruction) ?
                 runner->prev_instruction->arg : tgr_runner_parse_multiplicative_expression(runner);
    if (!tgr_runner_execute_binary_expression(runner, &left, &right, operation)) {
      return left;
    }
  }
  return left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_relational_expression(tgr_runner_ptr runner)
{
  tgr_value left = tgr_runner_parse_additive_expression(runner);
  while (runner->curr_instruction && 
         runner->curr_instruction->kind >= c_tgr_instruction_greater &&
         runner->curr_instruction->kind <= c_tgr_instruction_less_or_equal)
  {
    tgr_instruction_ptr operation = runner->curr_instruction;
    tgr_value right;

    tgr_runner_go_to_next_instruction(runner);
    right = tgr_instruction_has_arg(runner->prev_instruction) ?
                       runner->prev_instruction->arg : tgr_runner_parse_additive_expression(runner);
    if (!tgr_runner_execute_binary_expression(runner, &left, &right, operation)) {
      return left;
    }
  }
  return left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_equality_expression(tgr_runner_ptr runner)
{
  tgr_value left = tgr_runner_parse_relational_expression(runner);
  while (runner->curr_instruction && 
          (runner->curr_instruction->kind == c_tgr_instruction_equal ||
          runner->curr_instruction->kind == c_tgr_instruction_not_equal))
  {
    tgr_instruction_ptr operation = runner->curr_instruction;
    tgr_value right;

    tgr_runner_go_to_next_instruction(runner);
    right = tgr_instruction_has_arg(runner->prev_instruction) ? 
                     runner->prev_instruction->arg : tgr_runner_parse_relational_expression(runner);
    if (!tgr_runner_execute_binary_expression(runner, &left, &right, operation)) {
      return left;
    }
  }
  return left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_logical_and_expression(tgr_runner_ptr runner)
{
  tgr_value left = tgr_runner_parse_equality_expression(runner);
  while (runner->curr_instruction && runner->curr_instruction->kind == c_tgr_instruction_and) {
    if (!tgr_runner_execute_bool_cast(runner, &left)) {
      return left;
    } else {
      tgr_value right;

      if (!tgr_value_get_bool(&left)) ++runner->in_false_block;
      
      tgr_runner_go_to_next_instruction(runner);
      right = tgr_instruction_has_arg(runner->prev_instruction) ? 
                      runner->prev_instruction->arg : tgr_runner_parse_equality_expression(runner);
      if (!tgr_runner_execute_bool_cast(runner, &right)) {
        return right;
      }

      if (!tgr_value_get_bool(&left)) --runner->in_false_block;
      left = tgr_boolean(tgr_value_get_bool(&left) && tgr_value_get_bool(&right));
    }
  }
  return left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_logical_or_expression(tgr_runner_ptr runner)
{
  tgr_value left = tgr_runner_parse_logical_and_expression(runner);
  while (runner->curr_instruction && runner->curr_instruction->kind == c_tgr_instruction_or) {
    if (!tgr_runner_execute_bool_cast(runner, &left)) {
      return left;
    } else {
      tgr_value right;

      if (tgr_value_get_bool(&left)) ++runner->in_false_block;
      tgr_runner_go_to_next_instruction(runner);
      right = tgr_instruction_has_arg(runner->prev_instruction) ? 
                    runner->prev_instruction->arg : tgr_runner_parse_logical_and_expression(runner);
      if (!tgr_runner_execute_bool_cast(runner, &right)) {
        return right;
      }
      if (tgr_value_get_bool(&left)) --runner->in_false_block;
      left = tgr_boolean(tgr_value_get_bool(&left) || tgr_value_get_bool(&right));
    }
  }
  return left;
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_parse_assignment_expression(tgr_runner_ptr runner)
{
  tgr_value left = tgr_runner_parse_logical_or_expression(runner);
  if (runner->curr_instruction && runner->curr_instruction->kind == c_tgr_instruction_assign) {
    tgr_instruction_ptr operation = runner->curr_instruction;
    tgr_value right;

    tgr_runner_go_to_next_instruction(runner);
    right = tgr_instruction_has_arg(runner->prev_instruction) ? 
                    runner->prev_instruction->arg : tgr_runner_parse_assignment_expression(runner);
    if (!tgr_runner_execute_binary_expression(runner, &left, &right, operation)) {
      return left;
    }
  }
  return left;
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_runner_parse_statement(tgr_runner_ptr runner)
{
  if (!runner->curr_instruction) {
    /* epxected statement; */
    return;
  }

  if (runner->curr_instruction->kind == c_tgr_instruction_if) {
    tgr_value conditionValue;

    tgr_runner_go_to_next_instruction(runner);
    conditionValue = tgr_runner_parse_assignment_expression(runner);
    if (!tgr_runner_execute_bool_cast(runner, &conditionValue)) {
      return;
    }
    if (!tgr_value_get_bool(&conditionValue)) ++runner->in_false_block;
    tgr_runner_parse_statement(runner);
    if (!tgr_value_get_bool(&conditionValue)) --runner->in_false_block;

    if (runner->curr_instruction && runner->curr_instruction->kind == c_tgr_instruction_else) {
      tgr_runner_go_to_next_instruction(runner);
      if (tgr_value_get_bool(&conditionValue)) ++runner->in_false_block;
      tgr_runner_parse_statement(runner);
      if (tgr_value_get_bool(&conditionValue)) --runner->in_false_block;
    }

  } else if (runner->curr_instruction->kind == c_tgr_instruction_return) {
    tgr_value result;

    tgr_runner_go_to_next_instruction(runner);
    result = tgr_instruction_has_arg(runner->prev_instruction) ? 
                    runner->prev_instruction->arg : tgr_runner_parse_assignment_expression(runner);
    if (tgr_runner_check_for_error(runner, &result)) {
      return;
    }
    if (!runner->in_false_block) {
      runner->return_value = result;
      runner->curr_instruction = 0;
    }
  } else if (runner->curr_instruction->kind == c_tgr_instruction_left_brace) {
    tgr_runner_go_to_next_instruction(runner);
    while (runner->curr_instruction && 
           runner->curr_instruction->kind != c_tgr_instruction_right_brace)
    {
      tgr_runner_parse_statement(runner);
    }
    if (runner->curr_instruction) {
      tgr_runner_go_to_next_instruction(runner);
    }
  } else {
    tgr_runner_parse_assignment_expression(runner);
  }
}

TRIGGER_DECL
tgr_value TRIGGER_CDECL tgr_runner_run(tgr_runner_ptr runner)
{
  tgr_trigger_ptr trigger = tgr_get_triggers()->first;

  for (; trigger; trigger = trigger->next) {
    if (tgr_strcmp(runner->triggerable_name, trigger->name) == 0 &&
        runner->run_mode == trigger->run_mode)
    {
      runner->running_data.trigger = trigger;
      runner->running_data.run_id = ++(trigger->number_of_runs);
      runner->prev_instruction = 0;
      runner->curr_instruction = trigger->code.instructions.first;
      runner->in_false_block = TRIGGER_FALSE;
      
      tgr_runner_skip_directives(runner);
      while (runner->curr_instruction) {
        tgr_runner_parse_statement(runner);
      }
    }
  }
  return runner->return_value;
}

TRIGGER_DECL
void TRIGGER_CDECL tgr_runner_add_arg(tgr_runner_ptr runner, const char* name, const tgr_value arg)
{
  tgr_args_add(&runner->running_data.args, name, arg);
}

/**************************************************************************************************/
#endif /* TRIGGER_IMPLEMENTATION */

TRIGGER_EXTERN_C_END

#endif /* __trigger_c_runner_h__ */
