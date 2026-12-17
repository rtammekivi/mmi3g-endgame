/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern int nvma_error __asm__("d_0838215c");

struct nvma_layer;

struct nvma_ops {
    void *pad0[5];
    int (*enable)(nvma_layer *l, int on);
    void *pad18[7];
    int (*plane)(nvma_layer *l, int n);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

struct nvma_fifo_ops {
    void *pad0[15];
    int (*sync)(nvma_layer *l, int on);
};
extern nvma_fifo_ops nvma_fifo_ops_obj __asm__("d_082c5438");

struct nvma_vip_ops {
    void *pad0[2];
    int (*select)(nvma_layer *l, int n);
};
extern nvma_vip_ops nvma_vip_ops_obj __asm__("d_082c5474");

struct nvma_layer {
    char pad0[32];
    char *dev;
    unsigned char head;
    char pad25[72 - 37];
    unsigned char synced;
};

int nvma_layer_ctl(nvma_layer *l, unsigned int op) __asm__("FUN_0814cbc0");
int nvma_layer_ctl(nvma_layer *l, unsigned int op)
{
    int ret = 1;
    char *dev = l->dev;
    switch (op) {
    case 0:
        ret = nvma_ops_obj.enable(l, 1);
        if (!ret)
            nvma_error = 3;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        if (__builtin_expect(*(unsigned int *)(dev + l->head * 0x198 + 0x43c) & 1, 0)) {
            ret = nvma_ops_obj.plane(l, op - 1);
            if (!ret)
                nvma_error = 3;
            break;
        }
        nvma_error = 0xc9;
        ret = 0;
        break;
    case 6:
        if (!l->synced)
            break;
        ret = nvma_fifo_ops_obj.sync(l, 0);
        if (!ret)
            nvma_error = 3;
        else
            l->synced = 0;
        break;
    case 7:
        if (l->synced)
            break;
        ret = nvma_fifo_ops_obj.sync(l, 1);
        if (!ret)
            nvma_error = 3;
        else
            l->synced = 1;
        break;
    case 8:
    case 9:
        if (__builtin_expect(*(unsigned int *)(dev + l->head * 0x198 + 0x43c) & 0x10000, 0)) {
            ret = nvma_vip_ops_obj.select(l, op - 8);
            if (!ret)
                nvma_error = 3;
            break;
        }
        nvma_error = 0x320;
        ret = 0;
        break;
    default:
        nvma_error = 0xc8;
        ret = 0;
        break;
    }
    return ret;
}
