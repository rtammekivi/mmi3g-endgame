/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

int g080a5164(void *, const unsigned long long *a, const unsigned long long *b) __asm__("FUN_080a5164");
int g080a5164(void *, const unsigned long long *a, const unsigned long long *b)
{
    if (*a > *b)
        return -1;
    return *b > *a;
}

int g080a5208(void *, const unsigned long long *a, const unsigned long long *b) __asm__("FUN_080a5208");
int g080a5208(void *, const unsigned long long *a, const unsigned long long *b)
{
    if (*a > *b)
        return -1;
    return *b > *a;
}

int g080ac68c(void *, const unsigned long long *a, const unsigned long long *b) __asm__("FUN_080ac68c");
int g080ac68c(void *, const unsigned long long *a, const unsigned long long *b)
{
    if (*a > *b)
        return -1;
    return *b > *a;
}
