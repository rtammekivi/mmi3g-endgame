/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti084362f4 __asm__("d_09cdbfb4");
extern const char fmt1_084362f4[] __asm__("s_09517770");
extern const char fmt2_084362f4[] __asm__("s_095177bc");
extern const char fmt3_084362f4[] __asm__("s_0951780c");
extern const char fmt4_084362f4[] __asm__("s_09517854");
extern const char fmt5_084362f4[] __asm__("s_09517898");
extern int flag084362f4 __asm__("d_095d00b0");
int f1_084362f4(char *, char *, int *, char *) __asm__("FUN_08431ca4");
int f2_084362f4(char *, char *, int *, int, int) __asm__("FUN_08431dc0");

struct S084362f4 {
    char m_0;
    char pad[3];
    char *m_4;
    char pad2[16];
    char *m_24;
};

int f084362f4(S084362f4 *self, char *a, int *key, int x, int s) __asm__("FUN_084362f4");
int f084362f4(S084362f4 *self, char *a, int *key, int x, int s)
{
    int ret = 1;
    CHBTrace t(&ti084362f4);
    if (self->m_24) {
        if (!flag084362f4) {
            if (self->m_4) {
                if (self->m_4 == a) {
                    ret = f2_084362f4(self->m_24, a, key, x, s) ? 0 : 5;
                } else {
                    ret = 6;
                    t.error(fmt1_084362f4);
                    if (a)
                        t.error(fmt2_084362f4, (unsigned char)a[4], (unsigned char)self->m_0);
                }
            } else {
                ret = 6;
                t.error(fmt3_084362f4);
            }
        } else if (a) {
            char c = 0;
            int k = 7;
            if (f1_084362f4(self->m_24, a, &k, &c)) {
                ret = f2_084362f4(self->m_24, a, key, x, s) ? 0 : 5;
            } else
                ret = 2;
        } else
            t.error(fmt4_084362f4);
    } else
        t.error(fmt5_084362f4);
    return ret;
}
