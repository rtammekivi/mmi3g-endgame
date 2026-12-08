/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9R0867732cC1EPKc=0x08609af8 _ZN9R0867732cD1Ev=0x08609ae0 _ZN9R08677704C1EPKc=0x08609af8 _ZN9R08677704D1Ev=0x08609ae0 _ZN9R086777a8C1EPKc=0x08609af8 _ZN9R086777a8D1Ev=0x08609ae0 _ZN9R08677900C1EPKc=0x08609af8 _ZN9R08677900D1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct R0867732c {
    R0867732c(const char *);
    ~R0867732c();
    int m_[3];
};
struct O0867732c {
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
    virtual void vf(int, int, const R0867732c &, int);
};
extern const CHBTraceInfo ti0867732c __asm__("d_09ce42ec");
extern const char info0867732c[] __asm__("d_09ce3c30");
extern const char str0867732c[] __asm__("d_095b7830");
O0867732c *s10867732c(char *) __asm__("FUN_08677100");
void f0867732c(char *self, int a) __asm__("FUN_0867732c");
void f0867732c(char *self, int a)
{
    CHBTrace t(&ti0867732c);
    G g(info0867732c);
    s10867732c(self)->vf(4, a, R0867732c(str0867732c), 0);
}

struct R08677704 {
    R08677704(const char *);
    ~R08677704();
    int m_[3];
};
struct O08677704 {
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
    virtual void vf(int, int, const R08677704 &, int);
};
extern const CHBTraceInfo ti08677704 __asm__("d_09ce46b8");
extern const char info08677704[] __asm__("d_09ce3c30");
extern const char str08677704[] __asm__("d_095b7830");
O08677704 *s108677704(char *) __asm__("FUN_08677100");
void f08677704(char *self, int a) __asm__("FUN_08677704");
void f08677704(char *self, int a)
{
    CHBTrace t(&ti08677704);
    G g(info08677704);
    s108677704(self)->vf(13, a, R08677704(str08677704), 0);
}

struct R086777a8 {
    R086777a8(const char *);
    ~R086777a8();
    int m_[3];
};
struct O086777a8 {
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
    virtual void vf(int, int, const R086777a8 &, int);
};
extern const CHBTraceInfo ti086777a8 __asm__("d_09ce46c4");
extern const char info086777a8[] __asm__("d_09ce3c30");
extern const char str086777a8[] __asm__("d_095b7830");
O086777a8 *s1086777a8(char *) __asm__("FUN_08677100");
void f086777a8(char *self, int a) __asm__("FUN_086777a8");
void f086777a8(char *self, int a)
{
    CHBTrace t(&ti086777a8);
    G g(info086777a8);
    s1086777a8(self)->vf(12, a, R086777a8(str086777a8), 0);
}

struct R08677900 {
    R08677900(const char *);
    ~R08677900();
    int m_[3];
};
struct O08677900 {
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
    virtual void vf(int, int, const R08677900 &, int);
};
extern const CHBTraceInfo ti08677900 __asm__("d_09ce46e8");
extern const char info08677900[] __asm__("d_09ce3c30");
extern const char str08677900[] __asm__("d_095b7830");
O08677900 *s108677900(char *) __asm__("FUN_08677100");
void f08677900(char *self, int a) __asm__("FUN_08677900");
void f08677900(char *self, int a)
{
    CHBTrace t(&ti08677900);
    G g(info08677900);
    s108677900(self)->vf(15, a, R08677900(str08677900), 0);
}
