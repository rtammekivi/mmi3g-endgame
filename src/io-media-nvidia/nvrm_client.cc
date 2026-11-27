/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: devctl=0x08045690 memcpy=0x0804524c fprintf=0x0804557c _Stderr=0x08380678 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int devctl(int fd, int cmd, void *data, int n, int *info);
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];
extern const char s_no_subcmd[] __asm__("s_082b4e5c");
extern const char s_getExtraParamSize[] __asm__("s_082b4e30");

struct nvrm_client {
    int id;
    int dev;
    int fd;
    char pad0c[96];
    nvrm_client *next;
};

struct nvrm_card {
    int flags;
    int a;
    int b;
    int x0c;
    int c;
    char pad14[36];
};

struct nvrm_card_info {
    int index;
    int a;
    int b;
    int c;
};

struct nvrm_query {
    int id;
    int dev;
    int arg;
    int result;
    char pad10[0x3c4 - 16];
};

extern nvrm_client *nvrm_clients __asm__("d_08382248");
extern nvrm_card nvrm_cards[] __asm__("d_08382300");

static inline int nvrm_ioctl(int fd, int cmd, void *p, int n, void *out, int extra)
{
    if (devctl(fd, cmd, p, n, 0) < 0)
        return 1;
    if (extra)
        memcpy(out, p, extra);
    return 0;
}

static inline nvrm_client *nvrm_find(int id, int dev)
{
    for (nvrm_client *c = nvrm_clients; c; c = c->next)
        if (c->id == id && (!dev || c->dev == dev))
            return c;
    return 0;
}

int nvrm_query_client(int id, int dev, int arg) __asm__("FUN_0815bc20");
int nvrm_query_client(int id, int dev, int arg)
{
    nvrm_query q;
    q.id = id;
    q.dev = dev;
    q.arg = arg;
    nvrm_client *f = nvrm_find(id, dev);
    if (!f)
        return 2;
    int err = nvrm_ioctl(f->fd, 0xc3c40521, &q, 16, 0, 0);
    if (err == 0)
        err = q.result;
    return err;
}

int nvrm_card_info_get(nvrm_card_info *p) __asm__("FUN_0815bca0");
int nvrm_card_info_get(nvrm_card_info *p)
{
    if (p->index <= 0) {
        nvrm_card *c = &nvrm_cards[p->index];
        if (c->flags & 1) {
            p->a = c->a;
            p->b = c->b;
            p->c = c->c;
            return 0;
        }
    }
    return 1;
}

int getExtraParamSize(const char *name, unsigned int sub, const unsigned short *t, int *extra) __asm__("FUN_0815bd00");
int getExtraParamSize(const char *name, unsigned int sub, const unsigned short *t, int *extra)
{
    for (; t[0]; t += 3) {
        if (t[0] == sub || t[0] == 0xffff) {
            if (extra)
                *extra = t[2] ? t[2] - t[1] : 0;
            return t[1];
        }
    }
    fprintf(_Stderr, s_no_subcmd, s_getExtraParamSize, name, sub);
    if (extra)
        *extra = 0;
    return 0;
}
