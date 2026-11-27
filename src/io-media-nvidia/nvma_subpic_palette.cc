/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c calloc=0x08045510 free=0x08045e64 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" void *calloc(unsigned int n, unsigned int size);
extern "C" void free(void *p);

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

struct nvma_subpic;
struct nvma_dev {
    char pad0[88];
    void *dev;
    char pad5c[140 - 92];
    int (*upload8)(nvma_subpic *s, unsigned int fourcc, unsigned short x, unsigned short y, unsigned short w, unsigned short h, const char *src, int pitch);
    int (*upload32)(nvma_subpic *s, unsigned int fourcc, unsigned short x, unsigned short y, unsigned short w, unsigned short h, const char *src, int pitch);
};

struct nvma_ops {
    void *pad0[6];
    int (*alloc)(nvma_dev *dev, int kind, int size, nvma_mem *mem);
    void *pad28;
    int (*release)(nvma_dev *dev, nvma_mem *mem);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");
extern int nvma_error __asm__("d_0838215c");

struct nvma_subpic {
    int type;
    nvma_dev *owner;
    char pad8[8];
    unsigned short w;
    unsigned short h;
    nvma_dev *dev;
    unsigned short width;
    unsigned short height;
    int pitch;
    char *palette;
    nvma_mem mem;
};

void nvma_dev_unref(void *d) __asm__("FUN_0814bd40");
void nvma_object_init(void *o) __asm__("FUN_08151fc0");
void nvma_object_term(void *o) __asm__("FUN_08151fe0");
void nvma_dev_blit(nvma_dev *d, unsigned char a, unsigned char b, char *c, int d2, unsigned short e, unsigned short f, unsigned short g, unsigned short h, int i) __asm__("FUN_0814bba0");
void nvma_dev_copy(nvma_dev *d, unsigned char id, char *dst, int dpitch, unsigned short w, unsigned short h, const void *src, int spitch, int flag) __asm__("FUN_0814aac0");

nvma_subpic *nvma_subpic_create(nvma_dev *dev, unsigned short w, unsigned short h) __asm__("FUN_08149c60");

int nvma_subpic_set_palette(nvma_subpic *s, const unsigned int *pal) __asm__("FUN_08149d40");
int nvma_subpic_set_palette(nvma_subpic *s, const unsigned int *pal)
{
    nvma_dev *dev = s->dev;
    unsigned int buf[256];
    for (int i = 0; i < 16; i++) {
        unsigned int hi = (i << 24) | (i << 28);
        for (int j = 0; j < 16; j++)
            buf[i * 16 + j] = (pal[j] & 0xffffff) | hi;
    }
    nvma_dev_copy(dev, s->mem.id, s->palette, 0x400, 0x400, 1, buf, 0x400, 1);
    return 1;
}

int nvma_subpic_fill(nvma_subpic *s, const nvma_rect *rect, int color) __asm__("FUN_08149de0");
int nvma_subpic_fill(nvma_subpic *s, const nvma_rect *rect, int color)
{
    nvma_dev *dev = s->dev;
    nvma_rect r;
    if (rect) {
        memcpy(&r, rect, 8);
        if (r.x0 < 0)
            r.x0 = 0;
        if (r.x1 > s->width)
            r.x1 = s->width;
        if (r.y0 < 0)
            r.y0 = 0;
        if (r.y1 > s->height)
            r.y1 = s->height;
        if (r.x0 >= r.x1 || r.y0 >= r.y1)
            return 1;
    } else {
        r.x0 = 0;
        r.y0 = 0;
        r.x1 = s->width;
        r.y1 = s->height;
    }
    nvma_dev_blit(dev, 4, s->mem.id, s->mem.addr, s->pitch, r.x0, r.y0, r.x1 - r.x0, r.y1 - r.y0, color);
    return 1;
}

int nvma_subpic_upload(nvma_subpic *s, const nvma_rect *rect, unsigned int fourcc, const char *src, int pitch) __asm__("FUN_08149f40");

int nvma_subpic_destroy(nvma_subpic *s) __asm__("FUN_0814a200");

struct nvma_color_fmt {
    char pad0[20];
    unsigned char enabled;
    unsigned char bits[4];
    unsigned char mode;
};

int nvma_color_fmt_check(const nvma_color_fmt *f) __asm__("FUN_0814a260");
