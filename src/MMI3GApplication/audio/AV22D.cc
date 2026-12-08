/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
struct StrB {
    char *p;
    StrB &operator=(const StrB &s) __asm__("FUN_08444368");
};
struct StrA {
    char *p;
    StrA &operator=(const StrA &s) __asm__("FUN_080641d0");
};
void base0907603c(void *t, int a, int b, int c, int d) __asm__("FUN_0907603c");
void base090763fc(void *t, int a, int b) __asm__("FUN_090763fc");

struct S09076c64 {
    char pad[16];
    int m16;
    StrB s20;
};
void init09076c64(S09076c64 *t, int a, int b, int d, unsigned short e, int f, const StrB &g) __asm__("FUN_09076c64");
void init09076c64(S09076c64 *t, int a, int b, int d, unsigned short e, int f, const StrB &g)
{
    base0907603c(t, a, b, e, f);
    t->m16 = d;
    t->s20 = g;
}
