/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -fno-if-conversion */
/* asmtree-syms: calloc=0x08045510 free=0x08045e64 memcpy=0x0804524c */
extern "C" void *calloc(unsigned int n, unsigned int size);
extern "C" void free(void *p);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

#define NV_START(f, subch, method, n)                                                                                  \
    do {                                                                                                               \
        if ((f)->free <= (n))                                                                                          \
            nv_fifo_wait((f), (n));                                                                                    \
        (f)->buf[(f)->put++] = ((n) << 18) | ((subch) << 13) | (method);                                              \
        (f)->free -= (n) + 1;                                                                                          \
    } while (0)
#define NV_OUT(f, v) ((f)->buf[(f)->put++] = (v))

extern int nvma_error __asm__("d_0838215c");

struct nvma_dev;
struct nvma_vip;
struct nvma_surf;

struct nv_fifo {
    void *pad0[2];
    nvma_dev *dev;
    char padc[20 - 12];
    int put;
    int free;
    unsigned int *buf;
    char pad20[48 - 32];
    unsigned long long base;
};

struct nvma_vip_buf {
    unsigned char used;
    char pad1[3];
    unsigned int offset;
    char pad8[4];
    unsigned long long fence;
};

struct nvma_vip_ent {
    unsigned int x0;
    unsigned int x4;
    char pad8[14 - 8];
    unsigned short state;
};

struct nvma_sync_ops {
    void *pad0[2];
    void (*set_dst)(nv_fifo *f, void *s, int v);
    int (*release)(nv_fifo *f, void *s);
};

struct nvma_dev {
    char pad0[68];
    unsigned int caps;
    unsigned int mask;
    unsigned int flags;
    char pad50[112 - 80];
    int (*fifo_init)(nv_fifo *f);
    char pad74[172 - 116];
    void (*blit)(nv_fifo *f, nvma_vip_buf *b, unsigned short pitch, nvma_surf *s, unsigned short w,
                 unsigned short h, int one);
    char padb0[0x2d8 - 176];
    char *base;
    char pad2dc[0x2fc - 0x2dc];
    nvma_sync_ops sync;
    char pad30c;
    unsigned char count;
};

struct nvma_surf {
    char pad0[20];
    int state;
    char pad18[28 - 24];
    nvma_dev *dev;
    char pad20[36 - 32];
    unsigned short w;
    unsigned short h;
    char pad28[88 - 40];
    char sync[4];
};

struct nvma_vip {
    int type;
    nvma_dev *owner;
    char pad8[16 - 8];
    unsigned short w2;
    unsigned short h2;
    unsigned int sel2;
    unsigned int fourcc2;
    char pad1c[32 - 28];
    nvma_dev *dev;
    unsigned short w;
    unsigned short h;
    short x28;
    char pad2a[44 - 42];
    unsigned int sel;
    unsigned int fourcc;
    unsigned int mask;
    unsigned char active;
    unsigned char rd;
    unsigned char wr;
    char pad3b[64 - 59];
    int x40;
    nv_fifo *fifo;
    unsigned short pitch;
    unsigned char nbuf;
    nvma_vip_buf *bufs;
    nvma_vip_ent *status;
    nvma_vip_ent *ents;
    int fd;
    unsigned int waited;
    unsigned int misses;
    char pad64[144 - 100];
};

struct nvma_vip_ops {
    void *pad0[6];
    int (*setup)(nvma_vip *v);
    void (*teardown)(nvma_vip *v);
    int (*enable)(nvma_vip *v, int on);
};
extern nvma_vip_ops nvma_vip_ops_obj __asm__("d_082c5474");

struct nvma_mem_ops {
    void *pad0[6];
    int (*alloc)(nvma_dev *dev, int type, unsigned int size, nvma_vip_buf *b);
    void *pad1c;
    void (*release)(nvma_dev *dev, nvma_vip_buf *b);
};
extern nvma_mem_ops nvma_mem_ops_obj __asm__("d_082c53f8");

struct nv_fifo_ops {
    void *pad0[6];
    void (*close)(nv_fifo *f);
};
extern nv_fifo_ops nv_fifo_ops_obj __asm__("d_082c5438");

void nvma_object_init(void *o) __asm__("FUN_08151fc0");
void nvma_object_term(void *o) __asm__("FUN_08151fe0");
int nvma_poll(int fd, unsigned long long ns) __asm__("FUN_08151e60");
void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");
unsigned long long nv_fifo_fence(nv_fifo *f) __asm__("FUN_0814b960");
void nv_fifo_finish(nv_fifo *f) __asm__("FUN_0814bd40");
nv_fifo *nv_fifo_open(nvma_dev *dev, int size) __asm__("FUN_0814b2c0");
unsigned long long nv_parity64(unsigned long long x) __asm__("FUN_0814bde0");

int nvma_vip_alloc(nvma_vip *v) __asm__("FUN_081565e0");
int nvma_vip_free(nvma_vip *v) __asm__("FUN_08156500");
int nvma_vip_start(nvma_vip *v) __asm__("FUN_08156740");
int nvma_vip_next(nvma_vip *v, unsigned long long *ts) __asm__("FUN_081567c0");
int nvma_vip_capture(nvma_vip *v, nvma_surf *s, unsigned long long timeout, unsigned long long *ts, void *dst, unsigned int len) __asm__("FUN_08156860");
void nvma_vip_retire(nvma_vip *v) __asm__("FUN_08156a00");
void nvma_vip_blit(nvma_vip *v, nvma_surf *s, void *dst, unsigned int len) __asm__("FUN_08156ac0");

nvma_vip *nvma_vip_create(nvma_dev *dev, unsigned int sel, unsigned int fourcc, unsigned int mask)
    __asm__("FUN_081561a0");
extern "C" int aa_vip_width;
extern "C" void aa_pci_unbind(void);
nvma_vip *nvma_vip_create(nvma_dev *dev, unsigned int sel, unsigned int fourcc, unsigned int mask)
{
    int w, h;
    if (!(sel & dev->caps)) {
        nvma_error = 1001;
        return 0;
    }
    if (fourcc != 0x3231564e) {
        nvma_error = 300;
        return 0;
    }
    switch (sel) {
    case 1:
        w = aa_vip_width ? aa_vip_width : 720;
        h = 488;
        break;
    case 2:
        w = 720;
        h = 576;
        break;
    default:
        nvma_error = 1000;
        return 0;
    }
    nvma_vip *v = (nvma_vip *)calloc(1, sizeof(nvma_vip));
    if (!v) {
        nvma_error = 1;
        return 0;
    }
    v->sel = sel;
    v->dev = dev;
    v->w = w;
    v->h = h;
    v->x28 = 19;
    v->fourcc = fourcc;
    v->waited = 0;
    v->misses = 0;
    v->mask = dev->mask & mask;
    aa_pci_unbind();
    if (!nvma_vip_alloc(v)) {
        free(v);
        return 0;
    }
    v->owner = dev;
    v->type = 9;
    nvma_object_init(v);
    v->w2 = v->w;
    v->h2 = v->h;
    v->sel2 = v->sel;
    v->fourcc2 = v->fourcc;
    dev->count++;
    return v;
}

