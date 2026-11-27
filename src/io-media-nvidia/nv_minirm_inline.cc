/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 _ZdlPv=0x08045420 */
#define GT_ADJ(p, o) ((p) + *(int *)(*(char **)(p) - (o)))

struct gt_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern gt_trace gt_trace_obj __asm__("d_083807ac");
extern char gt_mutex_obj __asm__("d_08380ee0");

extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);
void gt_mutex_destroy(void *m) __asm__("FUN_08165400");

void gt_trace_tcf(void) __asm__("FUN_08228a40");
void gt_trace_tcf(void)
{
    if (gt_trace_obj.buf)
        _ZdaPv(gt_trace_obj.buf);
}

void gt_mutex_tcf(void)
{
    gt_mutex_destroy(&gt_mutex_obj);
}

struct gt_ref {
    void *vt;
    int ref;
    int AddRef() { return ++ref; }
    int Dec() { return --ref; }
};

struct gt_prim {
    virtual void v0();
    virtual void v1();
    virtual ~gt_prim();
};

struct gt_obj : gt_prim, gt_ref {
    int add_ref();
    int release_a() __asm__("FUN_08228ae0");
    int release_b() __asm__("FUN_08228b80");
};

int gt_obj::add_ref()
{
    return gt_ref::AddRef();
}

int gt_obj_add_ref_thunk(char *p)
{
    return ((gt_obj *)GT_ADJ(p, 12))->add_ref();
}

int gt_obj::release_a()
{
    int n = gt_ref::Dec();
    if (n == 0)
        delete this;
    return n;
}

int gt_obj_release_a_thunk(char *p)
{
    return ((gt_obj *)GT_ADJ(p, 16))->release_a();
}

int gt_obj_add_ref_b(gt_obj *o)
{
    return o->gt_ref::AddRef();
}

int gt_obj_add_ref_b_thunk(char *p)
{
    return gt_obj_add_ref_b((gt_obj *)GT_ADJ(p, 12));
}

int gt_obj::release_b()
{
    int n = gt_ref::Dec();
    if (n == 0)
        delete this;
    return n;
}

int gt_obj_release_b_thunk(char *p)
{
    return ((gt_obj *)GT_ADJ(p, 16))->release_b();
}

int gt_a_m1(char *p, void *a) __asm__("FUN_082276a0");
int gt_a_m2(char *p, void *a) __asm__("FUN_08227860");
int gt_b_m1(char *p, void *a) __asm__("FUN_082284c0");
int gt_b_m2(char *p, void *a) __asm__("FUN_08228680");

int gt_a_m1_vthunk(char *p, void *a)
{
    return gt_a_m1(GT_ADJ(p, 20), a);
}

int gt_a_m1_thunk(char *p, void *a)
{
    return gt_a_m1(p - 4, a);
}

int gt_a_m2_vthunk(char *p, void *a)
{
    return gt_a_m2(GT_ADJ(p, 20), a);
}

int gt_a_m2_thunk(char *p, void *a)
{
    return gt_a_m2(p - 4, a);
}

int gt_b_m1_vthunk(char *p, void *a)
{
    return gt_b_m1(GT_ADJ(p, 20), a);
}

int gt_b_m1_thunk(char *p, void *a)
{
    return gt_b_m1(p - 4, a);
}

int gt_b_m2_vthunk(char *p, void *a)
{
    return gt_b_m2(GT_ADJ(p, 20), a);
}

int gt_b_m2_thunk(char *p, void *a)
{
    return gt_b_m2(p - 4, a);
}

void gt_iface_dtor_a(void **p)
{
    *p = (void *)0x082a689c;
}

void gt_iface_ddtor_a(void **p)
{
    *p = (void *)0x082a689c;
    _ZdlPv(p);
}

void gt_iface_dtor_b(void **p)
{
    *p = (void *)0x082a689c;
}

void gt_iface_ddtor_b(void **p)
{
    *p = (void *)0x082a689c;
    _ZdlPv(p);
}
