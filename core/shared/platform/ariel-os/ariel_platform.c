/*
 *
 *
 *
 */

#include "platform_api_vmcore.h"
// #include "platform_api_extension.h"

/****************************************************
 *                     Section 1                    *
 *        Interfaces required by the runtime        *
 ****************************************************/


/**
 * Initialize the platform internal resources if needed,
 * this function is called by wasm_runtime_init() and
 * wasm_runtime_full_init()
 *
 * @return 0 if success
 */
int
bh_platform_init(void)
{
    return 0;
}

/**
 * Destroy the platform internal resources if needed,
 * this function is called by wasm_runtime_destroy()
 */
void
bh_platform_destroy(void)
{

}

/**
 ******** memory allocator APIs **********
 */
void *ariel_malloc(unsigned size);
void *ariel_realloc(void *ptr, unsigned size);
void ariel_free(void *ptr);

void *
os_malloc(unsigned size)
{
    return ariel_malloc(size);
}



void *
os_realloc(void *ptr, unsigned size)
{
    return ariel_realloc(ptr, size);
}

void
os_free(void *ptr)
{
    return ariel_free(ptr);
}

/**
 * Note: the above APIs can simply return NULL if wasm runtime
 *       isn't initialized with Alloc_With_System_Allocator.
 *       Refer to wasm_runtime_full_init().
 */

/**
 * The above API will return NULL and static allocation will be used.
 */

int
os_printf(const char *format, ...)
{
    return 0;
}

int
os_vprintf(const char *format, va_list ap)
{
    return 0;
}

uint64 ariel_time_get_boot_us();

/**
 * Get microseconds after boot.
 */
uint64
os_time_get_boot_us(void)
{
    return ariel_time_get_boot_us();
}


/**
 * Get thread-specific CPU-time clock in microseconds
 */
uint64
os_time_thread_cputime_us(void)
{
    return ariel_time_get_boot_us();
}

/**
 * Get current thread id.
 * Implementation optional: Used by runtime for logging only.
 */
korp_tid
os_self_thread(void)
{
    return 0;
}

/**
 * Get current thread's stack boundary address, used for runtime
 * to check the native stack overflow. Return NULL if it is not
 * easy to implement, but may have potential issue.
 */
uint8 *
os_thread_get_stack_boundary(void)
{
    return NULL;
}

/**
 * Set whether the MAP_JIT region write protection is enabled for this thread.
 * Pass true to make the region executable, false to make it writable.
 */
void
os_thread_jit_write_protect_np(bool enabled) { }

/**
 ************** mutext APIs ***********
 *  vmcore:  Not required until pthread is supported by runtime
 *  app-mgr: Must be implemented
 */

int
os_mutex_init(korp_mutex *mutex)
{
    return 0;
}

int
os_mutex_destroy(korp_mutex *mutex)
{
    return 0;
}

int
os_mutex_lock(korp_mutex *mutex)
{
    return 0;
}

int
os_mutex_unlock(korp_mutex *mutex)
{
    return 0;
}

/**************************************************
 *                    Section 2                   *
 *            APIs required by WAMR AOT           *
 **************************************************/



void *
os_mmap(void *hint, size_t size, int prot, int flags, os_file_handle file)
{
    void *addr;

    if (size >= UINT32_MAX)
        return NULL;

    if ((addr = BH_MALLOC((uint32)size)))
        memset(addr, 0, (uint32)size);

    return addr;
}

void
os_munmap(void *addr, size_t size) {
    return BH_FREE(addr);
}

int
os_mprotect(void *addr, size_t size, int prot)
{
    return 0;
}


/* Doesn't guarantee that protection flags will be preserved.
   os_mprotect() must be called after remapping. */
void *
os_mremap(void *old_addr, size_t old_size, size_t new_size) {
    return os_mremap_slow(old_addr, old_size, new_size);
}


/**
 * Flush cpu data cache, in some CPUs, after applying relocation to the
 * AOT code, the code may haven't been written back to the cpu data cache,
 * which may cause unexpected behaviour when executing the AOT code.
 * Implement this function if required, or just leave it empty.
 */
void
os_dcache_flush(void) { }


/**
 * Flush instruction cache.
 */
void
os_icache_flush(void *start, size_t len) { }


os_raw_file_handle
os_invalid_raw_handle(void)
{
    return -1;
}

void *
bsearch (const void *key, const void *base0,
         size_t nmemb, size_t size,
         int (*compar)(const void *, const void *))
{
	const char *base = (const char *) base0;
	int lim, cmp;
	const void *p;

	for (lim = nmemb; lim != 0; lim >>= 1) {
		p = base + (lim >> 1) * size;
		cmp = (*compar)(key, p);
		if (cmp == 0)
			return (void *)p;
		if (cmp > 0) {	/* key > p: move right */
			base = (const char *)p + size;
			lim--;
		} /* else move left */
	}
	return (NULL);
}

// int snprintf(char *buf, size_t count, const char *format, ...) { return 0; }
// int vsnprintf(char *buf, size_t count, const char *format, va_list arg) { return 0; }