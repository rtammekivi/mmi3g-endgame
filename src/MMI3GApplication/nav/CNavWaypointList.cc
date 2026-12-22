/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#pragma interface

class CNavTrailPoint {
public:
    CNavTrailPoint();
    virtual ~CNavTrailPoint();

private:
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    unsigned short m_24;
    int m_28;
};

class CNavTrailPointList {
public:
    CNavTrailPointList &operator=(const CNavTrailPointList &other) __asm__("FUN_081df87c");

private:
    int m_0[11];
};

class CNavWaypointListData {
public:
    virtual void read();

private:
    CNavTrailPoint m_position;
    int m_36;
    CNavTrailPoint m_points[32];
    CNavTrailPointList m_trail;
};

class CNavWaypointList : public CNavWaypointListData {
public:
    CNavWaypointList &operator=(const CNavWaypointList &other) __asm__("FUN_081df8bc");
};

CNavWaypointList &CNavWaypointList::operator=(const CNavWaypointList &other)
{
    CNavWaypointListData::operator=(other);
    return *this;
}
