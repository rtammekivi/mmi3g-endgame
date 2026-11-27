

















#ifndef __MMAN_H_INCLUDED
#define __MMAN_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

_C_STD_BEGIN

#if defined(__SIZE_T)
typedef __SIZE_T	size_t;
#undef __SIZE_T
#endif

#if defined(__MODE_T)
typedef __MODE_T	mode_t;
#undef __MODE_T
#endif

_C_STD_END

#if defined(__OFF_T)
typedef __OFF_T		off_t;
#undef __OFF_T
#endif

#if defined(__OFF64_T)
typedef __OFF64_T	off64_t;
#undef __OFF64_T
#endif

#if !defined(__EXT_POSIX1_199309) && (defined(__EXT_POSIX1_198808) || defined(__EXT_POSIX1_199009))
#error POSIX Threads needs P1003.1b-1993 or later
#endif

#include <_pack64.h>


#define MAP_SHARED      0x00000001
#define MAP_PRIVATE     0x00000002
#if defined(__EXT_UNIX_MISC) || defined(__EXT_QNX)
#define MAP_FILE        0x00000000
#define MAP_PRIVATEANON 0x00000003
#endif
#if defined(__EXT_QNX)
#define MAP_ANONYMOUS   MAP_ANON
#define MAP_TYPE        0x0000000f
#endif
#if defined(__EXT_UNIX_HIST)
#define MAP_NORESERVE	0x00004000
#define MAP_RENAME		0x00008000
#endif


#define MAP_FIXED       0x00000010
#if defined(__EXT_QNX)
#define MAP_ELF         0x00000020
#define MAP_NOSYNCFILE  0x00000040
#define MAP_LAZY        0x00000080
#define MAP_STACK       0x00001000
#define MAP_BELOW       0x00002000
#define MAP_NOINIT		0x00004000
#define MAP_PHYS        0x00010000
#define MAP_NOX64K      0x00020000
#define MAP_BELOW16M    0x00040000
#define MAP_ANON        0x00080000
#define MAP_SYSRAM      0x01000000
#define MAP_SPARE1 		0x10000000
#define MAP_SPARE2 		0x20000000
#define MAP_SPARE3 		0x40000000
#define MAP_SPARE4 		0x80000000
#define MAP_RESERVMASK 	0xf0000000


#define PG_MODIFIED		0x00100000
#define PG_REFERENCED	0x00200000
#define PG_HWMAPPED		0x00400000
#define PG_MASK			0x00f00000
#endif


#define PROT_NONE       0x00000000
#define PROT_READ       0x00000100
#define PROT_WRITE      0x00000200
#define PROT_EXEC       0x00000400
#if defined(__EXT_QNX)
#define PROT_NOCACHE    0x00000800
#define PROT_MASK       0x00000f00
#endif


#define MS_ASYNC                0x0000001
#define MS_SYNC                 0x0000002
#define MS_INVALIDATE           0x0000004
#if defined(__EXT_QNX)
#define MS_INVALIDATE_ICACHE    0x1000000
#define MS_CACHE_ONLY			0x2000000
#endif


#define MCL_CURRENT		0x000000001
#define MCL_FUTURE		0x000000002

#define MAP_FAILED      ((void *)-1)

#if defined(__EXT_POSIX1_200112)
#define POSIX_MADV_NORMAL		0
#define POSIX_MADV_SEQUENTIAL	1
#define POSIX_MADV_RANDOM		2
#define POSIX_MADV_WILLNEED		3
#define POSIX_MADV_DONTNEED		4
#endif

#if defined(__EXT_QNX)
#define NOFD            	(-1)
#define MAP_DEVICE_FAILED	((_Uintptrt)MAP_FAILED)

#if defined(__X86__) \
 || defined(__PPC__) \
 || defined(__MIPS__) \
 || defined(__SH__) \
 || defined(__ARM__)
	#define __PAGESIZE 0x1000
#else
    #error PAGESIZE not configured for system
#endif
#endif

__BEGIN_DECLS

#if defined(__EXT_QNX)
#define UNMAP_INIT_REQUIRED	0x00000001
#define UNMAP_INIT_OPTIONAL	0x00000002

