/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 */
#include "CHBString.h"
void operator delete(void *);
extern char vt08530910[] __asm__("d_09550aec");
void f085339b8(char *) __asm__("FUN_085339b8");
void f08539974(char *) __asm__("FUN_08539974");
void f085398ec(char *) __asm__("FUN_085398ec");
void f0853a444(char *) __asm__("FUN_0853a444");
void g08530910(char *s) __asm__("FUN_08530910");
void g08530910(char *s)
{
    char *b = s + 0x23c;
    char *p = *(char **)(b + 20);
    *(char **)s = vt08530910;
    if (p) {
        f085339b8(p);
        operator delete(p);
    }
    *(int *)(b + 20) = 0;
    f08539974(s + 0x238);
    f085398ec(s + 0x22c);
    f0853a444(s);
}
