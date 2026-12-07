/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBString.h"

void a08630590(char *s) __asm__("FUN_08630590");
char *g08681224() __asm__("FUN_08681224");
char *h08676d34(char *p) __asm__("FUN_08676d34");
void i086443cc(char *p, int v, const CHBString &s) __asm__("FUN_086443cc");
char j08644284(char *p) __asm__("FUN_08644284");
CHBString k086441ec(char *p) __asm__("FUN_086441ec");
void l0862fadc(char *s, char *c, const CHBString &str) __asm__("FUN_0862fadc");
void f0860a888(char *self, unsigned char *v) __asm__("FUN_0860a888");

extern const char s0860a888[] __asm__("s_095a5a54");

void f0860a888(char *self, unsigned char *v)
{
    char *s = self + 40;
    a08630590(s);
    char *p = h08676d34(g08681224());
    i086443cc(p, *v, CHBString(s0860a888));
    char c = j08644284(p);
    CHBString r = k086441ec(p);
    l0862fadc(s, &c, r);
}
