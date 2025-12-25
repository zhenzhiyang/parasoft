/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#include "cpptest.h"

/* For compatibility. Check if the following macro is defined. */
#ifndef CPPTEST_STD_HEADERS_ALLOWED
#  define CPPTEST_STD_HEADERS_ALLOWED 1
#endif

#if CPPTEST_STD_HEADERS_ALLOWED

#include <stdio.h>

#if CPPTEST_THREADS == 0 && CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_POSIX
#include <pthread.h>
#endif

#if CPPTEST_HAS_UNISTD_HEADER
#include <unistd.h>
#endif

#if CPPTEST_HAS_FCNTL_HEADER
#include <fcntl.h>
#endif

#if CPPTEST_HAS_SIGNAL_HEADER
#include <signal.h>
#endif

#if CPPTEST_HAS_UTIME_HEADER
#include <sys/types.h>
#include <utime.h>
#endif

#if CPPTEST_HAS_SYS_TIME_HEADER
#include <sys/time.h>
#endif

#if CPPTEST_HAS_SYS_UIO_HEADER
#include <sys/uio.h>
#endif

#include <assert.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>


#undef __THROW
#define __THROW

#undef __nonnull
#define __nonnull(a)

#ifndef __const
#define __const const
#endif

#ifndef __restrict
#define __restrict
#endif

#if defined(_MSC_VER) && defined(_WCTYPE_T_DEFINED)
#define _WINT_T
#endif
#if defined(_WINTT)
#define _WINT_T
#endif

