/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CISPosHistoryC1EP13CISPosFaltMan=0x08eed9bc memset=0x0804b7cc labs=0x08049574 __sdivsi3_i4=0x08048e3c __movstrSI12_i4=0x0804d180 __fpscr_values=0x09a61230 */
#include "CISPos.h"

int headingDifference(short left, short right) __asm__("FUN_08e80d30");
int turnAngle(short from, short to) __asm__("FUN_08e80cf8");
int turnHeading(short heading, short angle) __asm__("FUN_08e80d7e");
short addHeading(short heading, short angle) __asm__("FUN_08e80d7e");
extern "C" int abs(int value) __asm__("FUN_0804cdac");
extern "C" long labs(long value);
void getDistance(const CISPosGeo &from, const CISPosGeo &to, int *distance, short *angle) __asm__("FUN_0827c708");
void movePoint(CISPosGeo *position, int distance, short heading) __asm__("FUN_0827c5d4");

CISPosHistory::CISPosHistory(CISPosFaltMan *falts) : m_falts(falts), m_way(0), m_state(State_Straight), m_direction(1), m_startWay(0), m_heading(0)
{
    reset();
}

int CISPosHistory::getDifference(short left, short right)
{
    int difference;
    if (left >= 0)
        difference = headingDifference(left, right);
    else
        difference = headingDifference(right, getVehicle()->m_direction);
    return difference;
}

void CISPosHistory::updateStates()
{
    for (CISPosFalt *falt = m_falts->m_used; falt; falt = falt->m_next) {
        switch (falt->m_state) {
        case CISPosFalt::State_53:
            if (falt->m_match.getMatchValue() <= 15) {
                falt->m_state = CISPosFalt::State_52;
                falt->m_84 = 0;
            }
        case CISPosFalt::State_52:
            if (falt->m_distance.m_heading > 30 || falt->m_offset < -10.0f) {
                falt->m_state = CISPosFalt::State_53;
                falt->m_84 = 0;
            }
            break;
        }
    }
}

void CISPosHistory::normalize()
{
    int minimum = 0x7fffffff;
    CISPosFalt *falt;
    for (falt = m_falts->m_used; falt; falt = falt->m_next) {
        int value = falt->m_match.getMaximum();
        if (value < minimum)
            minimum = value;
    }
    if (minimum > 0) {
        for (falt = m_falts->m_used; falt; falt = falt->m_next)
            falt->m_match.reduce(1);
    }
}

int CISPosHistory::rateDistance(CISPosFalt *falt)
{
    if (!falt)
        return 360;
    int distance;
    getDistance(falt->m_position, *getLastPosition(), &distance, 0);
    return distance * 2;
}

void CISPosHistory::updateHeading()
{
    short direction = getVehicle()->m_direction;
    m_heading = addHeading(direction, static_cast<short>(-getVehicle()->m_drift));
}

int CISPosHistory::rateEnd(CISPosFalt *falt)
{
    if (!falt)
        return 360;
    int distance;
    getDistance(falt->m_position, *getLastPosition(), &distance, 0);
    int margin = falt->m_distance.m_margin;
    int turn = turnAngle(falt->m_heading, falt->m_turn);
    int isTurning = turn && margin;
    if (isTurning) {
        int rest = static_cast<int>(falt->getPath()->getLength() + 0.5f) - falt->getOffset();
        int part = (margin - rest) * 16 / margin;
        short heading = turnHeading(falt->m_heading, -(turn * part >> 4));
        short difference = headingDifference(heading, m_heading);
        return ((distance + difference * 3) >> 1) + falt->m_92;
    }
    return rateHeading(falt);
}

