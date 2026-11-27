/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: devctl=0x08045690 memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int devctl(int fd, int cmd, void *data, int n, int *info);
extern const char s_query[] __asm__("s_082b4a94");
extern const char s_program[] __asm__("s_082b4a9c");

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

struct nvdsp_req {
    int id;
    int dev;
    unsigned int sub;
    int result;
    char data[0x3b4];
};

extern nvdsp_client *nvdsp_clients __asm__("d_08382160");
extern const unsigned short nvdsp_query_params[] __asm__("nvdsp_query_params");
extern const unsigned short nvdsp_program_params[] __asm__("nvdsp_program_params");
__asm__(".set nvdsp_query_params, d_082c53a3 + 0x18b\n\t.set nvdsp_program_params, d_082c53a3 + 0x1b5");

int nvdsp_extra_param_size(const char *name, unsigned int sub, const unsigned short *t, int *extra) __asm__("FUN_08158280");

static inline int nvdsp_req_ioctl(int fd, int cmd, nvdsp_req *p, int n, void *out, int extra)
{
    if (devctl(fd, cmd, p, n, 0) < 0)
        return 1;
    if (extra)
        memcpy(out, p->data, extra);
    return 0;
}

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

int nvdsp_query_sub(int id, int dev, unsigned int sub, void *p) __asm__("FUN_08157ae0");
int nvdsp_query_sub(int id, int dev, unsigned int sub, void *p)
{
    nvdsp_req q;
    int extra;
    q.id = id;
    q.dev = dev;
    q.sub = sub;
    unsigned int off = nvdsp_extra_param_size(s_query, sub, nvdsp_query_params, &extra);
    if (off > sizeof q.data)
        return 5;
    nvdsp_client *f = nvdsp_find(id, dev);
    if (!f)
        return 2;
    int fd = f->fd;
    int n = extra + off + 16;
    char *d = q.data;
    if (off)
        memcpy(d, p, off);
    int err = nvdsp_req_ioctl(fd, 0xc3c40524, &q, n, p, off);
    if (err == 0)
        err = q.result;
    return err;
}

int nvdsp_program_sub(int id, int dev, unsigned int sub, void *p) __asm__("FUN_08157c20");
int nvdsp_program_sub(int id, int dev, unsigned int sub, void *p)
{
    nvdsp_req q;
    int extra;
    q.id = id;
    q.dev = dev;
    q.sub = sub;
    unsigned int off = nvdsp_extra_param_size(s_program, sub, nvdsp_program_params, &extra);
    if (off > sizeof q.data)
        return 5;
    nvdsp_client *f = nvdsp_find(id, dev);
    if (!f)
        return 2;
    int fd = f->fd;
    int n = extra + off + 16;
    char *d = q.data;
    if (off)
        memcpy(d, p, off);
    int err = nvdsp_req_ioctl(fd, 0xc3c40525, &q, n, p, off);
    if (err == 0)
        err = q.result;
    return err;
}

int nvdsp_query_client(int id, int dev) __asm__("FUN_08157d60");
int nvdsp_query_client(int id, int dev)
{
    nvdsp_query q;
    q.id = id;
    q.dev = dev;
    nvdsp_client *f = nvdsp_find(id, dev);
    if (!f)
        return 2;
    int err = nvdsp_ioctl(f->fd, 0xc3c00521, &q, 12, 0, 0);
    if (err == 0)
        err = q.result;
    return err;
}
