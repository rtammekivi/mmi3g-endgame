/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CGMapHotspot {
public:
    CGMapHotspot &operator=(const CGMapHotspot &other) __asm__("FUN_08d66b98");

private:
    int m_id;
    float m_distance;
    int m_x;
    int m_y;
    int m_width;
    int m_height;
    int m_kind;
};

CGMapHotspot &CGMapHotspot::operator=(const CGMapHotspot &other)
{
    if (&other != this) {
        m_id = other.m_id;
        m_distance = other.m_distance;
        m_x = other.m_x;
        m_y = other.m_y;
        m_width = other.m_width;
        m_height = other.m_height;
        m_kind = other.m_kind;
    }
    return *this;
}

class CGMapAnchor {
public:
    CGMapAnchor &operator=(const CGMapAnchor &other) __asm__("FUN_08d6731c");

private:
    short m_column;
    short m_row;
    double m_longitude;
    double m_latitude;
};

CGMapAnchor &CGMapAnchor::operator=(const CGMapAnchor &other)
{
    if (&other != this) {
        m_column = other.m_column;
        m_row = other.m_row;
        m_longitude = other.m_longitude;
        m_latitude = other.m_latitude;
    }
    return *this;
}
