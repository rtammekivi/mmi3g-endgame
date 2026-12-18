/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdlPv=0x08054dcc _ZN9B08048668D2Ev=0x08058d80 _ZTV9V08048668=0x08075ff4 _ZN9V08048668D2Ev=0x08048668 _ZTV9V0804d9e0=0x080768b4 _ZN9V0804d9e0D2Ev=0x0804d9e0 _ZN9V0804d9e0D1Ev=0x0804d9fc _ZN9V0804d9e0D0Ev=0x0804da18 _ZTV9V08059734=0x08077a20 _ZN9V08059734D0Ev=0x08059734 _ZN9M08050d1cD1Ev=0x08050cf8 _ZN9X08050d1cD1Ev=0x08050d1c _ZN9M0805d0e8D1Ev=0x0805f2a8 _ZN9X0805d0e8D1Ev=0x0805d0e8 _ZN9M0805ea64D1Ev=0x080583c4 _ZN9X0805ea64D1Ev=0x0805ea64 _ZN9B0806e0b4D2Ev=0x0805b7d8 _ZTV9V0806e0b4=0x0807d804 _ZN9V0806e0b4D2Ev=0x0806e0b4 _ZN9B0806e1b4D2Ev=0x0805bbc4 _ZTV9V0806e1b4=0x0807d82c _ZN9V0806e1b4D2Ev=0x0806e1b4 _ZN9B08070ad4D2Ev=0x08072f04 _ZTV9V08070ad4=0x0807db48 _ZN9V08070ad4D2Ev=0x08070ad4 _ZN9B080535bcD2Ev=0x0805d540 _ZTV9V080535bc=0x08076f00 _ZN9V080535bcD2Ev=0x080535bc _ZN9B08054774D2Ev=0x080597d0 _ZTV9V08054774=0x08076ffc _ZN9V08054774D2Ev=0x08054774 _ZN9B0805d300D2Ev=0x080598cc _ZTV9V0805d300=0x08077f34 _ZN9V0805d300D2Ev=0x0805d300 _ZN9C0806ca5aC1ERKS_=0x0806ca5a */

extern "C" void *memcpy(void *d, const void *s, unsigned n);
extern "C" void *memset(void *d, int c, unsigned n);

int f08043d84(void *p, const unsigned *a, const unsigned *b) __asm__("FUN_08043d84");
int f08043d84(void *p, const unsigned *a, const unsigned *b)
{
    unsigned x = *a;
    unsigned y = *b;
    if (x > y)
        return -1;
    return y > x;
}

int f08058fc0(void *p, const int *a, const int *b) __asm__("FUN_08058fc0");
int f08058fc0(void *p, const int *a, const int *b)
{
    int x = *a;
    int y = *b;
    if (x > y)
        return -1;
    return y > x;
}

int f0806afd4(void *p, const int *a, const int *b) __asm__("FUN_0806afd4");
int f0806afd4(void *p, const int *a, const int *b)
{
    int x = *a;
    int y = *b;
    if (x > y)
        return -1;
    return y > x;
}

int g08046f00(int *p, int i, int n, const void *v) __asm__("FUN_08046f00");
int f08047000(int *p, const void *v) __asm__("FUN_08047000");
int f08047000(int *p, const void *v)
{
    return g08046f00(p, *p, 1, v);
}

int g08048098(int *p, int i, int n, const void *v) __asm__("FUN_08048098");
int f080481ec(int *p, const void *v) __asm__("FUN_080481ec");
int f080481ec(int *p, const void *v)
{
    return g08048098(p, *p, 1, v);
}

int g08049650(int *p, int i, int n, const void *v) __asm__("FUN_08049650");
int f08049750(int *p, const void *v) __asm__("FUN_08049750");
int f08049750(int *p, const void *v)
{
    return g08049650(p, *p, 1, v);
}

int g0804b938(int *p, int i, int n, const void *v) __asm__("FUN_0804b938");
int f0804ba38(int *p, const void *v) __asm__("FUN_0804ba38");
int f0804ba38(int *p, const void *v)
{
    return g0804b938(p, *p, 1, v);
}

int g0804bad0(int *p, int i, int n, const void *v) __asm__("FUN_0804bad0");
int f0804bc34(int *p, const void *v) __asm__("FUN_0804bc34");
int f0804bc34(int *p, const void *v)
{
    return g0804bad0(p, *p, 1, v);
}

int g08052960(int *p, int i, int n, const void *v) __asm__("FUN_08052960");
int f08052a7c(int *p, const void *v) __asm__("FUN_08052a7c");
int f08052a7c(int *p, const void *v)
{
    return g08052960(p, *p, 1, v);
}

