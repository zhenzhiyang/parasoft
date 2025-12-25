/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_fileutil_h__
#define __cpptest_fileutil_h__

#include "cpptest/common.h"

#include CPPTEST_stdio     /* Needed for fopen, perror, and fprintf */
#include CPPTEST_limits    /* Needed for PATH_MAX */
#include CPPTEST_string    /* Needed for strcmp */
#include <errno.h>         /* Needed for errno macros */
#ifndef CPPTEST_NOSYSTEM
#include <sys/stat.h>      /* Needed for mkdir */
#endif /* CPPTEST_NOSYSTEM */

#ifdef CPPTEST_LINUX
# include <libgen.h>        /* Needed for dirname */
# include <alloca.h>        /* Needed for alloca */
#endif /* CPPTEST_LINUX */

#if defined(CPPTEST_WIN32) && !defined(CPPTEST_CYGWIN)

# include <direct.h>    /* Needed for _S_IFDIR */
# include <stdlib.h>    /* Needed for stat */

# define mkdir(x, y) _mkdir(x)    /* Have to ignore perms. */
# define PATH_MAX 1024
# define S_ISDIR(x) (x & _S_IFDIR)
#else
# ifndef PATH_MAX
   /* PATH_MAX is not defined if GNU extensions are disabled.
    * (when -std=c11 is used instead of -std=gnu11)
    */
#  define PATH_MAX 4096
# endif
#endif /* CPPTEST_WIN32 and !CPPTEST_CYGWIN */

#if defined(CPPTEST_WIN32) && !defined(CPPTEST_CYGWIN)
/**
 * Return the directory of a path component.
 * @return "." for both an empty path and a path which is only "."
 * @return "/foo/bar/bletch" for "/foo/bar/bletch/zork.txt"
 */
static char* dirname(char* path)
{
    size_t last;
    char dir[PATH_MAX];
    char drive[3];
    int  absolute = 0;

    /* If null pointer, or empty string, or no '/' found, then return "." */
    if (!path || (path[0] == '\0') || (strchr(path, '/') == 0)) {
        return ".";
    }

    memset(dir, 0, sizeof(dir));
    _splitpath(path, drive, dir, 0, 0);
    if (strlen(dir) == 1) {
        if (dir[0] == '/' || dir[0] == '\\') {
            absolute = 1;
        }
    }
    _makepath(path, drive, dir, 0, 0);
    last = strlen(path) -1;
    if (!absolute) {
        if (path[last] == '/' || path[last] == '\\') {
            path[last] = '\0';
        }
    }
    return path;
}
#endif /* CPPTEST_WIN32 and !CPPTEST_CYGWIN */


#if (defined(CPPTEST_LINUX) || defined(CPPTEST_WIN32)) \
     && !defined(CPPTEST_CYGWIN) && !defined(CPPTEST_NOSYSTEM) \
     && !defined(CPPTEST_VXWORKS)

#define CPPTEST_MKPATH

/**
 * Make a directory, including any subdirectories using the given mode for
 * permissions.
 * @param path The path to create this is expected to be a directory
 * path, not a filename path. For example, for /path/to/foo.txt,
 * "path" should point to: "/path/to", not "/path/to/foo.txt".
 * @param mode the permissions mode to use for the created subdirectories.
 * @return -1 on error and set errno appropriately.
 * @return 0 on success.
 * @note This will fail for any reason that mkdir may fail, if the
 * directories cannot be created.
 */
static int mkpath(const char *path, int mode)
{
    char        tmp[PATH_MAX];
    char        *dir;
    int         r;
    struct stat buf;

    if (!path) {
        errno = EINVAL;
        return -1;
    }
    if (strcmp(path, ".") == 0) {
        return 0;
    }
    strcpy(tmp, path);
    if (stat(tmp, &buf) == 0) {
        if (!S_ISDIR(buf.st_mode)) {
            errno = ENOTDIR;
            return -1;
        }
        return 0;
    }
    dir = dirname(tmp);
    r = mkpath(dir, mode);
    if (r < 0) {
        return r;
    }
    r = mkdir(path, (unsigned int)mode);
    if (r < 0 && errno == EEXIST) {
        return 0;
    }
    return r;
}
#endif /* (defined(CPPTEST_LINUX) || defined(CPPTEST_WIN32)) \
     && !defined(CPPTEST_CYGWIN) && !defined(CPPTEST_NOSYSTEM) \
     && !defined(CPPTEST_VXWORKS) */

static FILE* CDECL_CALL cpptestFileOpen(const char* filename, const char* mode)
{
#ifdef CPPTEST_MKPATH
    /**
     * The dirname() call *modifies* the input string.  So a copy must be made
     * to preserve the original.
     */
    char file[PATH_MAX];
    char *dir;
    strcpy(file, filename);

    dir = dirname(file);
    if (strcmp(dir, ".") != 0) {
        if (mkpath(file, 0755) < 0) {
            fprintf(stderr, "Cannot make %s: ", dir);
            perror("");
        }
    }
#endif /* (CPPTEST_LINUX or CPPTEST_WIN32) && !CPPTEST_CYGWIN && !CPPTEST_NOSYSTEM && !CPPTEST_VXWORKS */
    return fopen(filename, mode);
}

#endif  /* __cpptest_fileutil_h__ */
