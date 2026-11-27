/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: __get_errno_ptr=0x08045684 write=0x08045534 strcmp=0x08045a50 */
struct tmp_obj {
    int fd;
    int hdr_fd;
    int pos;
    int pad[4];
    int wait;
    int notify;
    int user;
    char flags;
};

struct tmp_chan {
    char pad[0x408];
    int a;
    int b;
    int c;
    int d;
    int e;
    char pad2[0x448 - 0x41c];
    int f;
};

struct tmp_opt {
    const char *name;
    const char *desc;
    int off;
    void *type;
    int flags;
};

extern struct tmp_opt tmp_opts[] __asm__("d_082a37a8");

int *__get_errno_ptr(void);
int write(int fd, const void *buf, int n);
int strcmp(const char *a, const char *b);
void FUN_0808d5a0(int fd);

long long FUN_0808da20(struct tmp_obj *o, const char *buf, long long n)
{
    long long total = 0;
    int r;
    int len;

    if ((o->flags & 5) == 5) {
        *__get_errno_ptr() = 9;
        return -1;
    }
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

long long FUN_0808db00(struct tmp_obj *o)
{
    return o->pos;
}

int FUN_0808db20(void)
{
    return -1;
}

int FUN_0808db40(void *o, struct tmp_chan *c)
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

int FUN_0808dba0(struct tmp_obj *o)
{
    if (o)
        return o->user;
    return 0;
}

int FUN_0808dbc0(struct tmp_obj *o, const char *name, int *val)
{
    struct tmp_opt *p = tmp_opts;

    if (o == 0 || name == 0 || val == 0)
        return 22;
    do {
        if (strcmp(name, p->name)) {
            p++;
            continue;
        }
        switch (p->off) {
        case 28:
            o->wait = *val;
            return 0;
        case 32:
            o->notify = *val;
            if (o->notify && (o->flags & 1) && !(o->flags & 4)) {
                FUN_0808d5a0(o->hdr_fd);
                o->flags |= 4;
            }
            return 0;
        }
    } while (p->name);
    return -1;
}
