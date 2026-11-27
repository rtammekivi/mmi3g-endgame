/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: free=0x08045e64 */
extern "C" void free(void *p);

extern int nvma_error __asm__("d_0838215c");

struct nvma_dev {
    char pad0[88];
    void *dev;
};

struct nvma_obj8;

struct nvma_ops {
    void *pad0[8];
    int (*release)(nvma_dev *dev, void *mem);
    void *pad24[10];
    void (*free_ctx)(nvma_dev *dev, int a, int b, int c, int d);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

struct nvma_ops2 {
    void *pad0[3];
    void (*free_ctx)(nvma_dev *dev, int a, int b, int c, int d);
};
extern nvma_ops2 nvma_ops2_obj __asm__("d_082c5438");

struct nvma_surf {
    int type;
    char pad4[16];
    unsigned int kind;
    char pad18[28 - 24];
    nvma_dev *dev;
    char pad20[36 - 32];
    int fmt;
};

struct nvma_obj8 {
    int type;
    char pad4[24];
    nvma_dev *dev;
    unsigned char mode;
    char pad21[40 - 33];
    int fmt;
    char pad2c[52 - 44];
    char mem0[72 - 52];
    char mem1[92 - 72];
    int ctx_d;
    int ctx_a;
    int ctx_b;
    int ctx_c;
};

typedef int (*nvma_blit_fn)(nvma_obj8 *o, nvma_surf *src, nvma_surf *mask);

void nvma_dev_unref(void *d) __asm__("FUN_0814bd40");
void nvma_object_term(void *o) __asm__("FUN_08151fe0");
int nvma_obj8_blit_a(nvma_obj8 *o, nvma_surf *src, nvma_surf *mask) __asm__("FUN_0815d560");
int nvma_obj8_blit_b(nvma_obj8 *o, nvma_surf *src, nvma_surf *mask) __asm__("FUN_0815d860");

int nvma_obj8_blit(nvma_obj8 *o, nvma_surf *mask, nvma_surf *src, int *out) __asm__("FUN_0815d420");
int nvma_obj8_blit(nvma_obj8 *o, nvma_surf *mask, nvma_surf *src, int *out)
{
    nvma_surf *m = 0;
    nvma_dev *dev = o->dev;
    if (mask) {
        m = mask;
        if (mask->dev != dev) {
            nvma_error = 101;
            return 0;
        }
        if (mask->fmt != o->fmt) {
            nvma_error = 402;
            return 0;
        }
        if (mask->kind - 1 > 1) {
            nvma_error = 301;
            return 0;
        }
    }
    if (src->dev != dev) {
        nvma_error = 101;
        return 0;
    }
    if (src->fmt != o->fmt) {
        nvma_error = 402;
        return 0;
    }
    if (!o->mode)
        *out = nvma_obj8_blit_b(o, src, m);
    else
        *out = nvma_obj8_blit_a(o, src, m);
    return 1;
}

int nvma_obj8_destroy(nvma_obj8 *o) __asm__("FUN_0815d4e0");
int nvma_obj8_destroy(nvma_obj8 *o)
{
    nvma_dev *dev = o->dev;
    nvma_dev_unref(dev->dev);
    nvma_ops_obj.release(dev, o->mem0);
    nvma_ops_obj.release(dev, o->mem1);
    nvma_ops_obj.free_ctx(dev, o->ctx_a, o->ctx_b, o->ctx_c, o->ctx_d);
    nvma_object_term(o);
    free(o);
    return 1;
}
