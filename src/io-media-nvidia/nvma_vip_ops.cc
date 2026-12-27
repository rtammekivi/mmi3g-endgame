/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: free=0x08045e64 */
extern "C" void free(void *p);

extern int nvma_error __asm__("d_0838215c");

struct nv_fifo;

struct nvma_dev {
    char pad0[0x30d];
    unsigned char count;
};

struct nvma_surf {
    char pad0[28];
    nvma_dev *dev;
};

struct nvma_vip {
    char pad0[32];
    nvma_dev *dev;
    char pad24[56 - 36];
    unsigned char active;
    char pad39[68 - 57];
    nv_fifo *fifo;
};

struct nvma_vip_ops {
    void *pad0[8];
    int (*enable)(nvma_vip *v, int on);
};
extern nvma_vip_ops nvma_vip_ops_obj __asm__("d_082c5474");

void nvma_object_term(void *o) __asm__("FUN_08151fe0");
void nv_fifo_finish(nv_fifo *f) __asm__("FUN_0814bd40");
int nvma_vip_free(nvma_vip *v) __asm__("FUN_08156500");
int nvma_vip_start(nvma_vip *v) __asm__("FUN_08156740");
int nvma_vip_next(nvma_vip *v, unsigned long long *ts) __asm__("FUN_081567c0");
int nvma_vip_capture(nvma_vip *v, nvma_surf *s, unsigned long long timeout, unsigned long long *ts, void *dst, unsigned int len) __asm__("FUN_08156860");

int nvma_vip_enable(nvma_vip *v, int on) __asm__("FUN_08156340");
int nvma_vip_enable(nvma_vip *v, int on)
{
    int r = 1;
    switch (on) {
    case 0:
        if (v->active) {
            v->active = on;
            nvma_vip_ops_obj.enable(v, on);
        }
        break;
    case 1:
        if (!v->active)
            r = nvma_vip_start(v);
        break;
    default:
        nvma_error = 200;
        r = 0;
    }
    return r;
}

int nvma_vip_get(nvma_vip *v, unsigned char x, int *out)
{
    if (x) {
        nvma_error = 6;
        return 0;
    }
    *out = nvma_vip_next(v, 0);
    return 1;
}

extern "C" int aa_vfield;
extern "C" int aa_vpci;
extern "C" int aa_vsrc1;
extern "C" int aa_vip_read(nvma_vip *v, nvma_surf *s, unsigned long long timeout, unsigned long long *ts, void *dst,
                           unsigned int len);

int nvma_vip_read(nvma_vip *v, nvma_surf *s, unsigned long long timeout, unsigned long long *ts, void *dst,
                  unsigned int len) __asm__("FUN_08156420");
int nvma_vip_read(nvma_vip *v, nvma_surf *s, unsigned long long timeout, unsigned long long *ts, void *dst,
                  unsigned int len)
{
    if (v->dev != s->dev) {
        nvma_error = 101;
        return 0;
    }
    if ((aa_vfield || aa_vpci) && aa_vsrc1)
        return aa_vip_read(v, s, timeout, ts, dst, len);
    return nvma_vip_capture(v, s, timeout, ts, dst, len);
}

extern "C" void aa_pci_unbind(nvma_dev *dev);

int nvma_vip_destroy(nvma_vip *v) __asm__("FUN_08156460");
int nvma_vip_destroy(nvma_vip *v)
{
    nvma_dev *dev = v->dev;
    if (v->active) {
        v->active = 0;
        nvma_vip_ops_obj.enable(v, 0);
    }
    nv_fifo_finish(v->fifo);
    aa_pci_unbind(dev);
    nvma_object_term(v);
    nvma_vip_free(v);
    free(v);
    dev->count--;
    return 1;
}
