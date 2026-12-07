/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo t09cde7c8 __asm__("d_09cde7c8");
extern const char m09539f20[] __asm__("s_09539f20");
extern char cfg[] __asm__("d_09cde604");
extern char key1[] __asm__("d_09cde5f4");
extern char key2[] __asm__("d_09cde5e4");
extern void *gA __asm__("d_09a37944");
extern void *gB __asm__("d_09cde7d4");

extern "C" {
void G807c07c(char *, char *, int *) __asm__("FUN_0807c07c");
void G807c09c(char *, char *, CHBString *) __asm__("FUN_0807c09c");
int G84d7dd4(void *, void *, int *, CHBString *) __asm__("FUN_084d7dd4");
}

int FUN_084c2888() __asm__("FUN_084c2888");
int FUN_084c2888()
{
    CHBTrace trace(&t09cde7c8);
    int v = -1;
    CHBString s;
    int flag = 0;
    G807c07c(cfg, key1, &v);
    G807c09c(cfg, key2, &s);
    if (v == 1)
        flag = v;
    else
        flag = 0;
    if (gA && gB)
        G84d7dd4(gA, gB, &flag, &s);
    else
        trace.info(m09539f20);
    return 0;
}
