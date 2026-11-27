/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: calloc=0x08045510 free=0x08045e64 */
extern "C" void *calloc(unsigned int n, unsigned int size);
extern "C" void free(void *p);

extern int nvma_error __asm__("d_0838215c");

struct nvma_dev;
struct nvma_surf;
struct nvma_pair {
    int a;
    int b;
};

struct nvma_vmix_hw {
    char pad0[60];
    int refs;
    unsigned char busy;
    unsigned char mode;
    char pad42[2];
    int param;
    void (*release)(nvma_dev *dev);
    void (*render)(void *v, unsigned char field, unsigned short flags, nvma_surf *cur, nvma_surf *prev, nvma_surf *next, int a, int b, int c, int d);
    void (*sync)(nvma_vmix_hw *hw, long long p);
    void (*start)(nvma_vmix_hw *hw, int arg);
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
    char pad28[8];
    int pending;
    long long a;
    long long b;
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

void nvma_surf_flush(nvma_surf *s, int mask) __asm__("FUN_0814dde0");
void nvma_surf_flush(nvma_surf *s, int mask)
{
    nvma_vmix_hw *hw = s->dev->vmix;
    if (!hw)
        return;
    if ((s->pending & 1) && (mask & 1)) {
        hw->sync(hw, s->a);
        s->pending &= ~1;
    }
    if ((s->pending & 2) && (mask & 2)) {
        hw->sync(hw, s->b);
        s->pending &= ~2;
    }
}

int nvma_vmix_destroy(nvma_vmix *v) __asm__("FUN_0814de80");
int nvma_vmix_destroy(nvma_vmix *v)
{
    nvma_dev *dev = v->dev;
    nvma_vmix_hw *hw = dev->vmix;
    nvma_object_term(v);
    if (v->active)
        hw->busy = 0;
    if (--hw->refs == 0)
        hw->release(dev);
    free(v);
    return 1;
}

int nvma_vmix_start(nvma_vmix *v, int arg) __asm__("FUN_0814df00");
int nvma_vmix_start(nvma_vmix *v, int arg)
{
    nvma_vmix_hw *hw = v->dev->vmix;
    if (!v->active && hw->busy) {
        nvma_error = 0x2be;
        return 0;
    }
    v->active = 1;
    hw->busy = 1;
    hw->start(hw, arg);
    return 1;
}

int nvma_vmix_set_param(nvma_vmix *v, int param) __asm__("FUN_0814df60");
int nvma_vmix_set_param(nvma_vmix *v, int param)
{
    nvma_vmix_hw *hw = v->dev->vmix;
    if (!v->active) {
        nvma_error = 0x2bf;
        return 0;
    }
    hw->param = param;
    return 1;
}
