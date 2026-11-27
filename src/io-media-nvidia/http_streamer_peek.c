/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: realloc=0x080457d4 free=0x08045e64 memcpy=0x0804524c */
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

void *realloc(void *p, unsigned n);
void free(void *p);
void *memcpy(void *d, const void *s, unsigned n);
int FUN_0808c560(struct http_h *h, char *buf, int n) __asm__("FUN_0808c560");
int FUN_0808c220(char *buf, int n, int fd) __asm__("FUN_0808c220");

long long FUN_0808cda0(struct http_h *h, void *buf, long long n)
{
    char *p;
    int len;

    if (h->pos > 0)
        return -1;
    if (n > h->buflen) {
        len = (int)n - h->buflen;
        p = realloc(h->buf, n);
        if (p == 0) {
            free(h->buf);
            h->buf = 0;
            h->buflen = 0;
            return -1;
        }
        h->buf = p;
        if (h->ringsize)
            FUN_0808c560(h, p + h->buflen, len);
        else
            FUN_0808c220(p + h->buflen, len, h->fd);
        h->buflen = n;
    }
    memcpy(buf, h->buf, n);
    return n;
}
