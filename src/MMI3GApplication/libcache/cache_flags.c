/* asmtree-cflags: -gcc=2.95 -qnx -O1 -fdelayed-branch -fcall-used-pr */
#include "cache.h"

unsigned cache_flags(struct cache_ctrl *cinfo)
{
	unsigned flags = 0x88;
	struct cacheattr_entry *cache, *c;
	int idx;

	cinfo->cache_line_size = 0;
	cache = SYSPAGE_ENTRY(cacheattr);
	idx = SYSPAGE_ENTRY(cpuinfo)->data_cache;
	while (idx != CACHE_LIST_END) {
		c = &cache[idx];
		if (!(c->flags & 0x08))
			flags &= ~0x08;
		if (!(c->flags & 0x80))
			flags &= ~0x80;
		if (cinfo->cache_line_size == 0 || c->line_size < cinfo->cache_line_size)
			cinfo->cache_line_size = c->line_size;
		idx = c->next;
		if (idx == CACHE_LIST_END || !flags)
			break;
	}
	return flags;
}
