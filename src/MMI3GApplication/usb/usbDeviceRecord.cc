/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct A089c1b28 {
    int m_0;
    int m_4;
    unsigned m_8 : 8;
    unsigned m_9 : 8;
    int m_12;
    int m_16;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
    CHBString m_32;
    CHBString m_36;
    CHBString m_40;
    int m_44;
    int m_48;
    unsigned m_52 : 8;
    unsigned m_53 : 8;
    unsigned m_54 : 8;
    int m_56;
    A089c1b28 &operator=(const A089c1b28 &o) __asm__("FUN_089c1b28");
    bool operator==(const A089c1b28 &o) const __asm__("FUN_089c1bdc");
};

A089c1b28 &A089c1b28::operator=(const A089c1b28 &o)
{
    if (this != &o) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_9 = o.m_9;
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_28 = o.m_28;
        m_32 = o.m_32;
        m_36 = o.m_36;
        m_40 = o.m_40;
        m_44 = o.m_44;
        m_48 = o.m_48;
        m_52 = o.m_52;
        m_53 = o.m_53;
        m_54 = o.m_54;
        m_56 = o.m_56;
    }
    return *this;
}

bool A089c1b28::operator==(const A089c1b28 &o) const
{
    bool r = true;
    if (this != &o)
        if (m_0 != o.m_0 || m_4 != o.m_4 || m_8 != o.m_8 || m_9 != o.m_9 || m_12 != o.m_12 || m_16 != o.m_16 ||
            m_20 != o.m_20 || m_24 != o.m_24 || m_28 != o.m_28 || m_32 != o.m_32 || m_36 != o.m_36 ||
            m_40 != o.m_40 || m_44 != o.m_44 || m_48 != o.m_48 || m_52 != o.m_52 || m_53 != o.m_53 ||
            m_54 != o.m_54 || m_56 != o.m_56)
            r = false;
    return r;
}

struct A089c3db4 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    unsigned m_16 : 8;
    unsigned m_17 : 8;
    int m_20;
    int m_24;
    CHBString m_28;
    CHBString m_32;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    int m_52;
    int m_56;
    unsigned m_60 : 8;
    unsigned m_61 : 8;
    unsigned m_62 : 8;
    int m_64;
    A089c3db4 &operator=(const A089c3db4 &o) __asm__("FUN_089c3db4");
    void get(A089c1b28 &d) const __asm__("FUN_089c3e78");
};

A089c3db4 &A089c3db4::operator=(const A089c3db4 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_17 = o.m_17;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_28 = o.m_28;
        m_32 = o.m_32;
        m_36 = o.m_36;
        m_40 = o.m_40;
        m_44 = o.m_44;
        m_48 = o.m_48;
        m_52 = o.m_52;
        m_56 = o.m_56;
        m_60 = o.m_60;
        m_61 = o.m_61;
        m_62 = o.m_62;
        m_64 = o.m_64;
    }
    return *this;
}

void A089c3db4::get(A089c1b28 &d) const
{
    d.m_0 = m_8;
    d.m_4 = m_12;
    d.m_8 = m_16;
    d.m_9 = m_17;
    d.m_12 = m_20;
    d.m_16 = m_24;
    d.m_20 = m_28;
    d.m_24 = m_32;
    d.m_28 = m_36;
    d.m_32 = m_40;
    d.m_36 = m_44;
    d.m_40 = m_48;
    d.m_44 = m_52;
    d.m_48 = m_56;
    d.m_52 = m_60;
    d.m_53 = m_61;
    d.m_54 = m_62;
    d.m_56 = m_64;
}
