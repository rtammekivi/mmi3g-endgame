/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

struct Ent087b3478 {
    long long m_0;
    long long m_8;
    char m_16[16];
    long long m_32;
    char m_40[20];
    CHBString m_60;
    char m_64[40];
};

struct Lst087b3478 {
    int m_count;
    Ent087b3478 *at(int i) __asm__("FUN_087b2c68");
    void remove(int a, int b) __asm__("FUN_087b3400");
};

extern const CHBTraceInfo trace087b3478 __asm__("d_09cf9cb4");
extern const char s087b3478A[] __asm__("s_0960c76c");
extern const char s087b3478B[] __asm__("s_0960c7c8");
extern const char s087b3478C[] __asm__("s_0960c818");
extern const char s087b3478D[] __asm__("s_0960c864");
extern const char s087b3478E[] __asm__("s_0960c8bc");

struct Cls087b3478 {
    void f(const long long *k, const long long *r, const CHBString *s, int mode) __asm__("FUN_087b3478");

    char m_0[32];
    Lst087b3478 m_32;
};

void Cls087b3478::f(const long long *k, const long long *r, const CHBString *s, int mode)
{
    CHBTrace trace(&trace087b3478);
    int flag = 0;
    if (mode == 1) {
        trace.info(s087b3478A, *k, *r);
        flag = 1;
    }
    if (*k > 0 && *r > 0) {
        Lst087b3478 *l = &m_32;
        if (s->isEmpty()) {
            for (int i = 0; i < m_32.m_count; i++) {
                if (l->at(i)->m_0 == *k) {
                    Ent087b3478 *e = l->at(i);
                    if (e->m_8 == *r) {
                        if (flag) {
                            trace.info(s087b3478B, e->m_8, *k);
                            l->at(i)->m_32 = 0;
                        } else {
                            trace.info(s087b3478C, e->m_8, *k);
                            l->remove(i, i);
                            i--;
                        }
                    }
                }
            }
        } else {
            for (int i = 0; i < m_32.m_count; i++) {
                if (l->at(i)->m_60 == *s) {
                    if (*k == l->at(i)->m_0) {
                        if (flag) {
                            Ent087b3478 *e = l->at(i);
                            trace.info(s087b3478D, e->m_8, *k, s->c_str());
                            l->at(i)->m_32 = 0;
                        } else {
                            Ent087b3478 *e = l->at(i);
                            trace.info(s087b3478E, e->m_8, *k, s->c_str());
                            l->remove(i, i);
                            i--;
                        }
                    }
                }
            }
        }
    }
}
