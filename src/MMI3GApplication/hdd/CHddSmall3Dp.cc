/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"
extern char vt08538284[] __asm__("d_09553308");
int f0853822c() __asm__("FUN_0853822c");
void b08538284(char *, int, int, int, int, char *, char *) __asm__("FUN_080936c8");
void g08538284(char *s, int a, int b) __asm__("FUN_08538284");
void g08538284(char *s, int a, int b)
{
    b08538284(s, a, b, 11, f0853822c(), s + 104, s + 108);
    *(char **)s = vt08538284;
}

