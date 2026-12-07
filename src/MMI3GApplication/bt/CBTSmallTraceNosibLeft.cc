/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern char vtA0898d4fc[] __asm__("d_096fea5c");
extern char vtB0898d4fc[] __asm__("d_096fec30");
extern char vtC0898d4fc[] __asm__("d_096fec48");

void base0898d4fc(int *p) __asm__("FUN_089905dc");
extern const CHBTraceInfo trace0898d4fc __asm__("d_09d06c00");
void f0898d4fc(int *p) __asm__("FUN_0898d4fc");
void f0898d4fc(int *p)
{
    base0898d4fc(p);
    p[0] = (int)vtA0898d4fc;
    p[4] = (int)vtB0898d4fc;
    p[7] = (int)vtC0898d4fc;
    CHBTrace trace(&trace0898d4fc);
}

void init0898d568(int *p) __asm__("FUN_089903e0");
extern const CHBTraceInfo trace0898d568 __asm__("d_09d06bf4");
void f0898d568(int *p) __asm__("FUN_0898d568");
void f0898d568(int *p)
{
    p[0] = (int)vtA0898d4fc;
    p[4] = (int)vtB0898d4fc;
    p[7] = (int)vtC0898d4fc;
    {
        CHBTrace trace(&trace0898d568);
    }
    init0898d568(p);
}

extern const CHBTraceInfo trace0898e258 __asm__("d_09d06fe4");
void on0898e258(int *p, int v) __asm__("FUN_0898e148");
void f0898e258(int *p) __asm__("FUN_0898e258");
void f0898e258(int *p)
{
    CHBTrace trace(&trace0898e258);
    p[18] = 0;
    on0898e258(p, 1);
}

extern const CHBTraceInfo trace08971124 __asm__("d_09d05dc0");
int find08971124(int a) __asm__("FUN_08968024");
int use08971124(int a) __asm__("FUN_0897014c");
class C08971124 {
public:
    void on() __asm__("FUN_08971124");
    int m_0[2];
    int m_8;
};
void C08971124::on()
{
    CHBTrace trace(&trace08971124);
    use08971124(find08971124(m_8));
}
