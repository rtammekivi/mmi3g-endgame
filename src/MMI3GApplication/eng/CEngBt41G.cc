/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i08926738 __asm__("d_09d04408");
extern const char sA08926738[] __asm__("s_096d1f00");
extern const char sB08926738[] __asm__("s_096d1f3c");
extern const char sC08926738[] __asm__("s_096d1f50");
extern const char sD08926738[] __asm__("s_096d1f90");
extern const char sE08926738[] __asm__("s_096d1fa8");
extern long long gA08926738 __asm__("d_096d1fc8");
extern long long gB08926738 __asm__("d_096d1fd0");
void ctor08926738(char *, char *) __asm__("FUN_0847d218");
void dtor08926738(char *) __asm__("FUN_08429a0c");
void f1_08926738(char *, char *, char *) __asm__("FUN_08921e70");
void f2_08926738(int, unsigned, char *) __asm__("FUN_0847dcac");
void f3_08926738(char *, char *, char *) __asm__("FUN_08926644");
void f4_08926738(char *, char *, char *) __asm__("FUN_089266dc");
void f5_08926738(int, char *, const char &) __asm__("FUN_0847deac");
void f6_08926738(char *, long long *) __asm__("FUN_089535f0");

void f08926738(char *self, long long *key) __asm__("FUN_08926738");
void f08926738(char *self, long long *key)
{
    int *sp = (int *)self;
    CHBTrace t(&i08926738);
    t.info(sA08926738, *key);
    switch (*key) {
    case 0x170000:
    case 0x170001:
    case 0x170002:
    case 0x170003:
    case 0x170004: {
        t.info(sB08926738);
        char tmp[16];
        int *cc = (int *)(*(char **)(self + 116) + 64);
        *(int *)(self + 60) = cc[15];
        ctor08926738(tmp, (char *)(cc + 10));
        if (*(int *)(self + 60) != 2) {
            t.info(sC08926738, *key);
            *(long long *)(self + 68) = ((long long)*(int *)(self + 116) << 32) + gA08926738;
            *(long long *)(self + 48) = *key;
            *(int *)(self + 56) = 0;
            f1_08926738(self + 8, self + 68, self + 48);
            f2_08926738(*(int *)(self + 116), 0xc0000001, self + 100);
            dtor08926738(tmp);
            return;
        }
        if (*key == 0x170004) {
            sp[16] = 0;
            f3_08926738(self, tmp, self + 76);
            t.info(sD08926738, sp[19]);
            dtor08926738(tmp);
            break;
        }
        char loc0;
        char *lp = &loc0;
        *lp = 0;
        f4_08926738(self, tmp, lp);
        t.info(sE08926738, (unsigned char)*lp, 1);
        if ((*key == 0x170000 && *lp == 3) || (*key == 0x170001 && *lp == 2) || (*key == 0x170002 && *lp == 11)) {
            *(long long *)(self + 68) = ((long long)*(int *)(self + 116) << 32) + gB08926738;
            *(long long *)(self + 48) = *key;
            *(int *)(self + 56) = 0;
            f1_08926738(self + 8, self + 68, self + 48);
            f2_08926738(*(int *)(self + 116), 0x80000003, self + 100);
            f5_08926738(*(int *)(self + 116), lp, 1);
            dtor08926738(tmp);
            return;
        } else if (*key == 0x170003 && *lp == 4) {
            sp[16] = 0;
            sp[19] = 1;
            dtor08926738(tmp);
        } else {
            sp[16] = 0;
            sp[19] = 0;
            dtor08926738(tmp);
        }
        break;
    }
    default:
        sp[16] = 2;
        break;
    }
    f6_08926738(self, key);
}
