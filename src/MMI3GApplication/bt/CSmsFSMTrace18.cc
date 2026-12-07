/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0898f3b0 __asm__("d_09d06e94");
void fnA(int a, int b) __asm__("FUN_09027f24");
void fnB(char *p, char *q, char *r, int a, int b) __asm__("FUN_090284e4");
void fnC(int x) __asm__("FUN_09227368");

struct Q { int m_0; };
struct Dev {
    char m_0[0x4f4];
    int m_4f4;
    const int &v() const { return m_4f4; }
};

class CObj {
public:
    void run(const Q &q) __asm__("FUN_0898f3b0");

private:
    char m_0[44];
    Dev *m_2c;
};

void CObj::run(const Q &q)
{
    CHBTrace trace(&trace0898f3b0);
    char c = 0;
    fnA(0, 0);
    fnB((char *)q.m_0 + 17, &c, &c, 0, 0);
    fnC(m_2c->v());
}
