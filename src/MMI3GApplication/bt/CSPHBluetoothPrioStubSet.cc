/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct CSPHBluetoothPrioValue {
    char m_0[4];
    int equals(const CSPHBluetoothPrioValue &other) const __asm__("FUN_0913b408");
    int assign(const CSPHBluetoothPrioValue &other) __asm__("FUN_0913b460");
};

class CSPHBluetoothPrioStubSet {
public:
    void setInt88(const int &value) __asm__("FUN_0913b724");
    void setValue(const CSPHBluetoothPrioValue &value) __asm__("FUN_0913b748");
    void setInt74(int value) __asm__("FUN_0913b7a4");
    void setText(const CHBString &value) __asm__("FUN_0913b7e0");
    void setInt6c(const int &value) __asm__("FUN_0913b83c");

private:
    void notify(unsigned code) __asm__("FUN_0913b57c");
    char m_0[0x6c];
    int m_6c;
    CHBString m_70;
    int m_74;
    CSPHBluetoothPrioValue m_78;
    char m_7c[0x88 - 0x7c];
    int m_88;
    char m_8c[0x90 - 0x8c];
    int m_90;
    int m_94;
    int m_98;
};

void CSPHBluetoothPrioStubSet::setInt88(const int &value)
{
    m_88 = value;
    notify(0xc0000004);
}

void CSPHBluetoothPrioStubSet::setValue(const CSPHBluetoothPrioValue &value)
{
    if (m_98 == 2 && m_78.equals(value))
        return;
    m_78.assign(value);
    notify(0xc0000003);
}

void CSPHBluetoothPrioStubSet::setInt74(int value)
{
    if (m_94 == 2 && m_74 == value)
        return;
    m_74 = value;
    notify(0xc0000002);
}

void CSPHBluetoothPrioStubSet::setText(const CHBString &value)
{
    if (m_90 == 2 && m_70 == value)
        return;
    m_70 = value;
    notify(0xc0000001);
}

void CSPHBluetoothPrioStubSet::setInt6c(const int &value)
{
    m_6c = value;
    notify(0xc0000000);
}
