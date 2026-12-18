/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZdlPv=0x08054dcc _ZdaPv=0x08055104 _ZN9E08043c58C1Ev=0x08043c44 _ZN7CHBListI9E08043c58EC1Ev=0x08043c58 _ZN9E08045f78C1Ev=0x0805a794 _ZN7CHBListI9E08045f78EC1Ev=0x08045f78 _ZN9E0804cdccC1Ev=0x0804cdb8 _ZN7CHBListI9E0804cdccEC1Ev=0x0804cdcc _ZN9E0804ce64C1Ev=0x0804ce50 _ZN7CHBListI9E0804ce64EC1Ev=0x0804ce64 _ZN9E0804cef0C1Ev=0x0804cedc _ZN7CHBListI9E0804cef0EC1Ev=0x0804cef0 _ZN9E0804f3d8C1Ev=0x0804f370 _ZN7CHBListI9E0804f3d8EC1Ev=0x0804f3d8 _ZN9E08053998C1Ev=0x08053984 _ZN7CHBListI9E08053998EC1Ev=0x08053998 _ZTV9V080455cc=0x08075908 _ZN9V080455ccD2Ev=0x080455cc _ZN9V080455ccD1Ev=0x080455f4 _ZN9V080455ccD0Ev=0x0804561c _ZN9M0804e0bcD1Ev=0x0805d0e8 _ZN9B0804e0bcD2Ev=0x0804f2a4 _ZN9X0804e0bcD1Ev=0x0804e0bc _ZN9M0804f27cD1Ev=0x0804b204 _ZN9B0804f27cD2Ev=0x0804f264 _ZN9X0804f27cD1Ev=0x0804f27c _ZN9B0804f438C2Ev=0x0804f3d8 _ZN9X0804f438C1Ei=0x0804f438 _ZN9B08049f14C2Ev=0x08049e78 _ZN9X08049f14C1Ei=0x08049f14 _ZN9B0804e68cC2Ev=0x0804ee38 _ZTV9V0804e68c=0x080769d8 _ZN9V0804e68cC1Ev=0x0804e68c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E08043c58 {
    E08043c58();
    int m_d[2];
};
template CHBList<E08043c58>::CHBList();

struct E08045f78 {
    E08045f78();
    int m_d[2];
};
template CHBList<E08045f78>::CHBList();

struct E0804cdcc {
    E0804cdcc();
    int m_d[2];
};
template CHBList<E0804cdcc>::CHBList();

struct E0804ce64 {
    E0804ce64();
    int m_d[2];
};
template CHBList<E0804ce64>::CHBList();

struct E0804cef0 {
    E0804cef0();
    int m_d[2];
};
template CHBList<E0804cef0>::CHBList();

struct E0804f3d8 {
    E0804f3d8();
    int m_d[2];
};
template CHBList<E0804f3d8>::CHBList();

struct E08053998 {
    E08053998();
    int m_d[2];
};
template CHBList<E08053998>::CHBList();

struct V080455cc;
extern V080455cc *d0807f4dc __asm__("d_0807f4dc");
struct V080455cc {
    virtual ~V080455cc();
};
V080455cc::~V080455cc()
{
    if (d0807f4dc == this)
        d0807f4dc = 0;
}

struct I08045648 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void *p);
    virtual void v3();
    virtual void v4(void *p);
    virtual void v5();
    virtual int v6();
};
extern I08045648 *d0807f4dc_i __asm__("d_0807f4dc");
void f08045648(void *p) __asm__("FUN_08045648");
void f08045648(void *p)
{
    if (d0807f4dc_i)
        d0807f4dc_i->v2(p);
}

void f08045698(void *p) __asm__("FUN_08045698");
void f08045698(void *p)
{
    if (d0807f4dc_i)
        d0807f4dc_i->v4(p);
}

int f08045708() __asm__("FUN_08045708");
int f08045708()
{
    int r = 0;
    if (d0807f4dc_i)
        r = d0807f4dc_i->v6();
    return r;
}

struct I08047860 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual long long v5(int a, int n);
};
I08047860 *f08047860(I08047860 *i, int a) __asm__("FUN_08047860");
I08047860 *f08047860(I08047860 *i, int a)
{
    i->v5(a, 2);
    return i;
}

I08047860 *f0804787e(I08047860 *i, int a) __asm__("FUN_0804787e");
I08047860 *f0804787e(I08047860 *i, int a)
{
    i->v5(a, 2);
    return i;
}

I08047860 *f0805242c(I08047860 *i, int a) __asm__("FUN_0805242c");
I08047860 *f0805242c(I08047860 *i, int a)
{
    i->v5(a, 1);
    return i;
}

I08047860 *f0805244a(I08047860 *i, int a) __asm__("FUN_0805244a");
I08047860 *f0805244a(I08047860 *i, int a)
{
    i->v5(a, 1);
    return i;
}

int g08043b28() __asm__("FUN_08043b28");
int g08043b3c() __asm__("FUN_08043b3c");
void f08049038(int *p) __asm__("FUN_08049038");
void f08049038(int *p)
{
    p[0] = g08043b28();
    p[1] = g08043b3c();
}

extern char d08080354[] __asm__("d_08080354");
void *g0804c6a4(void *p, void *q) __asm__("FUN_0804c6a4");
void *f08049b58(void *p, void *q) __asm__("FUN_08049b58");
void *f08049b58(void *p, void *q)
{
    if (q == d08080354)
        return p;
    return g0804c6a4(p, q);
}

