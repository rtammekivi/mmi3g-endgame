/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9B089bf2e8C2EP9X089bf2e8=0x089bdef4 _ZN9M089bf2e8C1Ev=0x089be07c _ZTV9I089bf2e8=0x09a31388 _ZN9D089bf2e8C2EP9X089bf2e8=0x089bf2e8 _ZN9C0842c740C2Ev=0x0842c740 _ZN9V089b95b4C1Eii=0x08084d62 _ZN9V089b95b4D1Ev=0x08084da2 _ZN9B089b95b4C2EiRK9V089b95b4iiPv=0x085236bc _ZTV9D089b95b4=0x09719d6c _ZN9D089b95b4C2EPv=0x089b95b4 _ZN9B08600784D2Ev=0x08c78280 _ZN9M08600784D1Ev=0x0807ff4c _ZTV9D08600784=0x0959e3c8 _ZN9D08600784D2Ev=0x08600784 _ZN9P089ba240C2Ev=0x09032458 _ZN9Q089ba240C2Ev=0x08075388 _ZN9X089ba240C1Ev=0x0807dd08 _ZTV9D089ba240=0x09719da0 _ZN9D089ba240C2Ev=0x089ba240 _ZN9P086021d8C2Ev=0x09083c58 _ZN9Q086021d8C2Ev=0x08600f94 _ZN9R086021d8C2Ev=0x08075388 _ZTV9I086021d8=0x09a31388 _ZN9M086021d8C1Eii=0x080847d8 _ZN9N086021d8C1Ev=0x080642b0 _ZN9S086021d8C1EPKc=0x08078040 _ZN9S086021d8D1Ev=0x08077774 _ZTV9D086021d8=0x0959e4f4 _ZN9D086021d8C2Ev=0x086021d8 _ZN9A0860916cC1Ev=0x08607c94 _ZN9A0860916caSERKS_=0x08607d54 _ZTV9I0860916c=0x09a31388 _ZN9I0860916caSERKS_=0x080641d0 _ZN9N0860916cC1Ev=0x080642b0 _ZN9N0860916caSERKS_=0x080b1208 _ZN9T0860916cC1Ev=0x08073e7c _ZN9T0860916caSERKS_=0x080d6bd4 _ZN9D0860916cC2ERKS_=0x0860916c */

class X089bf2e8;
class D089bf2e8;
int attach089bf2e8(X089bf2e8 *x, D089bf2e8 *d) __asm__("FUN_089bf1b4");

class B089bf2e8 {
public:
    B089bf2e8(X089bf2e8 *x);
    char m_0[24];
};
class M089bf2e8 {
public:
    M089bf2e8();
    char m_0[92];
};
class I089bf2e8 {
public:
    virtual void f();
};
class D089bf2e8 : public B089bf2e8 {
public:
    D089bf2e8(X089bf2e8 *x);
    M089bf2e8 m_24;
    I089bf2e8 m_116;
};

D089bf2e8::D089bf2e8(X089bf2e8 *x) : B089bf2e8(x)
{
    attach089bf2e8(x, this);
}

struct L08436824 {
    void resize(int n, const int &v) __asm__("FUN_080774b0");
    void squeeze() __asm__("FUN_0805f374");
    char m[16];
};
struct C08436824 {
    int m_0;
    int m_4;
    L08436824 m_8;
    int m_24;
    void reset() __asm__("FUN_08436824");
};

void C08436824::reset()
{
    m_4 = 0;
    m_8.resize(0, 0);
    m_24 = 0;
    m_8.squeeze();
}

struct B0842c740 {
    int set(const int &v) __asm__("FUN_0806232e");
    int m;
};
struct X0842c740 {
    void init() __asm__("FUN_0807dd08");
    int m_0;
    B0842c740 m_4;
};
struct C0842c740 {
    C0842c740();
    char m_0, m_1;
    X0842c740 m_4;
};

C0842c740::C0842c740()
{
    X0842c740 &x = m_4;
    x.init();
    m_0 = 0;
    m_1 = 0;
    x.m_4.set(0);
}

class V084230e8 {
public:
    virtual ~V084230e8();
};
class C084230e8 {
public:
    void clear() __asm__("FUN_084230e8");
    int m_0;
    V084230e8 *m_4, *m_8, *m_12, *m_16, *m_20, *m_24;
};

void C084230e8::clear()
{
    delete m_8;
    delete m_12;
    delete m_16;
    delete m_20;
    delete m_24;
    delete m_4;
    m_4 = 0;
    m_8 = 0;
    m_12 = 0;
    m_16 = 0;
    m_20 = 0;
    m_24 = 0;
}

