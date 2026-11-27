/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: strcmp=0x08045a50 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
int strcmp(const char *a, const char *b);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);

extern const char s_track_bound[] __asm__("s_082a30e8");
extern const char s_nsectors[] __asm__("s_082a31f0");
extern const char s_retry[] __asm__("s_082a3270");
extern const char s_max_retry[] __asm__("s_082a3238");
extern const char s_readcd[] __asm__("s_082a31ac");
extern const char s_rsvd3[] __asm__("s_082a3154");

struct cdda {
	char pad[0x374];
	int mutex[2];
	int f37c;
	int f380;
	int has_bound;
	unsigned bound;
	unsigned max_bound;
	int f390;
	int read_retry;
	int max_retry;
	int f39c;
	int nsectors;
	int f3a4;
	int readcd;
	int rsvd3;
};

int FUN_0808c020(struct cdda *c, const char *name, void *value)
{
	if (!c || !name || !value)
		return 22;
	if (!strcmp(name, s_track_bound)) {
		unsigned v;
		if (!c->has_bound)
			goto bad;
		v = *(unsigned *)value;
		if (v > c->max_bound)
			goto bad;
		pthread_mutex_lock(c->mutex);
		c->bound = v;
		pthread_mutex_unlock(c->mutex);
		return 0;
	}
	if (!strcmp(name, s_nsectors)) {
		int v = *(int *)value;
		if (v == c->nsectors || !v)
			goto bad;
		pthread_mutex_lock(c->mutex);
		c->nsectors = v;
		pthread_mutex_unlock(c->mutex);
		return 0;
	}
	if (0) {
bad:
		return 0xfc1;
	}
	if (!strcmp(name, s_retry)) {
		pthread_mutex_lock(c->mutex);
		c->read_retry = *(int *)value;
		pthread_mutex_unlock(c->mutex);
		return 0;
	}
	if (!strcmp(name, s_max_retry)) {
		pthread_mutex_lock(c->mutex);
		c->max_retry = *(int *)value;
		pthread_mutex_unlock(c->mutex);
		return 0;
	}
	if (!strcmp(name, s_readcd)) {
		pthread_mutex_lock(c->mutex);
		c->readcd = *(int *)value;
		pthread_mutex_unlock(c->mutex);
		return 0;
	}
	if (!strcmp(name, s_rsvd3)) {
		pthread_mutex_lock(c->mutex);
		c->rsvd3 = *(unsigned char *)value;
		pthread_mutex_unlock(c->mutex);
		return 0;
	}
	return 0xfc0;
}
