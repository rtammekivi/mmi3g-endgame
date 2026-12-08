/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace0897b514 __asm__("d_09d05ff4");
extern const char s1_0897b514[] __asm__("s_096f3b24");
extern const char s2_0897b514[] __asm__("s_096f3b28");
extern const char s3_0897b514[] __asm__("s_096f3b50");
extern const char s4_0897b514[] __asm__("s_096f3b7c");
extern const char s5_0897b514[] __asm__("s_096f3bb4");
extern const char s6_0897b514[] __asm__("s_096f3be0");
extern const char s7_0897b514[] __asm__("s_096f3c2c");
extern const char s8_0897b514[] __asm__("s_096f3c44");
extern const char s9_0897b514[] __asm__("s_096f3c7c");
extern const char s10_0897b514[] __asm__("s_096f3cac");

struct Msg44D {
    int pad[6];
    int type;
    int code;
};

typedef void (*Vc44D)(void *, int *);

int find44D(void *o, const CHBString &s) __asm__("FUN_0813706c");
void start44D(void *t, int ms, int once) __asm__("FUN_08094afc");
void sync44D(void *o) __asm__("FUN_0897af0c");

void f0897b514(char *self, Msg44D *m) __asm__("FUN_0897b514");
void f0897b514(char *self, Msg44D *m)
{
    CHBTrace trace(&trace0897b514);
    int code = m->code;
    switch (m->type) {
    case 0x205: {
        if (code == 1)
            goto ok;
        if (code == 0x80000004) {
        ok:
            int r;
            {
                char *o = self + 0x108;
                CHBString s(s1_0897b514);
                r = find44D(o, s);
            }
            if (r) {
                char *t = self + 0x114;
                int nz = *(int *)(t + 12) != 0;
                if (!nz) {
                    trace.info(s2_0897b514);
                    start44D(t, 3000, 1);
                } else {
                    trace.info(s3_0897b514);
                }
            } else {
                trace.info(s4_0897b514);
            }
        } else {
            trace.info(s5_0897b514, code);
        }
        break;
    }
    case 0x201:
    case 0x204:
        trace.error(s6_0897b514, code);
        break;
    case 0x200: {
        if (code == 0x80000004) {
            int k = 0xfc;
            char *q = *(char **)(self + k);
            __asm__("" : "+r"(k));
            k -= 4;
            int r = *(int *)(q + k);
            *(CHBString *)(self + 0x108) = s1_0897b514;
            sync44D(self);
            int a;
            int b;
            int c;
            switch (r) {
            case 0:
                a = r;
                ((Vc44D) * (int *)(*(char **)self + 36))(self, &a);
                break;
            case 8:
                {
                    char *vp = *(char **)self;
                    b = 2;
                    ((Vc44D) * (int *)(vp + 36))(self, &b);
                }
                break;
            default: {
                trace.info(s7_0897b514, r);
                char *vp2 = *(char **)self;
                c = 1;
                ((Vc44D) * (int *)(vp2 + 36))(self, &c);
                break;
            }
            }
            trace.info(s8_0897b514, r);
        } else {
            trace.info(s9_0897b514, code);
        }
        break;
    }
    default:
        trace.info(s10_0897b514);
        break;
    }
}