int g080580b8(int *p, int i, int n, const void *v) __asm__("FUN_080580b8");
int f080581d8(int *p, const void *v) __asm__("FUN_080581d8");
int f080581d8(int *p, const void *v)
{
    return g080580b8(p, *p, 1, v);
}

int g0805aba4(int *p, int i, int n, const void *v) __asm__("FUN_0805aba4");
int f0805ad10(int *p, const void *v) __asm__("FUN_0805ad10");
int f0805ad10(int *p, const void *v)
{
    return g0805aba4(p, *p, 1, v);
}

int g0807293c(int *p, int i, int n, const void *v) __asm__("FUN_0807293c");
int f08072a7c(int *p, const void *v) __asm__("FUN_08072a7c");
int f08072a7c(int *p, const void *v)
{
    return g0807293c(p, *p, 1, v);
}

struct B08048668 {
    virtual ~B08048668();
    int m_4;
};
struct V08048668 : B08048668 {
    ~V08048668();
    int m_8;
};
V08048668::~V08048668()
{
    m_8 = 0;
}

struct G0804aef0 {
    int m_0, m_4, m_8;
    void *m_12;
};
extern G0804aef0 d080804d8 __asm__("d_080804d8");
int *g080577b0(void *p) __asm__("FUN_080577b0");
int f0804aef0() __asm__("FUN_0804aef0");
int f0804aef0()
{
    return *g080577b0(d080804d8.m_12);
}

extern G0804aef0 d08080764 __asm__("d_08080764");
int f0805c1bc() __asm__("FUN_0805c1bc");
int f0805c1bc()
{
    return *g080577b0(d08080764.m_12);
}

struct W0804c32c {
    int m_0;
    int m_4;
};

extern W0804c32c d0807fac8 __asm__("d_0807fac8");
void f08058c58(const W0804c32c *p) __asm__("FUN_08058c58");
void f08058c58(const W0804c32c *p)
{
    d0807fac8 = *p;
}

struct I0804c348 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual long long v5(void *a, int n);
};
void f0804c348(void *a, I0804c348 *i) __asm__("FUN_0804c348");
void f0804c348(void *a, I0804c348 *i)
{
    i->v5(a, 8);
}

struct C0804c3a4 {
    int m_0;
    int m_4;
};
C0804c3a4 &f0804c3a4(C0804c3a4 *p, const C0804c3a4 &o) __asm__("FUN_0804c3a4");
C0804c3a4 &f0804c9e0(C0804c3a4 *p, const C0804c3a4 &o) __asm__("FUN_0804c9e0");
C0804c3a4 &f0804c3a4(C0804c3a4 *p, const C0804c3a4 &o)
{
    if (p != &o) {
        int a = o.m_0;
        int b = o.m_4;
        p->m_0 = a;
        p->m_4 = b;
    }
    return *p;
}
C0804c3a4 &f0804c9e0(C0804c3a4 *p, const C0804c3a4 &o)
{
    if (p != &o) {
        int a = o.m_0;
        int b = o.m_4;
        p->m_0 = a;
        p->m_4 = b;
    }
    return *p;
}

struct V0804d9e0 {
    virtual ~V0804d9e0();
    int m_4, m_8, m_12, m_16;
};
V0804d9e0::~V0804d9e0()
{
    m_12 = 0;
    m_16 = 0;
}

struct V08059734 {
    virtual ~V08059734();
    int m_4;
};
V08059734::~V08059734()
{
    m_4 = 0;
}

struct S08050474 {
    int *m_0;
};
int g0804fe9c(S08050474 *p, int a, int b) __asm__("FUN_0804fe9c");
int f08050474(S08050474 *p, const S08050474 *q) __asm__("FUN_08050474");
int f08050474(S08050474 *p, const S08050474 *q)
{
    p->m_0 = q->m_0;
    return g0804fe9c(p, 0, q->m_0[1]);
}

struct M08050d1c {
    ~M08050d1c();
    int m_d[6];
};
struct X08050d1c {
    ~X08050d1c();
    int m_0;
    M08050d1c m_4;
    int m_28;
};
X08050d1c::~X08050d1c()
{
    m_28 = 0;
}

struct I08050f64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct P08050f64 {
    int m_0;
    int m_4;
    I08050f64 *m_8;
};
void f08050f64(P08050f64 *p) __asm__("FUN_08050f64");
void f08050f64(P08050f64 *p)
{
    if (p->m_8)
        p->m_8->v2();
}

