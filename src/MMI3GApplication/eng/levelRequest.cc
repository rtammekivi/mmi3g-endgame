/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace089045a0 __asm__("d_09d03574");
extern const char m_089045a0[] __asm__("s_096bdad4");
char *obj089045a0(void *) __asm__("FUN_08754f30");
int level089045a0(char *) __asm__("FUN_0809d2a8");

struct P089045a0 {
    int a;
    int b;
};
struct I089045a0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void req(const int &k, const long long &p, int *out, const int &x);
};
struct E089045a0 {
    char pad[36];
    I089045a0 *m_36;
    void *m_40;
    int pad2;
    int m_48;
};

void f089045a0(E089045a0 *s) __asm__("FUN_089045a0");
void f089045a0(E089045a0 *s)
{
    CHBTrace trace(&trace089045a0);
    s->m_48 = (unsigned short)level089045a0(obj089045a0(s->m_40) + 0x1a8);
    s->m_36->req(3, 36LL, &s->m_48, 0);
    trace.info(m_089045a0, s->m_48);
}