int CISPosHistory::rateStart(CISPosFalt *falt)
{
    int result = 360;
    if (!falt)
        return result;
    int way;
    short end = static_cast<short>(toHeading(falt->getPath()->getEndAngle()) + 0.5f);
    short next = falt->m_endTurn;
    if (end != next) {
        int margin = falt->m_distance.m_margin;
        way = falt->m_distance.m_way;
        int turn = turnAngle(falt->m_endTurn, falt->m_heading);
        int isTurning = turn && margin;
        if (isTurning) {
            int offset = falt->getOffset() >= 0 ? falt->getOffset() : 0;
            int part = (margin - offset) * 16 / margin;
            turn = turn * part >> 4;
            short heading = turnHeading(static_cast<short>(toHeading(falt->getPath()->getEndAngle()) + 0.5f), turn);
            result = headingDifference(heading, getVehicle()->m_direction) + way + falt->m_92;
        } else {
            result = rateHeading(falt);
        }
    } else {
        way = falt->m_distance.m_way;
        int value = way * 3;
        result = ((abs(falt->m_distance.m_heading) + value) >> 1) + falt->m_92;
    }
    return result;
}

int CISPosHistory::rateCourse(CISPosFalt *falt)
{
    int result = 360;
    if (!falt)
        return result;
    if (falt->m_uturn.m_state) {
        return rateDistance(falt);
    }
    int isHeadingOnly = (m_falts->m_flags >> 9) & 1;
    if (!isHeadingOnly) {
        if (falt->isNearStart())
            result = rateStart(falt);
        else if (falt->isNearEnd())
            result = rateEnd(falt);
        else
            result = rateHeading(falt);
    } else {
        result = rateHeading(falt);
    }
    return result;
}

int CISPosHistory::rateRoundabout(CISPosFalt *falt)
{
    int result = 360;
    if (!falt)
        return result;
    m_direction = falt->getPath()->getAttributes()->get32() ? -1 : 1;
    if (getPosition()->m_car.isDrivingLeft())
        m_direction = -m_direction;
    switch (m_state) {
    case State_Straight:
    case State_Entering: {
        short heading = falt->m_distance.m_heading;
        heading += getDifference(m_heading, falt->m_heading);
        result = heading + 2 * falt->m_distance.m_way;
        if (falt->getPath()->getAttributes()->get48())
            result >>= 1;
        else
            result *= 2;
        break;
    }
    case State_Inside: {
        short heading = falt->m_distance.m_heading;
        heading += getDifference(m_heading, falt->m_heading);
        result = heading + 2 * falt->m_distance.m_way;
        if (falt->getPath()->getAttributes()->get48())
            result >>= 1;
        else
            result *= 2;
        break;
    }
    case State_Leaving:
        result = rateCourse(falt);
        if (falt->getPath()->getAttributes()->get48())
            result *= 2;
        else
            result >>= 1;
        break;
    }
    return result;
}

void CISPosHistory::rate(CISPosFalt *falt)
{
    if (!falt)
        return;
    int value;
    if (m_falts->m_state == CISPosFalt::State_58 && (falt->getState() == CISPosFalt::State_52 || falt->getState() == CISPosFalt::State_53))
        value = rateRoundabout(falt);
    else if (m_falts->m_serpentine > 0)
        value = rateOffRoad(falt);
    else if (m_falts->m_state == CISPosFalt::State_61)
        value = rateTunnel(falt);
    else if (falt->m_state == CISPosFalt::State_64)
        value = falt->m_match.getMatchValue() + 1;
    else
        value = rateCourse(falt);
    int offset = falt->getOffset();
    if (offset < 0) {
        if (m_falts->m_active == 1)
            value += labs(offset);
        else
            value += offset * offset * 4;
    } else {
        offset = static_cast<int>(falt->getPath()->getLength() + 0.5f) - falt->getOffset();
        if (offset < 0) {
            if (m_falts->m_active == 1)
                value += labs(offset);
            else
                value += offset * offset * 2;
        } else if (falt->m_state == CISPosFalt::State_52) {
            value -= falt->m_rank == 0;
        }
    }
    if (value < 0)
        value = 0;
    if (value > 360)
        value = 360;
    falt->m_match.add(value);
}

