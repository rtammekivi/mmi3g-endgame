/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

struct nedl_obj;
struct nedl_obj_vt {
    void *pad[4];
    int (*notify)(nedl_obj *o, int id, int what);
};
struct nedl_obj {
    nedl_obj_vt *vt;
};

struct nedl_notifier {
    char pad[48];
    nedl_obj *obj;
    int id;
};

struct nedl_surf_cfg {
    int a;
    int b;
    int c;
};

struct nedl {
    char pad0[0x28c];
    void *surf[4];
    char pad1[0x378 - 0x29c];
    nedl_surf_cfg cfg;
    char pad2[0x3bc - 0x384];
    nedl_notifier ntf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
#define NV_TRACE (&nv_trace_obj)
extern char nv_trace_guard __asm__("d_0838079c");
#define NV_TRACE_GUARD (&nv_trace_guard)

extern "C" int atexit(void (*fn)(void));
void nv_trace_tcf(void) __asm__("FUN_080a0d20");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
int nv_surf_set(void *s, int a, int b, int c) __asm__("FUN_0814c720");
void nv_surf_flush(void *s) __asm__("FUN_0814c820");

extern const char s_sem_failed[] __asm__("s_082a5808");

int nedl_cmd_surf_set(nedl *self, nedl_msg *m) __asm__("FUN_0809c860");
int nedl_cmd_surf_flush(nedl *self, nedl_msg *m) __asm__("FUN_0809c940");

static inline nv_trace *nv_trace_get(void)
{
    if (*NV_TRACE_GUARD == 0) {
        nv_trace *t = NV_TRACE;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = new char[0x2000];
        *NV_TRACE_GUARD = 1;
        atexit(nv_trace_tcf);
    }
    return NV_TRACE;
}

int nedl_cmd_surf_set(nedl *self, nedl_msg *m)
{
    nedl_notifier *n = &self->ntf;
    if (n->obj && n->id != -1)
        n->obj->vt->notify(n->obj, n->id, 4);
    int idx = m->arg[0];
    self->cfg.a = m->arg[1];
    self->cfg.b = m->arg[2];
    self->cfg.c = m->arg[3];
    if (nv_surf_set(self->surf[idx], self->cfg.a, self->cfg.b, self->cfg.c) == 0)
        nv_trace_print(nv_trace_get(), 1, s_sem_failed, 0);
    return 0;
}

int nedl_cmd_surf_flush(nedl *self, nedl_msg *m)
{
    nedl_notifier *n = &self->ntf;
    if (n->obj && n->id != -1)
        n->obj->vt->notify(n->obj, n->id, 5);
    for (unsigned int i = 0; i < 4; i++)
        nv_surf_flush(self->surf[i]);
    return 0;
}
