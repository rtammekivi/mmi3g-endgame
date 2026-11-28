/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern int nvma_error __asm__("d_0838215c");

struct nvma_dev;
struct nvma_surf;
struct nvma_vmix_hw {
    char pad0[60];
    int refs;
    unsigned char busy;
    unsigned char mode;
};

struct nvma_dev {
    char pad0[0x2c8];
    nvma_vmix_hw *vmix;
};

struct nvma_vmix {
    int type;
    nvma_dev *owner;
    char pad8[8];
    nvma_dev *dev;
    unsigned char active;
};

int nvma_vmix_set_mode(nvma_vmix *v, unsigned int mode) __asm__("FUN_0814dd80");
int nvma_vmix_set_mode(nvma_vmix *v, unsigned int mode)
{
    nvma_vmix_hw *hw = v->dev->vmix;
    if (!v->active) {
        nvma_error = 0x2bf;
        return 0;
    }
    if (mode > 1) {
        nvma_error = 0x2c0;
        return 0;
    }
    hw->mode = mode;
    return 1;
}
