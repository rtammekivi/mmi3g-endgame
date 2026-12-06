/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct CEnumEntry {
    int value;
    const char *name;
};

extern const CEnumEntry enumTable_0952b728[] __asm__("d_0952b728");
extern const CEnumEntry enumTable_0952c7a0[] __asm__("d_0952c7a0");
extern const CEnumEntry enumTable_0952de48[] __asm__("d_0952de48");
extern const CEnumEntry enumTable_09536b28[] __asm__("d_09536b28");
extern const CEnumEntry enumTable_09536c00[] __asm__("d_09536c00");
extern const CEnumEntry enumTable_09536c88[] __asm__("d_09536c88");
extern const CEnumEntry enumTable_09536e28[] __asm__("d_09536e28");
extern const CEnumEntry enumTable_09536e78[] __asm__("d_09536e78");
extern const CEnumEntry enumTable_09536ec8[] __asm__("d_09536ec8");
extern const CEnumEntry enumTable_09536ee0[] __asm__("d_09536ee0");
extern const CEnumEntry enumTable_09537a4c[] __asm__("d_09537a4c");
extern const CEnumEntry enumTable_095397ac[] __asm__("d_095397ac");

class CTelDevEnumValue {
public:
    int fromValue_0849dc5c(const int &v) __asm__("FUN_0849dc5c");
    int fromValue_084a091c(const int &v) __asm__("FUN_084a091c");
    int fromValue_084a3364(const int &v) __asm__("FUN_084a3364");
    int fromValue_084b2a38(const int &v) __asm__("FUN_084b2a38");
    int fromValue_084b2b70(const int &v) __asm__("FUN_084b2b70");
    int fromValue_084b2dbc(const int &v) __asm__("FUN_084b2dbc");
    int fromValue_084b9070(const int &v) __asm__("FUN_084b9070");
    int fromValue_084b94c0(const int &v) __asm__("FUN_084b94c0");
    int fromValue_084b9610(const int &v) __asm__("FUN_084b9610");
    int fromValue_084b97f0(const int &v) __asm__("FUN_084b97f0");
    int fromValue_084bcb80(const int &v) __asm__("FUN_084bcb80");
    int fromValue_084bf390(const int &v) __asm__("FUN_084bf390");

private:
    int m_0;
    CHBString m_4;
    int m_8;
};

int CTelDevEnumValue::fromValue_0849dc5c(const int &v)
{
    for (unsigned i = 0; i <= 1; i++) {
        if (enumTable_0952b728[i].value == v) {
            m_4 = enumTable_0952b728[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 1;
    return 0;
}

int CTelDevEnumValue::fromValue_084a091c(const int &v)
{
    for (unsigned i = 0; i <= 2; i++) {
        if (enumTable_0952c7a0[i].value == v) {
            m_4 = enumTable_0952c7a0[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 2;
    return 0;
}

int CTelDevEnumValue::fromValue_084a3364(const int &v)
{
    for (unsigned i = 0; i <= 3; i++) {
        if (enumTable_0952de48[i].value == v) {
            m_4 = enumTable_0952de48[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 3;
    return 0;
}

int CTelDevEnumValue::fromValue_084b2a38(const int &v)
{
    for (unsigned i = 0; i <= 7; i++) {
        if (enumTable_09536c00[i].value == v) {
            m_4 = enumTable_09536c00[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 7;
    return 0;
}

int CTelDevEnumValue::fromValue_084b2b70(const int &v)
{
    for (unsigned i = 0; i <= 9; i++) {
        if (enumTable_09536b28[i].value == v) {
            m_4 = enumTable_09536b28[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 9;
    return 0;
}

int CTelDevEnumValue::fromValue_084b2dbc(const int &v)
{
    for (unsigned i = 0; i <= 4; i++) {
        if (enumTable_09536ee0[i].value == v) {
            m_4 = enumTable_09536ee0[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 4;
    return 0;
}

int CTelDevEnumValue::fromValue_084b9070(const int &v)
{
    for (unsigned i = 0; i <= 9; i++) {
        if (enumTable_09536c88[i].value == v) {
            m_4 = enumTable_09536c88[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 9;
    return 0;
}

int CTelDevEnumValue::fromValue_084b94c0(const int &v)
{
    for (unsigned i = 0; i <= 5; i++) {
        if (enumTable_09536e28[i].value == v) {
            m_4 = enumTable_09536e28[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 5;
    return 0;
}

int CTelDevEnumValue::fromValue_084b9610(const int &v)
{
    for (unsigned i = 0; i <= 3; i++) {
        if (enumTable_09536e78[i].value == v) {
            m_4 = enumTable_09536e78[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 3;
    return 0;
}

int CTelDevEnumValue::fromValue_084b97f0(const int &v)
{
    for (unsigned i = 0; i <= 2; i++) {
        if (enumTable_09536ec8[i].value == v) {
            m_4 = enumTable_09536ec8[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 2;
    return 0;
}

int CTelDevEnumValue::fromValue_084bcb80(const int &v)
{
    for (unsigned i = 0; i <= 2; i++) {
        if (enumTable_09537a4c[i].value == v) {
            m_4 = enumTable_09537a4c[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 2;
    return 0;
}

int CTelDevEnumValue::fromValue_084bf390(const int &v)
{
    for (unsigned i = 0; i <= 2; i++) {
        if (enumTable_095397ac[i].value == v) {
            m_4 = enumTable_095397ac[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 2;
    return 0;
}