extern char d08080610[] __asm__("d_08080610");
void *g0805b254(void *p, void *q) __asm__("FUN_0805b254");
void *f0804ecc4(void *p, void *q) __asm__("FUN_0804ecc4");
void *f0804ecc4(void *p, void *q)
{
    if (q == d08080610)
        return p;
    return g0805b254(p, q);
}

void *g08051218() __asm__("FUN_08051218");
void g08051580(void *p) __asm__("FUN_08051580");
void g0805152c(void *p) __asm__("FUN_0805152c");
void g080514e0(void *p) __asm__("FUN_080514e0");
int f08051b18() __asm__("FUN_08051b18");
int f08051b18()
{
    void *t = g08051218();
    if (t)
        g08051580(t);
    return 0;
}

int f08051b40() __asm__("FUN_08051b40");
int f08051b40()
{
    void *t = g08051218();
    if (t)
        g0805152c(t);
    return 0;
}

int f08051b68() __asm__("FUN_08051b68");
int f08051b68()
{
    void *t = g08051218();
    if (t)
        g080514e0(t);
    return 0;
}

void g0805413c(void *p) __asm__("FUN_0805413c");
void g08054124(void *p) __asm__("FUN_08054124");
void f08054194(void **p) __asm__("FUN_08054194");
void f08054194(void **p)
{
    if (*p)
        g0805413c(*p);
}

void f080541e0(void **p) __asm__("FUN_080541e0");
void f080541e0(void **p)
{
    if (*p) {
        g0805413c(*p);
        *p = 0;
    }
}

void f08054170(void **p, void *v) __asm__("FUN_08054170");
void f08054170(void **p, void *v)
{
    *p = v;
    if (v)
        g08054124(v);
}

void f080541b8(void **p, void *const *q) __asm__("FUN_080541b8");
void f080541b8(void **p, void *const *q)
{
    void *v = *q;
    *p = v;
    if (v)
        g08054124(v);
}

extern char d080806ac[] __asm__("d_080806ac");
void operator delete[](void *p);
void f080547c0(char *p) __asm__("FUN_080547c0");
void f080547c0(char *p)
{
    if (p == d080806ac)
        return;
    if (p != 0)
        operator delete[](p);
}

struct S080586b0 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};
extern S080586b0 *d0807fabc __asm__("d_0807fabc");
S080586b0 *g08058484() __asm__("FUN_08058484");
int f080586b0() __asm__("FUN_080586b0");
int f080586b0()
{
    S080586b0 *s = d0807fabc;
    if (!s)
        s = g08058484();
    return s->m_12;
}

int f080586d8() __asm__("FUN_080586d8");
int f080586d8()
{
    S080586b0 *s = d0807fabc;
    if (!s)
        s = g08058484();
    return s->m_16;
}

int f08058700() __asm__("FUN_08058700");
int f08058700()
{
    S080586b0 *s = d0807fabc;
    if (!s)
        s = g08058484();
    return s->m_4;
}

void g080540cc(void *p) __asm__("FUN_080540cc");
void f08053724(int *p) __asm__("FUN_08053724");
void f08053724(int *p)
{
    g080540cc(p);
    p[0] = 0;
    p[1] = 0;
}

void g08058b64(void *p) __asm__("FUN_08058b64");
void f080589c8(char *p) __asm__("FUN_080589c8");
void f080589c8(char *p)
{
    g08058b64(p);
    *(int *)(p + 96) = 0;
}

struct M0804e0bc {
    ~M0804e0bc();
    int m_d[3];
};
struct B0804e0bc {
    ~B0804e0bc();
    int m_d[31];
};
struct X0804e0bc : B0804e0bc {
    ~X0804e0bc();
    M0804e0bc m_124;
};
X0804e0bc::~X0804e0bc()
{
}

struct M0804f27c {
    ~M0804f27c();
    int m_d[3];
};
struct B0804f27c {
    ~B0804f27c();
    int m_d[7];
};
struct X0804f27c : B0804f27c {
    ~X0804f27c();
    M0804f27c m_28;
};
X0804f27c::~X0804f27c()
{
}

struct B0804f438 {
    B0804f438();
    int m_d[5];
};
struct X0804f438 : B0804f438 {
    X0804f438(int v);
    int m_20;
};
X0804f438::X0804f438(int v) : m_20(v)
{
}

struct B08049f14 {
    B08049f14();
    int m_d[6];
};
struct X08049f14 : B08049f14 {
    X08049f14(int v);
    int m_24;
};
X08049f14::X08049f14(int v) : m_24(v)
{
}

struct B0804e68c {
    B0804e68c();
    virtual ~B0804e68c();
};
struct V0804e68c : B0804e68c {
    V0804e68c();
};
V0804e68c::V0804e68c()
{
}

void g0804c9ca(void *p, const void *q) __asm__("FUN_0804c9ca");
struct P08049d90 {
    int m_0;
    int m_4;
    int m_8;
};
void f08049d90(P08049d90 *p, const void *q, int v) __asm__("FUN_08049d90");
void f08049d90(P08049d90 *p, const void *q, int v)
{
    g0804c9ca(p, q);
    p->m_8 = v;
}

void f0804ae20(P08049d90 *p, const void *q, int v) __asm__("FUN_0804ae20");
void f0804ae20(P08049d90 *p, const void *q, int v)
{
    g0804c9ca(p, q);
    p->m_8 = v;
}

int g0804c45c(void *a, void *b) __asm__("FUN_0804c45c");
int f0804c980(long long *p, void *q) __asm__("FUN_0804c980");
int f0804c980(long long *p, void *q)
{
    *p = 0;
    return g0804c45c(q, p);
}
