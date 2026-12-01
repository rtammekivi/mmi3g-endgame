#ifndef LIBCACHE_CACHE_H
#define LIBCACHE_CACHE_H

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <dlfcn.h>
#include <alloca.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/syspage.h>

struct cache_ctrl;

struct cache_dll_funcs {
	int version;
	int (*flush)(struct cache_ctrl *cinfo, void *vaddr, unsigned long long paddr, size_t len);
	int (*invalidate)(struct cache_ctrl *cinfo, void *vaddr, unsigned long long paddr, size_t len);
	void (*fini)(struct cache_ctrl *cinfo);
};

struct cache_ctrl {
	unsigned cache_line_size;
	unsigned cache_flush_rate;
	unsigned cache_invalidate_rate;
	unsigned flags;
	int reserved16;
	int (*dll_init)(int flags, struct cache_ctrl *cinfo);
	int (*flush)(struct cache_ctrl *cinfo, void *vaddr, unsigned long long paddr, size_t len);
	int (*invalidate)(struct cache_ctrl *cinfo, void *vaddr, unsigned long long paddr, size_t len);
	void (*fini)(struct cache_ctrl *cinfo);
	void *dll_handle;
	int reserved40;
	int fd;
};

int cache_msync_flush(struct cache_ctrl *cinfo, void *vaddr, unsigned long long paddr, size_t len);
int cache_msync_invalidate(struct cache_ctrl *cinfo, void *vaddr, unsigned long long paddr, size_t len);

unsigned cache_flags(struct cache_ctrl *cinfo);

#endif
