/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nv_obj;
struct nv_obj_vt {
    void *pad0;
    void (*release)(nv_obj *o);
};
struct nv_obj {
    nv_obj_vt *vt;
};

struct nedl {
    char pad0[0x210];
    nv_obj *cap;
    char pad214[0x2a4 - 0x214];
    void *bufs[5];
    void *extra;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" int atexit(void (*fn)(void));
extern "C" void *_Znaj(unsigned int n);
void nv_trace_tcf(void) __asm__("FUN_080a0d20");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
int nv_capture_stop(nv_obj *cap) __asm__("FUN_0809f940");
int nedl_unbind(nedl *self) __asm__("FUN_0809d420");
int nv_free(void *p) __asm__("FUN_08151fa0");

int nedl_capture_stop(nedl *self) __asm__("FUN_0809b820");

extern const char s_stop_capture_failed[] __asm__("s_082a57ec");

static inline nv_trace *nv_trace_get()
{
    if (nv_trace_guard == 0) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_trace_tcf);
    }
    return &nv_trace_obj;
}

int nedl_capture_stop(nedl *self)
{
    if (__builtin_expect(self->cap != 0, 0))
        if (__builtin_expect(nv_capture_stop(self->cap) < 0, 0))
            nv_trace_print(nv_trace_get(), 1, s_stop_capture_failed);
    nedl_unbind(self);
    for (unsigned int i = 0; i < 5; i++) {
        if (__builtin_expect(self->bufs[i] != 0, 0)) {
            nv_free(self->bufs[i]);
            self->bufs[i] = 0;
        }
    }
    if (__builtin_expect(self->extra != 0, 0)) {
        nv_free(self->extra);
        self->extra = 0;
    }
    if (__builtin_expect(self->cap != 0, 0)) {
        self->cap->vt->release(self->cap);
        self->cap = 0;
    }
    return 0;
}
