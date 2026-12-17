/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
int cmpStr(const char *a, const char *b) __asm__("FUN_0806d7e8");
int eq09077900(const char *a, const char *b) __asm__("FUN_09077900");
int eq09077900(const char *a, const char *b)
{
    int r = 0;
    if (*(const long long *)(a + 0) == *(const long long *)(b + 0) && cmpStr(a + 8, b + 8) && cmpStr(a + 12, b + 12) &&
        *(const int *)(a + 16) == *(const int *)(b + 16) && *(const int *)(a + 20) == *(const int *)(b + 20) &&
        *(const int *)(a + 24) == *(const int *)(b + 24))
        r = 1;
    return r;
}

struct Str {
    char *p;
    Str &operator=(const Str &s) __asm__("FUN_08078b38");
};
struct Base09076310 {
    char pad[16];
    void assign(const Base09076310 &o) __asm__("FUN_09075d30");
};
struct S09076310 : Base09076310 {
    int m16;
    short m20;
    int m24;
    short m28;
    Str m32, m36, m40;
    char m44;
    void assign(const S09076310 &o) __asm__("FUN_09076310");
};
void S09076310::assign(const S09076310 &o)
{
    Base09076310::assign(o);
    m16 = o.m16;
    m20 = o.m20;
    m24 = o.m24;
    m28 = o.m28;
    m32 = o.m32;
    m36 = o.m36;
    m40 = o.m40;
    m44 = o.m44;
}

struct StrA {
    char *p;
    StrA &operator=(const StrA &s) __asm__("FUN_080641d0");
};
struct StrB {
    char *p;
    StrB &operator=(const StrB &s) __asm__("FUN_08086194");
};
struct S09073dfc {
    unsigned char m0;
    int m4;
    StrA m8, m12, m16, m20, m24, m28, m32, m36, m40;
    StrB m44;
    void set(const StrA &a8, const int &a4, const StrA &a12, const StrA &a16, const StrA &a20, const StrA &a24,
             const StrA &a28, const unsigned char &a0, const StrA &a32, const StrA &a36, const StrA &a40,
             const StrB &a44) __asm__("FUN_09073dfc");
};
void S09073dfc::set(const StrA &a8, const int &a4, const StrA &a12, const StrA &a16, const StrA &a20, const StrA &a24,
                    const StrA &a28, const unsigned char &a0, const StrA &a32, const StrA &a36, const StrA &a40,
                    const StrB &a44)
{
    m4 = a4;
    m0 = a0;
    m8 = a8;
    m12 = a12;
    m16 = a16;
    m20 = a20;
    m24 = a24;
    m28 = a28;
    m32 = a32;
    m36 = a36;
    m40 = a40;
    m44 = a44;
}
