/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08831d10 __asm__("d_09cfd10c");
extern const char msg08831d10[] __asm__("s_09660890");

struct Slot1bc {
    int m_0;
    int m_4;
    char m_8[28];
    int m_24;
};

int fnA08831d10(void *o, int a) __asm__("FUN_08648508");
void fnB08831d10(void *o) __asm__("FUN_0882fd60");

class CBthsHmi19 {
public:
    void f08831d10(int a) __asm__("FUN_08831d10");

private:
    char m_0[0x150];
    void *m_150;
    char m_154[0x1bc - 0x154];
    Slot1bc m_1bc;
};

void CBthsHmi19::f08831d10(int a)
{
    CHBTrace trace(&trace08831d10);
    trace.info(msg08831d10);
    Slot1bc *s = &m_1bc;
    int v = s->m_24;
    if (v == 0) {
        fnA08831d10((char *)this + 0x154, a);
        s->m_4 = 0;
        fnB08831d10(m_150);
    }
}
