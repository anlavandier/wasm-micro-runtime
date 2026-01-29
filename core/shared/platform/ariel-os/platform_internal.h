#ifndef _PLATFORM_INTERNAL_H
#define _PLATFORM_INTERNAL_H

#include <inttypes.h>
#include <stdbool.h>
#include <stdarg.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


#ifndef BH_PLATFORM_ARIEL
#define BH_PLATFORM_ARIEL
#endif

#define BH_APPLET_PRESERVED_STACK_SIZE (2 * BH_KB)

typedef struct {
    int dummy;
} korp_thread;
typedef int korp_tid;
typedef int korp_mutex;
typedef unsigned int korp_sem;

/* korp_rwlock is used in platform_api_extension.h,
   we just define the type to make the compiler happy */
typedef struct {
    int dummy;
} korp_rwlock;

typedef struct {
    int dummy;
} korp_cond;


/* The below types are used in platform_api_extension.h,
   we just define them to make the compiler happy */
typedef int os_file_handle;
typedef void *os_dir_stream;
typedef int os_raw_file_handle;
typedef int os_poll_file_handle;
typedef unsigned int os_nfds_t;

typedef int os_timespec;

static inline os_file_handle
os_get_invalid_handle(void)
{
    return -1;
}

/* There is no MMU in Ariel so the function return 1024 to make the compiler
   happy */
static inline int
os_getpagesize()
{
    return 1024;
}






#endif /* end of _BH_PLATFORM_H */