struct P08052ed8 {
    int m_0, m_4, m_8;
    int *m_12;
    int *m_16;
};
unsigned char f08052ed8(const P08052ed8 *p) __asm__("FUN_08052ed8");
unsigned char f08052ed8(const P08052ed8 *p)
{
    return p->m_12 ? (unsigned char)*p->m_12 : 0;
}

unsigned char f08052ef2(const P08052ed8 *p) __asm__("FUN_08052ef2");
unsigned char f08052ef2(const P08052ed8 *p)
{
    return p->m_16 ? (unsigned char)*p->m_16 : 0;
}

extern "C" int *__get_errno_ptr() __asm__("FUN_08042d78");
void f08057360(int e) __asm__("FUN_08057360");
void f08057360(int e)
{
    *__get_errno_ptr() = e;
}

extern const char s08077b70[] __asm__("s_08077b70");
void g0805aea4(int a, const char *s, int b) __asm__("FUN_0805aea4");
int f0805ae84(int a, int b) __asm__("FUN_0805ae84");
int f0805ae84(int a, int b)
{
    g0805aea4(a, s08077b70, b);
    return 0;
}

void f0805b0a4(int *p) __asm__("FUN_0805b0a4");
void f0805b0a4(int *p)
{
    int v = *p;
    *p = v > 0 ? v - 1 : 0;
}

extern char d08080738[] __asm__("d_08080738");
void *f0805b254(void *p, void *q) __asm__("FUN_0805b254");
void *f0805b254(void *p, void *q)
{
    return q == d08080738 ? p : 0;
}

struct M0805d0e8 {
    ~M0805d0e8();
    int m_d[3];
};
struct X0805d0e8 {
    ~X0805d0e8();
    int m_0;
    M0805d0e8 m_4;
};
X0805d0e8::~X0805d0e8()
{
    m_0 = 0;
}

struct M0805ea64 {
    ~M0805ea64();
    int m_d[8];
};
struct X0805ea64 {
    ~X0805ea64();
    int m_0;
    int m_4;
    M0805ea64 m_8;
    int m_40;
};
X0805ea64::~X0805ea64()
{
    m_0 = 0;
    m_40 = 0;
}

extern long long d080807cc __asm__("d_080807cc");
long long g0805ed24(int a) __asm__("FUN_0805ed24");
void f0805ed70() __asm__("FUN_0805ed70");
void f0805ed70()
{
    d080807cc = g0805ed24(0);
}

void g0804c38e(void *p, const void *q) __asm__("FUN_0804c38e");
struct P0806291c {
    int m_0;
    int m_4;
    int m_8[2];
};
void f0806291c(P0806291c *p, int a, int b, const void *q) __asm__("FUN_0806291c");
void f0806291c(P0806291c *p, int a, int b, const void *q)
{
    p->m_0 = a;
    p->m_4 = b;
    g0804c38e(p->m_8, q);
}

struct P08064e6c {
    int m_0;
    short m_4;
    char m_6[188];
};
void f08064e6c(P08064e6c *p, const P08064e6c *q) __asm__("FUN_08064e6c");
void f08064e6c(P08064e6c *p, const P08064e6c *q)
{
    p->m_0 = q->m_0;
    memcpy(p->m_6, q->m_6, 188);
}

struct P0806cab4 {
    int m_0;
    char m_4[188];
};
void f0806cab4(P0806cab4 *p, const P0806cab4 *q) __asm__("FUN_0806cab4");
void f0806cab4(P0806cab4 *p, const P0806cab4 *q)
{
    p->m_0 = q->m_0;
    memcpy(p->m_4, q->m_4, 188);
}

void f0806cd7c(P0806cab4 *p) __asm__("FUN_0806cd7c");
void f0806cd7c(P0806cab4 *p)
{
    p->m_0 = 0;
    memset(p->m_4, 0, 188);
}

void f0806cdf4(void *p) __asm__("FUN_0806cdf4");
void f0806cdf4(void *p)
{
    memset(p, 0, 380);
}

void g0805348c(void *p) __asm__("FUN_0805348c");
void f08067b4c(char *p) __asm__("FUN_08067b4c");
void f08067b4c(char *p)
{
    g0805348c(p + 856);
}

int f08068134(const char *p) __asm__("FUN_08068134");
int f08068134(const char *p)
{
    return *(const int *)(p + 828);
}

int f08068148(const char *p) __asm__("FUN_08068148");
int f08068148(const char *p)
{
    return *(const int *)(p + 832);
}

