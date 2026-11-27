

















#ifndef _MALLOC_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#if !defined(__cplusplus) || defined(_STD_USING) || defined(_GLOBAL_USING)
#define _MALLOC_H_INCLUDED
#endif

#ifndef _MALLOC_H_DECLARED
#define _MALLOC_H_DECLARED

#include <_pack64.h>

_C_STD_BEGIN

#if defined(__SIZE_T)
typedef __SIZE_T	size_t;
#undef __SIZE_T
#endif

_C_STD_END

#if defined(__EXT_QNX) && !defined(_alloca)
 #ifndef _ALLOCA_H_INCLUDED
  #include <alloca.h>
 #endif
#endif


__BEGIN_DECLS
_C_STD_BEGIN
extern void *calloc(size_t __n, size_t __size);
extern void *malloc(size_t __size);
extern void *realloc(void *__ptr, size_t __size);
extern void free(void *__ptr);
_C_STD_END

#if defined(__EXT_POSIX1_200112)
extern int posix_memalign(void **__memptr, _CSTD size_t __alignment, _CSTD size_t __size);
#endif

#if defined(__EXT_XOPEN_EX)
extern void *valloc(_CSTD size_t __size);
#endif

#if defined(__EXT_QNX)
extern int cfree(void *__ptr);
extern void *_scalloc(_CSTD size_t __size);
extern void *_smalloc(_CSTD size_t __size);
extern void *_srealloc(void *__ptr, _CSTD size_t __old_size, _CSTD size_t __new_size);
extern void _sfree(void *__ptr, _CSTD size_t __size);
#endif

#if defined(__EXT_QNX)

enum malloc_opt_cmds {
	MALLOC_VERIFY,
	MALLOC_VERIFY_ON,
	MALLOC_STATS,
	MALLOC_FREE_CHECK,
	MALLOC_ARENA_SIZE,
	MALLOC_MONOTONIC_GROWTH,
	MALLOC_MEMORY_HOLD,
	MALLOC_ARENA_CACHE_MAXSZ,
	MALLOC_ARENA_CACHE_MAXBLK,
	MALLOC_ARENA_CACHE_FREE_NOW,
	MALLOC_LAST
};


#define M_MXFAST	(int)MALLOC_LAST
#define M_NLBLKS	(int)(MALLOC_LAST+1)
#define M_GRAIN		(int)(MALLOC_LAST+2)
#define M_TRIM_THRESHOLD	(int)(MALLOC_LAST+3)
#define M_TOP_PAD	(int)(MALLOC_LAST+4)
#define M_MMAP_THRESHOLD	(int)(MALLOC_LAST+5)
#define M_MMAP_MAX	(int)(MALLOC_LAST+6)

struct malloc_stats {
	unsigned	m_small_freemem;
	unsigned	m_freemem;
	unsigned	m_small_overhead;
	unsigned	m_overhead;
	unsigned	m_small_allocmem;
	unsigned	m_allocmem;
	unsigned	m_coreallocs;
	unsigned	m_corefrees;
	unsigned	m_heapsize;
	unsigned	m_frees;
	unsigned	m_allocs;
	unsigned	m_reallocs;
	unsigned	m_small_blocks;
	unsigned	m_blocks;
	unsigned	m_hblocks;
};

struct mallinfo {
	int	arena;
	int	ordblks;
	int	smblks;
	int	hblks;
	int	hblkhd;
	int	usmblks;
	int	fsmblks;
	int	uordblks;
	int	fordblks;
	int	keepcost;
};

enum mcheck_status {
    MCHECK_DISABLED = -1, MCHECK_OK = 0, MCHECK_HEAD, MCHECK_TAIL, MCHECK_FREE
};

extern struct mallinfo mallinfo(void);
extern int mallopt(int __cmd, int __value);
extern enum mcheck_status mprobe(void *__ptr);
extern int mcheck(void (*__abort_fn)(enum mcheck_status __status));

extern void *memalign(_CSTD size_t __alignment, _CSTD size_t __size);
#endif
__END_DECLS

#include <_packpop.h>

#endif

#ifdef _STD_USING
using std::malloc; using std::calloc;
using std::free; using std::realloc;
#endif

#endif


