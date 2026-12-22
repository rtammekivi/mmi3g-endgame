/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */

class CDirectoryItem {
public:
    CDirectoryItem &operator=(const CDirectoryItem &other) __asm__("FUN_0856bb04");

private:
    int m_0[18];
};

struct CDirectoryItemId {
    char m_0[16];
};

class CDirectoryItemPair {
public:
    CDirectoryItemPair &operator=(const CDirectoryItemPair &other) __asm__("FUN_0870c320");

private:
    CDirectoryItem m_0;
    CDirectoryItem m_72;
    int m_144;
    CDirectoryItemId m_148;
};

CDirectoryItemPair &CDirectoryItemPair::operator=(const CDirectoryItemPair &other)
{
    m_0 = other.m_0;
    m_72 = other.m_72;
    m_144 = other.m_144;
    m_148 = other.m_148;
    return *this;
}
