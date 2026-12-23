/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop  */
#include "CHBTrace.h"
void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_0805b3fc");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_0805b40c");

extern const CHBTraceInfo trace08075bfc __asm__("d_08080600");
extern const char name08075bfc[] __asm__("s_080769c4");
void staticInit08075bfc(int initialize, int priority) __asm__("FUN_0804e224");

void staticInit08075bfc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08075bfc, name08075bfc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08075bfc);
}

extern const CHBTraceInfo trace080761d4 __asm__("d_0808060c");
extern const char name080761d4[];

void staticInit080761d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace080761d4, name080761d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace080761d4);
}