void CISPosHistory::enter()
{
    int side = m_direction;
    char direction = getVehicle()->m_turn > 0.0f ? side : -side;
    switch (m_state) {
    case State_Straight:
        if (direction > 0) {
            m_state = State_Entering;
            m_startWay = getVehicle()->m_wheelWay;
        }
        break;
    case State_Entering:
        if (direction < 0 || getVehicle()->m_wheelWay > m_startWay + 20)
            m_state = State_Inside;
        break;
    case State_Inside:
        if (direction > 0)
            m_state = State_Leaving;
        break;
    case State_Leaving:
        if (direction <= 0)
            m_state = State_Straight;
        break;
    }
}

void CISPosHistory::estimate()
{
    CISPosGeo position = *getLastPosition();
    m_way = static_cast<int>(getVehicle()->m_carSpeed / 3.6f);
    if (!m_way) {
        m_position = *getLastPosition();
        return;
    }
    if (getVehicle()->m_turn != 0.0f) {
        int radius = labs(static_cast<int>(1.0f / getVehicle()->m_turn));
        int angle = abs(static_cast<short>(m_way * getVehicle()->m_turn * 57.29578f));
        if (angle > 5) {
            short heading = getVehicle()->m_direction;
            if (getVehicle()->m_turn < 0.0f)
                heading = addHeading(heading, 90);
            else
                heading = addHeading(heading, -90);
            movePoint(&position, radius, heading);
            heading = addHeading(heading, 180);
            heading -= static_cast<int>(m_way * (getVehicle()->m_turn * 57.29578f));
            if (heading < 0)
                heading += 360;
            if (heading > 359)
                heading %= 360;
            movePoint(&position, radius, heading);
        } else {
            movePoint(&position, m_way, getVehicle()->m_direction);
        }
    } else {
        movePoint(&position, m_way, getVehicle()->m_direction);
    }
    m_position = position;
}

void CISPosHistory::updatePossibilities(CISPosFalt *falt)
{
    if (!falt)
        return;
    if ((m_falts->m_flags >> 1) & 1)
        falt->m_tunnel.update();
    if ((m_falts->m_flags >> 2) & 1)
        falt->m_parking.update();
}

void CISPosHistory::checkPossibilities(CISPosFalt *falt)
{
    if (!falt)
        return;
    if ((m_falts->m_flags >> 8) & 1)
        falt->m_tunnel.check();
    if ((m_falts->m_flags >> 12) & 1)
        falt->m_parking.check();
    if ((m_falts->m_flags >> 3) & 1)
        falt->m_restingArea.check();
    if ((m_falts->m_flags >> 4) & 1)
        falt->m_autoRoute.check();
    falt->m_frc.check();
    falt->m_oneway.check();
    falt->m_speed.check();
    if ((m_falts->m_flags >> 5) & 1)
        falt->m_uturn.check();
    falt->m_road.check();
}

void CISPosHistory::applyPossibilities()
{
    CISPosFalt *falt;
    for (falt = m_falts->m_used; falt; falt = falt->m_next) {
        if (falt->m_state != CISPosFalt::State_50)
            updatePossibilities(falt);
    }
    for (falt = m_falts->m_used; falt; falt = falt->m_next) {
        if (falt->m_state != CISPosFalt::State_50)
            checkPossibilities(falt);
    }
}

void CISPosHistory::update()
{
    m_falts->count();
    estimate();
    updateHeading();
    CISPosFalt *falt;
    for (falt = m_falts->m_used; falt; falt = falt->m_next) {
        if (falt->m_state != CISPosFalt::State_50) {
            falt->updateCar();
            m_falts->m_flags |= falt->getFlags();
        }
    }
    for (falt = m_falts->m_used; falt; falt = falt->m_next) {
        if (falt->m_state != CISPosFalt::State_50)
            rate(falt);
    }
    applyPossibilities();
    updateStates();
    m_falts->clearFixes();
    normalize();
}
