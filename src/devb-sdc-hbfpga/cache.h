#ifndef CACHE_H
#define CACHE_H

#include <stddef.h>
#include <stdint.h>

#define CACHE_FLUSH_INLINE 0x80000000
#define CACHE_INVAL_INLINE 0x40000000
#define CACHE_FLUSH_SNOOPED 0x20000000
#define CACHE_INVAL_SNOOPED 0x10000000

struct cache_ctrl {
    unsigned cache_line_size;
    unsigned cache_flush_rate;
    unsigned cache_invalidate_rate;
    unsigned flags;
    int fd;
    int (*dll_init)(int flags, struct cache_ctrl *cinfo);
    void (*flush)(struct cache_ctrl *cinfo, void *vaddr, uint64_t paddr, size_t len);
    void (*invalidate)(struct cache_ctrl *cinfo, void *vaddr, uint64_t paddr, size_t len);
    void (*fini)(struct cache_ctrl *cinfo);
    int reserved[9];
};

int cache_init(int flags, struct cache_ctrl *cinfo, const char *dllname);

static inline void cache_flush(struct cache_ctrl *cinfo, void *vaddr, uint64_t paddr, size_t len)
{
    uintptr_t line, p;
    unsigned n;

    if (cinfo->flags & CACHE_FLUSH_SNOOPED)
        return;
    if (cinfo->flags & CACHE_FLUSH_INLINE) {
        line = cinfo->cache_line_size;
        p = (uintptr_t)vaddr & -line;
        for (n = ((uintptr_t)vaddr + len + line - p - 1) / line; n != 0; n--) {
            __asm__ __volatile__("ocbwb @%0" : : "r"(p) : "memory");
            p += line;
        }
    } else
        cinfo->flush(cinfo, vaddr, paddr, len);
}

static inline void cache_invalidate(struct cache_ctrl *cinfo, void *vaddr, uint64_t paddr, size_t len)
{
    uintptr_t line, p;
    unsigned n;

    if (cinfo->flags & CACHE_INVAL_SNOOPED)
        return;
    if (cinfo->flags & CACHE_INVAL_INLINE) {
        line = cinfo->cache_line_size;
        p = (uintptr_t)vaddr & -line;
        for (n = ((uintptr_t)vaddr + len + line - p - 1) / line; n != 0; n--) {
            __asm__ __volatile__("ocbi @%0" : : "r"(p) : "memory");
            p += line;
        }
    } else
        cinfo->invalidate(cinfo, vaddr, paddr, len);
}

#endif