extern void *_mmap(void *__addr, _CSTD size_t __len, int __prot, int __flags, int __fd, off64_t __off, unsigned __align, void **__base, _CSTD size_t *__size);
extern void *_mmap2(void *__addr, _CSTD size_t __len, int __prot, int __flags, int __fd, off64_t __off, unsigned __align, unsigned __preload, void **__base, _CSTD size_t *__size);
extern _Uintptrt mmap_device_io(_CSTD size_t __len, _Uint64t __io);
extern void *mmap_device_memory(void *__addr, _CSTD size_t __len, int __prot, int __flags, _Uint64t __physical);
extern int munmap_device_io(_Uintptrt __io, _CSTD size_t __len);
extern int munmap_device_memory(void *__addr, _CSTD size_t __len);
extern int munmap_flags(void *__addr, _CSTD size_t __len, unsigned __flags);
#endif

#if defined(__EXT_POSIX1_200112)
extern int posix_madvise(void *__addr, _CSTD size_t __len, int __advice);
#endif

#if _LARGEFILE64_SOURCE - 0 > 0 || _FILE_OFFSET_BITS - 0 == 64
extern void *mmap64(void *__addr, _CSTD size_t __len, int __prot, int __flags, int __fd, off64_t __off);
#endif
#if _FILE_OFFSET_BITS - 0 == 64
#if defined(__WATCOMC__)
extern void *mmap(void *__addr, _CSTD size_t __len, int __prot, int __flags, int __fd, off_t __off);
#pragma aux mmap "mmap64";
#else
static __inline void * __attribute__((__unused__)) mmap(void *__addr, _CSTD size_t __len, int __prot, int __flags, int __fd, off_t __off) {
    return mmap64(__addr, __len, __prot, __flags, __fd, __off);
}
#endif
#elif !defined(_FILE_OFFSET_BITS) || _FILE_OFFSET_BITS == 32
extern void *mmap(void *__addr, _CSTD size_t __len, int __prot, int __flags, int __fd, off_t __off);
#else
 #error _FILE_OFFSET_BITS value is unsupported
#endif
extern int mprotect(__const void *__addr, _CSTD size_t __len, int __prot);
extern int mlock(__const void * __addr, _CSTD size_t __len);
extern int mlockall(int __flags);
extern int msync(void *__addr, _CSTD size_t __len, int __flags);
extern int munmap(void *__addr, _CSTD size_t __len);
extern int munlock(__const void *__addr, _CSTD size_t __len);
extern int munlockall(void);

extern int shm_open(__const char *__path, int __oflag, _CSTD mode_t __mode);
extern int shm_unlink(__const char *__path);

#if defined(__EXT_POSIX1_200112)

#define POSIX_TYPED_MEM_ALLOCATE			0x0001
#define POSIX_TYPED_MEM_ALLOCATE_CONTIG		0x0002
#define POSIX_TYPED_MEM_MAP_ALLOCATABLE		0x0004
extern int posix_typed_mem_open(__const char *__name, int __oflag, int __tflag);

struct posix_typed_mem_info64 {
    _Uint64t            posix_tmi_length;
    _Uint32t            reserved[4];
};

struct posix_typed_mem_info {
#if __INT_BITS__ == 32
#if defined(__LITTLEENDIAN__)
    _CSTD size_t        posix_tmi_length;
    _Uint32t            posix_tmi_length_hi;
#elif defined(__BIGENDIAN__)
    _Uint32t            posix_tmi_length_hi;
    _CSTD size_t        posix_tmi_length;
#else
 #error endian not configured for system
#endif
#elif __INT_BITS__ == 64
    _CSTD size_t        posix_tmi_length;
#else
 #error Not configured for number of INT bits
#endif
    _Uint32t            reserved[4];
};
extern int posix_typed_mem_get_info(int __fd, struct posix_typed_mem_info *__info);

