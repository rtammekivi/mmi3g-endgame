/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

struct CBSSEnumEntry {
    int value;
    const char *name;
};

extern const CBSSEnumEntry tableA[] __asm__("d_09520450");

class CBSSEnumA {
public:
    bool setValue(const int &v) __asm__("FUN_08482bd4");
    bool setName(const CHBString &s) __asm__("FUN_08483778");

private:
    int m_0;
    CHBString m_name;
    int m_value;
};

bool CBSSEnumA::setValue(const int &v)
{
    for (unsigned i = 0; i < 2; i++) {
        if (tableA[i].value == v) {
            m_name = tableA[i].name;
            m_value = v;
            return true;
        }
    }
    m_name.truncate(0);
    m_value = 0;
    return false;
}

bool CBSSEnumA::setName(const CHBString &s)
{
    for (unsigned i = 0; i < 2; i++) {
        if (CHBString(tableA[i].name) == s) {
            m_value = tableA[i].value;
            m_name = s;
            return true;
        }
    }
    m_name.truncate(0);
    m_value = 0;
    return false;
}

extern const CBSSEnumEntry tableB[] __asm__("d_09520438");

class CBSSEnumB {
public:
    bool setValue(const int &v) __asm__("FUN_08483a20");
    bool setName(const CHBString &s) __asm__("FUN_08483990");

private:
    int m_0;
    CHBString m_name;
    int m_value;
};

bool CBSSEnumB::setValue(const int &v)
{
    for (unsigned i = 0; i < 3; i++) {
        if (tableB[i].value == v) {
            m_name = tableB[i].name;
            m_value = v;
            return true;
        }
    }
    m_name.truncate(0);
    m_value = 2;
    return false;
}

bool CBSSEnumB::setName(const CHBString &s)
{
    for (unsigned i = 0; i < 3; i++) {
        if (CHBString(tableB[i].name) == s) {
            m_value = tableB[i].value;
            m_name = s;
            return true;
        }
    }
    m_name.truncate(0);
    m_value = 2;
    return false;
}

extern const CBSSEnumEntry tableC[] __asm__("d_09520460");

class CBSSEnumC {
public:
    bool setValue(const int &v) __asm__("FUN_08483b10");
    bool setName(const CHBString &s) __asm__("FUN_08483a80");

private:
    int m_0;
    CHBString m_name;
    int m_value;
};

bool CBSSEnumC::setValue(const int &v)
{
    for (unsigned i = 0; i < 5; i++) {
        if (tableC[i].value == v) {
            m_name = tableC[i].name;
            m_value = v;
            return true;
        }
    }
    m_name.truncate(0);
    m_value = 4;
    return false;
}

bool CBSSEnumC::setName(const CHBString &s)
{
    for (unsigned i = 0; i < 5; i++) {
        if (CHBString(tableC[i].name) == s) {
            m_value = tableC[i].value;
            m_name = s;
            return true;
        }
    }
    m_name.truncate(0);
    m_value = 4;
    return false;
}

extern const CBSSEnumEntry tableD[] __asm__("d_09520488");

class CBSSEnumD {
public:
    bool setValue(const int &v) __asm__("FUN_08483c00");
    bool setName(const CHBString &s) __asm__("FUN_08483b70");

private:
    int m_0;
    CHBString m_name;
    int m_value;
};

bool CBSSEnumD::setValue(const int &v)
{
    for (unsigned i = 0; i < 5; i++) {
        if (tableD[i].value == v) {
            m_name = tableD[i].name;
            m_value = v;
            return true;
        }
    }
    m_name.truncate(0);
    m_value = 4;
    return false;
}

bool CBSSEnumD::setName(const CHBString &s)
{
    for (unsigned i = 0; i < 5; i++) {
        if (CHBString(tableD[i].name) == s) {
            m_value = tableD[i].value;
            m_name = s;
            return true;
        }
    }
    m_name.truncate(0);
    m_value = 4;
    return false;
}
