/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int chkH(char *self, char *p) __asm__("FUN_086fd83c");
int nameH(char *self) __asm__("FUN_086fcfd8");

struct SubH {
    char m_pad[56];
    char *m_56;
};

extern const CHBTraceInfo t0870476c __asm__("0x09cf6250");
extern const char file0870476c[] __asm__("s_095d6bc8");
extern const char fmt0870476c_0[] __asm__("s_095d6fd8");
extern const char fmt0870476c_1[] __asm__("s_095d7004");
void g0870476c_0(char *o, short, int, char *) __asm__("FUN_08705a4c");
void g0870476c_1(char *o, short, int) __asm__("FUN_08705aa8");

void f0870476c(char *self, char *p) __asm__("FUN_0870476c");
void f0870476c(char *self, char *p)
{
    CHBTrace trace(&t0870476c);
    char *q = p + 20;
    if (chkH(self, q))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0870476c_0, n);
        if (!s->m_56)
            hbAssertFailed(387, file0870476c);
        g0870476c_0(s->m_56, *(short *)(p + 28), *(int *)(q + 12), p + 36);
    } else if (*(short *)(q + 2) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0870476c_1, n);
        if (!s->m_56)
            hbAssertFailed(395, file0870476c);
        g0870476c_1(s->m_56, *(short *)(p + 40), *(int *)(q + 24));
    }
    __asm__ volatile("" : : "r"(p));
}
