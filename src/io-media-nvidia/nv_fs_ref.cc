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

struct NvRefBase {
    virtual void f0();
    unsigned long refs;
};

struct V0 { virtual void v(); };
struct V1 { virtual void v(); };
struct V2 { virtual void v(); };
struct V3 { virtual void v(); };
struct V4 { virtual void v(); };
struct V5 { virtual void v(); };
struct V6 { virtual void v(); };
struct V7 { virtual void v(); };
struct V8 { virtual void v(); };
struct V9 { virtual void v(); };
struct V10 { virtual void v(); };
struct V11 { virtual void v(); };
struct V12 { virtual void v(); };
struct V13 { virtual void v(); };
struct V14 { virtual void v(); };
struct V15 { virtual void v(); };
struct V16 { virtual void v(); };
struct V17 { virtual void v(); };
struct V18 { virtual void v(); };
struct V19 { virtual void v(); };
struct V20 { virtual void v(); };
struct V21 { virtual void v(); };
struct V22 { virtual void v(); };
struct V23 { virtual void v(); };
struct V24 { virtual void v(); };
struct V25 { virtual void v(); };
struct V26 { virtual void v(); };
struct V27 { virtual void v(); };
struct V28 { virtual void v(); };
struct V29 { virtual void v(); };
struct V30 { virtual void v(); };
struct V31 { virtual void v(); };
struct V32 { virtual void v(); };
struct V33 { virtual void v(); };

struct NvFsRelObj : virtual V0, virtual V1, virtual V2, virtual V3, virtual V4, virtual V5,
                    virtual V6, virtual V7, virtual V8, virtual V9, virtual V10, virtual V11,
                    virtual V12, virtual V13, virtual V14, virtual V15, virtual V16, virtual V17,
                    virtual V18, virtual V19, virtual V20, virtual V21, virtual V22, virtual V23,
                    virtual V24, virtual V25, virtual V26, virtual V27, virtual V28, virtual V29,
                    virtual V30, virtual V31, virtual V32, virtual V33, virtual NvRefBase {
    virtual void m0();
    virtual void m1();
    virtual void del();
    unsigned long release();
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

unsigned long NvFsRelObj::release()
{
    unsigned long n = --refs;
    if (n == 0)
        del();
    return n;
}

unsigned long th_081717e0(char *p)
{
    return ((NvFsRelObj *)(p + *(int *)(*(char **)p - 16)))->release();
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
