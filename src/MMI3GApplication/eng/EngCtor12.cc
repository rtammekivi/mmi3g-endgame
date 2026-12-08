/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
#include "CHBClientBase.h"

extern char vt08920230[] __asm__("d_096ce634");
extern char vt08920230b[] __asm__("d_096ce670");
extern const char s08920230[] __asm__("s_096ce67c");
extern const char s08920230b[] __asm__("s_096ce698");
void base08920230(char *) __asm__("FUN_08953b10");
void sub08920230(char *) __asm__("FUN_086c3d20");
int open08920230(const char *) __asm__("FUN_086c2c58");
void init08920230(char *) __asm__("FUN_089201f0");

void f08920230(char *self) __asm__("FUN_08920230");
void f08920230(char *self)
{
    base08920230(self);
    char *sub = self + 100;
    sub08920230(sub);
    *(char **)self = vt08920230;
    *(char **)sub = vt08920230b;
    char *b = self + 64;
    int h = open08920230(s08920230);
    *(int *)(b + 56) = -1;
    *(int *)(b + 52) = h;
    *(int *)(b + 60) = 0;
    if (!h)
        hbAssertFailed(47, s08920230b);
    init08920230(self);
}
