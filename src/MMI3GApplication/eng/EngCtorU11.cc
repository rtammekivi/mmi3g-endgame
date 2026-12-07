/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBClientBase.h"
#include "CHBTrace.h"

extern char vt08926344[] __asm__("d_096d1dc4");
extern char vt08926344b[] __asm__("d_096d1dfc");
extern const char sA08926344[] __asm__("s_096d1e08");
extern const char sB08926344[] __asm__("s_096d1e20");
extern const char sC08926344[] __asm__("s_096d1e3c");
extern const char sD08926344[] __asm__("s_096d1e94");
extern const CHBTraceInfo i08926344 __asm__("d_09d043fc");
void base08926344(char *) __asm__("FUN_08953b10");
void sub08926344(char *) __asm__("FUN_0847e948");
char *openA08926344(const char *) __asm__("FUN_0847dc20");
char *openB08926344(const char *) __asm__("FUN_088d2b08");

void f08926344(char *self) __asm__("FUN_08926344");
void f08926344(char *self)
{
    base08926344(self);
    char *sub = self + 100;
    sub08926344(sub);
    *(char **)self = vt08926344;
    char *b = self + 64;
    *(char **)sub = vt08926344b;
    *(char **)(b + 52) = openA08926344(sA08926344);
    *(char **)(b + 56) = openB08926344(sB08926344);
    CHBTrace t(&i08926344);
    if (*(char **)(b + 52) == 0)
        t.error(sC08926344);
    if (*(char **)(b + 52) == 0)
        hbAssertFailed(67, sD08926344);
}
