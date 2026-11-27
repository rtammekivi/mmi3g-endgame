/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
extern int nvma_error __asm__("d_0838215c");

struct nvma_disp {
    char pad0[88];
    void *fifo;
    char pad5c[0x304 - 92];
    void (*unbind_done)(void *fifo, void *hw, int r);
    int (*unbind)(void *fifo, void *hw);
    unsigned char bound;
    char pad30d[0x415 - 0x30d];
    unsigned char used;
    unsigned char used_fmts;
};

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
    nvma_disp *disp;
    int fmt;
    char pad28[4];
    nvma_slot slots[2];
    unsigned char bound;
    char pad7d[3];
    int hw[5];
};

struct nvma_frame;

struct nvma_layer {
    char pad0[32];
    nvma_disp *disp;
    unsigned char head;
    unsigned char port;
    unsigned char cur;
    char pad27;
    int fmt;
    char pad2c[13];
    unsigned char keyed;
    unsigned char resync;
    char pad3b[13];
    unsigned char lut_dirty;
    char pad49[11];
    nvma_frame *frames[2];
    nvma_surf *bound[2];
    nvma_surf *queued[2];
};

struct nvma_pos {
    int x;
    int y;
};

struct nvma_ops {
    void *pad0[3];
    void (*close)(nvma_layer *l);
    void (*present)(nvma_surf *s, nvma_layer *l, nvma_pos *pos);
    int (*enable)(nvma_layer *l, int on);
    void *pad18[7];
    void (*set_key)(nvma_layer *l, int on);
    void *pad38[17];
    int (*lut_update)(nvma_layer *l, int f);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

extern "C" void free(void *p);
void nvma_object_term(void *o) __asm__("FUN_08151fe0");

void nvma_layer_flush(nvma_layer *l) __asm__("FUN_0814cd80");

int nvma_layer_show(nvma_surf *s, nvma_layer *l) __asm__("FUN_0814d2c0");
int nvma_layer_show(nvma_surf *s, nvma_layer *l)
{
    nvma_disp *disp = l->disp;
    int cur = l->cur;
    int port = l->port;
    if (disp != s->disp) {
        nvma_error = 101;
        return 0;
    }
    if (l->fmt != s->fmt) {
        nvma_error = 0x192;
        return 0;
    }
    if (l->resync) {
        while (l->bound[0] || l->bound[1])
            nvma_layer_flush(l);
        l->resync = 0;
    }
    while (l->bound[cur])
        nvma_layer_flush(l);
    l->bound[cur] = s;
    s->slots[port].owner[cur] = l;
    if (disp->bound || s->bound) {
        int r = disp->unbind(disp->fifo, s->hw);
        disp->unbind_done(disp->fifo, s->hw, r);
    }
    nvma_ops_obj.present(s, l, 0);
    l->cur ^= 1;
    nvma_ops_obj.enable(l, 0);
    return 1;
}

int nvma_layer_show_at(nvma_surf *s, nvma_layer *l, nvma_pos pos) __asm__("FUN_0814d420");
int nvma_layer_show_at(nvma_surf *s, nvma_layer *l, nvma_pos pos)
{
    nvma_disp *disp = l->disp;
    int cur = l->cur;
    int port = l->port;
    if (disp != s->disp) {
        nvma_error = 101;
        return 0;
    }
    if (l->fmt != s->fmt) {
        nvma_error = 0x192;
        return 0;
    }
    if (!l->resync) {
        while (l->bound[0] || l->bound[1])
            nvma_layer_flush(l);
        l->resync = 1;
    }
    while (l->bound[cur])
        nvma_layer_flush(l);
    l->bound[cur] = s;
    s->slots[port].owner[cur] = l;
    if (disp->bound || s->bound) {
        int r = disp->unbind(disp->fifo, s->hw);
        disp->unbind_done(disp->fifo, s->hw, r);
    }
    nvma_ops_obj.present(s, l, &pos);
    l->cur ^= 1;
    nvma_ops_obj.enable(l, 0);
    return 1;
}

int nvma_layer_destroy(nvma_layer *l) __asm__("FUN_0814d580");
int nvma_layer_destroy(nvma_layer *l)
{
    nvma_disp *disp = l->disp;
    while (l->bound[0] || l->bound[1])
        nvma_layer_flush(l);
    nvma_ops_obj.enable(l, 1);
    if (l->keyed && nvma_ops_obj.set_key)
        nvma_ops_obj.set_key(l, 0);
    if (l->lut_dirty)
        nvma_ops_obj.lut_update(l, 0);
    for (int i = 0; i < 2; i++) {
        if (l->queued[i]) {
            l->queued[i]->slots[l->port].owner[i] = 0;
            l->queued[i] = 0;
        }
    }
    nvma_ops_obj.close(l);
    disp->used_fmts &= ~(1 << l->port);
    disp->used &= ~(1 << l->head);
    nvma_object_term(l);
    free(l);
    return 1;
}
