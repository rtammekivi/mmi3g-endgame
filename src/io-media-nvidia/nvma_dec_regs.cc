/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct nvma_ops {
    void *pad0[16];
    void (*yield)(void *dev);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

struct nvma_slot {
    char pad0[14];
    short busy;
};

struct nvma_dec_dev {
    char pad0[0x2f4];
    nvma_slot *slots;
    unsigned int *regs[8];
};

struct nvma_dec {
    char pad0[32];
    nvma_dec_dev *dev;
    char pad24;
    unsigned char id;
};

int nvma_dec_set_field(nvma_dec *d, unsigned char top) __asm__("FUN_0814fca0");
int nvma_dec_set_field(nvma_dec *d, unsigned char top)
{
    nvma_dec_dev *dev = d->dev;
    unsigned int id = d->id;
    unsigned int *regs = dev->regs[id];
    while (dev->slots[id + 4].busy)
        nvma_ops_obj.yield(dev);
    dev->slots[id + 4].busy = -1;
    *regs = top ? 8 : 16;
    return 1;
}

int nvma_dec_set_size(nvma_dec *d, short w, short h) __asm__("FUN_0814fd40");
int nvma_dec_set_size(nvma_dec *d, short w, short h)
{
    nvma_dec_dev *dev = d->dev;
    unsigned int id = d->id;
    unsigned int *regs = dev->regs[id];
    while (dev->slots[id + 4].busy)
        nvma_ops_obj.yield(dev);
    dev->slots[id + 4].busy = -1;
    regs[2] = (h << 16) | (unsigned short)w;
    regs[0] = 1;
    return 1;
}
