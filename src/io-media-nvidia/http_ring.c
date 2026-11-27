/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c pthread_cond_wait=0x08045c54 pthread_cond_signal=0x08045024 printf=0x0804503c memcpy=0x0804524c */
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_cond_wait(void *c, void *m);
int pthread_cond_signal(void *c);
int printf(const char *f, ...);
void *memcpy(void *d, const void *s, unsigned n);
int FUN_0808c220(char *buf, int len, int fd) __asm__("FUN_0808c220");

extern const char s_eof[] __asm__("s_082a3548");

struct ring {
	int fd;
	int f04[6];
	int mutex[2];
	int cond[2];
	int eof;
	int full;
	int wpos;
	int rpos;
	int size;
	char *buf;
};

int FUN_0808c460(struct ring *r)
{
	for (;;) {
		int w, e, n;

		pthread_mutex_lock(r->mutex);
		if (r->rpos == r->wpos && r->full && r->fd != -1)
			pthread_cond_wait(r->cond, r->mutex);
		if (r->fd == -1)
			break;
		e = (r->wpos < r->rpos ? r->rpos : r->size) - r->wpos;
		n = FUN_0808c220(r->buf + r->wpos, e, r->fd);
		if (n <= 0)
			break;
		w = (r->wpos + n) % r->size;
		r->wpos = w;
		if (w == r->rpos)
			r->full = 1;
		pthread_cond_signal(r->cond);
		pthread_mutex_unlock(r->mutex);
	}
	r->eof = 1;
	pthread_cond_signal(r->cond);
	pthread_mutex_unlock(r->mutex);
	printf(s_eof);
	return 0;
}

int FUN_0808c560(struct ring *r, char *dst, int len)
{
	int total = 0;

	while (len > 0) {
		int n;

		pthread_mutex_lock(r->mutex);
		if (r->rpos == r->wpos && !r->full && !r->eof)
			pthread_cond_wait(r->cond, r->mutex);
		n = (r->rpos < r->wpos ? r->wpos : r->size) - r->rpos;
		if (n > len)
			n = len;
		memcpy(dst, r->buf + r->rpos, n);
		len -= n;
		dst += n;
		r->rpos = (r->rpos + n) % r->size;
		total += n;
		r->full = 0;
		pthread_cond_signal(r->cond);
		pthread_mutex_unlock(r->mutex);
	}
	return total;
}
