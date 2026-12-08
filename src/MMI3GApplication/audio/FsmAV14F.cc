/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Sub68 {
    char m_pad[28];
    int m_1c;
    int val() const { return m_1c; }
};
struct Q {
    char m_pad[68];
    Sub68 m_44;
    char m_pad2[0x654 - 68 - sizeof(Sub68)];
    char *m_654;
    Sub68 &sub() { return m_44; }
};
struct S {
    char m_pad[4];
    Q *m_4;
    char m_pad2[4];
    char *m_c;
};

extern const CHBTraceInfo ti5d324 __asm__("d_09cd8fdc");
extern const char sf5d324[] __asm__("s_09493278");
int a5d324(Sub68 *p) __asm__("FUN_0834ba1a");
char *h5d324(char *p) __asm__("FUN_084ec308");
int k5d324(char *p) __asm__("FUN_0809e6ec");
void g5d324(char *o, const int &v, const int *p) __asm__("FUN_08390af4");

void f0835d324(S *self, const int *p) __asm__("FUN_0835d324");
void f0835d324(S *self, const int *p)
{
    CHBTrace trace(&ti5d324);
    if (a5d324(&self->m_4->sub()) != self->m_4->sub().m_1c || k5d324(h5d324(self->m_c) + 0x1a8) == 0) {
        trace.info(sf5d324, *p);
        Q *q = self->m_4;
        char *o = q->m_654;
        g5d324(o, a5d324(&q->sub()), p);
    }
}

extern const CHBTraceInfo ti5d690 __asm__("d_09cd8fd0");
extern const char sa5d690[] __asm__("s_094932c8");
extern const char sb5d690[] __asm__("s_094932d8");
int a5d690(char *s, const int *p) __asm__("FUN_08080b28");
void b5d690(char *s, const int *p) __asm__("FUN_0806dfe8");
void g5d690(char *o, const int &v, const int *p) __asm__("FUN_08390b34");

void f0835d690(S *self, const int *p) __asm__("FUN_0835d690");
void f0835d690(S *self, const int *p)
{
    CHBTrace trace(&ti5d690);
    char *s = (char *)self + 16;
    if (a5d690(s, p) == -1) {
        trace.info(sa5d690, *p);
        b5d690(s, p);
    }
    trace.info(sb5d690, *p);
    Q *q = self->m_4;
    char *o = q->m_654;
    g5d690(o, a5d324(&q->sub()), p);
}

extern const CHBTraceInfo ti5d9b0 __asm__("d_09cd9010");
extern const char sf5d9b0[] __asm__("s_09493448");
char *h5d9b0(char *p) __asm__("FUN_084ec31c");

void f0835d9b0(S *self, const int *p) __asm__("FUN_0835d9b0");
void f0835d9b0(S *self, const int *p)
{
    CHBTrace trace(&ti5d9b0);
    if (a5d324(&self->m_4->sub()) != self->m_4->sub().m_1c || k5d324(h5d9b0(self->m_c) + 0x1a8) == 0) {
        trace.info(sf5d9b0, *p);
        Q *q = self->m_4;
        char *o = q->m_654;
        g5d324(o, q->sub().val(), p);
    }
}

extern const CHBTraceInfo ti5dd18 __asm__("d_09cd9004");
extern const char sa5dd18[] __asm__("s_094934ac");
extern const char sb5dd18[] __asm__("s_094934bc");

void f0835dd18(S *self, const int *p) __asm__("FUN_0835dd18");
void f0835dd18(S *self, const int *p)
{
    CHBTrace trace(&ti5dd18);
    char *s = (char *)self + 16;
    if (a5d690(s, p) == -1) {
        trace.info(sa5dd18, *p);
        b5d690(s, p);
    }
    trace.info(sb5dd18, *p);
    Q *q = self->m_4;
    char *o = q->m_654;
    g5d690(o, q->sub().val(), p);
}