#if _LARGEFILE64_SOURCE - 0 > 0 || _FILE_OFFSET_BITS - 0 == 64
extern int posix_mem_offset64(__const void *__addr, _CSTD size_t __len, off64_t *__off, _CSTD size_t *__contig_len, int *__fd);
#endif
#if _FILE_OFFSET_BITS - 0 == 64
#if defined(__WATCOMC__)
extern int posix_mem_offset(__const void *__addr, _CSTD size_t __len, off_t *__off, _CSTD size_t *__contig_len, int *__fd);
#pragma aux posix_mem_offset "posix_mem_offset64";
#else
static __inline int __attribute__((__unused__)) posix_mem_offset(__const void *__addr, _CSTD size_t __len, off_t *__off, _CSTD size_t *__contig_len, int *__fd) {
    return posix_mem_offset64(__addr, __len, __off, __contig_len, __fd);
}
#endif
#elif !defined(_FILE_OFFSET_BITS) || _FILE_OFFSET_BITS == 32
extern int posix_mem_offset(__const void *__addr, _CSTD size_t __len, off_t *__off, _CSTD size_t *__contig_len, int *__fd);
#else
 #error _FILE_OFFSET_BITS value is unsupported
#endif
#endif


#if defined(__EXT_QNX)
#if _LARGEFILE64_SOURCE - 0 > 0 || _FILE_OFFSET_BITS - 0 == 64
extern int mem_offset64(__const void *__addr, int __fd, _CSTD size_t __len, off64_t *__off, _CSTD size_t *__contig_len);
#endif
#if _FILE_OFFSET_BITS - 0 == 64
#if defined(__WATCOMC__)
extern int mem_offset(__const void *__addr, int __fd, _CSTD size_t __len, off_t *__off, _CSTD size_t *__contig_len);
#pragma aux mem_offset "mem_offset64";
#else
static __inline int __attribute__((__unused__)) mem_offset(__const void *__addr, int __fd, _CSTD size_t __len, off_t *__off, _CSTD size_t *__contig_len) {
    return mem_offset64(__addr, __fd, __len, __off, __contig_len);
}
#endif
#elif !defined(_FILE_OFFSET_BITS) || _FILE_OFFSET_BITS == 32
extern int mem_offset(__const void *__addr, int __fd, _CSTD size_t __len, off_t *__off, _CSTD size_t *__contig_len);
#else
 #error _FILE_OFFSET_BITS value is unsupported
#endif
#endif

#if defined(__EXT_QNX)


struct mem_info {
#if __INT_BITS__ == 32
#if defined(__LITTLEENDIAN__)
    _CSTD size_t        mi_length;
    _Uint32t            mi_length_hi;
#elif defined(__BIGENDIAN__)
    _Uint32t            mi_length_hi;
    _CSTD size_t        mi_length;
#else
 #error endian not configured for system
#endif
#elif __INT_BITS__ == 64
    _CSTD size_t        mi_length;
#else
 #error Not configured for number of INT bits
#endif
    _Uint32t            mi_reserved[4];
};

#define mem_get_info(__fd, __flags, __info) \
	posix_typed_mem_get_info((__fd), (struct posix_typed_mem_info *)(__info))
#endif

#if defined(__EXT_QNX)

#define TYPEMEM_BACKSTORE   "/backstore"
#define TYPEMEM_SYSRAM      "/sysram"
#define TYPEMEM_DEVICE      "/device"

#define TYPEMEM_SYSRAM_ISA  "/sysram.isa"
#define TYPEMEM_SYSRAM_DMA  "/sysram.dma"
#define TYPEMEM_DEVICE_ISA  "/device.isa"

extern int shm_ctl(int __fd, int __flags, _Uint64t __physical, _Uint64t __size);
extern int shm_ctl_special(int __fd, int __flags, _Uint64t __physical, _Uint64t __size, unsigned __special);

#define SHMCTL_ANON			0x00000001
#define SHMCTL_PHYS			0x00000002
#define SHMCTL_ISADMA		0x00000004
#define SHMCTL_GLOBAL		0x00000010
#define SHMCTL_PRIV			0x00000020
#define SHMCTL_LOWERPROT	0x00000040
#define SHMCTL_LAZYWRITE	0x00000080
#define SHMCTL_NOX64K		0x00000100

#define SHMCTL_HAS_SPECIAL	0x00008000
#define SHMCTL_FLAG_MASK	0x0000ffff
#endif

#include <_packpop.h>

__END_DECLS

#endif


