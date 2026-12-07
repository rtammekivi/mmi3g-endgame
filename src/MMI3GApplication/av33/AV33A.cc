/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08432ac0 __asm__("d_09cdbf90");
extern const char fmt08432ac0[] __asm__("s_09515e94");
int f1_08432ac0(char *, char *, int *, char *) __asm__("FUN_08431ca4");
int f2_08432ac0(char *, char *, int *, unsigned char, int) __asm__("FUN_08432420");
void f3_08432ac0(char *) __asm__("FUN_08435340");
const char *nm08432ac0(int *) __asm__("FUN_08426b00");

int f08432ac0(char *self, char *a, int *key, int x) __asm__("FUN_08432ac0");
int f08432ac0(char *self, char *a, int *key, int x)
{
    int ok = 0;
    CHBTrace t(&ti08432ac0);
    char b = 0;
    ok = f1_08432ac0(self, a, key, &b);
    if (!ok) {
        if (*key == 8)
            f3_08432ac0(a);
    } else {
        ok = f2_08432ac0(self, a, key, b, x);
        if (ok)
            goto next;
    }
    t.warning(fmt08432ac0, nm08432ac0(key));
next:
    if (*key == 4) {
        int k1 = 6;
        ok = f1_08432ac0(self, a, &k1, &b);
        if (ok) {
            int k2 = 6;
            ok = f2_08432ac0(self, a, &k2, b, x);
            if (!ok)
                goto w;
        } else {
        w:
            int k3;
            k3 = 6;
            t.warning(fmt08432ac0, nm08432ac0(&k3));
        }
    }
    return ok;
}

extern const CHBTraceInfo ti08431ca4 __asm__("d_09cdbf90");
extern const char fmt1_08431ca4[] __asm__("s_0951549c");
extern const char fmt2_08431ca4[] __asm__("s_095154e4");
extern const char fmt3_08431ca4[] __asm__("s_09515554");
const char *nm08431ca4(int *) __asm__("FUN_08426b00");
int f1_08431ca4(char *, unsigned char, unsigned char, int *) __asm__("FUN_08431994");
char *f2_08431ca4(char *, int) __asm__("FUN_08085ef4");
int f3_08431ca4(unsigned char, unsigned char) __asm__("FUN_0842700c");
int f4_08431ca4(int *, unsigned char) __asm__("FUN_084271bc");

int f08431ca4(char *self, char *a, int *key, char *out) __asm__("FUN_08431ca4");
int f08431ca4(char *self, char *a, int *key, char *out)
{
    CHBTrace t(&ti08431ca4);
    t.info(fmt1_08431ca4, (unsigned char)a[4], (unsigned char)a[5], nm08431ca4(key));
    int ok = 0;
    int l = 0;
    if (f1_08431ca4(self, a[4], a[5], &l)) {
        unsigned char i = 0;
        do {
            if (f3_08431ca4(*f2_08431ca4(self + 24, l), i) != 255) {
                if (f4_08431ca4(key, i)) {
                    *out = i;
                    ok = 1;
                }
            }
            i++;
            if (i > 9)
                break;
        } while (!ok);
        if (!ok)
            t.info(fmt2_08431ca4, nm08431ca4(key));
    } else
        t.info(fmt3_08431ca4, (unsigned char)a[4], (unsigned char)a[5]);
    return ok;
}
