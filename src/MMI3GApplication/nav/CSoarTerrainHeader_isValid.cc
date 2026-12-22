/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 strncmp=0x0804b0cc */

unsigned strlen(const char *text) __asm__("FUN_0804cc08");
int strncmp(const char *a, const char *b, unsigned size) __asm__("FUN_0804b0cc");

extern const char soarTerrainMagic[] __asm__("s_0982b6f0");

struct SSoarVersion {
    unsigned char m_major;
    unsigned char m_minor;
};

struct SSoarTileRange {
    unsigned m_levelCount;
    int m_minX;
    int m_maxX;
    int m_minY;
    int m_maxY;
};

class CSoarTerrainHeader {
public:
    bool isValid(const SSoarVersion &version) const __asm__("FUN_08cf03b0");

private:
    int m_size;
    char m_magic[12];
    SSoarVersion m_version;
    char m_18[26];
    double m_resolution;
    unsigned m_width;
    unsigned m_height;
    unsigned m_exponent;
    SSoarTileRange m_range;
};

bool CSoarTerrainHeader::isValid(const SSoarVersion &version) const
{
    bool valid = true;
    bool isSameMajor = m_version.m_major == version.m_major;
    valid &= isSameMajor;
    valid &= m_version.m_minor <= version.m_minor;
    valid &= strncmp(m_magic, soarTerrainMagic, strlen(soarTerrainMagic)) == 0;
    valid &= m_range.m_levelCount <= 1;
    valid &= m_resolution > 0.0;
    valid &= m_exponent > 4;
    valid &= m_width == 1u << m_exponent;
    valid &= m_height == 1u << m_exponent;
    valid &= m_range.m_maxY >= m_range.m_minY;
    valid &= m_range.m_maxX >= m_range.m_minX;
    return valid;
}
