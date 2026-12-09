/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: devctl=0x08045690 memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int devctl(int fd, int cmd, void *data, int n, int *info);
extern const char s_query[] __asm__("s_082b4e4c");
extern const char s_program[] __asm__("s_082b4e54");

struct nvrm_client {
    int id;
    int dev;
    int fd;
    char pad0c[96];
    nvrm_client *next;
};

struct nvrm_ctl_msg {
    int id;
    int dev;
    unsigned cmd;
    int status;
};

extern nvrm_client *nvrm_clients __asm__("d_08382248");

int getExtraParamSize(const char *name, unsigned int sub, const unsigned short *t, int *extra) __asm__("FUN_0815bd00");

static inline nvrm_client *nvrm_find(int id, int dev)
{
    for (nvrm_client *c = nvrm_clients; c; c = c->next)
        if (c->id == id && (!dev || c->dev == dev))
            { return c; }
    return 0;
}

static inline int nvrm_xfer(int fd, int cmd, void *m, void *d, int len, void *p, unsigned size)
{
    int n = len + ((char *)d - (char *)m);
    __asm__ volatile ("" : : "r" (d));
    __asm__ volatile ("" : : "r" (n));
    if (size)
        { memcpy(d, p, size); }
    if (devctl(fd, cmd, m, n, 0) < 0)
        { return 1; }
    if (size)
        { memcpy(p, d, size); }
    return 0;
}

static inline __attribute__((always_inline)) int nvrm_obj_words(unsigned t)
{
    int n;
    switch (t) {
    case 3: case 4: case 5: case 9: case 10: case 11: case 0x14: case 0x15: case 0x17: case 0x19: case 0x1b:
    case 0x1f:
        n = 2;
        break;
    case 0xc: case 0xd: case 0xe: case 0x1d:
        n = 4;
        break;
    case 0xf: case 0x10: case 0x11:
        n = 5;
        break;
    case 0x16: case 0x18: case 0x1a: case 0x1c:
        n = 3;
        break;
    default:
        n = 1;
        break;
    }
    return n;
}

int nvrm_query(int id, int dev, unsigned cmd, unsigned *p) __asm__("FUN_0815b5a0");
int nvrm_query(int id, int dev, unsigned cmd, unsigned *p)
{
    __asm__ ("" : "+r" (dev));
    nvrm_ctl_msg m;
    char data[0x3b8];
    int extra;
    unsigned a = 0, b = 0, s4 = 0, s5 = 0;
    m.id = id;
    m.dev = dev;
    m.cmd = cmd;
    unsigned size = getExtraParamSize(s_query, cmd, (const unsigned short *)0x08374ec0, &extra);
    if (size > 0x3b8)
        { return 5; }
    nvrm_client *c = nvrm_find(id, dev);
    if (!c)
        { return 2; }
    switch (cmd) {
    case 3: {
        s4 = p[4];
        __asm__ volatile ("" : : "r" (p));
        s5 = p[5];
        __asm__ volatile ("" : : "r" (p));
        a = p[2];
        b = p[3];
        int n = nvrm_obj_words(p[0] & 0xf7ffffff);
        memcpy(data + 24, (void *)a, (n + ((p[0] & 0x8000000) != 0)) * 4);
        break;
    }
    case 4:
    case 6:
        a = p[2];
        b = p[3];
        break;
    }
    int err = nvrm_xfer(c->fd, 0xc3c80524, &m, data, extra + size, p, size);
    if (err == 0) {
        err = m.status;
        if (__builtin_expect(err == 0, 0)) {
            switch (cmd) {
            case 3: {
                p[2] = a;
                p[3] = b;
                p[4] = s4;
                p[5] = s5;
                int n;
                switch (p[0] & 0xf7ffffff) {
                case 18: case 19: case 20:
                    n = 0;
                    __asm__ ("" : "+m" (n));
                    break;
                case 29:
                    n = 4;
                    break;
                default:
                    n = 1;
                    break;
                }
                memcpy((void *)s4, data + 56, n * 4);
                break;
            }
            case 4:
                p[2] = a;
                p[3] = b;
                memcpy((void *)a, data + 16, *(int *)data * 4);
                break;
            case 6:
                p[2] = a;
                p[3] = b;
                memcpy((void *)a, data + 16, *(int *)data * 2);
                break;
            }
        }
    }
    return err;
}

int nvrm_program(int id, int dev, unsigned cmd, unsigned *p) __asm__("FUN_0815b940");
int nvrm_program(int id, int dev, unsigned cmd, unsigned *p)
{
    __asm__ ("" : "+r" (dev));
    nvrm_ctl_msg m;
    char data[0x3b8];
    int extra;
    unsigned a = 0, b = 0, s4 = 0, s5 = 0;
    m.id = id;
    m.dev = dev;
    m.cmd = cmd;
    unsigned size = getExtraParamSize(s_program, cmd, (const unsigned short *)0x08374f32, &extra);
    if (size > 0x3b8)
        { return 5; }
    nvrm_client *c = nvrm_find(id, dev);
    __asm__ ("" : "+r" (c));
    if (!c)
        { return 2; }
    switch (cmd) {
    case 8: {
        s4 = p[4];
        s5 = p[5];
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        a = p[2];
        b = p[3];
        int n = nvrm_obj_words(p[0] & 0xf7ffffff);
        memcpy(data + 24, (void *)a, (n + ((p[0] & 0x8000000) != 0)) * 4);
        break;
    }
    case 1:
    case 16:
        if (p[26] > 0 && p[26] < 20000)
            { p[26] *= 10; }
        break;
    }
    int err = nvrm_xfer(c->fd, 0xc3c80525, &m, data, extra + size, p, size);
    if (err == 0) {
        err = m.status;
        __asm__ ("" : "+r" (err));
        if (err == 0) {
            if (cmd == 8) {
                p[2] = a;
                p[3] = b;
                p[5] = s5;
                p[4] = s4;
                if ((p[0] & 0xf7ffffff) == 0x1d)
                    { memcpy((void *)s4, data + 56, 16); }
            }
        }
    }
    return err;
}
