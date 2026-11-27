/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);

struct NvFs {
    void *vptr;
};

extern NvFs nv_fs_obj __asm__("d_083823a4");

struct NvRefCount {
    void *vptr;
    unsigned long refs;
};

struct NvFsObj;
struct NvFsVt {
    void *v[3];
    void (*del)(NvFsObj *o);
};
struct NvFsObj {
    NvFsVt *vt;
};

int nv_fs_m_0d40(char *p, int a, int b, int c) __asm__("FUN_08170d40");
int nv_fs_m_0f60(char *p, int a, int b, int c) __asm__("FUN_08170f60");
int nv_fs_m_1180(char *p, int a, int b, int c) __asm__("nv_fs_m_1180");
int nv_fs_m_11a0(char *p, int a, int b, int c) __asm__("FUN_081711a0");
int nv_fs_m_12c0(char *p, int a, int b, int c) __asm__("nv_fs_m_12c0");
int nv_fs_m_1300(char *p, int a, int b, int c) __asm__("nv_fs_m_1300");
int nv_fs_m_1540(char *p, int a, int b, int c, int d) __asm__("FUN_08171540");
int nv_fs_m_1580(char *p, int a, int b, int c) __asm__("nv_fs_m_1580");
__asm__(".set nv_fs_m_1180, FUN_08170f60 + 0x220\n\t.set nv_fs_m_12c0, FUN_081711a0 + 0x120\n\t.set nv_fs_m_1300, FUN_081711a0 + 0x160\n\t.set nv_fs_m_1580, FUN_08171540 + 0x40");

void nv_fs_dtor(void **p);

void nv_fs_tcf(void) __asm__("FUN_08171740");
void nv_fs_tcf(void)
{
    nv_fs_dtor((void **)&nv_fs_obj);
}

unsigned long nv_fs_add_ref(char *p)
{
    NvRefCount *r = (NvRefCount *)(p + *(int *)(*(char **)p - 152));
    return ++r->refs;
}

unsigned long th_08171780(char *p)
{
    return nv_fs_add_ref(p + *(int *)(*(char **)p - 12));
}

unsigned long nv_fs_release(NvFsObj *o)
{
    NvRefCount *r = (NvRefCount *)((char *)o + *(int *)(*(char **)o - 152));
    unsigned long n = --r->refs;
    if (n == 0)
        o->vt->del(o);
    return n;
}

unsigned long th_081717e0(char *p)
{
    return nv_fs_release((NvFsObj *)(p + *(int *)(*(char **)p - 16)));
}

void nv_fs_ddtor(void **p)
{
    *p = (void *)0x082b6b24;
    _ZdlPv(p);
}

void nv_fs_dtor(void **p)
{
    *p = (void *)0x082b6b24;
}

int th_08171840(char *p, int a, int b, int c)
{
    return nv_fs_m_0d40(p + *(int *)(*(char **)p - 20), a, b, c);
}

int th_08171860(char *p, int a, int b, int c)
{
    return nv_fs_m_0f60(p + *(int *)(*(char **)p - 20), a, b, c);
}

int th_08171880(char *p, int a, int b, int c)
{
    return nv_fs_m_1180(p + *(int *)(*(char **)p - 24), a, b, c);
}

int th_081718a0(char *p, int a, int b, int c)
{
    return nv_fs_m_11a0(p + *(int *)(*(char **)p - 28), a, b, c);
}

int th_081718c0(char *p, int a, int b, int c)
{
    return nv_fs_m_12c0(p + *(int *)(*(char **)p - 32), a, b, c);
}

int th_081718e0(char *p, int a, int b, int c)
{
    return nv_fs_m_1300(p + *(int *)(*(char **)p - 36), a, b, c);
}
