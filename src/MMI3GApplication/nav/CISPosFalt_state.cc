/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CISPosFaltC1Ev=0x08ee4e08 _ZN16CISPosPHGeometryC1Ev=0x08eec2e4 _ZN16CISPosMatchValueC1Ev=0x08ee3bf8 _ZN16CISPosMatchValueC2Ev=0x08ee3bf8 _ZN23CISPosTunnelPossibilityC1Ev=0x08eeb510 _ZN20CISPosFrcPossibilityC1Ev=0x08ee3c18 _ZN23CISPosOnewayPossibilityC1Ev=0x08ee3c3c _ZN24CISPosParkingPossibilityC1Ev=0x08ee3c60 _ZN28CISPosRestingAreaPossibilityC1Ev=0x08ee3c84 _ZN22CISPosSpeedPossibilityC1Ev=0x08eebfe8 _ZN26CISPosAutoRoutePossibilityC1Ev=0x08ee3ca8 _ZN22CISPosUturnPossibilityC1Ev=0x08ee3ccc _ZN21CISPosRoadPossibilityC1Ev=0x08eec180 memset=0x0804b7cc __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 */
#include "CISPos.h"

extern const char s_toEnd[] __asm__("s_09917734");
extern const char s_mode[] __asm__("s_09917754");
extern const char s_position[] __asm__("s_09917774");
extern const char s_start[] __asm__("s_0991779c");
extern const char s_matchValue[] __asm__("s_099177c0");
extern const char s_vidOutside[] __asm__("s_099177e4");
extern int posLastOutsideVid __asm__("d_09a5c000");
extern SPosTrace posDetailTrace __asm__("d_09d2ab18");

int isNoPosition(const CISPosPoint *position) __asm__("FUN_0827c2f0");
int getDistanceX(const CISPosGeo *from, const CISPosPoint *to) __asm__("FUN_0827c670");
int getDistanceY(const CISPosGeo *from, const CISPosPoint *to) __asm__("FUN_0827c450");
void movePosition(CISPosGeo *position, int x, int y) __asm__("FUN_0827c5a4");
void clearPosition(CISPosGeo *position) __asm__("FUN_0827c2cc");

int CISPosFalt::setMargin(int margin)
{
    m_distance.m_margin = margin;
    if (margin > getPath()->getLength() * 2.0f)
        m_distance.m_margin = static_cast<int>(getPath()->getLength() * 2.0f + 0.5f);
    return m_distance.m_margin;
}

const CISPosGeo &CISPosFalt::updateCar()
{
    CISPosKernel &kernel = getPosition()->m_kernel;
    switch (m_state) {
    case State_51:
    case State_52:
    case State_53:
    case State_54:
    case State_62:
        updatePosition();
        break;
    case State_56:
        if (isBest()) {
            if (!isNoPosition(&kernel.m_xStart)) {
                updatePosition();
                int x = getDistanceX(getLastPosition(), &kernel.m_xStart);
                int y = getDistanceY(getLastPosition(), &kernel.m_xStart);
                movePosition(&m_position, x, y);
            } else {
                m_position = *getLastPosition();
            }
        } else {
            updatePosition();
        }
        break;
    case State_64:
        m_position = *getLastPosition();
        break;
    default:
        clearPosition(&m_position);
        break;
    }
    updateHeading();
    updateWay();
    int margin = static_cast<int>(getVehicle()->m_carSpeed / 3.6f);
    if (margin < 15)
        margin = 15;
    setMargin(margin);
    return m_position;
}

void CISPosFalt::save(CISPosWriter &stream)
{
    int vid = 0;
    bool isForward = true;
    if (m_successors) {
        vid = getPath()->getTwid().getVid();
        isForward &= !getPath()->getTwid().isReverse();
    }
    stream.write(102);
    m_geometry.save(stream);
    stream.writeLong(vid);
    stream.writeFlag(!isForward);
    stream.writeLong(static_cast<int>(m_offset + 0.5f));
    stream.writeBytes(&m_state, sizeof(m_state));
    stream.writePosition(m_position);
    stream.writePosition(m_start);
    stream.write(m_match.m_mean);
}

