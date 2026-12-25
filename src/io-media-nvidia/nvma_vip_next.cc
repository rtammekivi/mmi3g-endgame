/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct nvma_dev {
    char pad0[76];
    unsigned int flags;
};

struct nvma_vip_ent {
    unsigned int x0;
    unsigned int x4;
    char pad8[14 - 8];
    unsigned short state;
};

struct nvma_vip {
    char pad0[32];
    nvma_dev *dev;
    char pad24[56 - 36];
    unsigned char active;
    unsigned char rd;
    unsigned char wr;
    char pad3b[84 - 59];
    volatile nvma_vip_ent *ents;
};

unsigned long long nv_parity64(unsigned long long x) __asm__("FUN_0814bde0");
void nvma_vip_retire(nvma_vip *v) __asm__("FUN_08156a00");

int nvma_vip_next(nvma_vip *v, unsigned long long *ts) __asm__("FUN_081567c0");
int nvma_vip_next(nvma_vip *v, unsigned long long *ts)
{
    if (!v->active)
        return 0;
    nvma_vip_retire(v);
    int i = v->wr * 2 | 1;
    if (v->ents[i].state)
        return 0;
    if (ts) {
        *ts = v->ents[i].x4;
        *ts <<= 32;
        *ts |= v->ents[i].x0;
        if (v->dev->flags & 2)
            *ts = nv_parity64(*ts);
    }
    return 1;
}
