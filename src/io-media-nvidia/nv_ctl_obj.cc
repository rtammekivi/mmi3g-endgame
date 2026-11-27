/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern char vt_689c __asm__("d_082a689c");
extern char vt_9d40 __asm__("d_082a9d40");

extern "C" {
void _ZdlPv(void *p);
}

struct NvRef {
    void *vt;
    int ref;
};

struct NvObj;
struct NvObjVt {
    void *v[3];
    void (*destroy)(NvObj *o);
};
struct NvObj {
    NvObjVt *vt;
    NvRef r;
};

int nv_cfa60(char *p) __asm__("FUN_080cfa60");
int nvctl_f3(char *p) __asm__("FUN_080cf6c0");
int nvctl_f2(char *p) __asm__("FUN_080cf6e0");
int nvctl_f4(char *p) __asm__("FUN_080cf700");

int t_080cfc20(char *p) __asm__("FUN_080cfc20");
int t_080cfc20(char *p)
{
    return nv_cfa60(p + ((int *)(*(char **)p - 64))[11]);
}

int t_080cfc40(char *p) __asm__("FUN_080cfc40");
int t_080cfc40(char *p)
{
    return nv_cfa60(p - 12);
}

int t_080cfc60(char *p) __asm__("FUN_080cfc60");
int t_080cfc60(char *p)
{
    return nv_cfa60(p - 4);
}

int nvctl_addref(NvObj *o) __asm__("FUN_080cfc80");
int nvctl_addref(NvObj *o)
{
    NvRef *r = &o->r;
    return ++r->ref;
}

int nvctl_addref_v(char *p) __asm__("FUN_080cfca0");
int nvctl_addref_v(char *p)
{
    return nvctl_addref((NvObj *)(p + ((int *)(*(char **)p - 64))[13]));
}

int nvctl_release(NvObj *o) __asm__("FUN_080cfcc0");
int nvctl_release(NvObj *o)
{
    NvRef *r = &o->r;
    int n = --r->ref;
    if (n == 0) {
        if (o)
            o->vt->destroy(o);
    }
    return n;
}

int nvctl_release_v(char *p) __asm__("FUN_080cfd00");
int nvctl_release_v(char *p)
{
    return nvctl_release((NvObj *)(p + ((int *)(*(char **)p - 64))[12]));
}

int t_080cfd20(char *p) __asm__("FUN_080cfd20");
int t_080cfd20(char *p)
{
    return nvctl_f3(p - 12);
}

int t_080cfd40(char *p) __asm__("FUN_080cfd40");
int t_080cfd40(char *p)
{
    return nvctl_f2(p - 12);
}

int t_080cfd60(char *p) __asm__("FUN_080cfd60");
int t_080cfd60(char *p)
{
    return nvctl_f4(p - 12);
}

void d_080cfd80(void **p) __asm__("FUN_080cfd80");
void d_080cfd80(void **p)
{
    *p = &vt_689c;
}

void d_080cfda0(void **p) __asm__("FUN_080cfda0");
void d_080cfda0(void **p)
{
    *p = &vt_689c;
    _ZdlPv(p);
}

void d_080cfdc0(void **p) __asm__("FUN_080cfdc0");
void d_080cfdc0(void **p)
{
    *p = &vt_9d40;
}

void d_080cfde0(void **p) __asm__("FUN_080cfde0");
void d_080cfde0(void **p)
{
    *p = &vt_9d40;
    _ZdlPv(p);
}
