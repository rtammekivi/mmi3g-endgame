/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_obj;
struct nv_obj_vt {
    void *pad0;
    int (*release)(nv_obj *o);
};
struct nv_obj {
    nv_obj_vt *vt;
};

struct nedl {
    char pad0[0x220];
    int x220;
    int x224;
    int x228;
    char pad22c[0x308 - 0x22c];
    float x308;
    int x30c;
    char pad310[0x374 - 0x310];
    nv_obj *sink;
    char pad378[0x4f4 - 0x378];
    int x4f4;
    int x4f8;
    char pad4fc[0x52c - 0x4fc];
    int x52c;
    int pad530;
    int released;
};

int nedl_reset_b(nedl *self) __asm__("FUN_0809d280");
void nedl_free_bufs(nedl *self) __asm__("FUN_0809bf80");

int nedl_close_x(nedl *self) __asm__("FUN_0809c040");

int nedl_close_x(nedl *self)
{
    self->x308 = 0.0f;
    self->x30c = 0;
    nedl_reset_b(self);
    self->x220 = 0;
    self->x228 = 0;
    self->x224 = 0;
    self->x52c = 0;
    self->x4f8 = 0;
    self->x4f4 = 1;
    if (__builtin_expect(self->sink != 0, 0)) {
        self->sink->vt->release(self->sink);
        self->released = 1;
    }
    nedl_free_bufs(self);
    return 0;
}
