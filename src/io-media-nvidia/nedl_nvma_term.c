/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_device;

struct nvma_state {
    int pad0[3];
    struct nv_device *dev;
};

struct nedl {
    char pad0[0x27c];
    struct nvma_state nvma;
};

int nvma_destroy(struct nv_device *dev) __asm__("FUN_08151ee0");

int nedl_nvma_term(struct nedl *self) __asm__("FUN_0809ae00");

int nedl_nvma_term(struct nedl *self)
{
    struct nvma_state *s = &self->nvma;
    if (s->dev) {
        nvma_destroy(s->dev);
        s->dev = 0;
    }
    return 0;
}
