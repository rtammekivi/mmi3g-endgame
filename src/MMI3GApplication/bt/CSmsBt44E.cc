/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace0897b290 __asm__("d_09d0603c");
extern const char s1_0897b290[] __asm__("s_096f37d8");
extern const char s2_0897b290[] __asm__("s_096f3808");
extern const char s3_0897b290[] __asm__("s_096f3854");
extern const char s4_0897b290[] __asm__("s_096f388c");
extern const char s5_0897b290[] __asm__("s_096f38d0");
extern const char s6_0897b290[] __asm__("s_096f391c");
extern const char s7_0897b290[] __asm__("s_096f3970");
extern const char s8_0897b290[] __asm__("s_096f39c8");
extern const char s9_0897b290[] __asm__("s_096f39f0");
extern const char s10_0897b290[] __asm__("s_096f3a34");
extern const char file_0897b290[] __asm__("s_096f3484");
extern const char s11_0897b290[] __asm__("s_096f3a68");
extern const char s12_0897b290[] __asm__("s_096f3a8c");
extern const char s13_0897b290[] __asm__("s_096f3aac");
extern const char s14_0897b290[] __asm__("s_096f3adc");
extern const char s15_0897b290[] __asm__("s_096f3afc");

struct Msg44E {
    int pad[6];
    int type;
    int code;
};

typedef void (*Vc44E)(void *, void *);

void sync44E(void *o) __asm__("FUN_0897af0c");
void fail44E(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

void f0897b290(char *self, Msg44E *m) __asm__("FUN_0897b290");
void f0897b290(char *self, Msg44E *m)
{
    CHBTrace trace(&trace0897b290);
    unsigned type = m->type;
    unsigned code = m->code;
    trace.info(s1_0897b290, code, type);
    CHBString s;
    switch (type) {
    case 0x203:
        if (code == 0xc0000000) {
            int a3 = 0;
            *(int *)(self + 0x110) = a3;
            ((Vc44E) * (int *)(*(char **)self + 16))(self, &a3);
            trace.warning(s2_0897b290);
            sync44E(self);
        } else {
            trace.warning(s3_0897b290, code);
        }
        break;
    case 0x202:
        if (code == 0xc0000000) {
            int *ps = (int *)(*(char **)(self + 0xf8) + 100);
            register int st __asm__("r2") = *ps;
            int one = 1;
            int a0;
            int a1;
            int a2;
            int a2b;
            switch (st) {
            case 0:
                a0 = st;
                *(int *)(self + 0x110) = st;
                ((Vc44E) * (int *)(*(char **)self + 16))(self, &a0);
                trace.info(s4_0897b290);
                break;
            case 1:
                a1 = 0;
                *(int *)(self + 0x110) = a1;
                ((Vc44E) * (int *)(*(char **)self + 16))(self, &a1);
                trace.info(s5_0897b290);
                break;
            case 2: {
                char *q = self + 0xfc;
                int v = *(int *)(q + 16);
                *(int *)(q + 20) = one;
                if (v == 1) {
                    a2 = v;
                    ((Vc44E) * (int *)(*(char **)self + 16))(self, &a2);
                    trace.info(s6_0897b290);
                } else {
                    a2b = 0;
                    ((Vc44E) * (int *)(*(char **)self + 16))(self, &a2b);
                    trace.info(s7_0897b290);
                }
                break;
            }
            default:
                trace.info(s8_0897b290, st);
                break;
            }
            sync44E(self);
        } else {
            trace.info(s9_0897b290, code);
        }
        break;
    case 0x201:
    case 0x204:
    case 0x205:
        trace.error(s10_0897b290, code);
        fail44E(0x12c, file_0897b290, s11_0897b290);
        break;
    case 0x200:
        if (code == 0x80000000) {
            s = *(CHBString *)(*(char **)(self + 0xf8) + 112);
            if (trace.isEnabled(64))
                trace.debug(s12_0897b290, *(char **)&s + 17);
            ((Vc44E) * (int *)(*(char **)self + 32))(self, &s);
        } else {
            trace.error(s13_0897b290, code);
            fail44E(0x139, file_0897b290, s14_0897b290);
        }
        break;
    default:
        fail44E(0x13e, file_0897b290, s15_0897b290);
        break;
    }
}
