/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: free=0x08045e64 */
extern "C" void free(void *p);

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    char *addr;
    int size;
};

struct nvma_surf;
struct nvma_dev {
    char pad0[88];
    void *fifo;
    char pad5c[0x304 - 92];
    void (*unbind_done)(void *fifo, void *slot, int r);
    int (*unbind)(void *fifo, void *slot);
    unsigned char bound;
};

struct nvma_ops {
    void *pad0[7];
    int (*alloc)(nvma_dev *dev, int *pitch, int h, int kind, nvma_mem *mem);
    int (*release)(nvma_dev *dev, nvma_mem *mem);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

struct nvma_plane {
    void *a;
    void *b;
    char pad8[32];
};

struct nvma_hwobj {
    int id;
    int x4;
    int cls;
    int fmt;
};

struct nvma_surf {
    int type;
    nvma_dev *owner;
    char pad8[8];
    unsigned short w;
    unsigned short h;
    unsigned char b20;
    unsigned char b21;
    unsigned char b22;
    unsigned char b23;
    unsigned char b24;
    unsigned char b25;
    char pad26[2];
    int x28;
    nvma_dev *dev;
    unsigned short width;
    unsigned short height;
    int pitch;
    nvma_plane planes[2];
    unsigned char bound;
    char pad7d[3];
    nvma_hwobj hw;
    char pad90[4];
    unsigned char mapped;
    char pad95[3];
    nvma_mem mem;
};

void nvma_dev_id_free(nvma_dev *dev, int id) __asm__("FUN_081520a0");
void nvma_object_term(void *o) __asm__("FUN_08151fe0");
void nvma_dev_unref(void *d) __asm__("FUN_0814bd40");
int nvma_surf_unmap(nvma_surf *s) __asm__("FUN_0814c820");
void nvma_plane_detach(void *p, nvma_surf *s) __asm__("FUN_0814d1c0");

int nvma_rgb_surf_destroy(nvma_surf *s) __asm__("FUN_0814c160");
int nvma_rgb_surf_destroy(nvma_surf *s)
{
    nvma_dev *dev = s->dev;
    void *fifo = dev->fifo;
    if (s->mapped)
        nvma_surf_unmap(s);
    if (dev->bound || s->bound)
        dev->unbind(fifo, &s->hw);
    nvma_dev_unref(fifo);
    for (int i = 0; i < 2; i++) {
        void *p = s->planes[i].a;
        if (!p)
            p = s->planes[i].b;
        if (p)
            nvma_plane_detach(p, s);
    }
    nvma_object_term(s);
    nvma_ops_obj.release(dev, &s->mem);
    nvma_dev_id_free(dev, s->hw.id);
    free(s);
    return 1;
}
