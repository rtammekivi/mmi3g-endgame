/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_obj;
struct nv_obj_vt {
    void *pad0;
    void (*release)(nv_obj *o);
    void *pad[2];
    int (*notify)(nv_obj *o, int id, int what);
};
struct nv_obj {
    nv_obj_vt *vt;
};

struct nedl_notifier {
    char pad[48];
    nv_obj *obj;
    int id;
};

struct nedl {
    char pad0[0x20c];
    nv_obj *rend;
    char pad210[0x244 - 0x210];
    int x244;
    char pad248[0x288 - 0x248];
    void *x288;
    void *bufs[4];
    void *x29c;
    void *x2a0;
    char pad2a4[0x2bc - 0x2a4];
    void *x2bc;
    char pad2c0[0x3bc - 0x2c0];
    nedl_notifier ntf;
};

int nedl_capture_stop(nedl *self) __asm__("FUN_0809b820");
int nv_free(void *p) __asm__("FUN_08151fa0");
int nv_free2(void *p) __asm__("FUN_08151ee0");

int nedl_capture_close(nedl *self) __asm__("FUN_0809bca0");
int nedl_stub_be20(void *self) __asm__("FUN_0809be20");
int nedl_stub_be40(void *self) __asm__("FUN_0809be40");
int nedl_stub_be60(void *self) __asm__("FUN_0809be60");
int nedl_stub_be80(void *self) __asm__("FUN_0809be80");
int nedl_stub_bea0(void *self) __asm__("FUN_0809bea0");
int nedl_stub_bec0(void *self) __asm__("FUN_0809bec0");
int nedl_stub_bee0(void *self) __asm__("FUN_0809bee0");

int nedl_capture_close(nedl *self)
{
    self->x244 = 0;
    nedl_notifier *n = &self->ntf;
    if (n->obj && n->id != -1)
        n->obj->vt->notify(n->obj, n->id, 2);
    if (__builtin_expect(self->rend != 0, 0)) {
        self->rend->vt->release(self->rend);
        self->rend = 0;
    }
    nedl_capture_stop(self);
    if (__builtin_expect(self->x2a0 != 0, 0)) {
        nv_free(self->x2a0);
        self->x2a0 = 0;
    }
    if (__builtin_expect(self->x2bc != 0, 0)) {
        nv_free(self->x2bc);
        self->x2bc = 0;
    }
    for (unsigned int i = 0; i < 4; i++) {
        if (__builtin_expect(self->bufs[i] != 0, 0)) {
            nv_free(self->bufs[i]);
            self->bufs[i] = 0;
        }
    }
    if (__builtin_expect(self->x29c != 0, 0)) {
        nv_free(self->x29c);
        self->x29c = 0;
    }
    if (__builtin_expect(self->x288 != 0, 0)) {
        nv_free2(self->x288);
        self->x288 = 0;
    }
    return 0;
}

int nedl_stub_be20(void *self)
{
    return 0;
}

int nedl_stub_be40(void *self)
{
    return 0;
}

int nedl_stub_be60(void *self)
{
    return 0;
}

int nedl_stub_be80(void *self)
{
    return 0;
}

int nedl_stub_bea0(void *self)
{
    return 0;
}

int nedl_stub_bec0(void *self)
{
    return 0;
}

int nedl_stub_bee0(void *self)
{
    return 0;
}
