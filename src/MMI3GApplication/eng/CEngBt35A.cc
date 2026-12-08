/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo i08919e14 __asm__("d_09d03ee0");
extern const char sA08919e14[] __asm__("s_096ca790");
extern const char sB08919e14[] __asm__("s_096ca7c8");
extern const char sC08919e14[] __asm__("s_096ca7d4");
extern const char sD08919e14[] __asm__("s_096ca7f0");
extern const char sE08919e14[] __asm__("s_096ca800");
extern const char sF08919e14[] __asm__("s_096ca810");
extern const char sG08919e14[] __asm__("s_096ca814");
extern const char sH08919e14[] __asm__("s_096ca824");
extern const char sI08919e14[] __asm__("s_096ca82c");
extern const char sJ08919e14[] __asm__("s_096ca87c");
extern const char sK08919e14[] __asm__("s_096ca890");
char *g08919e14(char *) __asm__("FUN_08754e04");
int h08919e14(int, int) __asm__("FUN_08c5ae20");

void f08919e14(char *self, long long *a) __asm__("FUN_08919e14");
void f08919e14(char *self, long long *a)
{
    CHBTrace t(&i08919e14);
    t.info(sA08919e14, *a);
    CHBString s(sB08919e14);
    if (*a == 1) {
        t.info(sC08919e14);
        char *q1 = *(char **)(self + 60);
        register int k1 __asm__("r0") = 0xbc;
        if (*(int *)(q1 + k1) == 2) {
            t.info(sD08919e14);
            char *q2 = *(char **)(self + 60);
            register int k2 __asm__("r0") = 0x80;
            if (*(int *)(q2 + k2)) {
                t.info(sE08919e14);
                s = sF08919e14;
                char *p = *(char **)(self + 52);
                char *vt = *(char **)p;
                int l12 = 3;
                int l8 = 6;
                (*(void (**)(char *, int *, long long *, CHBString *, int *))(vt + 64 + 44))(p, &l12, a, &s, &l8);
            } else if (*(int *)(self + 64 + 4)) {
                t.info(sG08919e14);
                unsigned char *b = (unsigned char *)(self + 65);
                if (!*b) {
                    t.info(sH08919e14);
                    h08919e14((int)g08919e14(*(char **)(self + 56)), 1);
                }
                *b |= 4;
            } else {
                t.warning(sI08919e14);
                char *p = *(char **)(self + 52);
                char *vt = *(char **)p;
                int l20 = 3;
                int l16 = 6;
                (*(void (**)(char *, int *, long long *, CHBString *, int *))(vt + 64 + 44))(p, &l20, a, &s, &l16);
            }
        } else {
            t.info(sJ08919e14);
            char *p = *(char **)(self + 52);
            char *vt = *(char **)p;
            int l28 = 3;
            int l24 = 4;
            (*(void (**)(char *, int *, long long *, CHBString *, int *))(vt + 64 + 44))(p, &l28, a, &s, &l24);
        }
    } else {
        t.info(sK08919e14);
        char *p = *(char **)(self + 52);
        char *vt = *(char **)p;
        int l36 = 3;
        int l32 = 2;
        (*(void (**)(char *, int *, long long *, CHBString *, int *))(vt + 64 + 44))(p, &l36, a, &s, &l32);
    }
}
