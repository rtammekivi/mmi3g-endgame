/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: memset=0x0804b7cc _ZN15CRGManeuverBaseC2Ev=0x08295bc0 _ZN11CRGManFlagsC1Ev=0x0828b2e8 _ZN11CRGManPointC1Ev=0x082c4490 _ZN9CRGManWayC1Ev=0x08286ec0 _ZN8CRGTurnsC1Ev=0x0828b29c _ZN16CRGGuidanceFlagsC1Ev=0x0828b2fa _ZN16CRGJunctionNamesC1Ev=0x0828b30c _ZN12CRGOtherNameC1Ev=0x0828b338 _ZN11CRGPositionC1Ev=0x082866dc _ZN11CRGManeuverC1Ev=0x0828b9c8 _ZN11CRGManeuverC2Ev=0x0828bb38 */

struct CRGManeuverBase {
    CRGManeuverBase();

    int m_0[5];
};

struct CRGManFlags {
    CRGManFlags();

    char m_flags;
};

struct CRGManPoint {
    CRGManPoint();

    int m_0[6];
};

struct CRGManWay {
    CRGManWay();

    int m_0[60];
};

struct CRGTurns {
    CRGTurns();

    int m_0[86];
};

struct CRGGuidanceFlags {
    CRGGuidanceFlags();

    char m_flags;
};

struct CRGJunctionNames {
    CRGJunctionNames();

    int m_0[69];
};

struct CRGOtherName {
    CRGOtherName();

    int m_0[66];
};

struct CRGPosition {
    CRGPosition();

    int m_link;
    int m_offset;
};

struct CRGKombiArrow {
    short m_arrow;
    short m_kind;
};

struct CRGLaneInfo { int m_0[209]; };
struct CRGActionInfo { int m_0[7]; };
struct CRGNameState { int m_0[2]; };
struct CRGLaneTable { int m_0[290]; };
struct CRGWayInfo { int m_0[14]; };

struct CRGManeuverPoint : CRGManeuverBase {
    CRGManeuverPoint()
        : m_guidance(0), m_state(0), m_distance(0), m_length(0), m_position(0), m_kind(), m_isShown(), m_arrow()
    {
        m_id = 0;
    }

    CRGManFlags m_flags;
    CRGManFlags m_nextFlags;
    CRGManPoint m_point;
    CRGManWay m_way;
    CRGTurns m_turns;
    CRGGuidanceFlags m_guidanceFlags;
    int m_guidance;
    int m_state;
    int m_distance;
    int m_length;
    int m_position;
    short m_kind;
    char m_isShown;
    short m_id;
    CRGKombiArrow m_arrow;
};

class CRGManeuver : public CRGManeuverPoint {
public:
    CRGManeuver();
    void clear() __asm__("FUN_0828b8ec");

private:
    CRGLaneInfo m_laneInfo;
    CRGActionInfo m_action;
    CRGJunctionNames m_name;
    CRGNameState m_nameState;
    CRGOtherName m_otherName;
    CRGLaneTable m_lanes;
    int m_wayFlags;
    char m_hasZoom;
    int m_wayIndex;
    int m_link;
    int m_x;
    int m_y;
    CRGWayInfo m_currentWay;
    int m_heading;
    int m_wayEnd;
    int m_nextLink;
    CRGWayInfo m_nextWay;
    CRGPosition m_vector;
    int m_viaPosition;
};

CRGManeuver::CRGManeuver()
    : m_laneInfo(), m_action(), m_nameState(), m_lanes(), m_wayFlags(0), m_hasZoom(0), m_wayIndex(-1), m_link(-1),
      m_x(-1), m_y(-1), m_currentWay(), m_heading(0), m_wayEnd(0), m_nextLink(-1), m_nextWay(), m_viaPosition(0)
{
    clear();
}
