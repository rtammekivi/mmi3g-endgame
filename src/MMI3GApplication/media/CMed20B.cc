/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t087ba36c __asm__("d_09cf9eb0");
extern const char ma087ba36c[] __asm__("s_09610b04");
extern const char mb087ba36c[] __asm__("s_09610b30");
void done087ba36c(void *self) __asm__("FUN_087ba254");

class Sink087ba36c {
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
    virtual int *v33();
};

struct Cls087ba36c {
    void set(const int *idx, const long long *value) __asm__("FUN_087ba36c");
    char m_pad[0x308];
    long long m_tab[2];
    char m_pad318[0x3ec - 0x318];
    unsigned m_3ec;
    char m_pad3f0[0x40c - 0x3f0];
    Sink087ba36c *m_40c;
};

void Cls087ba36c::set(const int *idx, const long long *value)
{
    CHBTrace trace(&t087ba36c);
    trace.info(ma087ba36c, *idx, *value);
    if (m_tab[*idx] != *value) {
        m_3ec |= 0x80000000;
        m_tab[*idx] = *value;
    }
    unsigned long long v = *(unsigned long long *)((char *)this + 0x310);
    if (v > 0 || *m_40c->v33() == 0) {
        m_3ec |= 0x40000000;
        done087ba36c(this);
    } else {
        trace.info(mb087ba36c);
    }
}
