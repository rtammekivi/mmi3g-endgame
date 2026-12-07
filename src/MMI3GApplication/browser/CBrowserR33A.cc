/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN5SListC1Ev=0x080642b0 _ZN5SListD1Ev=0x0804d4b0 _ZN4BObjC1Ev=0x085898a0 _ZN4BObjD1Ev=0x0858ad58 */
#include "CHBTrace.h"
#include "CHBString.h"

struct SList {
    SList();
    ~SList();
    void append(const CHBString &s) __asm__("FUN_08064d54");
    int d[4];
};

struct BObj {
    BObj();
    ~BObj();
    void set(const int &v) __asm__("FUN_0858c2f4");
    int d[4];
};

const char *name0881f348(void *p) __asm__("FUN_0881f348");
void run08588f10(void *o, const void *k, SList *l, BObj *b) __asm__("FUN_08588f10");

extern const CHBTraceInfo trace8819034 __asm__("d_09cfc53c");
extern const char mA[] __asm__("s_096548f0");
extern const char mB[] __asm__("s_09652f04");
extern const char mC[] __asm__("s_09654918");
extern const char lit[] __asm__("s_0965490c");
extern const CHBString key8819034 __asm__("d_09cfc264");
extern const char key2[] __asm__("d_09cfc268");

class CBrowserR33A {
public:
    void f08819034() __asm__("FUN_08819034");

private:
    char m_0[0x170];
    char m_170[0x438 - 0x170];
    char m_438[1];
};

void CBrowserR33A::f08819034()
{
    CHBTrace trace(&trace8819034);
    trace.info(mA);
    CHBString s(name0881f348(m_438));
    if (trace.isEnabled(64))
        trace.debug(mB, s.c_str());
    if (s != key8819034)
        return;
    SList l;
    BObj b;
    int x = 8;
    b.set(x);
    {
        CHBString t(lit);
        l.append(t);
    }
    trace.info(mC);
    run08588f10(m_170, key2, &l, &b);
}
