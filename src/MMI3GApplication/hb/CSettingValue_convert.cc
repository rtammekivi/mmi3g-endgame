/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti */
#pragma interface

class CSettingValue {
public:
    virtual void value0();
    virtual void value1();
    virtual void value2();
    virtual void value3();
    virtual void value4();
    virtual void value5();
    virtual void value6();
    virtual void value7();
    virtual unsigned type();
    double toDouble() __asm__("FUN_08f51dd8");
    int store(int value) __asm__("FUN_08f534d0");

private:
    enum { Empty, Int8, UInt8, Int16, Int32, UInt16, Bool, UInt32, Float };

    int read(int size, void *value) __asm__("FUN_08f51c04");
    int write(int kind, int offset, int size, const void *value) __asm__("FUN_08f520f4");
    void changed() __asm__("FUN_08f52da8");

    int m_4;
    int m_value;
};

double CSettingValue::toDouble()
{
    double result = 0;
    switch (type()) {
    case Int8:
    case Int16:
    case Int32:
    case Bool:
        result = m_value;
        break;
    case UInt8:
    case UInt16:
    case UInt32:
        result = (unsigned)m_value;
        break;
    case Float: {
        float value = 0;
        read(sizeof value, &value);
        result = value;
        break;
    }
    }
    return result;
}

int CSettingValue::store(int value)
{
    int result = write(3, 0, sizeof value, &value);
    changed();
    return result;
}
