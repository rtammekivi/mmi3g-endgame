/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: write=0x08045534 */
struct fd_obj {
    int fd;
    int pos;
};

struct fd_chan {
    char pad[0x408];
    int a;
    int b;
    int c;
    int d;
    int e;
    char pad2[0x448 - 0x41c];
    int f;
};

int write(int fd, const void *buf, int n);

long long FUN_0808a7c0(struct fd_obj *o, const char *buf, long long n)
{
    long long total = 0;
    int r;
    int len;

    while (n > 0) {
        len = n;
        if (n > 0x7fffffff)
            len = 0x7fffffff;
        r = write(o->fd, buf, len);
        if (r < 0)
            return total ? total : -1;
        buf += r;
        o->pos += r;
        total += r;
        n -= r;
    }
    return total;
}

long long FUN_0808a880(struct fd_obj *o)
{
    return o->pos;
}

int FUN_0808a8a0(void)
{
    return -1;
}

int FUN_0808a8c0(void *o, struct fd_chan *c)
{
    if (o == 0 || c == 0)
        return 22;
    c->b = 1;
    c->a = 0x8000;
    c->c = 1;
    c->d = 0x300;
    c->e = 0x80000;
    c->f = 8;
    return 0;
}
