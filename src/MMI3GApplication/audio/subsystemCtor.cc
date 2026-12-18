/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN3LogC1EPv=0x08079758 _ZN3LogD1Ev=0x0807970c _Znwj=0x0807e738 _ZN9M08365ee8C1EPv=0x08365ebc _ZTV9X08365ee8=0x09494688 _ZN9X08365ee8C2Ev=0x08365ee8 _ZN9A08365ee8C1Ev=0x08365450 _ZN9B08365ee8C1Ev=0x08369044 _ZN9C08365ee8C1EPv=0x0838bf10 _ZN9D08365ee8C1Ev=0x08366188 _ZN9E08365ee8C1Ei=0x08388474 _ZN9F08365ee8C1Ev=0x0836d98c */

extern char d_09cd9120[] __asm__("d_09cd9120");
extern const char d_09494aa4[] __asm__("d_09494aa4");
extern const char file08365ee8[] __asm__("d_09494730");
extern int d_09a3352c __asm__("d_09a3352c");
struct Log {
    void *l;
    Log(void *ctx);
    ~Log();
    void printf(const char *fmt, ...) __asm__("FUN_08079ddc");
};
void hbAssert08365ee8(int line, const char *file) __asm__("FUN_08084cfc");
class A08365ee8 {
public:
    A08365ee8();
    char m[4];
};
class B08365ee8 {
public:
    B08365ee8();
    char m[1136];
};
class C08365ee8 {
public:
    C08365ee8(void *a);
    char m[288];
};
class D08365ee8 {
public:
    D08365ee8();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void start();
    char m[408];
};
class E08365ee8 {
public:
    E08365ee8(int n);
    void set(int v) __asm__("FUN_08387688");
    char m[224];
};
class F08365ee8 {
public:
    F08365ee8();
    char m[32];
};
class M08365ee8 {
public:
    M08365ee8(void *owner);
    void init() __asm__("FUN_08365468");
    char m[20];
};
class X08365ee8 {
public:
    X08365ee8();
    virtual void f();
    M08365ee8 m_4;
    C08365ee8 *m_24;
    C08365ee8 *m_28;
    D08365ee8 *m_32;
    A08365ee8 *m_36;
    B08365ee8 *m_40;
    E08365ee8 *m_44;
    F08365ee8 *m_48;
    int m_52;
    int m_56;
    int m_60;
};

X08365ee8::X08365ee8() : m_4(this), m_24(0), m_28(0), m_32(0), m_36(new A08365ee8()), m_40(new B08365ee8()), m_44(0), m_52(0), m_56(0), m_60(0)
{
    Log log(d_09cd9120);
    A08365ee8 *a = m_36;
    m_28 = new C08365ee8(a);
    if (!m_28)
        hbAssert08365ee8(85, file08365ee8);
    m_32 = new D08365ee8();
    if (!m_32)
        hbAssert08365ee8(89, file08365ee8);
    d_09a3352c = 0;
    log.printf(d_09494aa4);
    m_44 = new E08365ee8(12);
    m_44->set(0x5809);
    m_48 = new F08365ee8();
    m_4.init();
    m_32->start();
}
