/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    char *addr;
    int size;
};

struct nvma_rect {
    short x0;
    short y0;
    short x1;
    short y1;
};

struct nvma_dev {
    char pad0[36];
    int base;
    int limit;
    char pad2c[88 - 44];
    void *fifo;
    char pad5c[0x304 - 92];
    void (*unbind_done)(void *fifo, void *hw, int r);
    int (*unbind)(void *fifo, void *hw);
    unsigned char bound;
};

struct nvma_ops {
    void *pad0[16];
    void *pad40[10];
    int (*ctx_alloc)(nvma_dev *dev, int parent, int a, int size, int kind, int *handle);
    int (*ctx_free)(nvma_dev *dev, int handle);
    int (*map)(nvma_dev *dev, int a, int b, int *parent);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");
extern int nvma_error __asm__("d_0838215c");

struct nvma_plane {
    void *a;
    void *b;
    char pad8[32];
};

struct nvma_hwobj {
    int id;
    int x4;
    int h0;
    int h1;
    int parent;
};

struct nvma_surf {
    int type;
    void *owner;
    char pad8[8];
    unsigned short w;
    unsigned short h;
    char pad14[12];
    nvma_dev *dev;
    unsigned short width;
    unsigned short height;
    volatile int pitch;
    nvma_plane planes[2];
    unsigned char bound;
    char pad7d[3];
    nvma_hwobj hw;
    unsigned char mapped;
    char pad95[3];
    nvma_mem mem;
};

int nvma_dev_id_alloc(nvma_dev *dev) __asm__("FUN_08152040");
void nvma_dev_id_free(nvma_dev *dev, int id) __asm__("FUN_081520a0");
void nvma_dev_unref(void *d) __asm__("FUN_0814bd40");
void nvma_dev_copy(nvma_dev *d, unsigned char id, char *dst, int dpitch, unsigned short w, unsigned short h, const char *src, int spitch, int flag) __asm__("FUN_0814aac0");
void nvma_dev_read(nvma_dev *d, unsigned char id, const char *src, int spitch, unsigned short w, unsigned short h, char *dst, int dpitch) __asm__("FUN_0814ada0");

int nvma_rgb_surf_upload(nvma_surf *s, const nvma_rect *rect, unsigned int fourcc, const char *src, int pitch)
    __asm__("FUN_0814c280");
int nvma_rgb_surf_upload(nvma_surf *s, const nvma_rect *rect, unsigned int fourcc, const char *src, int pitch)
{
    int st = 0;
    nvma_dev *dev = s->dev;
    void *fifo = dev->fifo;
    int ret = 1;
    __asm__ ("" : "+r" (fifo));
    __asm__ ("" : "+r" (fifo));
    nvma_rect r;
    if (rect) {
        memcpy(&r, rect, 8);
        if (r.x0 < 0)
            { r.x0 = 0; }
        if (r.x1 > s->width)
            { r.x1 = s->width; }
        if (r.y0 < 0)
            { r.y0 = 0; }
        if (r.y1 > s->height)
            { r.y1 = s->height; }
        if (r.x0 >= r.x1 || r.y0 >= r.y1)
            { return 1; }
    } else {
        rect = &r;
        r.x0 = 0;
        r.y0 = 0;
        r.x1 = s->width;
        r.y1 = s->height;
    }
    int bound = 0;
    if (dev->bound || s->bound) {
        bound = 1;
        st = dev->unbind(fifo, &s->hw);
    }
    switch (fourcc) {
    case 0x41524742: {
        unsigned short y0 = r.y0;
        __asm__ ("" : "+r" (src));
        src += (y0 - rect->y0) * pitch + (r.x0 - rect->x0) * 4;
        __asm__ volatile ("" : : "r" (rect));
        __asm__ volatile ("" : : "r" (pitch));
        __asm__ volatile ("" : : "r" (rect));
        nvma_dev_copy(dev, s->mem.id, s->mem.addr + y0 * s->pitch + r.x0 * 4, s->pitch, (r.x1 - r.x0) * 4,
                      r.y1 - y0, src, pitch, 1);
        break;
    }
    default:
        ret = 0;
        nvma_error = 0x12d;
        break;
    }
    if (__builtin_expect(bound, 0))
        { dev->unbind_done(fifo, &s->hw, st); }
    return ret;
}

int nvma_rgb_surf_download(nvma_surf *s, const nvma_rect *rect, unsigned int fourcc, char *dst, int pitch)
    __asm__("FUN_0814c4e0");
int nvma_rgb_surf_download(nvma_surf *s, const nvma_rect *rect, unsigned int fourcc, char *dst, int pitch)
{
    int st = 0;
    nvma_dev *dev = s->dev;
    void *fifo = dev->fifo;
    __asm__ ("" : "+r" (fifo));
    __asm__ ("" : "+r" (fifo));
    nvma_rect r;
    if (rect) {
        memcpy(&r, rect, 8);
        if (r.x0 < 0)
            { r.x0 = 0; }
        if (r.x1 > s->width)
            { r.x1 = s->width; }
        if (r.y0 < 0)
            { r.y0 = 0; }
        if (r.y1 > s->height)
            { r.y1 = s->height; }
        if (r.x0 >= r.x1 || r.y0 >= r.y1)
            { return 1; }
    } else {
        rect = &r;
        r.x0 = 0;
        r.y0 = 0;
        r.x1 = s->width;
        r.y1 = s->height;
    }
    int bound = 0;
    if (dev->bound || s->bound) {
        bound = 1;
        st = dev->unbind(fifo, &s->hw);
    }
    if (fourcc == 0x41524742) { __typeof__(s) s__c = s;
        unsigned short y0 = r.y0;
        __asm__ volatile ("" : : "r" (y0));
        __asm__ volatile ("" : : "r" (y0));
        __asm__ ("" : "+r" (dst));
        dst += (y0 - rect->y0) * pitch + (r.x0 - rect->x0) * 4;
        nvma_dev_read(dev, s__c->mem.id, s__c->mem.addr + y0 * s__c->pitch + r.x0 * 4, s__c->pitch, (r.x1 - r.x0) * 4,
                      r.y1 - y0, dst, pitch);
    } else
        { nvma_error = 0x12e; }
    if (bound)
        { dev->unbind_done(fifo, &s->hw, st); }
    return 1;
}