void f0806815c(char *p, int v) __asm__("FUN_0806815c");
void f0806815c(char *p, int v)
{
    *(int *)(p + 832) = v;
}

int f08068170(const char *p) __asm__("FUN_08068170");
int f08068170(const char *p)
{
    return *(const int *)(p + 160);
}

int f08068182(const char *p) __asm__("FUN_08068182");
int f08068182(const char *p)
{
    return *(const int *)(p + 824);
}

int f08068196(const char *p) __asm__("FUN_08068196");
int f08068196(const char *p)
{
    return *(const int *)(p + 436);
}

int g08072674(void *p, int a, int b) __asm__("FUN_08072674");
int f08068bc0(void *p, int b) __asm__("FUN_08068bc0");
int f08068bc0(void *p, int b)
{
    return g08072674(p, 0, b);
}

int f080739c8(void *p, int b) __asm__("FUN_080739c8");
int f080739c8(void *p, int b)
{
    return g08072674(p, 0, b);
}

int g0807273c(void *p, int a, int b) __asm__("FUN_0807273c");
int f08068c08(void *p, int a) __asm__("FUN_08068c08");
int f08068c08(void *p, int a)
{
    return g0807273c(p, a, 1);
}

int f080728b4(void *p, int a) __asm__("FUN_080728b4");
int f080728b4(void *p, int a)
{
    return g0807273c(p, a, 1);
}

int f08073a38(void *p, int a) __asm__("FUN_08073a38");
int f08073a38(void *p, int a)
{
    return g0807273c(p, a, 1);
}

struct P08068f70 {
    int m_0, m_4, m_8, m_12;
};
void f08068f70(P08068f70 *p) __asm__("FUN_08068f70");
void f08068f70(P08068f70 *p)
{
    p->m_0 = 0;
    p->m_4 = 0;
    p->m_8 = -1;
    p->m_12 = 0;
}

void f08074080(P08068f70 *p) __asm__("FUN_08074080");
void f08074080(P08068f70 *p)
{
    p->m_0 = 0;
    p->m_4 = 0;
    p->m_8 = -1;
    p->m_12 = 0;
}

long long g08068464(void *p) __asm__("FUN_08068464");
void *f08069568(void *p) __asm__("FUN_08069568");
void *f08069568(void *p)
{
    g08068464(p);
    return p;
}

long long g080683f0(void *p) __asm__("FUN_080683f0");
void *f080695b8(void *p) __asm__("FUN_080695b8");
void *f080695b8(void *p)
{
    g080683f0(p);
    return p;
}

int f08069bf4(int *p) __asm__("FUN_08069bf4");
int f08069bf4(int *p)
{
    return ++p[2];
}

int g0806a8c4(void *p, int a) __asm__("FUN_0806a8c4");
int f0806a8f4(void *p) __asm__("FUN_0806a8f4");
int f0806a8f4(void *p)
{
    return g0806a8c4(p, 1);
}

char *g0806aa30(void *p, int i) __asm__("FUN_0806aa30");
char *f0806ab10(void *p, int i) __asm__("FUN_0806ab10");
char *f0806ab10(void *p, int i)
{
    return g0806aa30(p, i) + 12;
}

char *g0806ab28(void *p, int i) __asm__("FUN_0806ab28");
char *f0806ab60(void *p, int i) __asm__("FUN_0806ab60");
char *f0806ab60(void *p, int i)
{
    return g0806ab28(p, i) + 4;
}

int g0806b08c(void *p, void *a, void *b) __asm__("FUN_0806b08c");
int f0806b104(void *p, void *a) __asm__("FUN_0806b104");
int f0806b104(void *p, void *a)
{
    return g0806b08c(p, a, a);
}

int g0806bdd8(void *p, void *a, void *b) __asm__("FUN_0806bdd8");
int f0806be50(void *p, void *a) __asm__("FUN_0806be50");
int f0806be50(void *p, void *a)
{
    return g0806bdd8(p, a, a);
}

struct C0806ca5a {
    int m_0;
    int m_4;
    C0806ca5a(const C0806ca5a &o);
};
C0806ca5a::C0806ca5a(const C0806ca5a &o) : m_0(o.m_0), m_4(o.m_4)
{
}

int g08046860(int a) __asm__("FUN_08046860");
int f0806df24() __asm__("FUN_0806df24");
int f0806df24()
{
    return g08046860(-1);
}

struct B0806e0b4 {
    virtual ~B0806e0b4();
    int m_d[3];
};
struct V0806e0b4 : B0806e0b4 {
    ~V0806e0b4();
    int m_16;
};
V0806e0b4::~V0806e0b4()
{
    m_16 = 0;
}

