/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Stack22M {
    int m_count;
    int *last() __asm__("FUN_080d91c8");
    void pop() __asm__("FUN_080d91e0");
};

struct Out22M {
    int m_count;
    void append(const int &value) __asm__("FUN_0806dfe8");
};

struct Sess22M {
    char m_0[24];
    int m_18;
    char m_1c[12];
    Out22M m_28;
};

struct Ctl22M {
    char m_0[0x118];
    void *m_118;
};

extern const CHBTraceInfo trace089719fc __asm__("d_09d05de4");
extern const char msg089719fc[] __asm__("s_096f0c28");
Sess22M *getSess22M(void *self) __asm__("FUN_08970458");
Ctl22M *getObj22M(int p) __asm__("FUN_08968034");
void setErr22M(Ctl22M *obj, int e) __asm__("FUN_08976c64");

class CSms22M2 {
public:
    void f089719fc() __asm__("FUN_089719fc");

private:
    char m_0[8];
    int m_8;
};

void CSms22M2::f089719fc()
{
    int kind = 18;
    CHBTrace trace(&trace089719fc);
    Sess22M *s = getSess22M(this);
    if (s) {
        Stack22M *st = (Stack22M *)((char *)s + 24);
        int v = *st->last();
        trace.info(msg089719fc, v);
        s->m_28.append(v);
        st->pop();
        if (s->m_18 > 0)
            kind = 17;
        setErr22M(getObj22M(m_8), kind);
    }
}
