/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11Str088303d0C1ERKS_=0x08078b38 _ZN9X088303d0C1ERKS_=0x080bbb08 _ZN9L088303d0C1ERKS_=0x0806c508 _ZN9S088303d0C1ERKS_=0x088303d0 */

struct Str088303d0 {
    Str088303d0(const Str088303d0 &o);
    ~Str088303d0();
    char *m_p;
};

struct X088303d0 {
    X088303d0(const X088303d0 &o);
    ~X088303d0();
    char m_d[16];
};

struct L088303d0 {
    L088303d0(const L088303d0 &o);
    ~L088303d0();
    char m_d[16];
};

struct S088303d0 {
    S088303d0(const S088303d0 &o);
    int m_0;
    Str088303d0 m_s0;
    Str088303d0 m_s1;
    Str088303d0 m_s2;
    Str088303d0 m_s3;
    Str088303d0 m_s4;
    Str088303d0 m_s5;
    Str088303d0 m_s6;
    Str088303d0 m_s7;
    X088303d0 m_x;
    L088303d0 m_l;
    X088303d0 m_y;
};

S088303d0::S088303d0(const S088303d0 &o)
    : m_0(o.m_0), m_s0(o.m_s0), m_s1(o.m_s1), m_s2(o.m_s2), m_s3(o.m_s3), m_s4(o.m_s4), m_s5(o.m_s5), m_s6(o.m_s6), m_s7(o.m_s7),
      m_x(o.m_x), m_l(o.m_l), m_y(o.m_y)
{
}
