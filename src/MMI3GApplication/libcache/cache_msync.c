/* asmtree-cflags: -gcc=2.95 -qnx -O1 -fdelayed-branch -nopad */
#include "cache.h"

int cache_msync_flush(struct cache_ctrl *cinfo, void *vaddr, unsigned long long paddr, size_t len)
{
	return msync(vaddr, len, MS_SYNC);
}

int cache_msync_invalidate(struct cache_ctrl *cinfo, void *vaddr, unsigned long long paddr, size_t len)
{
	return msync(vaddr, len, MS_INVALIDATE);
}
