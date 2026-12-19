/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9S08071308C1ERKS_=0x08071308 _ZN18A08071308_08073d42C1ERKS_=0x08073d42 _ZN9S08208230C1ERKS_=0x08208230 __movstrSI12_i4=0x0804d180 _ZN9S082c30bcC1ERKS_=0x082c30bc __movstrSI12_i4=0x0804d180 _ZN9S082e8988C1ERKS_=0x082e8988 _ZN18A082e8988_082e8964C1ERKS_=0x082e8964 _ZN9S0833ff3cC1ERKS_=0x0833ff3c _ZN18A0833ff3c_0833fea8C1ERKS_=0x0833fea8 _ZN9S083d87e4C1ERKS_=0x083d87e4 _ZN18A083d87e4_08078b38C1ERKS_=0x08078b38 _ZN9S08516474C1ERKS_=0x08516474 _ZN18A08516474_08078b38C1ERKS_=0x08078b38 */

struct P0 { int a, b; };
struct M12 { int a, b, c; };

struct A08071308_08073d42 {
    A08071308_08073d42(const A08071308_08073d42 &);
    char m_[8];
};
struct S08071308 {
    S08071308(const S08071308 &o);
    int m_0;
    A08071308_08073d42 m_4;
    int m_12;
    int m_16;
    int m_20;
    short m_24;
    short m_26;
};

S08071308::S08071308(const S08071308 &o) : m_0(o.m_0), m_4(o.m_4), m_12(o.m_12), m_16(o.m_16), m_20(o.m_20), m_24(o.m_24), m_26(o.m_26)
{
}

struct S08208230 {
    S08208230(const S08208230 &o);
    M12 m_0;
};

S08208230::S08208230(const S08208230 &o) : m_0(o.m_0)
{
}

struct S082c30bc {
    S082c30bc(const S082c30bc &o);
    M12 m_0;
};

S082c30bc::S082c30bc(const S082c30bc &o) : m_0(o.m_0)
{
}

struct A082e8988_082e8964 {
    A082e8988_082e8964(const A082e8988_082e8964 &);
    char m_[136];
};
struct S082e8988 {
    S082e8988(const S082e8988 &o);
    P0 m_0;
    A082e8988_082e8964 m_8;
    int m_144;
};

S082e8988::S082e8988(const S082e8988 &o) : m_0(o.m_0), m_8(o.m_8), m_144(o.m_144)
{
}

struct A0833ff3c_0833fea8 {
    A0833ff3c_0833fea8(const A0833ff3c_0833fea8 &);
    char m_[20];
};
struct S0833ff3c {
    S0833ff3c(const S0833ff3c &o);
    A0833ff3c_0833fea8 m_0;
    char m_20;
    char m_21;
};

S0833ff3c::S0833ff3c(const S0833ff3c &o) : m_0(o.m_0), m_20(o.m_20), m_21(o.m_21)
{
}

struct A083d87e4_08078b38 {
    A083d87e4_08078b38(const A083d87e4_08078b38 &);
    char m_[4];
};
struct S083d87e4 {
    S083d87e4(const S083d87e4 &o);
    int m_0;
    A083d87e4_08078b38 m_4;
    P0 m_8;
};

S083d87e4::S083d87e4(const S083d87e4 &o) : m_0(o.m_0), m_4(o.m_4), m_8(o.m_8)
{
}

struct A08516474_08078b38 {
    A08516474_08078b38(const A08516474_08078b38 &);
    char m_[4];
};
struct S08516474 {
    S08516474(const S08516474 &o);
    int m_0;
    int m_4;
    A08516474_08078b38 m_8;
    char m_12;
    char m_13;
    char m_14;
    char m_pad15[1];
    int m_16;
};

S08516474::S08516474(const S08516474 &o) : m_0(o.m_0), m_4(o.m_4), m_8(o.m_8), m_12(o.m_12), m_13(o.m_13), m_14(o.m_14), m_16(o.m_16)
{
}

