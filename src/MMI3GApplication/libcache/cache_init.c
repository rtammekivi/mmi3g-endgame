/* asmtree-cflags: -gcc=2.95 -qnx -O1 -fdelayed-branch -nopad */
#include "cache.h"

int cache_init(int flags, struct cache_ctrl *cinfo, const char *dllname)
{
	char arch[257], machine[257];
	char *name;
	size_t len1, len2;
	struct cache_dll_funcs *funcs;
	int err, ret;
	unsigned cf;

	cinfo->fd = 0;
	if (getenv("CACHE_NOP")) {
		cinfo->cache_flush_rate = 0;
		cinfo->cache_invalidate_rate = 0;
		goto nop;
	}
	if (getenv("CACHE_MSYNC")) {
		cinfo->flush = cache_msync_flush;
		cinfo->cache_flush_rate = 100;
		cinfo->invalidate = cache_msync_invalidate;
		cinfo->cache_invalidate_rate = 100;
		cinfo->flags = 0;
	}
	cf = cache_flags(cinfo);
	if (flags & 1)
		cf = 0;
	if (cf & 0x08) {
		cinfo->cache_flush_rate = 0;
		cinfo->cache_invalidate_rate = 0;
nop:
		cinfo->flags = 0x30000000;
		return 0;
	}
	if (dllname == 0) {
		if ((len1 = confstr(_CS_ARCHITECTURE, arch, sizeof arch)) == 0 ||
		    (len2 = confstr(_CS_MACHINE, machine, sizeof machine)) == 0 ||
		    (name = alloca(len1 + len2 + 12)) == 0)
			goto fail;
		sprintf(name, "cache-%s-%s.so", arch, machine);
	} else {
		name = (char *)dllname;
	}
	if ((cinfo->dll_handle = dlopen(name, RTLD_NOW)) != 0) {
		if ((funcs = dlsym(cinfo->dll_handle, "cachedll_funcs")) == 0) {
			err = errno;
			dlclose(cinfo->dll_handle);
			cinfo->dll_handle = funcs;
			errno = err;
fail:
			return -1;
		}
		if ((ret = cinfo->dll_init(flags, cinfo)) == -1) {
			err = errno;
			dlclose(cinfo->dll_handle);
			cinfo->dll_handle = 0;
			errno = err;
			return ret;
		}
		cinfo->flush = funcs->flush;
		cinfo->invalidate = funcs->invalidate;
		cinfo->fini = funcs->fini;
		cinfo->flags = 0;
		if (cinfo->flush == 0) {
			cinfo->flags = 0x80000000;
			cinfo->cache_flush_rate = 20;
		}
		if (cinfo->invalidate == 0) {
			cinfo->flags = 0x40000000;
			cinfo->cache_invalidate_rate = 20;
		}
		return 0;
	}
	if (dllname != 0)
		return -1;
	cinfo->cache_flush_rate = 20;
	cinfo->flags = 0xc0000000;
	cinfo->cache_invalidate_rate = 20;
	return 0;
}
