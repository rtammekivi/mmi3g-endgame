/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CSettingsFlags {
public:
    CSettingsFlags &operator=(const CSettingsFlags &other) __asm__("FUN_08707966");

private:
    int m_0;
    int m_4;
    unsigned char m_8;
};

CSettingsFlags &CSettingsFlags::operator=(const CSettingsFlags &other)
{
    if (&other != this) {
        m_0 = other.m_0;
        m_4 = other.m_4;
        m_8 = other.m_8;
    }
    return *this;
}
