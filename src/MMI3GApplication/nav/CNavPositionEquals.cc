/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */

struct SNavHeight {
    unsigned m_height : 16;
    unsigned m_type : 16;
};

class CNavPosition {
public:
    int equals(const CNavPosition &other) const __asm__("FUN_082081ec");

private:
    int m_longitude;
    int m_latitude;
    union {
        unsigned m_packed;
        SNavHeight m_height;
    };
};

int CNavPosition::equals(const CNavPosition &other) const
{
    int isEqual = 0;
    if (m_height.m_type == other.m_height.m_type && m_longitude == other.m_longitude &&
        m_latitude == other.m_latitude && (m_packed & 0xffff) == (other.m_packed & 0xffff))
        isEqual = 1;
    return isEqual;
}

struct SHeadingPair {
    void reset() __asm__("FUN_082083d4");

    int m_first;
    short m_firstHeading;
    int m_second;
    short m_secondHeading;
};

void SHeadingPair::reset()
{
    m_first = 0;
    m_firstHeading = 0;
    m_second = 0;
    m_secondHeading = 0;
}
