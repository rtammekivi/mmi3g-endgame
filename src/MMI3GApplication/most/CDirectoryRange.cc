/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CDirectoryRangeC1ERKS_=0x08704bd4 _ZN12CStringArrayC1ERKS_=0x08704bb4 */

struct CDirectoryKey {
    int m_0;
    int m_4;
};

class CStringArray {
public:
    CStringArray(const CStringArray &other);

private:
    int m_0[3];
};

class CDirectoryRange {
public:
    CDirectoryRange(const CDirectoryRange &other);

private:
    CDirectoryKey m_0;
    CStringArray m_8;
    CDirectoryKey m_20;
};

CDirectoryRange::CDirectoryRange(const CDirectoryRange &other)
    : m_0(other.m_0), m_8(other.m_8), m_20(other.m_20)
{
}
