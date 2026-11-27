/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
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
    char mapped;
    char pad15[3];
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
    int pitch;
    nvma_plane planes[2];
    unsigned char bound;
    char pad7d[3];
    nvma_hwobj hw;
    nvma_mem mem;
};

int nvma_dev_id_alloc(nvma_dev *dev) __asm__("FUN_08152040");
void nvma_dev_id_free(nvma_dev *dev, int id) __asm__("FUN_081520a0");
void nvma_dev_unref(void *d) __asm__("FUN_0814bd40");
void nvma_dev_copy(nvma_dev *d, unsigned char id, char *dst, int dpitch, unsigned short w, unsigned short h, const char *src, int spitch, int flag) __asm__("FUN_0814aac0");
void nvma_dev_read(nvma_dev *d, unsigned char id, const char *src, int spitch, unsigned short w, unsigned short h, char *dst, int dpitch) __asm__("FUN_0814ada0");

int nvma_rgb_surf_map(nvma_surf *s, int a, int b, unsigned int size) __asm__("FUN_0814c720");
int nvma_rgb_surf_map(nvma_surf *s, int a, int b, unsigned int size)
{
    nvma_hwobj *hw = &s->hw;
    nvma_dev *dev = s->dev;
    int err;
    if (hw->mapped) {
        err = 0xc9;
    } else {
        nvma_dev_id_free(dev, s->hw.id);
        hw->mapped = 1;
        if (nvma_ops_obj.map(dev, a, b, &hw->parent) &&
            nvma_ops_obj.ctx_alloc(dev, hw->parent, 0, 0x1000, 1, &hw->h0) &&
            nvma_ops_obj.ctx_alloc(dev, hw->parent, 0, 0x1000, 0, &hw->h1)) {
            hw->id = size >> 4;
            s->bound = 1;
            return 1;
        }
        err = 3;
    }
    nvma_error = err;
    return 0;
}

int nvma_rgb_surf_unmap(nvma_surf *s) __asm__("FUN_0814c820");
int nvma_rgb_surf_unmap(nvma_surf *s)
{
    nvma_hwobj *hw = &s->hw;
    nvma_dev *dev = s->dev;
    int err;
    if (!hw->mapped) {
        err = 0xc9;
    } else {
        nvma_dev_unref(dev->fifo);
        if (nvma_ops_obj.ctx_free(dev, hw->h0) && nvma_ops_obj.ctx_free(dev, hw->h1)) {
            hw->mapped = 0;
            hw->id = nvma_dev_id_alloc(dev);
            s->bound = 0;
            s->hw.h0 = 4;
            s->hw.h1 = 5;
            return 1;
        }
        err = 3;
    }
    nvma_error = err;
    return 0;
}
