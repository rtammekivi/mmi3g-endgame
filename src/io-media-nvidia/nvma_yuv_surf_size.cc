/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: free=0x08045e64 */
extern "C" void free(void *p);

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    char *addr;
    int size;
};

struct nvma_dev {
    char pad0[88];
    void *fifo;
    char pad5c[0x304 - 92];
    void (*unbind_done)(void *fifo, void *slot, int r);
    int (*unbind)(void *fifo, void *slot);
    unsigned char bound;
    unsigned char yuv_bound;
};

struct nvma_ops {
    void *pad0[6];
    int (*alloc_linear)(nvma_dev *dev, int kind, int size, nvma_mem *mem);
    void *pad7;
    int (*release)(nvma_dev *dev, nvma_mem *mem);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");
extern int nvma_error __asm__("d_0838215c");

struct nvma_hwobj {
    int id;
    int x4;
    int cls;
    int fmt;
};

struct nvma_yuv_surf {
    int type;
    nvma_dev *owner;
    char pad8[8];
    int fourcc2;
    int x20;
    unsigned short w;
    unsigned short h;
    nvma_dev *dev;
    int fourcc;
    unsigned short width;
    unsigned short height;
    char *uv;
    unsigned pitch;
    char pad48[40];
    nvma_hwobj hw;
    char pad104[8];
    nvma_mem mem;
};

void nvma_dev_id_free(nvma_dev *dev, int id) __asm__("FUN_081520a0");
void nvma_object_term(void *o) __asm__("FUN_08151fe0");
void nvma_dev_unref(void *d) __asm__("FUN_0814bd40");

int nvma_yuv_surf_size(int fourcc, unsigned short *w, unsigned short *h, unsigned *pitch, unsigned *ysize, unsigned *size) __asm__("FUN_08148520");
int nvma_yuv_surf_size(int fourcc, unsigned short *w, unsigned short *h, unsigned *pitch, unsigned *ysize, unsigned *size)
{
    if (fourcc != 0x3231564e) {
        nvma_error = 300;
        return 0;
    }
    *w = (*w + 15) & ~15;
    *h = (*h + 15) & ~15;
    *pitch = (*w + 127) & ~127;
    *ysize = *pitch * *h;
    *size = *ysize + (*ysize >> 1);
    return 1;
}

int nvma_yuv_surf_destroy(nvma_yuv_surf *s) __asm__("FUN_081485a0");
int nvma_yuv_surf_destroy(nvma_yuv_surf *s)
{
    nvma_dev *dev = s->dev;
    void *fifo = dev->fifo;
    if (dev->yuv_bound)
        dev->unbind(fifo, &s->hw);
    nvma_dev_unref(fifo);
    nvma_object_term(s);
    nvma_ops_obj.release(dev, &s->mem);
    nvma_dev_id_free(dev, s->hw.id);
    free(s);
    return 1;
}
