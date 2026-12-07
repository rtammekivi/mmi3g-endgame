/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ejj=0x08328e10 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo trace087a4fe0 __asm__("d_09cf95e4");
extern const char sql087a4fe0[] __asm__("s_09603a6c");

class CHBVariant64 {
public:
    CHBVariant64(unsigned lo, unsigned hi);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class Holder087a4fe0 {
public:
    int state() __asm__("FUN_087a4f10");
    void run(void *dms, const CHBString &sql, int a, int b, int c, int d, const CHBVariant64 &v, int e) __asm__("FUN_087a4f48");
};

class Key087a4fe0 {
public:
    unsigned get() __asm__("FUN_087b77a8");
};

class Cls087a4fe0 {
public:
    void f087a4fe0(const int &a, const int &b) __asm__("FUN_087a4fe0");

    char m_pad0[0x408];
    void *m_dms;
    char m_pad40c[0x46c - 0x40c];
    Key087a4fe0 m_46c;
    char m_pad46d[0x4ac - 0x46d];
    Holder087a4fe0 m_4ac;
};

void Cls087a4fe0::f087a4fe0(const int &a, const int &b)
{
    CHBTrace trace(&trace087a4fe0);
    int st = m_4ac.state();
    if (!st) {
        CHBString sql(sql087a4fe0);
        CHBVariant64 key(m_46c.get(), 0);
        m_4ac.run(m_dms, sql, a, b, st, st, key, -1);
    }
}
