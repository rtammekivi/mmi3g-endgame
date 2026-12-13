/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV9W091be46c=0x09a31388 _ZN9S091be46cC1ERKS_=0x091be46c _ZN9B09076140C2ERKS_=0x09075d30 _ZN9S09076140C1ERKS_=0x09076140 _ZN9B09076140C2Ev=0x09075d08 _ZN9S090762d0C1Ev=0x090762d0 _ZTV9V090762d0=0x09a31388 _ZN9P090feb28C1ERKS_=0x090feb00 _ZN9Q090feb28C1ERKS_=0x090feb14 _ZN9S090feb28C1ERKS_=0x090feb28 _ZN9P09107228C1ERKS_=0x091071e8 _ZN9Q09107228C1ERKS_=0x091071fc _ZN9S09107228C1ERKS_=0x09107228 _ZN9T09078d98C1EPKc=0x08078040 _ZN9U09078d98C1Ev=0x0835cd10 _ZN9S09078d98C1Ev=0x09078d98 _ZN9B09072ab4C2Ev=0x080dd394 _ZN9S09072ab4C1ERKS_=0x09072ab4 */

struct W091be46c {
    W091be46c() {}
    virtual ~W091be46c();
    W091be46c &operator=(const W091be46c &o) __asm__("FUN_080641d0");
};

struct S091be46c {
    S091be46c(const S091be46c &o);
    short m_0;
    short m_2;
    int m_4;
    W091be46c m_8;
};

S091be46c::S091be46c(const S091be46c &o)
{
    m_0 = o.m_0;
    m_2 = o.m_2;
    m_4 = o.m_4;
    m_8 = o.m_8;
}

struct B09076140 {
    B09076140();
    B09076140(const B09076140 &o);
    char m_0[16];
};

struct S09076140 : B09076140 {
    S09076140(const S09076140 &o);
    int m_16;
    short m_20;
    int m_24;
};

S09076140::S09076140(const S09076140 &o) : B09076140(o), m_16(o.m_16), m_20(o.m_20), m_24(o.m_24)
{
}

struct V090762d0 {
    V090762d0() {}
    virtual ~V090762d0();
};

struct S090762d0 : B09076140 {
    S090762d0();
    int m_16;
    short m_20;
    int m_24;
    short m_28;
    V090762d0 m_32;
    V090762d0 m_36;
    V090762d0 m_40;
    char m_44;
};

S090762d0::S090762d0() : m_16(0), m_20(0), m_24(0), m_28(0), m_44(0)
{
}

struct P090feb28 {
    P090feb28(const P090feb28 &o);
    int m_0;
};

struct Q090feb28 {
    Q090feb28(const Q090feb28 &o);
    int m_0;
};

struct S090feb28 {
    S090feb28(const S090feb28 &o);
    long long m_0;
    P090feb28 m_8;
    Q090feb28 m_12;
};

S090feb28::S090feb28(const S090feb28 &o) : m_0(o.m_0), m_8(o.m_8), m_12(o.m_12)
{
}

struct P09107228 {
    P09107228(const P09107228 &o);
    int m_0;
};

struct Q09107228 {
    Q09107228(const Q09107228 &o);
    int m_0;
};

struct S09107228 {
    S09107228(const S09107228 &o);
    long long m_0;
    P09107228 m_8;
    Q09107228 m_12;
};

S09107228::S09107228(const S09107228 &o) : m_0(o.m_0), m_8(o.m_8), m_12(o.m_12)
{
}

struct T0836bf20 {
    T0836bf20 &operator=(const T0836bf20 &o) __asm__("FUN_0806d09c");
    char m_0[2];
};

struct S0836bf20 {
    S0836bf20 &operator=(const S0836bf20 &o) __asm__("FUN_0836bf20");
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    short m_16;
    T0836bf20 m_18;
};

S0836bf20 &S0836bf20::operator=(const S0836bf20 &o)
{
    m_4 = o.m_4;
    m_8 = o.m_8;
    m_12 = o.m_12;
    m_16 = o.m_16;
    m_18 = o.m_18;
    return *this;
}

struct T09078d98 {
    T09078d98(const char *s);
    int m_0;
};

struct U09078d98 {
    U09078d98();
    char m_0[16];
};

extern const char text09078d98[] __asm__("s_0998d9cc");

struct S09078d98 {
    S09078d98();
    long long m_0;
    int m_8;
    int m_12;
    T09078d98 m_16;
    U09078d98 m_20;
    int m_36;
};

S09078d98::S09078d98() : m_0(-1), m_8(-1), m_12(-1), m_16(text09078d98), m_36(0)
{
}

struct B09072ab4 {
    B09072ab4();
    B09072ab4 &operator=(const B09072ab4 &o) __asm__("FUN_080ec240");
    char m_0[196];
};

struct S09072ab4 : B09072ab4 {
    S09072ab4(const S09072ab4 &o);
    S09072ab4 &operator=(const S09072ab4 &o)
    {
        B09072ab4::operator=(o);
        m_196 = o.m_196;
        m_200 = o.m_200;
        m_204 = o.m_204;
        m_208 = o.m_208;
        return *this;
    }
    int m_196;
    int m_200;
    int m_204;
    int m_208;
};

S09072ab4::S09072ab4(const S09072ab4 &o)
{
    *this = o;
}
