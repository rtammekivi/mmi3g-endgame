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

int nvma_bit_index(unsigned int v, unsigned char *out) __asm__("FUN_0814db60");
int nvma_bit_index(unsigned int v, unsigned char *out)
{
    for (unsigned int i = 0; i < 32; i++) {
        unsigned int m = 1 << i;
        if (v & m) {
            if (v == m) {
                *out = i;
                return 1;
            }
            break;
        }
    }
    return 0;
}

nvma_vmix *nvma_vmix_create(nvma_dev *dev) __asm__("FUN_0814dba0");
nvma_vmix *nvma_vmix_create(nvma_dev *dev)
{
    nvma_vmix *v = (nvma_vmix *)calloc(1, 24);
    if (!v) {
        nvma_error = 1;
        return 0;
    }
    if (!dev->vmix && !nvma_vmix_hw_init(dev)) {
        free(v);
        return 0;
    }
    dev->vmix->refs++;
    v->type = 7;
    *(int *)&v->dev = (int)dev;
    *(int *)&v->owner = (int)dev;
    nvma_object_init(v);
    return v;
}
