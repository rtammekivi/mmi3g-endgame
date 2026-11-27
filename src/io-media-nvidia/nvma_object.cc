/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c poll=0x08045a14 __udivdi3_i4=0x08045bac */
struct pollfd {
    int fd;
    short events;
    short revents;
};
extern "C" int poll(pollfd *fds, unsigned int n, int timeout);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct nvma_rec;
struct nvma_dev {
    char pad0[0x414];
    unsigned char count;
    unsigned char busy;
};

struct nvma_obj {
    int type;
    char pad4[60];
    int flags;
    char pad44[12];
    unsigned char count;
};

struct nvma_ops {
    void *pad0[10];
    int (*op10)(nvma_obj *o, unsigned char x);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

extern int nvma_error __asm__("d_0838215c");

void nvma_rec_update(nvma_rec *r) __asm__("FUN_08150b80");
int nvma_obj1_destroy(nvma_obj *o) __asm__("FUN_0814d580");
int nvma_yuv_surf_destroy(nvma_obj *o) __asm__("FUN_081485a0");
int nvma_subpic_destroy(nvma_obj *o) __asm__("FUN_0814a200");
int nvma_rgb_surf_destroy(nvma_obj *o) __asm__("FUN_0814c160");
int nvma_mixer_destroy(nvma_obj *o) __asm__("FUN_08148f20");
int nvma_obj6_destroy(nvma_obj *o) __asm__("FUN_08157060");
int nvma_vmix_destroy(nvma_obj *o) __asm__("FUN_0814de80");
int nvma_obj8_destroy(nvma_obj *o) __asm__("FUN_0815d4e0");
int nvma_obj9_destroy(nvma_obj *o) __asm__("FUN_08156460");

int nvma_head_set_data(nvma_dev *d, unsigned int idx, const void *src, unsigned int len) __asm__("FUN_08151b40");
int nvma_head_set_data(nvma_dev *d, unsigned int idx, const void *src, unsigned int len)
{
    if (idx >= d->count) {
        nvma_error = 400;
        return 0;
    }
    if ((d->busy >> idx) & 1) {
        nvma_error = 401;
        return 0;
    }
    if (len > 256)
        len = 256;
    if (src) {
        char *p = (char *)d + idx * 0x198;
        memcpy(p + 0x4b0, src, len);
        nvma_rec_update((nvma_rec *)(p + 0x418));
    }
    return 1;
}

int nvma_obj_op10(nvma_obj *o, unsigned char x) __asm__("FUN_08151c00");
int nvma_obj_op10(nvma_obj *o, unsigned char x)
{
    if ((o->flags & 1) == 0) {
        nvma_error = 110;
        return 0;
    }
    if (x > 2) {
        nvma_error = 111;
        return 0;
    }
    return nvma_ops_obj.op10(o, x);
}

int nvma_object_destroy_type(nvma_obj *o) __asm__("FUN_08151c60");
int nvma_object_destroy_type(nvma_obj *o)
{
    int r;
    switch (o->type) {
    case 1:
        r = nvma_obj1_destroy(o);
        break;
    case 2:
        r = nvma_yuv_surf_destroy(o);
        break;
    case 3:
        r = nvma_subpic_destroy(o);
        break;
    case 4:
        r = nvma_rgb_surf_destroy(o);
        break;
    case 5:
        r = nvma_mixer_destroy(o);
        break;
    case 6:
        r = nvma_obj6_destroy(o);
        break;
    case 7:
        r = nvma_vmix_destroy(o);
        break;
    case 8:
        r = nvma_obj8_destroy(o);
        break;
    case 9:
        r = nvma_obj9_destroy(o);
        break;
    default:
        nvma_error = 100;
        r = 0;
    }
    return r;
}

struct nvma_ops2 {
    void *pad0[9];
    int (*get)(nvma_obj *o, unsigned char x, void *c, void *d);
};
extern nvma_ops2 nvma_ops2_obj __asm__("d_082c5474");

int nvma_obj_get(nvma_obj *o, unsigned char x, void *c, void *d, int *out) __asm__("FUN_08151e00");
int nvma_obj_get(nvma_obj *o, unsigned char x, void *c, void *d, int *out)
{
    if (o->count <= x) {
        if (out)
            *out = 0;
        nvma_error = 0x44c;
        return 0;
    }
    int r = nvma_ops2_obj.get(o, x, c, d);
    if (out)
        *out = r;
    return 0;
}

int nvma_poll(int fd, unsigned long long ns) __asm__("FUN_08151e60");
int nvma_poll(int fd, unsigned long long ns)
{
    int ms;
    if (ns == (unsigned long long)-1)
        ms = -1;
    else {
        unsigned long long v = ns / 1000000;
        if (v > 0x7fffffff)
            v = 0x7fffffff;
        ms = v;
    }
    pollfd p;
    p.fd = fd;
    p.events = 0x85;
    p.revents = 0;
    return poll(&p, 1, ms);
}
