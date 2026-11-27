/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: free=0x08045e64 close=0x08045e10 pthread_mutex_lock=0x08045c48 pthread_cond_signal=0x08045024 pthread_mutex_unlock=0x08045a5c pthread_join=0x08045dc8 pthread_mutex_destroy=0x08045c3c pthread_cond_destroy=0x08045cb4 strlen=0x08045d20 */
struct stream {
    char *name;
    const void *ops;
    void *ctrl;
    void *handle;
};

struct http_h {
    int fd;
    char *name;
    int pos;
    int size;
    int buflen;
    char *buf;
    int tid;
    int mutex[2];
    int cond[2];
    int eof;
    int full;
    int wpos;
    int rpos;
    int ringsize;
    char *ring;
};

void free(void *p);
int close(int fd);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_mutex_destroy(void *m);
int pthread_cond_signal(void *c);
int pthread_cond_destroy(void *c);
int pthread_join(int tid, void **ret);
unsigned strlen(const char *s);

int FUN_0808cfc0(struct stream *st)
{
    struct http_h *h = st->handle;

    close(h->fd);
    pthread_mutex_lock(h->mutex);
    h->fd = -1;
    pthread_cond_signal(h->cond);
    pthread_mutex_unlock(h->mutex);
    if (h->ringsize)
        pthread_join(h->tid, 0);
    pthread_mutex_destroy(h->mutex);
    pthread_cond_destroy(h->cond);
    free(h->buf);
    free(h->ring);
    free(h->name);
    free(h);
    free(st->name);
    free(st);
    return 0;
}

long long FUN_0808d080(struct http_h *h, long long off, int whence)
{
    return -1;
}

long long FUN_0808d0a0(struct http_h *h, void *buf, int n)
{
    return -1;
}

long long FUN_0808d0c0(struct http_h *h)
{
    return h->pos;
}

long long FUN_0808d0e0(struct http_h *h)
{
    return h->size;
}

int FUN_0808d100(struct http_h *h, char **name, int *len)
{
    *name = h->name;
    *len = h->name ? strlen(h->name) : 0;
    return h->name ? 0 : -1;
}

int FUN_0808d160(struct http_h *h, char *info)
{
    if (info == 0)
        return 22;
    *(int *)(info + 0x3fc + 12) = 0x1000;
    *(int *)(info + 0x3fc + 16) = 1;
    *(int *)(info + 0x3fc + 20) = 1;
    *(int *)(info + 0x3fc + 24) = 0x300;
    *(int *)(info + 0x3fc + 28) = 0x80000;
    *(int *)(info + 0x448) = 1;
    if (h->name) {
        *(int *)(info + 4) = 0x49435920;
    } else {
        int h1 = 'H', t = 'T', p = 'P';
        *(int *)(info + 4) = (h1 << 24) | (t << 16) | (t << 8) | p;
    }
    return 0;
}
