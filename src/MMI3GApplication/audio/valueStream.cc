/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CValueStream;

struct B09076c20 {
    void write(CValueStream &s) const __asm__("FUN_09075dc8");
    void read(CValueStream &s) __asm__("FUN_09075e20");
    char m_0[16];
};

struct T09076c20 {
    CValueStream &write(CValueStream &s) const __asm__("FUN_084451e0");
    CValueStream &read(CValueStream &s) __asm__("FUN_084454b8");
    int m_0;
};

CValueStream &operator<<(CValueStream &s, const int &v) __asm__("FUN_0805e9f6");
CValueStream &operator>>(CValueStream &s, int &v) __asm__("FUN_0805e9d8");
CValueStream &operator<<(CValueStream &s, const short &v) __asm__("FUN_0805e9ba");
CValueStream &operator>>(CValueStream &s, short &v) __asm__("FUN_0805e99c");
CValueStream &operator<<(CValueStream &s, const unsigned &v) __asm__("FUN_0805edb2");
CValueStream &operator>>(CValueStream &s, unsigned &v) __asm__("FUN_0805ed94");

struct S09076c20 : B09076c20 {
    int m_16;
    T09076c20 m_20;
};

CValueStream &operator<<(CValueStream &s, const S09076c20 &v) __asm__("FUN_09076c20");
CValueStream &operator>>(CValueStream &s, S09076c20 &v) __asm__("FUN_09076ce8");

CValueStream &operator<<(CValueStream &s, const S09076c20 &v)
{
    v.write(s);
    s << v.m_16;
    v.m_20.write(s);
    return s;
}

CValueStream &operator>>(CValueStream &s, S09076c20 &v)
{
    v.read(s);
    s >> v.m_16;
    v.m_20.read(s);
    return s;
}

struct S09076228 : B09076c20 {
    int m_16;
    short m_20;
    unsigned m_24;
};

CValueStream &operator<<(CValueStream &s, const S09076228 &v) __asm__("FUN_0907627c");
CValueStream &operator>>(CValueStream &s, S09076228 &v) __asm__("FUN_09076228");

CValueStream &operator<<(CValueStream &s, const S09076228 &v)
{
    v.write(s);
    s << v.m_16;
    s << v.m_20;
    s << v.m_24;
    return s;
}

CValueStream &operator>>(CValueStream &s, S09076228 &v)
{
    v.read(s);
    s >> v.m_16;
    s >> v.m_20;
    s >> v.m_24;
    return s;
}
