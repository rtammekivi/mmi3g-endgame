/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9V089c6f00C1Ehiit=0x08f73bf6 _ZN9V089c6f00D1Ev=0x08f73be8 */
#include "CHBTrace.h"

extern const CHBTraceInfo trace089c6f00 __asm__("d_09d08c64");
char *obj089c6f00(void *p) __asm__("FUN_090046d6");
int byte089c6f00(char *p) __asm__("FUN_0809d03c");
int word089c6f00(char *p) __asm__("FUN_0809d630");
int half089c6f00(char *p) __asm__("FUN_0809d2a8");

struct V089c6f00 {
    V089c6f00(unsigned char a, int b, int c, unsigned short d);
    ~V089c6f00();
    char m_d[16];
};
struct I089c6f00 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void update(const V089c6f00 &v);
};
struct S089c6f00 {
    char pad[20];
    I089c6f00 m_20;
    char pad2[0xc4 - 24];
    void *m_c4;
    void refresh() __asm__("FUN_089c6f00");
};

void S089c6f00::refresh()
{
    CHBTrace trace(&trace089c6f00);
    char *o = obj089c6f00(m_c4);
    unsigned char a = byte089c6f00(o + 0x1a8);
    int b = word089c6f00(o + 0x1d8);
    int c = word089c6f00(o + 0x1c0);
    unsigned short d = half089c6f00(o + 0x1f0);
    V089c6f00 v(a, b, c, d);
    ((I089c6f00 *)((char *)this + 20))->update(v);
}
