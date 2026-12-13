/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct Str0907ae90 {
    Str0907ae90 &operator=(const Str0907ae90 &o) __asm__("FUN_080641d0");
    int m_0;
};
struct S0907ae90 {
    void set(unsigned char a, unsigned char b, unsigned char c, unsigned char d, unsigned char e, const Str0907ae90 &s) __asm__("FUN_0907ae90");
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    Str0907ae90 m_8;
};
void S0907ae90::set(unsigned char a, unsigned char b, unsigned char c, unsigned char d, unsigned char e, const Str0907ae90 &s)
{
    m_0 = a;
    m_1 = b;
    m_2 = c;
    m_3 = d;
    m_4 = e;
    m_8 = s;
}
struct Str0907a64c {
    Str0907a64c &operator=(const Str0907a64c &o) __asm__("FUN_080641d0");
    int m_0;
};
struct S0907a64c {
    void set(unsigned char a, unsigned char b, const Str0907a64c &s, const Str0907a64c &t, int c, unsigned char d) __asm__("FUN_0907a64c");
    unsigned char m_0;
    unsigned char m_1;
    Str0907a64c m_4;
    Str0907a64c m_8;
    int m_12;
    unsigned char m_16;
};
void S0907a64c::set(unsigned char a, unsigned char b, const Str0907a64c &s, const Str0907a64c &t, int c, unsigned char d)
{
    m_0 = a;
    m_1 = b;
    m_4 = s;
    m_8 = t;
    m_12 = c;
    m_16 = d;
}
struct B090761b8 {
    void set(int a, int b, unsigned short w, int l) __asm__("FUN_0907603c");
    char m_0[16];
};
struct S090761b8 : B090761b8 {
    void set(int a, int b, int c, unsigned short v, unsigned short w, int l, int m) __asm__("FUN_090761b8");
    void setOwn(int c, unsigned short v, int m) { m_16 = c; m_20 = v; m_24 = m; }
    int m_16;
    unsigned short m_20;
    int m_24;
};
void S090761b8::set(int a, int b, int c, unsigned short v, unsigned short w, int l, int m)
{
    B090761b8::set(a, b, w, l);
    setOwn(c, v, m);
}
