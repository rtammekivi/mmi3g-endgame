/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
struct StrA {
    char *p;
    StrA &operator=(const StrA &s) __asm__("FUN_080641d0");
};
struct S08f6c7f4 {
    int m0, m4;
    char c8, c9, c10;
    StrA s12, s16, s20, s24;
};
void init08f6c7f4(S08f6c7f4 *t, const int &a, const int &b, const char &c, const char &d, const char &e, const StrA &s1, const StrA &s2, const StrA &s3, const StrA &s4) __asm__("FUN_08f6c7f4");
void init08f6c7f4(S08f6c7f4 *t, const int &a, const int &b, const char &c, const char &d, const char &e, const StrA &s1, const StrA &s2, const StrA &s3, const StrA &s4)
{
    t->m0 = a;
    t->m4 = b;
    t->c8 = c;
    t->c9 = d;
    t->c10 = e;
    t->s12 = s1;
    t->s16 = s2;
    t->s20 = s3;
    t->s24 = s4;
}

