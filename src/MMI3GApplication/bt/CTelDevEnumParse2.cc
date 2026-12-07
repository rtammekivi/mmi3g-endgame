/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

struct CEnumEntry {
    int value;
    const char *name;
};

extern const CEnumEntry enumTable_08488efc[] __asm__("d_09523620");
extern const CEnumEntry enumTable_08488f9c[] __asm__("d_09523648");
extern const CEnumEntry enumTable_0848908c[] __asm__("d_09523680");
extern const CEnumEntry enumTable_0849dbcc[] __asm__("d_0952b728");
extern const CEnumEntry enumTable_0849dcbc[] __asm__("d_0952b738");

class CTelDevEnumB {
public:
    int parse_08488efc(const CHBString &s) __asm__("FUN_08488efc");
    int parse_08488f9c(const CHBString &s) __asm__("FUN_08488f9c");
    int parse_0848908c(const CHBString &s) __asm__("FUN_0848908c");
    int parse_0849dbcc(const CHBString &s) __asm__("FUN_0849dbcc");
    int parse_0849dcbc(const CHBString &s) __asm__("FUN_0849dcbc");

private:
    int m_0;
    CHBString m_4;
    int m_8;
};

int CTelDevEnumB::parse_08488efc(const CHBString &s)
{
    for (unsigned i = 0; i <= 4; i++) {
        if (CHBString(enumTable_08488efc[i].name) == s) {
            m_8 = enumTable_08488efc[i].value;
            m_4 = s;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 0;
    return 0;
}

int CTelDevEnumB::parse_08488f9c(const CHBString &s)
{
    for (unsigned i = 0; i <= 6; i++) {
        if (CHBString(enumTable_08488f9c[i].name) == s) {
            m_8 = enumTable_08488f9c[i].value;
            m_4 = s;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 3;
    return 0;
}

int CTelDevEnumB::parse_0848908c(const CHBString &s)
{
    for (unsigned i = 0; i <= 1; i++) {
        if (CHBString(enumTable_0848908c[i].name) == s) {
            m_8 = enumTable_0848908c[i].value;
            m_4 = s;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 0;
    return 0;
}

int CTelDevEnumB::parse_0849dbcc(const CHBString &s)
{
    for (unsigned i = 0; i <= 1; i++) {
        if (CHBString(enumTable_0849dbcc[i].name) == s) {
            m_8 = enumTable_0849dbcc[i].value;
            m_4 = s;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 1;
    return 0;
}

int CTelDevEnumB::parse_0849dcbc(const CHBString &s)
{
    for (unsigned i = 0; i <= 12; i++) {
        if (CHBString(enumTable_0849dcbc[i].name) == s) {
            m_8 = enumTable_0849dcbc[i].value;
            m_4 = s;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 5;
    return 0;
}

