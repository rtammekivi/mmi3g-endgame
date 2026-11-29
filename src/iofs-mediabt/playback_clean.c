#include <pthread.h>
#include "mediafs.h"

void iofsmediabt_playback_clean(struct fs_mount *mnt)
{
	struct hier_node *d;
	int notified;
	unsigned e, *p;
	struct fs_attr *a;

	notified = 0;
	if ((d = hier_getdir(mnt, 4, 0)) == 0)
		return;
	mnt->node->owner = pthread_self();
	mnt->node->lockcnt++;
	p = 0;
	e = d->w8 & 0xffffff;
	if (e != 0 && e != 0xffffff) do {
		p = &mnt->table[e << mnt->shift];
		if ((a = attr_open(mnt, d, e)) != 0) {
			if (!notified) {
				notified = 1;
				notify(a->parent);
			}
			mcache_set(mnt, e, 0, 0, 0);
			*p = (*p & 0xffffff) | 0xff000000;
			a->x50 = 0;
			a->waiting |= 0x400000;
			attr_close(mnt, a, 0, 0);
		}
		e = *p & 0xffffff;
	} while (e != 0 && e != 0xffffff);
	if (p != 0)
		*p = (*p & 0xff000000) | 0xffffff;
	else
		d->w8 = (d->w8 & 0xff000000) | 0xffffff;
	mnt->node->lockcnt--;
}
