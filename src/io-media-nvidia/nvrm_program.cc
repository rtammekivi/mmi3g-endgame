/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: devctl=0x08045690 memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int devctl(int fd, int cmd, void *data, int n, int *info);
extern const char s_program[] __asm__("s_082b4e54");

struct nvrm_client {
    int id;
    int dev;
    int fd;
    char pad0c[96];
    nvrm_client *next;
};

struct nvrm_req {
    int id;
    int dev;
    unsigned int cmd;
    int result;
    char data[0x3b8];
};

struct nvrm_alloc_args {
    unsigned int cls;
    int x4;
    unsigned long long in;
    unsigned long long out;
};

struct nvrm_mode_args {
    int pad0[26];
    unsigned int clock;
};

extern nvrm_client *nvrm_clients __asm__("d_08382248");
extern const unsigned short nvrm_program_params[] __asm__("d_08374f32");

int getExtraParamSize(const char *name, unsigned int sub, const unsigned short *t, int *extra) __asm__("FUN_0815bd00");

static inline int nvrm_xfer(int fd, nvrm_req *q, void *p, unsigned int size, int extra)
{
    char *d = q->data;
    int n = extra + size + (d - (char *)q);
    if (size)
        memcpy(d, p, size);
    if (devctl(fd, 0xc3c80525, q, n, 0) < 0)
        return 1;
    if (size)
        memcpy(p, d, size);
    return 0;
}

static inline nvrm_client *nvrm_find(int id, int dev)
{
    for (nvrm_client *c = nvrm_clients; c; c = c->next)
        if (c->id == id && (!dev || c->dev == dev))
            return c;
    return 0;
}

int nvrm_program(int id, int dev, unsigned int cmd, void *p) __asm__("FUN_0815b940");
int nvrm_program(int id, int dev, unsigned int cmd, void *p)
{
    nvrm_req q;
    int extra;
    unsigned long long in = 0;
    unsigned long long out = 0;
    q.id = id;
    q.dev = dev;
    q.cmd = cmd;
    unsigned int size = getExtraParamSize(s_program, cmd, nvrm_program_params, &extra);
    if (size > sizeof q.data)
        return 5;
    nvrm_client *c = nvrm_find(id, dev);
    if (!c)
        return 2;
    switch (cmd) {
    case 1:
        case 16: {
            nvrm_mode_args *m = (nvrm_mode_args *)p;
            if (m->clock > 0 && m->clock < 20000)
                m->clock *= 10;
            break;
        }
        case 8: {
            char *x = q.data;
            nvrm_alloc_args *a = (nvrm_alloc_args *)p;
            in = a->in;
            out = a->out;
            int n = 1;
            switch (a->cls & 0xf7ffffff) {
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
            }
            if (a->cls & 0x8000000)
                n++;
            memcpy(x + 24, (void *)(unsigned int)in, n * 4);
            break;
        }
    }
    int err = nvrm_xfer(c->fd, &q, p, size, extra);
    if (err == 0)
        err = q.result;
    if (err == 0) {
        if (cmd == 8) {
            nvrm_alloc_args *a = (nvrm_alloc_args *)p;
            a->in = in;
            a->out = out;
            if ((a->cls & 0xf7ffffff) == 0x1d)
                memcpy((void *)(unsigned int)out, q.data + 56, 16);
        }
    }
    return err;
}
