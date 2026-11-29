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
    char data[0x2000];
    long a;
    unsigned long len;
};

struct nvdsp_fw {
    unsigned char magic[8];
    char data[20];
};

extern nvdsp_client *nvdsp_clients __asm__("d_08382160");
extern nvdsp_fw nvdsp_fw_hdr __asm__("nvdsp_fw_hdr");
__asm__(".set nvdsp_fw_hdr, d_082c53a3 + 0x1dd");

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
int nvdsp_fw_load(int id, int dev) __asm__("FUN_08157f20");
int nvdsp_fw_load(int id, int dev)
{
    nvdsp_msg m;
    if (nvdsp_query_client(id, dev))
        return 1;
    nvdsp_client *f = nvdsp_find(id, dev);
    if (!f)
        return 2;
    const unsigned char *p = nvdsp_fw_hdr.magic;
    unsigned int magic = p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
    __asm__("" : "+r"(p));
    unsigned int i;
    for (i = 0; i < 20; i++)
        ;
    m.a = magic;
    m.len = i;
    int fd = f->fd;
    memcpy(m.data, p + 8, 20);
    int t = devctl(fd, 0xa0080107, &m, sizeof m, 0) == -1;
    __asm__("" : "+r"(t));
    return t != 0;
}
