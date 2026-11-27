/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: devctl=0x08045690 memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int devctl(int fd, int cmd, void *data, int n, int *info);

struct nvdsp_client {
    int id;
    int dev;
    int fd;
    char pad0c[96];
    nvdsp_client *next;
};

struct nvdsp_query {
    int id;
    int dev;
    int result;
    char pad0c[0x3c0 - 12];
};

struct nvdsp_msg {
    union {
        char data[0x2000];
        int w[0x800];
    };
    int a;
    unsigned int len;
};

struct nvdsp_rm_req {
    int x00;
    int x04;
    int w[4];
    int fd;
};

extern nvdsp_client *nvdsp_clients __asm__("d_08382160");

static inline int nvdsp_ioctl(int fd, int cmd, void *p, int n, void *out, int extra)
{
    if (devctl(fd, cmd, p, n, 0) < 0)
        return 1;
    if (extra)
        memcpy(out, p, extra);
    return 0;
}

static inline nvdsp_client *nvdsp_find(int id, int dev)
{
    for (nvdsp_client *c = nvdsp_clients; c; c = c->next)
        if (c->id == id && (!dev || c->dev == dev))
            return c;
    return 0;
}

int nvdsp_query_client(int id, int dev) __asm__("FUN_08157d60");
int nvdsp_rm_ctl(int a, int b, int cmd, nvdsp_rm_req *p) __asm__("FUN_081580e0");
int nvdsp_rm_ctl(int a, int b, int cmd, nvdsp_rm_req *p)
{
    nvdsp_msg m;
    int fd = p->fd;
    int dcmd;
    switch (cmd) {
    case 1:
        m.w[0] = p->w[0];
        m.w[1] = p->w[1];
        m.w[2] = p->w[2];
        m.w[3] = p->w[3];
        dcmd = 0xa0080103;
        break;
    case 2:
        dcmd = 0xe0080104;
        break;
    default:
        return 1;
    }
    if (devctl(fd, dcmd, &m, 64, 0) == -1)
        return 1;
    if (cmd == 2) {
        p->w[0] = m.w[0];
        p->w[1] = m.w[1];
        p->w[2] = m.w[2];
        p->w[3] = m.w[3];
    }
    return 0;
}
