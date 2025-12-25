/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */


#ifndef __trigger_cpp_Runner_h__
#define __trigger_cpp_Runner_h__

#include <trigger/cpp/RValue.h>

TRIGGER_NAMESPACE_START


class RunnerHelper
{
public:
  RunnerHelper(const char* name, tgr_run_mode run_mode)
    : mRunner(tgr_runner_alloc(name, run_mode, /*prev_runner=*/0))
  {
  }

  RunnerHelper(const RunnerHelper& other)
    : mRunner(other.mRunner)
  {
    ((RunnerHelper&)other).mRunner = 0;
  }

  RunnerHelper& WithArg(const char* name, RValue value)
  {
    if (mRunner) {
      tgr_runner_add_arg(mRunner, name, value);
    }
    return *this;
  }

  RunnerHelper& WithArg(const char* name, const volatile void* obj, tgr_type_ptr type)
  {
    if (mRunner) {
      tgr_runner_add_arg(mRunner, name, tgr_object(obj, type));
    }
    return *this;
  }

  RunnerHelper& WithIntArg(const char* name, int value)
  {
    if (mRunner) {
      tgr_runner_add_arg(mRunner, name, tgr_int(value));
    }
    return *this;
  }

  RunnerHelper& WithRefArg(const char* name, const volatile void* ref, tgr_type_ptr type)
  {
    if (mRunner) {
      tgr_runner_add_arg(mRunner, name, tgr_object(ref, tgr_ref_type(type)));
    }
    return *this;
  }

  RunnerHelper& WithPtrArg(const char* name, const volatile void* ref, tgr_type_ptr type)
  {
    if (mRunner) {
      tgr_runner_add_arg(mRunner, name, tgr_object(ref, tgr_ptr_type(type)));
    }
    return *this;
  }

  RunnerHelper* operator->()
  {
    return this;
  }

  Value End()
  {
    if (mRunner) {
      Value result = tgr_runner_run(mRunner);
      tgr_runner_destroy(mRunner);
      mRunner = 0;
      return result;
    } else {
      return tgr_void();
    }
  }

private:

  tgr_runner* mRunner;
};


class Runner
{
public:

  static RunnerHelper RunTrigger(const char* name, tgr_run_mode run_mode)
  {
    return RunnerHelper(name, run_mode);
  }
};

TRIGGER_NAMESPACE_END

#endif /* __trigger_cpp_Runner_h__ */
