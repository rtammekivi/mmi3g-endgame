/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CIntList {
public:
    int count() const { return m_count; }
    int &operator[](int i) __asm__("FUN_08073230");

private:
    int m_count;
};

class CAudioVector {
public:
    int at(const unsigned char &index) __asm__("FUN_0837e378");

private:
    int m_0;
    CIntList m_list;
};

int CAudioVector::at(const unsigned char &index)
{
    int n = m_list.count();
    if (index < n)
        return m_list[index];
    return -1;
}
