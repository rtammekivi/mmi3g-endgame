/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZNK13CMmeTrackInfoeqERKS_=0x08f9c914 */

struct CMmeTrackInfo {
    bool operator==(const CMmeTrackInfo &other) const;

    long long m_0;
    long long m_8;
    long long m_16;
    int m_type;
    int m_28;
    long long m_32;
    long long m_40;
};

bool CMmeTrackInfo::operator==(const CMmeTrackInfo &other) const
{
    bool equal = true;
    if (this != &other) {
        equal = false;
        if (m_0 != other.m_0 || m_8 != other.m_8 || m_16 != other.m_16)
            return equal;
        if (m_type == other.m_type
            && (m_type == 0 || (m_type == 1 && m_32 == other.m_32 && m_40 == other.m_40) || (m_type == 2 && m_32 == other.m_32 && m_40 == other.m_40)))
            equal = true;
    }
    return equal;
}