struct B0806e1b4 {
    virtual ~B0806e1b4();
    int m_d[3];
};
struct V0806e1b4 : B0806e1b4 {
    ~V0806e1b4();
    int m_16;
};
V0806e1b4::~V0806e1b4()
{
    m_16 = 0;
}

struct B08070ad4 {
    virtual ~B08070ad4();
    int m_4;
};
struct V08070ad4 : B08070ad4 {
    ~V08070ad4();
    int m_8;
};
V08070ad4::~V08070ad4()
{
    m_8 = 0;
}

struct B080535bc {
    virtual ~B080535bc();
};
struct V080535bc : B080535bc {
    ~V080535bc();
};
V080535bc::~V080535bc()
{
}

struct B08054774 {
    virtual ~B08054774();
};
struct V08054774 : B08054774 {
    ~V08054774();
};
V08054774::~V08054774()
{
}

struct B0805d300 {
    virtual ~B0805d300();
};
struct V0805d300 : B0805d300 {
    ~V0805d300();
};
V0805d300::~V0805d300()
{
}

int g0806e048(void *p) __asm__("FUN_0806e048");
int f0806e5e4(void **p) __asm__("FUN_0806e5e4");
int f0806e5e4(void **p)
{
    return g0806e048(p[4]);
}

int g0806f8d0(void *a, void *b, int c) __asm__("FUN_0806f8d0");
int f0806f00c(void *p, void *a, void *b) __asm__("FUN_0806f00c");
int f0806f00c(void *p, void *a, void *b)
{
    return g0806f8d0(a, b, 89);
}

int g0806f8bc(void *a, void *b, int c) __asm__("FUN_0806f8bc");
int f0806f028(void *p, void *a, void *b) __asm__("FUN_0806f028");
int f0806f028(void *p, void *a, void *b)
{
    return g0806f8bc(a, b, 89);
}

int g0806f8a8(void *a, void *b, int c) __asm__("FUN_0806f8a8");
int f0806f044(void *p, void *a, void *b) __asm__("FUN_0806f044");
int f0806f044(void *p, void *a, void *b)
{
    return g0806f8a8(a, b, 89);
}

int g0806f560(void *a, void *b) __asm__("FUN_0806f560");
int f0806f070(void *p, void *a, void *b) __asm__("FUN_0806f070");
int f0806f070(void *p, void *a, void *b)
{
    return g0806f560(a, b);
}

struct P08070b54 {
    int m_0;
    int m_4;
    void *m_8;
    int m_12;
};
int g08070e84(void *p) __asm__("FUN_08070e84");
int f08070b54(P08070b54 *p) __asm__("FUN_08070b54");
int f08070b54(P08070b54 *p)
{
    p->m_12 = 0;
    return g08070e84(p->m_8);
}

extern "C" int iofunc_notify_trigger_(void *nop, int cnt, int index) __asm__("FUN_080429f8");
int f08070ee8(char *p, int index) __asm__("FUN_08070ee8");
int f08070ee8(char *p, int index)
{
    return iofunc_notify_trigger_(p + 328, 1, index);
}

int g080628f8(void *p) __asm__("FUN_080628f8");
int f08071734(int *p) __asm__("FUN_08071734");
int f08071734(int *p)
{
    p[0] = 0;
    return g080628f8(p + 1);
}

void f08071a54(int *p, int a, int b, int c) __asm__("FUN_08071a54");
void f08071a54(int *p, int a, int b, int c)
{
    p[0] = a;
    p[1] = b;
    p[2] = c;
}

int g08071e90(void *p, int a, int b) __asm__("FUN_08071e90");
int f08071fa0(void *p, int b) __asm__("FUN_08071fa0");
int f08071fa0(void *p, int b)
{
    return g08071e90(p, 257, b);
}

void g08057000(void *p) __asm__("FUN_08057000");
int f08073174(char *p) __asm__("FUN_08073174");
int f08073174(char *p)
{
    g08057000(p + 8);
    return 0;
}

struct I08073190 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual long long v4();
    int m_d[9];
    int m_40;
};
void f08073190(I08073190 *p) __asm__("FUN_08073190");
void f08073190(I08073190 *p)
{
    p->m_40 = 0;
    p->v4();
}

int g0806f8e4(void *a, void *b) __asm__("FUN_0806f8e4");
int f080733d8(void *a, void *b) __asm__("FUN_080733d8");
int f080733d8(void *a, void *b)
{
    return g0806f8e4(b, a);
}
