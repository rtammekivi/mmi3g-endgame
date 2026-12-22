/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 */
#include "CISPos.h"

extern const char s_invalidPath[] __asm__("s_09917714");

short headingDifference(short left, short right) __asm__("FUN_08e80d30");
short addHeadings(short left, short right) __asm__("FUN_08e80db4");
void getWayEnd(const void *from, const void *to, int *way, short *heading) __asm__("FUN_0827c708");
IPath *getEmptyPath() __asm__("FUN_08eead34");

void CISPosFalt::inheritGeometry(const CISPosFalt *other)
{
    m_match.inherit(other ? &other->m_match : 0);
}

int CISPosFalt::isNearStart()
{
    return m_offset < m_distance.m_margin;
}

float CISPosFalt::getBaseTolerance()
{
    if (getPosition() && getPosition()->getFixState() <= 3)
        return 35.0f;
    return 30.0f;
}

void CISPosFalt::updateHeading()
{
    m_distance.m_heading = headingDifference(getVehicle()->m_direction, m_heading);
}

int CISPosFalt::updateWay()
{
    if (getLastPosition()->m_x || getLastPosition()->m_y) {
        m_distance.m_lastWay = m_distance.m_way;
        getWayEnd(&m_position, getLastPosition(), &m_distance.m_way, 0);
    }
    return m_distance.m_way;
}

int CISPosFalt::isBest()
{
    return this == getPosition()->m_falts.best();
}

int CISPosFalt::isAlone()
{
    if (m_state == State_52 || m_state == State_53) {
        getPosition()->m_falts.count();
        if (getPosition()->m_falts.getActive() == 1) {
            m_state = State_62;
            return 1;
        }
    }
    return m_state == State_62;
}

void CISPosFalt::kill(const char *reason, int isForced)
{
    if (isForced || !isAlone())
        m_state = State_50;
}

IPath *CISPosFalt::getSuccessor(int index)
{
    if (index < 0 || index >= getSuccessorAmount()) {
        navTrace(&posErrorTrace, s_invalidPath, index);
        return getEmptyPath();
    }
    return m_successors->getPath(index);
}

float CISPosFalt::updateTolerance(int isNew)
{
    float tolerance = getPath()->getLength() * 0.016f;
    float limit;
    if (isNew && getPath()->getAttributes()->getState() == 0)
        limit = 150.0f;
    else if (isNew && getPath()->getAttributes()->getState() == 5)
        limit = 100.0f;
    else if (getPath()->getAttributes()->get40() || getPath()->getAttributes()->get44())
        limit = getBaseTolerance() + 20.0f;
    else if (getPath()->getAttributes()->get8() > 50)
        limit = 35.0f;
    else
        limit = getBaseTolerance();
    if (tolerance > limit)
        tolerance = limit;
    m_tolerance = limit + tolerance;
    return m_tolerance;
}

void CISPosFalt::updatePosition()
{
    IPath *path = getPath();
    float offset = path->getLength() - m_offset;
    m_position = fromMap(path->getPoint(offset));
    m_heading = static_cast<short>(toHeading(path->getAngle(offset)) + 0.5f);
}

void CISPosFalt::inheritPossibilities(CISPosFalt *other)
{
    m_tunnel.setFalt(this);
    m_tunnel.inherit(other ? &other->m_tunnel : 0, other ? other->getPath()->getAttributes()->get56() : 0);
    m_frc.setFalt(this);
    int isSame = 0;
    if (other && other->getPath()->getAttributes()->getClass() == getPath()->getAttributes()->getClass())
        isSame = 1;
    m_frc.inherit(other ? &other->m_frc : 0, isSame);
    m_oneway.setFalt(this);
    m_oneway.inherit(other ? &other->m_oneway : 0, other ? getPosition()->isClosed(other->getPath()) : 0);
    m_parking.setFalt(this);
    m_parking.inherit(other ? &other->m_parking : 0, 1);
    m_restingArea.setFalt(this);
    m_restingArea.inherit(other ? &other->m_restingArea : 0, 1);
    m_speed.setFalt(this);
    m_speed.inherit(other ? &other->m_speed : 0, 1);
    m_autoRoute.setFalt(this);
    m_autoRoute.inherit(other ? &other->m_autoRoute : 0, 1);
    m_uturn.setFalt(this);
    m_uturn.inherit(other ? &other->m_uturn : 0, 1);
    m_road.setFalt(this);
    m_road.inherit(other ? &other->m_road : 0, 1);
}

void CISPosFalt::init(CISPosFalt *other)
{
    if (!other) {
        m_turn = static_cast<short>(toHeading(getPath()->getStartAngle()) + 0.5f);
    } else {
        short start = static_cast<short>(toHeading(getPath()->getStartAngle()) + 0.5f);
        short end = static_cast<short>(toHeading(other->getPath()->getEndAngle()) + 0.5f);
        m_turn = addHeadings(end, start);
    }
    inheritGeometry(other);
    inheritPossibilities(other);
    if (other) {
        int value = other->m_match.get60();
        m_match.set60(value);
    }
}

int CISPosFalt::isNearEnd()
{
    return getPath()->getLength() - m_offset < m_distance.m_margin;
}

int CISPosFalt::isInside()
{
    return !isNearEnd() && !isNearStart();
}

int CISPosFalt::getFlags()
{
    int flags = 0;
    if (m_state != State_50) {
    if (getPath()->getAttributes()->get56())
        flags = 2;
    if (getPath()->getAttributes()->get40() || getPath()->getAttributes()->get44())
        flags |= 4;
    if (getPath()->getAttributes()->getState() == 0)
        flags |= 16;
    if (getPath()->getAttributes()->get52())
        flags |= 8;
    if (getPath()->getAttributes()->getState() == 3)
        flags |= 16;
    if (m_uturn.m_state)
        flags |= 32;
    if (getPath()->getAttributes()->isTunnel())
        flags |= 64;
    if (m_distance.m_isMarked)
        flags |= 128;
    if (m_state == State_52 && isInside())
        flags |= 512;
    }
    return flags;
}
