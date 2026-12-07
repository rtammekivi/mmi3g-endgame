/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct KeyList22D {
    int m_count;
};
int *keyAt22D(KeyList22D *l, int i) __asm__("FUN_080a0610");
int *stAt22D(void *l, int i) __asm__("FUN_084ab284");
extern const CHBTraceInfo trace0897e548 __asm__("d_09d06080");

int f0897e548(char *self, const int *key) __asm__("FUN_0897e548");
int f0897e548(char *self, const int *key)
{
    CHBTrace trace(&trace0897e548);
    char *o = *(char **)(*(char **)(self + 0x4e4) + 20);
    char *base = o + 0x9c;
    for (int i = 0; i < ((KeyList22D *)base)->m_count; i++) {
        if (*keyAt22D((KeyList22D *)base, i) == *key) {
            if (*keyAt22D((KeyList22D *)(base + 96), i) == 1 && *stAt22D(base + 16, i) != 0)
                return 1;
            return 0;
        }
    }
    return 0;
}
