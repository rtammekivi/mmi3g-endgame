/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

typedef void (*Send3)(char *, int *, int *, char *, int *);

extern const CHBTraceInfo i08923d44 __asm__("d_09d04354");
extern const char m1_08923d44[] __asm__("s_096d0bf0");
extern const char m2_08923d44[] __asm__("s_096d0c6c");
extern const char m3_08923d44[] __asm__("s_096d0c70");
extern const char m4_08923d44[] __asm__("s_096d0cd4");
extern const char m5_08923d44[] __asm__("s_096d0d50");
extern const char m6_08923d44[] __asm__("s_096d0db0");
extern const char m7_08923d44[] __asm__("s_096d0dc0");
extern const char m8_08923d44[] __asm__("s_096d0dd0");
extern const char m9_08923d44[] __asm__("s_096d0de4");
extern const char m10_08923d44[] __asm__("s_096d0e00");
extern const char m11_08923d44[] __asm__("s_096d0e10");
extern const char m12_08923d44[] __asm__("s_096d0e24");
void copy_08923d44(char *, char *) __asm__("FUN_085f75a8");
void dtor_08923d44(char *) __asm__("FUN_085f75d0");
void dctor_08923d44(char *) __asm__("FUN_0835cd10");
void ddtor_08923d44(char *) __asm__("FUN_0835cd58");
void app_08923d44(char *, char *) __asm__("FUN_09079160");
void set_08923d44(char *, const char *) __asm__("FUN_090790dc");
void sc_08923d44(int *, const char *) __asm__("FUN_08078040");
void sd_08923d44(int *) __asm__("FUN_08077774");

void f08923d44(char *self, char *ev) __asm__("FUN_08923d44");
void f08923d44(char *self, char *ev)
{
    CHBTrace t(&i08923d44);
    char Lb[92];
    int e1, f1, e2, f2, e3, f3, e4, f4;
    if (*(int *)(ev + 28) == 0x80000003) {
        {
        if (*(long long *)(self + 120) == 0x190000 || *(long long *)(self + 120) == 0x190001) {
            char *p = *(char **)(self + 116);
            *(int *)(self + 60) = *(int *)(p + 160);
            copy_08923d44(Lb, p + 284);
            if (*(int *)(self + 60) != 2) {
                t.info(m1_08923d44, *(long long *)(self + 120));
                char *o = *(char **)(self + 4);
                char *vp = *(char **)o;
                f1 = 1;
                ((Send3)(*(int *)(vp + 64 + 44)))(o, &f1, (int *)(self + 120), (sc_08923d44((int *)(Lb + 44), m2_08923d44), e1 = 4, (char *)(Lb + 44)), &e1);
                sd_08923d44((int *)(Lb + 44));
            } else {
                if (t.isEnabled(64))
                    t.debug(m3_08923d44, *(long long *)(self + 120), *(int *)(Lb + 32) + 17);
                char *o = *(char **)(self + 4);
                register char *vp __asm__("r3") = *(char **)o;
                f2 = 1;
                e2 = 0;
                ((Send3)(*(int *)(vp + 64 + 44)))(o, &f2, (int *)(self + 120), Lb + 32, &e2);
            }
            *(long long *)(self + 120) = 0;
            dtor_08923d44(Lb);
        } else if (*(long long *)(self + 120) == 0x190002 || *(long long *)(self + 120) == 0x190003) {
            dctor_08923d44(Lb);
            char *p = *(char **)(self + 116);
            *(int *)(self + 60) = *(int *)(p + 160);
            copy_08923d44((Lb + 48), p + 284);
            if (*(int *)(self + 60) != 2) {
                t.info(m4_08923d44, *(long long *)(self + 120));
                char *o = *(char **)(self + 4);
                register char *vp __asm__("r3") = *(char **)o;
                f3 = 1;
                e3 = 4;
                ((Send3)(*(int *)(vp + 64 + 36)))(o, &f3, (int *)(self + 120), Lb, &e3);
            } else {
                t.info(m5_08923d44, *(long long *)(self + 120));
                app_08923d44(Lb, (Lb + 48) + 20);
                switch (*(int *)(Lb + 48)) {
                case 0x1b9:
                    set_08923d44(Lb, m6_08923d44);
                    break;
                case 0x1ba:
                    set_08923d44(Lb, m7_08923d44);
                    break;
                case 0x1bb:
                    set_08923d44(Lb, m8_08923d44);
                    break;
                case 0x1bc:
                    set_08923d44(Lb, m9_08923d44);
                    break;
                case 0x1bd:
                    set_08923d44(Lb, m10_08923d44);
                    break;
                default:
                    set_08923d44(Lb, m11_08923d44);
                }
                app_08923d44(Lb, (Lb + 48) + 24);
                app_08923d44(Lb, (Lb + 48) + 28);
                app_08923d44(Lb, (Lb + 48) + 32);
                char *o = *(char **)(self + 4);
                register char *vp __asm__("r3") = *(char **)o;
                f4 = 1;
                e4 = 0;
                ((Send3)(*(int *)(vp + 64 + 36)))(o, &f4, (int *)(self + 120), Lb, &e4);
            }
            *(long long *)(self + 120) = 0;
            dtor_08923d44((Lb + 48));
            ddtor_08923d44(Lb);
        }
        }
    } else {
        if (t.isEnabled(64))
            t.debug(m12_08923d44, *(int *)(ev + 28));
    }
}
