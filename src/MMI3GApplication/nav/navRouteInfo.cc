/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

struct CNavBoundingRectangle {
    CHBString toString() const __asm__("FUN_085cc4f8");
    bool operator==(const CNavBoundingRectangle &other) const __asm__("FUN_085cc538");

    int m_left;
    int m_right;
    int m_bottom;
    int m_top;
};

struct CNavSegmentID {
    CHBString toString() const __asm__("FUN_085cc484");
    int m_0[4];
};

class CNavSegmentIDList {
public:
    int count() const { return m_count; }
    const CNavSegmentID &operator[](int index) const __asm__("FUN_08563da4");
    bool operator==(const CNavSegmentIDList &other) const __asm__("FUN_085ccaf4");

private:
    int m_count;
    int m_4[6];
};

struct CNavRouteSummary {
    CHBString toString() const __asm__("FUN_085cc9a8");
    bool operator==(const CNavRouteSummary &other) const __asm__("FUN_085ccb20");

    int m_distance;
    int m_eta;
    int m_motorwayLength;
    int m_tollLength;
    int m_hasTunnel;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    CNavSegmentIDList m_segments;
};

struct CNavRouteChange {
    CHBString toString() const __asm__("FUN_085cc5ec");
    bool operator==(const CNavRouteChange &other) const __asm__("FUN_085cc68c");

    CNavRouteSummary m_oldRoute;
    CNavRouteSummary m_newRoute;
    int m_tmcMessageID;
    CNavBoundingRectangle m_boundingRectangle;
};

struct CNavManeuverPoint {
    bool operator==(const CNavManeuverPoint &other) const __asm__("FUN_085ce7c8");
    int m_0[5];
};

struct CNavManeuverInfo {
    bool operator==(const CNavManeuverInfo &other) const __asm__("FUN_085ce7f4");

    int m_distance;
    int m_eta;
    CNavManeuverPoint m_maneuver;
    CHBString m_turnToStreet;
    CHBString m_streetIconText;
    int m_streetIconID;
    int m_40;
};

extern const char sRouteChange[] __asm__("s_0958af78");
extern const char sRouteSummary[] __asm__("s_0958afbc");
extern const char sSegmentID[] __asm__("s_0958b090");

CHBString CNavRouteChange::toString() const
{
    CHBString text;
    text.format(sRouteChange, m_oldRoute.toString().c_str(), m_newRoute.toString().c_str(), m_tmcMessageID, m_boundingRectangle.toString().c_str());
    return text;
}

bool CNavRouteChange::operator==(const CNavRouteChange &other) const
{
    return m_oldRoute == other.m_oldRoute && m_newRoute == other.m_newRoute && m_tmcMessageID == other.m_tmcMessageID
        && m_boundingRectangle == other.m_boundingRectangle;
}

CHBString CNavRouteSummary::toString() const
{
    CHBString text;
    text.format(sRouteSummary, m_distance, m_eta, m_motorwayLength, m_tollLength, m_hasTunnel, m_20, m_24, m_28, m_32, m_36, m_40);
    for (int i = 0; i < m_segments.count(); i++) {
        CHBString segment;
        segment.format(sSegmentID, i, m_segments[i].toString().c_str());
        text.append(segment);
    }
    return text;
}

bool CNavRouteSummary::operator==(const CNavRouteSummary &other) const
{
    return m_distance == other.m_distance && m_eta == other.m_eta && m_motorwayLength == other.m_motorwayLength
        && m_tollLength == other.m_tollLength && m_hasTunnel == other.m_hasTunnel && m_20 == other.m_20 && m_24 == other.m_24
        && m_28 == other.m_28 && m_32 == other.m_32 && m_36 == other.m_36 && m_40 == other.m_40 && m_segments == other.m_segments;
}

bool CNavManeuverInfo::operator==(const CNavManeuverInfo &other) const
{
    return m_distance == other.m_distance && m_eta == other.m_eta && m_maneuver == other.m_maneuver
        && m_turnToStreet == other.m_turnToStreet && m_streetIconText == other.m_streetIconText
        && m_streetIconID == other.m_streetIconID && m_40 == other.m_40;
}