#ifdef __cplusplus
extern "C" {
#endif

void CppTest_Safe_Stub___assert_fail (__const char *__assertion, __const char *__file,
			   unsigned int __line, __const char *__function) __THROW
{
    cpptestAssertCall(__assertion, __file, __line);
}

void CppTest_Safe_Stub___assert_perror_fail (int __errnum, __const char *__file,
				  unsigned int __line,
				  __const char *__function) __THROW
{
    cpptestAssertCall(strerror(__errnum), __file, __line);
}

void CppTest_Safe_Stub___assert (const char *__assertion, const char *__file, int __line)
     __THROW
{
    cpptestAssertCall(__assertion, __file, __line);
}

#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 600000)
    /* Standarized in 'C Library ABI for the the ARM Architecture':
     *      void __aeabi_assert(const char *expr, const char *file, int line); */
void CppTest_Safe_Stub___aeabi_assert(const char *p1, const char *__file, int __line) __THROW
{
    cpptestAssertCall(p1, __file, __line);
}
#endif /* defined(__ARMCC_VERSION) && defined(__ARMCC_VERSION >= 600000) */

#ifdef __TI_COMPILER_VERSION__

void CppTest_Safe_Stub__assert(int expr, const char * msg) __THROW
{
    if (expr == 0) {
        cpptestAssertCall(msg, 0, 0U);
    }
}
#elif defined(__ghs__) && ((defined(__V850E) && (__GHS_VERSION_NUMBER <= 200)) || (defined(__PowerPC) && (__GHS_VERSION_NUMBER >= 201312)))

#  if defined(__PowerPC) && __GHS_VERSION_NUMBER >= 201714
#    if defined(__ATTRIBUTES)
int _assert(const char *, const char *, int) __attribute__((__noreturn__));
#    else
int _assert(const char *, const char *, int);
#    endif
#  endif

int CppTest_Safe_Stub__assert(const char *p1, const char *__file, int __line)
{
    cpptestAssertCall(p1, __file, __line);
}

#  if defined(__PowerPC) && __GHS_VERSION_NUMBER >= 201714
#    if defined(__ATTRIBUTES)
int _assert_(const char *, const char *, int, const char *) __attribute__((__noreturn__));
#    else
int _assert_(const char *, const char *, int, const char *);
#    endif

int CppTest_Safe_Stub__assert_(const char *p1, const char *__file, int __line, const char *__func)
{
    cpptestAssertCall(p1, __file, __line);
}
#  endif

#endif

void CppTest_Safe_Stub_exit (int __status) __THROW
{
    cpptestExitCall(__status);
}

int CppTest_Safe_Stub_raise (int __sig) __THROW
{
    cpptestRiseCall(__sig);
    return 0;
}

int CppTest_Safe_Stub_graise (int __sig) __THROW
{
    cpptestRiseCall(__sig);
    return 0;
}

void CppTest_Safe_Stub_abort (void) __THROW
{
    cpptestAbortCall();
}

/* 3.3 Resizing the Data Segment */

#if CPPTEST_HAS_UNISTD_HEADER
int CppTest_Safe_Stub_brk (void *__addr) __THROW
{
    return 0;
}

#if defined (CPPTEST_VXWORKS) || defined (__ARMCC_VERSION)
void *CppTest_Safe_Stub_sbrk (ptrdiff_t __delta) __THROW
{
    return 0;
}
#elif defined(_BSD_SOURCE) || defined(_SVID_SOURCE)
void *CppTest_Safe_Stub_sbrk (intptr_t __delta) __THROW
{
    return 0;
}
#endif
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 12.3 Opening Streams */

FILE *CppTest_Safe_Stub_fopen (__const char *__restrict __filename, __const char *__restrict __modes)
{
    return 0;
}

#ifdef __USE_LARGEFILE64 
FILE *CppTest_Safe_Stub_fopen64 (__const char *__restrict __filename, __const char *__restrict __modes)
{
    return 0;
}
#endif

FILE *CppTest_Safe_Stub_freopen (__const char *__restrict __filename, __const char *__restrict __modes,
       FILE *__restrict __stream)
{
    return 0;
}

#ifdef __USE_LARGEFILE64 
FILE *CppTest_Safe_Stub_freopen64 (__const char *__restrict __filename, __const char *__restrict __modes,
       FILE *__restrict __stream)
{
    return 0;
}
#endif

/* 12.7 Simple Output by Characters or Lines */

int CppTest_Safe_Stub_fputc (int __c, FILE *__stream)
{
    return 0;
}

#if defined(_WINT_T)
wint_t CppTest_Safe_Stub_fputwc (wchar_t __c, FILE *__stream)
{
    return 0;
}
#endif

int CppTest_Safe_Stub_fputc_unlocked(int __c, FILE *__stream)
{
    return 0;
}

#if defined(_WINT_T)
/* GNU extension */
wint_t CppTest_Safe_Stub_fputwc_unlocked(wint_t __c, FILE *__stream)
{
    return 0;
}
#endif

int CppTest_Safe_Stub_putc (int __c, FILE *__stream)
{
    return 0;
}

#if defined(_WINT_T)
wint_t CppTest_Safe_Stub_putwc (wchar_t __c, FILE *__stream)
{
    return 0;
}
#endif

int CppTest_Safe_Stub_putc_unlocked (int __c, FILE *__stream)
{
    return 0;
}

#if defined(_WINT_T)
/* GNU extension */
wint_t CppTest_Safe_Stub_putwc_unlocked (wchar_t __c, FILE *__stream)
{
    return 0;
}
#endif

int CppTest_Safe_Stub_putchar (int C)
{
    return 0;
}

#if defined(_WINT_T)
wint_t CppTest_Safe_Stub_putwchar (wchar_t C)
{
    return 0;
}
#endif

int CppTest_Safe_Stub_putchar_unlocked (int C)
{
    return 0;
}

#if defined(_WINT_T)
/* GNU extension */
wint_t CppTest_Safe_Stub_putwchar_unlocked (wchar_t C)
{
    return 0;
}
#endif

int CppTest_Safe_Stub_fputs (__const char *__restrict __s, FILE *__restrict __stream)
{
    return 0;
}

int CppTest_Safe_Stub_fputws (__const wchar_t *__restrict __s, FILE *__restrict __stream)
{
    return 0;
}

/* GNU extension */
int CppTest_Safe_Stub_fputs_unlocked (__const char *__restrict __s, FILE *__restrict __stream)
{
    return 0;
}

/* GNU extension */
int CppTest_Safe_Stub_fputws_unlocked (__const wchar_t *__restrict __s, FILE *__restrict __stream)
{
    return 0;
}

int CppTest_Safe_Stub_puts (const char* __s)
{
    return 0;
}

int CppTest_Safe_Stub_putw (int __w, FILE *__stream)
{
    return 0;
}

/* 12.11 Block Input/Output */

size_t CppTest_Safe_Stub_fwrite (__const void *__restrict __ptr, size_t __size,
       size_t __n, FILE *__restrict __s)
{
    return 0;
}

size_t CppTest_Safe_Stub_fwrite_unlocked (__const void *__restrict __ptr, size_t __size,
       size_t __n, FILE *__restrict __s)
{
    return 0;
}

/* 12.12.7 Formated Output Functions */

int CppTest_Safe_Stub_fprintf (FILE *__restrict __stream, __const char *__restrict __format, ...)
{
    return 0;
}

int CppTest_Safe_Stub_wfprintf (FILE *__restrict __stream, __const wchar_t *__restrict __format, ...)
{
    return 0;
}

/* 12.12.9 Variable Arguments Output Functions */

#ifndef __VXWORKS__
int CppTest_Safe_Stub_vfprintf (FILE *__restrict __s, __const char *__restrict __format, va_list __arg)
{
    return 0;
}

int CppTest_Safe_Stub_vfwprintf (FILE *__restrict __s, __const wchar_t *__restrict __format, va_list __arg)
{
    return 0;
}
#endif

/* 13.1 Opening and Closing Files */

#if CPPTEST_HAS_FCNTL_HEADER
int CppTest_Safe_Stub_open (__const char *__file, int __oflag, ...) __nonnull ((1))
{
    return 0;
}

#ifdef __USE_LARGEFILE64 
int CppTest_Safe_Stub_open64 (__const char *__file, int __oflag, ...) __nonnull ((1))
{
    return 0;
}
#endif

int CppTest_Safe_Stub_creat (__const char *__file, mode_t __mode) __nonnull ((1))
{
    return 0;
}

#ifdef __USE_LARGEFILE64 
int CppTest_Safe_Stub_creat64 (__const char *__file, mode_t __mode) __nonnull ((1))
{
    return 0;
}
#endif
#endif /* CPPTEST_HAS_FCNTL_HEADER */

/* 13.2 Input and Output Primitives */

#if CPPTEST_HAS_UNISTD_HEADER
ssize_t CppTest_Safe_Stub_write (int __fd, __const void *__buf, size_t __n)
{
    return 0;
}

#ifdef __USE_UNIX98
ssize_t CppTest_Safe_Stub_pwrite (int __fd, __const void *__buf, size_t __n, off_t __o)
{
    return 0;
}
#endif
 
#ifdef __USE_LARGEFILE64 
ssize_t CppTest_Safe_Stub_pwrite64 (int __fd, __const void *__buf, size_t __n, __off64_t __o)
{
    return 0;
}
#endif
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 13.4 Descriptors and Streams */

FILE *CppTest_Safe_Stub_fdopen (int __fd, __const char *__restrict __modes)
{
    return 0;
}

/* 13.6 Fast Scatter-Gather I/O */

#if CPPTEST_HAS_SYS_UIO_HEADER
ssize_t CppTest_Safe_Stub_writev (int __fd, __const struct iovec *__v,
          int __c)
{
    return 0;
}
#endif /* CPPTEST_HAS_SYS_UIO_HEADER */

/* 13.7 Memory-mapped I/O */

#if CPPTEST_HAS_SYS_MMAN_HEADER
void *CppTest_Safe_Stub_mmap (void *ADDRESS, size_t LENGTH,int PROTECT,
        int FLAGS, int FILEDES, off_t OFFSET)
{
    return 0;
}

#ifdef __USE_LARGEFILE64 
void *CppTest_Safe_Stub_mmap64 (void *ADDRESS, size_t LENGTH,int PROTECT,
        int FLAGS, int FILEDES, __off64_t OFFSET)
{
}
#endif
#endif /* CPPTEST_HAS_SYS_MMAN_HEADER */

/* 13.10.1 Asynchronous Read and Write Operations */

#if CPPTEST_HAS_AIO_HEADER
int CppTest_Safe_Stub_aio_write (struct aiocb *AIOCBP)
{
    return 0;
}

#ifdef __USE_LARGEFILE64 
int CppTest_Safe_Stub_aio_write64 (struct aiocb *AIOCBP)
{
    return 0;
}
#endif
 
int CppTest_Safe_Stub_lio_listio (int MODE, struct aiocb *const LIST[], int
        NENT, struct sigevent *SIG)
{
    return 0;
}

#ifdef __USE_LARGEFILE64 
int CppTest_Safe_Stub_lio_listio64 (int MODE, struct aiocb *const LIST[], int
        NENT, struct sigevent *SIG)
{
    return 0;
}
#endif
#endif /* CPPTEST_HAS_AIO_HEADER */

/* 13.11 Control Operations on Files */

#if CPPTEST_HAS_SYS_STAT_HEADER
int CppTest_Safe_Stub_fcntl (int __fd, int __cmd, ...)
{
    return 0;
}
#endif /* CPPTEST_HAS_SYS_STAT_HEADER */

/* 14.4 Hard Links */

#if CPPTEST_HAS_UNISTD_HEADER
int CppTest_Safe_Stub_link (__const char *__from, __const char *__to)
     __THROW __nonnull ((1, 2))
{
    return 0;
}
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 14.5 Symbolic Links */

#if CPPTEST_HAS_UNISTD_HEADER
#if defined __USE_BSD || defined __USE_XOPEN_EXTENDED || defined __USE_XOPEN2K
int CppTest_Safe_Stub_symlink (__const char *__from, __const char *__to)
     __THROW __nonnull ((1, 2))
{
    return 0;
}
#endif
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 14.6 Deleting Files */

#if CPPTEST_HAS_UNISTD_HEADER
int CppTest_Safe_Stub_unlink (__const char *__name) __THROW __nonnull ((1))
{
    return 0;
}
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 14.8 Creating Directories */

#if CPPTEST_HAS_UNISTD_HEADER
int CppTest_Safe_Stub_rmdir (__const char *__path) __THROW __nonnull ((1))
{
    return 0;
}
#endif /* CPPTEST_HAS_UNISTD_HEADER */

int CppTest_Safe_Stub_remove (__const char *__filename) __THROW
{
    return 0;
}

/* 14.7 Renaming Files */

int CppTest_Safe_Stub_rename (__const char *__old, __const char *__new) __THROW
{
    return 0;
}

/* 14.8 Creating Directories */

#if CPPTEST_HAS_SYS_STAT_HEADER
int CppTest_Safe_Stub_mkdir (__const char *__s, mode_t __m)
{
    return 0;
}
#endif /* CPPTEST_HAS_SYS_STAT_HEADER */

/* 14.9.4 File Owner */

#if CPPTEST_HAS_UNISTD_HEADER
int CppTest_Safe_Stub_chown (__const char *__file, uid_t __owner, gid_t __group) __THROW __nonnull ((1))
{
    return 0;
}

#if defined __USE_BSD || defined __USE_XOPEN_EXTENDED
int CppTest_Safe_Stub_fchown (int __fd, uid_t __owner, gid_t __group) __THROW
{
    return 0;
}
#endif
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 14.9.7 Assigning File Permissions */

#if CPPTEST_HAS_SYS_STAT_HEADER
int CppTest_Safe_Stub_chmod (__const char *__s, mode_t __m)
{
    return 0;
}

int CppTest_Safe_Stub_fchmod (int __f, mode_t __m)
{
    return 0;
}
#endif /* CPPTEST_HAS_SYS_STAT_HEADER */

/* 14.9.9 File Times */

#if CPPTEST_HAS_UTIME_HEADER
int CppTest_Safe_Stub_utime (__const char *__s, const struct utimbuf *TIMES)
{
    return 0;
}
#endif /* CPPTEST_HAS_UTIME_HEADER */

#if CPPTEST_HAS_SYS_TIME_HEADER
int CppTest_Safe_Stub_utimes (__const char *__s, struct timeval TVP[2])
{
    return 0;
}

int CppTest_Safe_Stub_lutimes (__const char *__s, struct timeval TVP[2])
{
    return 0;
}

int CppTest_Safe_Stub_futimes (int FD, struct timeval TVP[2])
{
    return 0;
}
#endif

/* 14.9.10 File Size */

#if CPPTEST_HAS_UNISTD_HEADER
int CppTest_Safe_Stub_truncate (__const char *__file, off_t __length) __THROW __nonnull ((1))
{
    return 0;
}

# ifdef __USE_LARGEFILE64 
int CppTest_Safe_Stub_truncate64 (__const char *__file, __off64_t __length) __THROW __nonnull ((1))
{
    return 0;
}
#endif

int CppTest_Safe_Stub_ftruncate (int __fd, off_t __length) __THROW
{
    return 0;
}

#ifdef __USE_LARGEFILE64 
int CppTest_Safe_Stub_ftruncate64 (int __fd, __off64_t __length) __THROW
{
    return 0;
}
#endif
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 14.10 Making Special Files */

#if CPPTEST_HAS_SYS_STAT_HEADER
int CppTest_Safe_Stub_mknod (__const char *__s, mode_t __mode, dev_t __dev)
{
    return 0;
}
#endif /* CPPTEST_HAS_SYS_STAT_HEADER */

/* 14.11 Temporary Files */

FILE *CppTest_Safe_Stub_tmpfile (void)
{
    return 0;
}

#ifdef __USE_LARGEFILE64 
FILE *CppTest_Safe_Stub_tmpfile64 (void)
{
    return 0;
}
#endif

/* 15.2 Pipe to a Subprocess */

FILE *CppTest_Safe_Stub_popen (__const char *__s, __const char *__c)
{
    return 0;
}

/* 15.3 FIFO Special Files */

#if CPPTEST_HAS_SYS_STAT_HEADER
int CppTest_Safe_Stub_mkfifo (__const char *__s, mode_t MODE)
{
    return 0;
}
#endif /* CPPTEST_HAS_SYS_STAT_HEADER */

/* 24.6.2 Signaling Another Process */

#if CPPTEST_HAS_SIGNAL_HEADER
#ifdef __USE_POSIX
int CppTest_Safe_Stub_kill (pid_t __pid, int __sig) __THROW
{
    return 0;
}
#endif

#if defined __USE_BSD || defined __USE_XOPEN_EXTENDED
int CppTest_Safe_Stub_killpg (pid_t __pgrp, int __sig) __THROW
{
    return 0;
}
#endif
#endif /* CPPTEST_HAS_SIGNAL_HEADER */

/* 24.8.1 Using `pause' */

#if CPPTEST_HAS_UNISTD_HEADER
int CppTest_Safe_Stub_pause (void)
{
    return 0;
}
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 26.1 Running a Command */

int CppTest_Safe_Stub_system (__const char *__s)
{
    return 0;
}

/* 26.4 Creating a Process */

#if CPPTEST_HAS_UNISTD_HEADER
pid_t CppTest_Safe_Stub_fork (void) __THROW
{
    return 0;
}

#if defined __USE_BSD || defined __USE_XOPEN_EXTENDED
pid_t CppTest_Safe_Stub_vfork (void) __THROW
{
    return 0;
}
#endif /* Use BSD. */
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 26.5 Executing a File */

#if CPPTEST_HAS_UNISTD_HEADER
int CppTest_Safe_Stub_execv (__const char *__path, char *__const __argv[])
     __THROW __nonnull ((1))
{
    return 0;
}

int CppTest_Safe_Stub_execl (__const char *__path, __const char *__arg, ...)
     __THROW __nonnull ((1))
{
    return 0;
}

int CppTest_Safe_Stub_execve (__const char *__path, char *__const __argv[],
		   char *__const __envp[]) __THROW __nonnull ((1))
{
    return 0;
}

int CppTest_Safe_Stub_execle (__const char *__path, __const char *__arg, ...)
     __THROW __nonnull ((1))
{
    return 0;
}

int CppTest_Safe_Stub_execvp (__const char *__file, char *__const __argv[])
     __THROW __nonnull ((1))
{
    return 0;
}

int CppTest_Safe_Stub_execlp (__const char *__file, __const char *__arg, ...)
     __THROW __nonnull ((1))
{
    return 0;
}
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 27.7.2 Process Group Functions */

#if CPPTEST_HAS_UNISTD_HEADER
pid_t CppTest_Safe_Stub_setsid (void) __THROW
{
    return 0;
}

int CppTest_Safe_Stub_setpgid (pid_t __pid, pid_t __pgid) __THROW
{
    return 0;
}

int CppTest_Safe_Stub_setpgrp (void) __THROW
{
    return 0;
}
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 27.7.3 Functions for Controlling Terminal Access */

#if CPPTEST_HAS_UNISTD_HEADER
int CppTest_Safe_Stub_tcsetpgrp (int __fd, pid_t __pgrp_id) __THROW
{
    return 0;
}
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 29.6 Setting the User ID */

#if CPPTEST_HAS_UNISTD_HEADER
int CppTest_Safe_Stub_seteuid (uid_t NEWEUID)
{
    return 0;
}

#if defined __USE_BSD || defined __USE_XOPEN_EXTENDED
int CppTest_Safe_Stub_setreuid (uid_t __ruid, uid_t __euid) __THROW
{
    return 0;
}
#endif

int CppTest_Safe_Stub_setuid (uid_t __uid) __THROW
{
    return 0;
}
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* 29.7 Setting the Group IDs */

#if CPPTEST_HAS_UNISTD_HEADER
int CppTest_Safe_Stub_setgid (gid_t __gid) __THROW
{
    return 0;
}

int CppTest_Safe_Stub_chroot (__const char *__path) __THROW __nonnull ((1))
{
    return 0;
}

#if defined __USE_BSD || defined __USE_XOPEN_EXTENDED
int CppTest_Safe_Stub_lchown (__const char *__file, uid_t __owner, gid_t __group)
     __THROW __nonnull ((1))
{
    return 0;
}
#endif
#endif /* CPPTEST_HAS_UNISTD_HEADER */

/* Threads */


#if !defined(NO_SAFE_STUBS_FOR_PTHREAD) && CPPTEST_THREADS == 0 && \
    CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_POSIX
int CppTest_Safe_Stub_pthread_atfork (void (*__prepare) (void),
			   void (*__parent) (void),
			   void (*__child) (void)) __THROW
{
    return 0;
}

int CppTest_Safe_Stub_pthread_cond_signal (pthread_cond_t *__cond) __THROW
{
    return 0;
}

int CppTest_Safe_Stub_pthread_cond_wait (pthread_cond_t *__restrict __cond,
			      pthread_mutex_t *__restrict __mutex)
{
    return 0;
}

int CppTest_Safe_Stub_pthread_create (pthread_t *__restrict __threadp,
			   __const pthread_attr_t *__restrict __attr,
			   void *(*__start_routine) (void *),
			   void *__restrict __arg) __THROW
{
    return 0;
}

int CppTest_Safe_Stub_pthread_detach (pthread_t __th) __THROW
{
    return 0;
}

int CppTest_Safe_Stub_pthread_equal (pthread_t __thread1, pthread_t __thread2) __THROW
{
    return 0;
}

void CppTest_Safe_Stub_pthread_exit (void *__retval)
{
    return;
}

int CppTest_Safe_Stub_pthread_key_create (pthread_key_t *__key,
			       void (*__destr_function) (void *)) __THROW
{
    return 0;
}

int CppTest_Safe_Stub_pthread_kill(pthread_t thread, int signo)
{
    return 0;
}

int CppTest_Safe_Stub_pthread_mutex_lock (pthread_mutex_t *__mutex) __THROW
{
    return 0;
}

int CppTest_Safe_Stub_pthread_mutex_unlock (pthread_mutex_t *__mutex) __THROW
{
    return 0;
}

int CppTest_Safe_Stub_pthread_once (pthread_once_t *__once_control,
			 void (*__init_routine) (void))
{
    return 0;
}

int CppTest_Safe_Stub_pthread_setcancelstate (int __state, int *__oldstate)
{
    return 0;
}

int CppTest_Safe_Stub_pthread_setcanceltype (int __type, int *__oldtype)
{
    return 0;
}

int CppTest_Safe_Stub_pthread_setspecific (pthread_key_t __key,
				__const void *__pointer) __THROW
{
    return 0;
}

int CppTest_Safe_Stub_pthread_sigmask(int how, const sigset_t *newmask, sigset_t *oldmask)
{
    return 0;
}

void CppTest_Safe_Stub_pthread_testcancel (void)
{
    return;
}
#endif /* NO_SAFE_STUBS_FOR_PTHREAD */

#if CPPTEST_HAS_SIGNAL_HEADER
int CppTest_Safe_Stub_sigwait (__const sigset_t *__restrict __set, int *__restrict __sig)
     __nonnull ((1, 2))
{
    return 0;
}
#endif /* CPPTEST_HAS_SIGNAL_HEADER */

#ifdef __cplusplus
}
#endif

#endif /* CPPTEST_STD_HEADERS_ALLOWED */
