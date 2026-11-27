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

void nvma_layer_surf_detach(nvma_layer *l, nvma_surf *s) __asm__("FUN_0814d1c0");
void nvma_layer_surf_detach(nvma_layer *l, nvma_surf *s)
{
    int port = l->port;
    int cur = l->cur;
    int other = 1 ^ cur;
    while (l->bound[0] || l->bound[1])
        nvma_layer_flush(l);
    if (l->queued[cur] == s) {
        s->slots[port].owner[cur] = 0;
        l->queued[cur] = 0;
    }
    if (l->queued[other] == s) {
        nvma_ops_obj.enable(l, 1);
        l->queued[other]->slots[port].owner[other] = 0;
        l->queued[other] = 0;
    }
}
