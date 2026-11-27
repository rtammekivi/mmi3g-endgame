/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: free=0x08045e64 memcpy=0x0804524c */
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
void *memcpy(void *d, const void *s, unsigned n);
int FUN_0808c560(struct http_h *h, char *buf, int n) __asm__("FUN_0808c560");
int FUN_0808c220(char *buf, int n, int fd) __asm__("FUN_0808c220");

long long FUN_0808cea0(struct http_h *h, char *buf, long long n)
{
    int done = 0;

    if (h->pos < h->buflen) {
        done = h->buflen - h->pos;
        if (done > n)
            done = n;
        memcpy(buf, h->buf + h->pos, done);
        n -= done;
    }
    if (h->size > 0 && h->pos + n > h->size)
        n = h->size - h->pos;
    if (n > 0) {
        if (h->ringsize > 0)
            done += FUN_0808c560(h, buf + done, n);
        else
            done += FUN_0808c220(buf + done, n, h->fd);
    }
    if (done > 0) {
        h->pos += done;
        if (h->buf && h->pos > h->buflen) {
            free(h->buf);
            h->buf = 0;
            h->buflen = 0;
        }
    }
    return done;
}
