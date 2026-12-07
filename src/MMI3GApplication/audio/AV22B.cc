/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
struct StrA {
    char *p;
    StrA &operator=(const StrA &s) __asm__("FUN_080641d0");
};
struct S08360110 {
    int m0, m4, m8, m12, m16;
    StrA s20;
    char c24;
    int m28, m32, m36, m40, m44;
};
void init08360110(S08360110 *t, int a, int b, const StrA &c, unsigned char d, int e1, int e2, int e3, int e4, int e5, int e6, int e7) __asm__("FUN_08360110");
void init08360110(S08360110 *t, int a, int b, const StrA &c, unsigned char d, int e1, int e2, int e3, int e4, int e5, int e6, int e7)
{
    t->m0 = a;
    t->m4 = b;
    t->s20 = c;
    t->c24 = d;
    t->m28 = e1;
    t->m32 = e2;
    t->m36 = e3;
    t->m8 = e4;
    t->m12 = e5;
    t->m40 = e6;
    t->m44 = e7;
}