void CISPosFalt::load(CISPosReader &stream)
{
    m_isLoaded = 1;
    int offset;
    stream.readLong(offset);
    m_offset = offset;
    navTrace(&posInfoTrace, s_toEnd, m_offset);
    m_state = stream.readValue(4);
    navTrace(&posInfoTrace, s_mode, m_state);
    if (m_state == State_54)
        m_uturn.m_state = 2;
    stream.readPosition(&m_position);
    navTrace(&posInfoTrace, s_position, reinterpret_cast<const CISPosPoint *>(&m_position)->m_x, reinterpret_cast<const CISPosPoint *>(&m_position)->m_y);
    stream.readPosition(&m_start);
    navTrace(&posInfoTrace, s_start, reinterpret_cast<const CISPosPoint *>(&m_start)->m_x, reinterpret_cast<const CISPosPoint *>(&m_start)->m_y);
    int value;
    stream.readLong(value);
    m_match.add(value);
    navTrace(&posInfoTrace, s_matchValue, m_match.m_mean);
    updateTolerance(1);
    updateEndTurn();
    updatePosition();
}

short CISPosFalt::updateEndTurn()
{
    if (getSuccessorAmount() == 3) {
        int index = 1;
        int vid = getPath()->getTwid().getVid();
        if (vid == getSuccessor(index)->getTwid().getVid())
            index = 2;
        m_endTurn = getTurn(getSuccessor(index));
    } else {
        m_endTurn = static_cast<short>(toHeading(getPath()->getEndAngle()) + 0.5f);
    }
    return m_endTurn;
}

int CISPosFalt::init(int vid, int isReverse)
{
    m_rank = 15;
    m_turn = 0;
    m_endTurn = 0;
    m_baseTolerance = getBaseTolerance();
    m_tolerance = 0.0f;
    m_offset = 0.0f;
    m_84 = 0;
    m_88 = 0;
    m_92 = 0;
    m_96 = 0;
    m_100 = 0;
    m_isLoaded = 0;
    m_state = 0;
    m_flags = 0;
    m_heading = 0;
    m_match.m_60 = 0;
    m_distance.m_heading = 0;
    m_distance.m_way = 0;
    m_distance.m_lastWay = 0;
    m_distance.m_margin = 0;
    m_104 = 0;
    m_distance.m_isMarked = 0;
    m_distance.m_20 = 0;
    delete m_successors;
    m_successors = 0;
    clearPosition(&m_position);
    clearPosition(&m_start);
    if (vid) {
        m_successors = getPosition()->getMap()->getJunction(vid, isReverse);
        if (m_successors) {
            m_offset = getPath()->getLength();
            m_state = State_51;
            updateEndTurn();
            updateTolerance(1);
        } else if (vid != posLastOutsideVid) {
            posLastOutsideVid = vid;
            m_distance.m_20 = 1;
            navTrace(&posDetailTrace, s_vidOutside, vid, !isReverse);
        }
    }
    m_match.reset();
    resetPossibilities();
    return m_successors != 0;
}

void CISPosFalt::reset()
{
    init(0, 1);
    m_next = 0;
    m_index = 0;
    m_tunnel.reset(this);
    m_frc.reset(this);
    m_oneway.reset(this);
    m_parking.reset(this);
    m_restingArea.reset(this);
    m_speed.reset(this);
    m_autoRoute.reset(this);
    m_uturn.reset(this);
    m_road.reset(this);
}

CISPosFalt::CISPosFalt()
    : m_next(0), m_index(0), m_rank(0), m_turn(0), m_endTurn(0), m_baseTolerance(0.0f), m_tolerance(0.0f), m_offset(0.0f), m_heading(0), m_84(0), m_88(0), m_92(0),
      m_96(0), m_100(0), m_104(0), m_isLoaded(0), m_successors(0), m_state(0), m_flags(0)
{
    reset();
}
