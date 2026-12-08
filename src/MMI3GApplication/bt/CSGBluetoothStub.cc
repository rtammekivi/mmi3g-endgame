/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct CSGBluetoothValueA {
    char m_0[16];
    int equals(const CSGBluetoothValueA &other) const __asm__("FUN_08fafe22");
    int assign(const CSGBluetoothValueA &other) __asm__("FUN_08fafddc");
};

struct CSGBluetoothValueB {
    char m_0[16];
    int equals(const CSGBluetoothValueB &other) const __asm__("FUN_08fafe22");
    int assign(const CSGBluetoothValueB &other) __asm__("FUN_08fafddc");
};

struct CSGBluetoothValueC {
    char m_0[12];
    int equals(const CSGBluetoothValueC &other) const __asm__("FUN_08fafee8");
    int assign(const CSGBluetoothValueC &other) __asm__("FUN_08fafe78");
};

struct CSGBluetoothText {
    char m_0[4];
    int equals(const CSGBluetoothText &other) const __asm__("FUN_0806d7e8");
    int assign(const CSGBluetoothText &other) __asm__("FUN_080641d0");
};

struct CSGBluetoothName {
    char m_0[4];
    int equals(const CSGBluetoothName &other) const __asm__("FUN_08f6ee44");
    int assign(const CSGBluetoothName &other) __asm__("FUN_08f6edea");
};

struct CSGBluetoothList {
    char m_0[4];
    int equals(const CSGBluetoothList &other) const __asm__("FUN_08fb0a44");
    int assign(const CSGBluetoothList &other) __asm__("FUN_08fb19bc");
};

class CSGBluetoothStub {
public:
    void setValueA(const CSGBluetoothValueA &value) __asm__("FUN_08fb1f28");
    void setValueC(const CSGBluetoothValueC &value) __asm__("FUN_08fb1e88");
    void setValueB(const CSGBluetoothValueB &value) __asm__("FUN_08fb1f88");
    void setName(const CSGBluetoothName &value) __asm__("FUN_08fb2068");
    void setText(const CSGBluetoothText &value) __asm__("FUN_08fb20c8");
    void setList(const CSGBluetoothList &value) __asm__("FUN_08fb22a4");
    void setInt124a(const int &value) __asm__("FUN_08fb2128");
    void setInt124b(const int &value) __asm__("FUN_08fb2028");
    void setInt124c(const int &value) __asm__("FUN_08fb1fe8");
    void setInt124d(const int &value) __asm__("FUN_08fb1ee8");
    void setInt64(const int &value) __asm__("FUN_08fb21c4");

private:
    void notify(unsigned code) __asm__("FUN_08fb19fc");
    char m_0[0x6c];
    int m_6c;
    char m_70[0x14];
    int m_84;
    CSGBluetoothText m_88;
    CSGBluetoothName m_8c;
    int m_90;
    int m_94;
    CSGBluetoothValueB m_98;
    CSGBluetoothValueA m_a8;
    int m_b8;
    CSGBluetoothValueC m_bc;
    CSGBluetoothList m_c8;
    char m_cc[0x40];
    int m_10c;
    char m_110[4];
    int m_114;
    int m_118;
    int m_11c;
    int m_120;
    int m_124;
    int m_128;
    int m_12c;
    int m_130;
    int m_134;
    int m_138;
};

void CSGBluetoothStub::setValueA(const CSGBluetoothValueA &value)
{
    if (m_12c == 2 && m_a8.equals(value))
        return;
    m_a8.assign(value);
    notify(0xc0000005);
}

void CSGBluetoothStub::setValueB(const CSGBluetoothValueB &value)
{
    if (m_128 == 2 && m_98.equals(value))
        return;
    m_98.assign(value);
    notify(0xc0000006);
}

void CSGBluetoothStub::setName(const CSGBluetoothName &value)
{
    if (m_11c == 2 && m_8c.equals(value))
        return;
    m_8c.assign(value);
    notify(0xc0000009);
}

void CSGBluetoothStub::setText(const CSGBluetoothText &value)
{
    if (m_118 == 2 && m_88.equals(value))
        return;
    m_88.assign(value);
    notify(0xc0000002);
}

void CSGBluetoothStub::setList(const CSGBluetoothList &value)
{
    if (m_138 == 2 && m_c8.equals(value))
        return;
    m_c8.assign(value);
    notify(0xc000000b);
}

void CSGBluetoothStub::setInt124a(const int &value)
{
    if (m_114 == 2 && m_84 == value)
        return;
    m_84 = value;
    notify(0xc0000000);
}

void CSGBluetoothStub::setInt124b(const int &value)
{
    if (m_120 == 2 && m_90 == value)
        return;
    m_90 = value;
    notify(0xc0000003);
}

void CSGBluetoothStub::setInt124c(const int &value)
{
    if (m_124 == 2 && m_94 == value)
        return;
    m_94 = value;
    notify(0xc0000004);
}

void CSGBluetoothStub::setInt124d(const int &value)
{
    if (m_130 == 2 && m_b8 == value)
        return;
    m_b8 = value;
    notify(0xc0000007);
}

void CSGBluetoothStub::setInt64(const int &value)
{
    if (m_10c == 2 && m_6c == value)
        return;
    m_6c = value;
    notify(0xc0000008);
}

void CSGBluetoothStub::setValueC(const CSGBluetoothValueC &value)
{
    if (m_134 == 2 && m_bc.equals(value))
        return;
    m_bc.assign(value);
    notify(0xc000000a);
}