class V089b95b4 {
public:
    V089b95b4(int major, int minor);
    ~V089b95b4();
    int m[2];
};
class B089b95b4 {
public:
    B089b95b4(int a, const V089b95b4 &v, int b, int c, void *p);
    virtual void f();
    char m_4[20];
};
class D089b95b4 : public B089b95b4 {
public:
    D089b95b4(void *p);
    virtual void f();
    short m_24;
};

D089b95b4::D089b95b4(void *p) : B089b95b4(1, V089b95b4(1, 0), 0, 3, p)
{
    m_24 = 0;
}

void hbAssert08600784(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file08600784[] __asm__("s_0959e460");

class B08600784 {
public:
    virtual ~B08600784();
    char m_4[40];
};
class M08600784 {
public:
    ~M08600784();
    int isEmpty() const __asm__("FUN_0808001c");
    int count() const __asm__("FUN_08082e10");
    int m;
};
class D08600784 : public B08600784 {
public:
    virtual void k();
    ~D08600784();
    M08600784 m_44;
};

D08600784::~D08600784()
{
    if (!m_44.isEmpty() && m_44.count() > 2)
        hbAssert08600784(45, file08600784);
}

class P089ba240 {
public:
    P089ba240();
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    char m_4[104];
};
class Q089ba240 {
public:
    Q089ba240();
    virtual void g0();
    char m_4[16];
};
class X089ba240 {
public:
    X089ba240();
    char m[24];
};
class D089ba240 : public P089ba240, public Q089ba240 {
public:
    D089ba240();
    int start() __asm__("FUN_089b9e2c");
    virtual void f0();
    virtual void g0();
    X089ba240 m_128;
    X089ba240 m_152;
    X089ba240 m_176;
    int m_200;
};
extern D089ba240 *inst089ba240 __asm__("d_09a504a8");

D089ba240::D089ba240()
{
    m_200 = 0;
    inst089ba240 = this;
    start();
}

class P086021d8 {
public:
    P086021d8();
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    char m_4[240];
};
class Q086021d8 {
public:
    Q086021d8();
    virtual void g0();
    virtual void g1();
    virtual void g2();
    virtual void g3();
    virtual void g4();
    virtual void g5();
    virtual void g6();
    virtual void g7();
    virtual void g8();
    virtual void g9();
    virtual void g10();
    virtual void g11();
    virtual void g12();
};
class R086021d8 {
public:
    R086021d8();
    virtual void h0();
    char m_4[16];
};
class I086021d8 {
public:
    virtual void f();
};
class M086021d8 {
public:
    M086021d8(int n, int m = 0);
    char m[8];
};
class S086021d8 {
public:
    S086021d8(const char *s);
    ~S086021d8();
    char *m;
};
class N086021d8 {
public:
    N086021d8();
    void set(int id, const S086021d8 &s) __asm__("FUN_0806e14c");
    char m[8];
};
class D086021d8 : public P086021d8, public Q086021d8, public R086021d8 {
public:
    D086021d8();
    int start() __asm__("FUN_08601454");
    virtual void f0();
    char m_268;
    int m_272;
    I086021d8 m_276;
    M086021d8 m_280;
    int m_288;
    int m_292;
    N086021d8 m_296;
};
extern D086021d8 *inst086021d8 __asm__("d_09a383cc");
extern const char d_0959f610[] __asm__("d_0959f610");

D086021d8::D086021d8() : m_268(0), m_272(0), m_280(1), m_288(0), m_292(0)
{
    m_296.set(10, S086021d8(d_0959f610));
    start();
    inst086021d8 = this;
}

class A0860916c {
public:
    A0860916c();
    A0860916c &operator=(const A0860916c &o);
    char m[36];
};
class I0860916c {
public:
    virtual void f();
    I0860916c &operator=(const I0860916c &o);
};
class N0860916c {
public:
    N0860916c();
    N0860916c &operator=(const N0860916c &o);
    char m[16];
};
class T0860916c {
public:
    T0860916c();
    T0860916c &operator=(const T0860916c &o);
    char m[16];
};
class D0860916c {
public:
    D0860916c(const D0860916c &o);
    A0860916c m_0;
    I0860916c m_36;
    A0860916c m_40;
    N0860916c m_76;
    T0860916c m_92;
    T0860916c m_108;
    T0860916c m_124;
};

D0860916c::D0860916c(const D0860916c &o)
{
    m_0 = o.m_0;
    m_36 = o.m_36;
    m_40 = o.m_40;
    m_76 = o.m_76;
    m_92 = o.m_92;
    m_108 = o.m_108;
    m_124 = o.m_124;
}
