/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
extern int nvma_error __asm__("d_0838215c");

struct nvma_stamp {
    unsigned long long done;
    unsigned long long queued;
};

struct nvma_slot {
    void *owner[2];
    nvma_stamp rec[2];
};

struct nvma_surf {
    char pad0[32];
    void *disp;
    char pad24[8];
    nvma_slot slots[2];
};

struct nvma_frame {
    char pad0[14];
    short busy;
};

struct nvma_layer {
    char pad0[32];
    void *disp;
    char pad24;
    unsigned char port;
    unsigned char cur;
    char pad27[45];
    nvma_frame *frames[2];
    nvma_surf *bound[2];
    nvma_surf *queued[2];
};

struct nvma_ops {
    void *pad0[5];
    int (*enable)(nvma_layer *l, int on);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

void nvma_layer_flush(nvma_layer *l) __asm__("FUN_0814cd80");

int nvma_layer_surf_done(nvma_surf *s, nvma_layer *l, unsigned long long *out) __asm__("FUN_0814cfc0");
int nvma_layer_surf_done(nvma_surf *s, nvma_layer *l, unsigned long long *out)
{
    if (l->disp != s->disp) {
        nvma_error = 101;
        return 0;
    }
    if (l->bound[0] == s || l->bound[1] == s) {
        do
            nvma_layer_flush(l);
        while (l->bound[0] == s || l->bound[1] == s);
    }
    if (out) {
        int i = l->port;
        if (s->slots[i].rec[0].done > s->slots[i].rec[1].done)
            *out = s->slots[i].rec[0].done;
        else
            *out = s->slots[i].rec[1].done;
    }
    return 1;
}
