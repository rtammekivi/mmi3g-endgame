/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern const char msg0898d318[] __asm__("s_096fe98c");
extern const char dat0898d318[] __asm__("d_09a6b4c0");
extern const unsigned char bA0898d318 __asm__("s_096f886e");
extern const unsigned char bB0898d318 __asm__("s_096f886d");

struct R44B {
    int id;
    char a;
    char b;
    char c;
};

struct P44B {
    int a;
    int b;
};

void str44B(void *s, const char *c) __asm__("FUN_08078040");
void cp44B(void *s, const char *c) __asm__("FUN_08078b38");
void lA44B(void *l, int n) __asm__("FUN_0898cdf8");
void lB44B(void *l, int n) __asm__("FUN_0898ce74");
void add44B(void *l, R44B *r) __asm__("FUN_0898d2fc");

void f0898d318(char *self) __asm__("FUN_0898d318");
void f0898d318(char *self)
{
    R44B r1;
    R44B r2;
    R44B r3;
    R44B r4;
    R44B r5;
    str44B(self, msg0898d318);
    cp44B(self + 4, dat0898d318);
    *(int *)(self + 8) = 500;
    P44B *p = (P44B *)(self + 12);
    int n = 6;
    do {
        p->a = -2;
        p->b = -2;
        p++;
    } while (--n != -1);
    void *la = self + 68;
    lA44B(la, 4);
    register char one __asm__("r10") = 1;
    lB44B(self + 88, 1);
    register char eighty __asm__("r11") = 80;
    r1.id = 44;
    r1.a = one;
    r1.b = eighty;
    r1.c = bA0898d318;
    add44B(la, &r1);
    unsigned char v = bB0898d318;
    r2.id = 46;
    r2.a = one;
    r2.b = eighty;
    r2.c = v;
    add44B(la, &r2);
    r3.id = 38;
    r3.a = one;
    r3.b = eighty;
    r3.c = v;
    add44B(la, &r3);
    r4.id = 66;
    r4.a = one;
    r4.b = eighty;
    r4.c = v;
    add44B(la, &r4);
    r5.id = 69;
    r5.a = one;
    r5.b = eighty;
    r5.c = v;
    add44B(la, &r5);
}
