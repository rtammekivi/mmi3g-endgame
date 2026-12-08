/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct E087d3148 {
    int m_0;
    int m_4;
    int m_8;
};

struct Src087d3148 {
    int m_count;
    int *at(int i) __asm__("FUN_0877793c");
};

struct Tab087d3148 {
    E087d3148 *at(int i) __asm__("FUN_087d1b98");
};

int valid087d3148(E087d3148 *e) __asm__("FUN_087d190e");

extern const CHBTraceInfo trace087d3148 __asm__("d_09cfa54c");
extern const char s087d3148[] __asm__("s_096282f8");

struct Cls087d3148 {
    int f(Src087d3148 *l) __asm__("FUN_087d3148");

    char m_pad0[56];
    Tab087d3148 m_tab;
};

int Cls087d3148::f(Src087d3148 *l)
{
    CHBTrace trace(&trace087d3148);
    int code = l->m_count;
    int ret = 1;
    switch (code) {
    case 0:
    case 1:
        ret = 1;
        break;
    case 2:
        ret = *l->at(1);
        break;
    case 3: {
        E087d3148 *e = m_tab.at(*l->at(1));
        if (valid087d3148(e))
            ret = e->m_8;
        break;
    }
    case 4: {
        E087d3148 *e1 = m_tab.at(*l->at(1));
        if (valid087d3148(e1)) {
            E087d3148 *e2 = m_tab.at(e1->m_8);
            if (valid087d3148(e2))
                ret = e2->m_8;
        }
        break;
    }
    case 5: {
        E087d3148 *e1 = m_tab.at(*l->at(1));
        if (valid087d3148(e1)) {
            E087d3148 *e2 = m_tab.at(e1->m_8);
            if (valid087d3148(e2)) {
                E087d3148 *e3 = m_tab.at(e2->m_8);
                if (valid087d3148(e3))
                    ret = e3->m_8;
            }
        }
        break;
    }
    }
    trace.info(s087d3148, ret, code);
    return ret;
}
