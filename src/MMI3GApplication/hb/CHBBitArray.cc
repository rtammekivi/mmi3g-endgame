/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
class CHBBitArray {
public:
    bool test(int index) const __asm__("FUN_0809b520");
    void set(int index) __asm__("FUN_0809b566");

private:
    int m_0;
    int m_count;
    unsigned char *m_data;
};

bool CHBBitArray::test(int index) const
{
    bool result = false;
    int byte = index / 8;
    unsigned char mask = 1 << (index % 8);
    if (index < m_count) {
        if (m_data)
            result = mask == (m_data[byte] & mask);
    }
    return result;
}

void CHBBitArray::set(int index)
{
    int byte = index / 8;
    unsigned char mask = 1 << (index % 8);
    if (index < m_count) {
        if (m_data)
            m_data[byte] |= mask;
    }
}
