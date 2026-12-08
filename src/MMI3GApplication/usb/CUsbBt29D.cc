/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const char litA089c0320[] __asm__("s_09d08b84");
extern const char litB089c0320[] __asm__("s_09d08b74");
extern const char litC089c0320[] __asm__("s_09d08b1c");
extern char ctx089c0320[] __asm__("d_0971bfa0");
void fmt089c0320(const char *a, const char *b, CHBString *s) __asm__("FUN_0807c09c");
char *get089c0320(char *ctx) __asm__("FUN_089bdbdc");
int use089c0320(char *o, const char *a, CHBString *s) __asm__("FUN_089bdd40");
void done089c0320(char *o) __asm__("FUN_089bdc50");
int f089c0320() __asm__("FUN_089c0320");

int f089c0320()
{
    CHBString s;
    fmt089c0320(litA089c0320, litB089c0320, &s);
    char *o = get089c0320(ctx089c0320);
    use089c0320(o, litC089c0320, &s);
    done089c0320(o);
    return 0;
}

extern const char litA089c0390[] __asm__("s_09d08b58");
extern const char litB089c0390[] __asm__("s_09d08b48");
void fmt089c0390(const char *a, const char *b, int *x) __asm__("FUN_0807c07c");
int use089c0390(char *o, const char *a, int on) __asm__("FUN_089bdda4");
int f089c0390() __asm__("FUN_089c0390");

int f089c0390()
{
    int x = 0;
    fmt089c0390(litA089c0390, litB089c0390, &x);
    char *o = get089c0320(ctx089c0320);
    use089c0390(o, litC089c0320, x != 0);
    done089c0320(o);
    return 0;
}
