/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern char vt08983774[] __asm__("d_096f8878");
extern const CHBTraceInfo trace08983774 __asm__("d_09d06398");
void a08983774(char *p) __asm__("FUN_09218874");
void b08983774(char *p) __asm__("FUN_089836c8");
void del08983774(void *p) __asm__("FUN_0807e414");

void f08983774(char *p) __asm__("FUN_08983774");
void f08983774(char *p)
{
    *(char **)p = vt08983774;
    {
        CHBTrace trace(&trace08983774);
    }
    ((CHBString *)(p + 0x134))->~CHBString();
    a08983774(p + 16);
    b08983774(p + 4);
}

void f089837d8(char *p) __asm__("FUN_089837d8");
void f089837d8(char *p)
{
    *(char **)p = vt08983774;
    {
        CHBTrace trace(&trace08983774);
    }
    ((CHBString *)(p + 0x134))->~CHBString();
    a08983774(p + 16);
    b08983774(p + 4);
}

void f0898383c(char *p) __asm__("FUN_0898383c");
void f0898383c(char *p)
{
    *(char **)p = vt08983774;
    {
        CHBTrace trace(&trace08983774);
    }
    ((CHBString *)(p + 0x134))->~CHBString();
    a08983774(p + 16);
    b08983774(p + 4);
    del08983774(p);
}
