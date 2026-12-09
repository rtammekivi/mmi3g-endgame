/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-cprop-registers */
extern int nvma_error __asm__("d_0838215c");

struct nvma_stamp {
    unsigned long long done;
    unsigned long long queued;
};

struct nvma_slot {
    nvma_stamp rec[2];
    char pad20[8];
};

struct nvma_surf {
    char pad0[32];
    void *disp;
    char pad24[16];
    nvma_slot slots[2];
};

struct nvma_layer {
    char pad0[32];
    void *disp;
    char pad24;
    unsigned char port;
    unsigned char cur;
    char pad27[53];
    nvma_surf *bound[2];
    nvma_surf *queued[2];
};

void nvma_layer_flush(nvma_layer *l) __asm__("FUN_0814cd80");

int nvma_layer_surf_stamp(nvma_surf *s, nvma_layer *l, nvma_stamp *out) __asm__("FUN_0814cec0");
int nvma_layer_surf_stamp(nvma_surf *s, nvma_layer *l, nvma_stamp *out)
{
    int cur = l->cur;
    int other = 1 ^ cur;
    if (l->disp != s->disp) {
        nvma_error = 101;
        return 0;
    }
    while (l->bound[cur] == s || l->queued[cur] == s || (l->bound[other] && l->queued[other] == s))
        nvma_layer_flush(l);
    if (out) {
        int i = l->port;
        int k = 1;
        if (s->slots[i].rec[0].queued > s->slots[i].rec[1].queued)
            k = 0;
        *out = s->slots[i].rec[k];
        __asm__ volatile ("" : : "r" (i));
        __asm__ volatile ("" : : "r" (s));
    }
    return 1;
}
