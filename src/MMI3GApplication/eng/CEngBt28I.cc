/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void prep08900cdc(char *, int *) __asm__("FUN_08900b64");
int step08900cdc(char *) __asm__("FUN_0890097c");
void fail08900cdc(int, const char *, const char *) __asm__("FUN_0807eea8");
int log08900cdc(const char *, const char *) __asm__("FUN_085d0b34");
int ev08900cdc(const char *) __asm__("FUN_085d0d00");
int fmt08900cdc(char *, int, const char *, const char *, const char *) __asm__("FUN_080492f0");
int out08900cdc(char *) __asm__("FUN_085d08d4");

extern const CHBTraceInfo i08900cdc __asm__("d_09d03278");
extern const char m1_08900cdc[] __asm__("s_096bb634");
extern const char f_08900cdc[] __asm__("s_096ba378");
extern const char a_08900cdc[] __asm__("s_096bb664");
extern const char l1_08900cdc[] __asm__("s_096ba3f0");
extern const char l2_08900cdc[] __asm__("s_096bb1a0");
extern const char FUN_08900cdc[] __asm__("s_096bb684");
extern const char f2_08900cdc[] __asm__("s_096bb6a0");
extern const char a2_08900cdc[] __asm__("s_096bb6ac");
extern const char l3_08900cdc[] __asm__("s_096bb6c0");
extern const char l4_08900cdc[] __asm__("s_096bb6e0");

void f08900cdc(char *self) __asm__("FUN_08900cdc");
void f08900cdc(char *self)
{
    CHBTrace t(&i08900cdc);
    char *s1 = *(char **)(self + 20) + 108;
    __asm__("" : "+r"(s1));
    if (*(int *)s1) {
        char buf[100];
        int x = 0;
        prep08900cdc(self, &x);
        if (!step08900cdc(self)) {
            t.error(m1_08900cdc);
        } else {
            char *s2 = *(char **)(self + 20) + 108;
            __asm__("" : "+r"(s2));
            if (*(int *)s2)
                fail08900cdc(951, f_08900cdc, a_08900cdc);
            else
                log08900cdc(l1_08900cdc, l2_08900cdc);
        }
        ev08900cdc(FUN_08900cdc);
        fmt08900cdc(buf, 100, f2_08900cdc, a2_08900cdc, FUN_08900cdc);
        out08900cdc(buf);
        log08900cdc(l3_08900cdc, l4_08900cdc);
    }
}
