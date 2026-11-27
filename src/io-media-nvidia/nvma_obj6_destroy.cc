/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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
    void *dev;
};

struct nvma_ops {
    void *pad0[8];
    int (*release)(nvma_dev *dev, nvma_mem *mem);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

struct nvma_obj6 {
    int type;
    char pad4[24];
    nvma_dev *dev;
    char pad20[16];
    nvma_mem mem;
};

void nvma_dev_unref(void *d) __asm__("FUN_0814bd40");
void nvma_object_term(void *o) __asm__("FUN_08151fe0");

int nvma_obj6_destroy(nvma_obj6 *s) __asm__("FUN_08157060");
int nvma_obj6_destroy(nvma_obj6 *s)
{
    nvma_dev *dev = s->dev;
    nvma_dev_unref(dev->dev);
    nvma_object_term(s);
    nvma_ops_obj.release(dev, &s->mem);
    free(s);
    return 1;
}
