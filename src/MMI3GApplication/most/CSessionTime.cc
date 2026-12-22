/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CSessionTimeC1Ev=0x087253a0 */

class CSessionTime {
public:
    CSessionTime();
    bool operator==(const CSessionTime &other) const __asm__("FUN_0872542e");

private:
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
};

CSessionTime::CSessionTime()
    : m_0(0), m_1(0), m_2(0), m_3(0), m_4(0), m_5(0), m_6(0)
{
}

bool CSessionTime::operator==(const CSessionTime &other) const
{
    bool equal = true;
    if (this != &other) {
        equal = m_0 == other.m_0;
        if (equal)
            equal = m_1 == other.m_1;
        if (equal)
            equal = m_2 == other.m_2;
        if (equal)
            equal = m_3 == other.m_3;
        if (equal)
            equal = m_4 == other.m_4;
        if (equal)
            equal = m_5 == other.m_5;
        if (equal)
            equal = m_6 == other.m_6;
    }
    return equal;
}
