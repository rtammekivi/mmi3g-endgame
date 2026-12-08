/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

struct K538cO {
    virtual int v0();
};
struct K538cM {
    int m_type;
    int m_pad[2];
    const char **m_a;
    int m_pad2[1];
    const char *m_b;
};
int cmp538c(const char *a, const char *b) __asm__("FUN_0804b60c");
int h1538c(char *self, int v, K538cM *m) __asm__("FUN_086031a8");
int h2538c(char *self, int v, K538cM *m) __asm__("FUN_08603330");
int h3538c(char *self, int v, K538cM *m) __asm__("FUN_08604274");
int h4538c(char *self, int v, K538cM *m) __asm__("FUN_086050c8");

extern const CHBTraceInfo ti0860538c __asm__("d_09ce2fb0");
extern const char d0_0860538c[] __asm__("s_095a2674");
extern const char i0_0860538c[] __asm__("s_095a26a4");
extern const char i1_0860538c[] __asm__("s_095a26e0");
extern const char i2_0860538c[] __asm__("s_095a2720");
extern const char s1_0860538c[] __asm__("s_095a0fc4");
extern const char s2_0860538c[] __asm__("s_095a1250");
extern const char s3_0860538c[] __asm__("s_095a27b0");
extern const char s4_0860538c[] __asm__("s_095a27bc");
extern const char f_0860538c[] __asm__("s_095a2770");
extern const char u_0860538c[] __asm__("s_095a27c8");

void f0860538c(char *self, K538cO *o, CHBString *s, K538cM *m) __asm__("FUN_0860538c");
void f0860538c(char *self, K538cO *o, CHBString *s, K538cM *m)
{
    CHBTrace trace(&ti0860538c);
    int v = 0;
    if (trace.isEnabled(64))
        trace.debug(d0_0860538c, s->c_str());
    if (!o)
        trace.info(i0_0860538c);
    else
        v = o->v0();
    if (!m)
        trace.info(i1_0860538c);
    else if (!v)
        trace.info(i2_0860538c);
    else if (m->m_type == 2 && *m->m_a && !cmp538c(*m->m_a, s1_0860538c)) {
        trace.info(f_0860538c, *m->m_a);
        h1538c(self, v, m);
    } else if (m->m_type == 2 && *m->m_a && !cmp538c(*m->m_a, s2_0860538c)) {
        trace.info(f_0860538c, *m->m_a);
        h2538c(self, v, m);
    } else if (m->m_type == 4 && m->m_b && !cmp538c(m->m_b, s3_0860538c)) {
        trace.info(f_0860538c, m->m_b);
        h3538c(self, v, m);
    } else if (m->m_type == 4 && m->m_b && !cmp538c(m->m_b, s4_0860538c)) {
        trace.info(f_0860538c, m->m_b);
        h4538c(self, v, m);
    } else
        trace.info(u_0860538c);
}
