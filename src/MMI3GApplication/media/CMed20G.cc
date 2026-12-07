/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo t087cdaa0 __asm__("d_09cfa360");
extern const char ma087cdaa0[] __asm__("s_09625e60");
extern const char mb087cdaa0[] __asm__("s_09625eb0");
extern const char mc087cdaa0[] __asm__("s_09625ebc");
extern const char md087cdaa0[] __asm__("s_09625ec8");
extern const char me087cdaa0[] __asm__("s_09625eec");
extern const char mf087cdaa0[] __asm__("s_09625f0c");

class Cls087cdaa0;

class Peer087cdaa0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int v3(Cls087cdaa0 *o, const CHBString &s, int a, int b, int c);
};

class Cls087cdaa0 {
public:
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
    virtual int v15();
    void f(Peer087cdaa0 *peer) __asm__("FUN_087cdaa0");
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
};

void Cls087cdaa0::f(Peer087cdaa0 *peer)
{
    CHBTrace trace(&t087cdaa0);
    if (v15()) {
        trace.error(ma087cdaa0);
        return;
    }
    trace.info(md087cdaa0, m_14 ? mb087cdaa0 : mc087cdaa0);
    int (**vt)(Peer087cdaa0 *, Cls087cdaa0 *, const CHBString &, int, int, int) = *(int (***)(Peer087cdaa0 *, Cls087cdaa0 *, const CHBString &, int, int, int))peer;
    if (m_14) {
        m_10 = vt[3](peer, this, CHBString(me087cdaa0), 0, 0, 1);
    } else {
        m_10 = vt[3](peer, this, CHBString(mf087cdaa0), 0, 0, 1);
    }
}
