/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct E08780848 {
    unsigned long long m_0;
    unsigned long long m_8;
    char m_pad[40];
};

struct List08780848 {
    int m_count;
    E08780848 *at(int i) __asm__("FUN_0876eeec");
};

struct Peer08780848 {
    char m_pad[100];
    List08780848 m_100;
    char m_pad2[248 - 100 - sizeof(List08780848)];
    int m_248;
};

struct C08780848 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void v11(int a);
    void f(int a) __asm__("FUN_08780848");
    void sig(unsigned id) __asm__("FUN_091832a8");
    void done() __asm__("FUN_087806a8");
    char m_pad[0x29c - 4];
    Peer08780848 *m_29c;
};

extern const CHBTraceInfo t08780848 __asm__("d_09cf83b4");
extern const char m08780848[] __asm__("s_095ee050");

void C08780848::f(int a)
{
    CHBTrace trace(&t08780848);
    int found = 0;
    Peer08780848 *p = m_29c;
    if (p->m_248 == 2) {
        char *q = (char *)this + 124;
        if (*(int *)(q + 8) != 0 && *(unsigned long long *)q != 0) {
            List08780848 *l = &p->m_100;
            for (int i = 0; i < l->m_count; i++) {
                if (l->at(i)->m_8 == (unsigned)*(int *)(q + 8)) {
                    E08780848 *e = l->at(i);
                    if (e->m_0 == *(unsigned long long *)q) {
                        trace.info(m08780848, *(int *)(q + 8), e->m_0);
                        found = 1;
                    }
                }
            }
        }
    }
    if (!found) {
        sig(0xc0000002);
        sig(0xc0000006);
        sig(0xc0000005);
        sig(0x80000000);
        sig(0xc0000001);
    }
    v11(a);
    done();
}
