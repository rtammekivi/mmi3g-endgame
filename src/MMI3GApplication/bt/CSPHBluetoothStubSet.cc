/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct CSPHBluetoothValue {
    char m_0[12];
    int equals(const CSPHBluetoothValue &other) const __asm__("FUN_091330f4");
    int assign(const CSPHBluetoothValue &other) __asm__("FUN_09133090");
};

class CSPHBluetoothStubSet {
public:
    void setValue(const CSPHBluetoothValue &value) __asm__("FUN_0913549c");
    void setInt108(int value) __asm__("FUN_091354fc");
    void setInt104(int value) __asm__("FUN_09135538");
    void setIntF4(int value) __asm__("FUN_09135588");
    void setText(const CHBString &value) __asm__("FUN_091355c4");
    void setInt70(const int &value) __asm__("FUN_091356e0");
    void setInt6c(const int &value) __asm__("FUN_09135720");

private:
    void notify(unsigned code) __asm__("FUN_09135040");
    char m_0[0x6c];
    int m_6c;
    int m_70;
    char m_74[0xf0 - 0x74];
    CHBString m_f0;
    int m_f4;
    char m_f8[0x104 - 0xf8];
    int m_104;
    int m_108;
    CSPHBluetoothValue m_10c;
    int m_118;
    int m_11c;
    char m_120[0x134 - 0x120];
    int m_134;
    int m_138;
    char m_13c[0x144 - 0x13c];
    int m_144;
    int m_148;
};

void CSPHBluetoothStubSet::setValue(const CSPHBluetoothValue &value)
{
    if (m_148 == 2 && m_10c.equals(value))
        return;
    m_10c.assign(value);
    notify(0xc000000c);
}

void CSPHBluetoothStubSet::setInt108(int value)
{
    if (m_144 == 2 && m_108 == value)
        return;
    m_108 = value;
    notify(0xc000000b);
}

void CSPHBluetoothStubSet::setInt104(int value)
{
    m_104 = value;
    notify(0xc000000a);
}

void CSPHBluetoothStubSet::setIntF4(int value)
{
    if (m_138 == 2 && m_f4 == value)
        return;
    m_f4 = value;
    notify(0xc0000008);
}

void CSPHBluetoothStubSet::setText(const CHBString &value)
{
    if (m_134 == 2 && m_f0 == value)
        return;
    m_f0 = value;
    notify(0xc0000002);
}

void CSPHBluetoothStubSet::setInt70(const int &value)
{
    if (m_11c == 2 && m_70 == value)
        return;
    m_70 = value;
    notify(0xc0000003);
}

void CSPHBluetoothStubSet::setInt6c(const int &value)
{
    if (m_118 == 2 && m_6c == value)
        return;
    m_6c = value;
    notify(0xc0000001);
}

class CSPHBtPresCtrlStubSet {
public:
    void setInt74(const int &value) __asm__("FUN_09139304");
    void setText(const CHBString &value) __asm__("FUN_09139328");

private:
    void notify(unsigned code) __asm__("FUN_091391dc");
    char m_0[0x70];
    CHBString m_70;
    int m_74;
    char m_78[4];
    int m_7c;
};

void CSPHBtPresCtrlStubSet::setInt74(const int &value)
{
    m_74 = value;
    notify(0xc0000002);
}

void CSPHBtPresCtrlStubSet::setText(const CHBString &value)
{
    if (m_7c == 2 && m_70 == value)
        return;
    m_70 = value;
    notify(0xc0000001);
}
