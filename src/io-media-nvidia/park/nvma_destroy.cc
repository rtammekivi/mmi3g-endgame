/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: free=0x08045e64 */
extern "C" void free(void *p);

struct nvma_obj;
struct nvma_dev {
    char pad0[32];
    void *x20;
    char pad24[12];
    void *x30;
    void *x34;
    char pad38[32];
    void *fifo;
    char pad5c[0x8e0 - 92];
    nvma_obj *objs;
};

struct nvma_obj {
    int type;
    nvma_dev *owner;
    nvma_obj *next;
    nvma_obj *prev;
};

struct nvma_ops {
    void *pad0;
    void (*close)(nvma_dev *dev);
    void *pad8[20];
    void (*fifo_close)(void *fifo);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

void nvma_dev_unref(void *d) __asm__("FUN_0814bd40");
int nvma_object_destroy_type(nvma_obj *o) __asm__("FUN_08151c60");

int nvma_destroy(nvma_dev *d) __asm__("FUN_08151ee0");
int nvma_destroy(nvma_dev *d)
{
    while (d->objs)
        nvma_object_destroy_type(d->objs);
    nvma_dev_unref(d->fifo);
    nvma_ops_obj.fifo_close(d->fifo);
    nvma_ops_obj.close(d);
    free(d->x30);
    free(d->x34);
    if (d->x20)
        free(d->x20);
    free(d);
    return 1;
}
