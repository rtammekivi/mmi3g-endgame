/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: calloc=0x08045510 free=0x08045e64 */
extern "C" void *calloc(unsigned int n, unsigned int size);
extern "C" void free(void *p);

extern int nvma_error __asm__("d_0838215c");

struct nvma_dev;
struct nvma_surf;
struct nvma_vmix_hw {
    char pad0[60];
    int refs;
    unsigned char busy;
    unsigned char mode;
    char pad42[6];
    void (*release)(nvma_dev *dev);
    void (*render)(void *v, unsigned char field, unsigned short flags, nvma_surf *cur, nvma_surf *prev, nvma_surf *next, int a, int b, int c, int d);
    void (*sync)(nvma_vmix_hw *hw, int a, int b);
    void (*start)(nvma_vmix_hw *hw);
};

struct nvma_dev {
    char pad0[0x2c8];
    nvma_vmix_hw *vmix;
};

struct nvma_surf {
    char pad0[28];
    nvma_dev *dev;
    char pad20[4];
    int fmt;
    char pad28[4];
    int pending;
    int a0;
    int a1;
    int b0;
    int b1;
};

struct nvma_vmix {
    int type;
    nvma_dev *owner;
    char pad8[8];
    nvma_dev *dev;
    unsigned char active;
};

void nvma_object_init(void *o) __asm__("FUN_08151fc0");
void nvma_object_term(void *o) __asm__("FUN_08151fe0");
int nvma_vmix_hw_init(nvma_dev *dev) __asm__("FUN_0815e600");
void nv_sync_wait(nvma_surf *s, unsigned int flags) __asm__("FUN_0814b220");

int nvma_vmix_render(nvma_vmix *v, unsigned char field, unsigned short flags, nvma_surf *cur, nvma_surf *prev, nvma_surf *next, int a, int b, int c, int d) __asm__("FUN_0814dc40");
int nvma_vmix_render(nvma_vmix *v, unsigned char field, unsigned short flags, nvma_surf *cur, nvma_surf *prev, nvma_surf *next, int a, int b, int c, int d)
{
    nvma_dev *dev = v->dev;
    nvma_vmix_hw *hw = dev->vmix;
    unsigned int f = field;
    if ((unsigned char)(field - 1) > 2) {
        nvma_error = 0x2bc;
        return 0;
    }
    if (!cur || cur->dev != dev) {
        nvma_error = 101;
        return 0;
    }
    if (prev) {
        if (prev->dev != dev) {
            nvma_error = 101;
            return 0;
        }
        if (prev->fmt != cur->fmt) {
            nvma_error = 0x192;
            return 0;
        }
    }
    if (next) {
        if (next->dev != dev) {
            nvma_error = 101;
            return 0;
        }
        if (next->fmt != cur->fmt) {
            nvma_error = 0x192;
            return 0;
        }
        if (!prev) {
            nvma_error = 0x2bd;
            return 0;
        }
    }
    flags &= 0xfffe;
    nv_sync_wait(cur, 3);
    if (prev)
        nv_sync_wait(prev, 2);
    if (next)
        nv_sync_wait(next, 2);
    hw->render(v, f, flags, cur, prev, next, a, b, c, d);
    return 1;
}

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
