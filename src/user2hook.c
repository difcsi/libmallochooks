#include "mallochooks/userapi.h"
#include "mallochooks/hookapi.h"

#include <strings.h>  /* for bzero */
#include <errno.h> /* for EINVAL */
#include <stdint.h> /* for PTRDIFF_MAX */
#include <unistd.h> /* for sysconf */

#ifndef MALLOC_ATTRIBUTES
#define MALLOC_ATTRIBUTES
#endif

#ifndef MALLOC_CALLER_EXPRESSION
#define MALLOC_CALLER_EXPRESSION __builtin_return_address(0)
#endif

#ifndef MALLOC_PREFIX
#define MALLOC_PREFIX(m) m
#endif

MALLOC_ATTRIBUTES
void *MALLOC_PREFIX(malloc)(size_t size)
{
	void *ret;
	ret = HOOK_PREFIX(malloc)(size, MALLOC_CALLER_EXPRESSION);
	return ret;
}
MALLOC_ATTRIBUTES
void *MALLOC_PREFIX(calloc)(size_t nmemb, size_t size)
{
	void *ret;
	ret = HOOK_PREFIX(malloc)(nmemb * size, MALLOC_CALLER_EXPRESSION);
	if (ret) bzero(ret, nmemb * size);
	return ret;
}
MALLOC_ATTRIBUTES
void MALLOC_PREFIX(free)(void *ptr)
{
	HOOK_PREFIX(free)(ptr, MALLOC_CALLER_EXPRESSION);
}
MALLOC_ATTRIBUTES
void *MALLOC_PREFIX(realloc)(void *ptr, size_t size)
{
	void *ret;
	ret = HOOK_PREFIX(realloc)(ptr, size, MALLOC_CALLER_EXPRESSION);
	return ret;
}
MALLOC_ATTRIBUTES
void *MALLOC_PREFIX(memalign)(size_t boundary, size_t size)
{
	void *ret;
	ret = HOOK_PREFIX(memalign)(boundary, size, MALLOC_CALLER_EXPRESSION);
	return ret;
}
MALLOC_ATTRIBUTES
int MALLOC_PREFIX(posix_memalign)(void **memptr, size_t alignment, size_t size)
{
	void *ret;
	ret = HOOK_PREFIX(memalign)(alignment, size, MALLOC_CALLER_EXPRESSION);
	
	if (!ret) return EINVAL; /* FIXME: check alignment, return ENOMEM/EINVAL as appropriate */
	else
	{
		*memptr = ret;
		return 0;
	}
}
MALLOC_ATTRIBUTES
void *MALLOC_PREFIX(aligned_alloc)(size_t alignment, size_t size)
{
	void *ret;
	if (size > PTRDIFF_MAX) { errno = ENOMEM; return NULL; }
	ret = HOOK_PREFIX(memalign)(alignment, size, MALLOC_CALLER_EXPRESSION);
	return ret;
}
MALLOC_ATTRIBUTES
void *MALLOC_PREFIX(valloc)(size_t size)
{
	void *ret;
	if (size > PTRDIFF_MAX) { errno = ENOMEM; return NULL; }
	ret = HOOK_PREFIX(memalign)(sysconf(_SC_PAGESIZE), size, MALLOC_CALLER_EXPRESSION);
	return ret;
}
MALLOC_ATTRIBUTES
void *MALLOC_PREFIX(pvalloc)(size_t size)
{
	void *ret;
	if (size > PTRDIFF_MAX) { errno = ENOMEM; return NULL; }
	size_t page_size = sysconf(_SC_PAGESIZE);
	ret = HOOK_PREFIX(memalign)(page_size, (size + page_size - 1) / page_size * page_size,
		MALLOC_CALLER_EXPRESSION);
	return ret;
}
MALLOC_ATTRIBUTES
size_t MALLOC_PREFIX(malloc_usable_size)(void *ptr)
{
	return HOOK_PREFIX(malloc_usable_size)(ptr);
}
