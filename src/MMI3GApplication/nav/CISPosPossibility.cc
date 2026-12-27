/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CISPosTwidC1ERKS_=0x08ee60da _ZN21CISPosJunctionPointerC1E10CISPosTwid=0x08ee616c _ZN21CISPosJunctionPointerD1Ev=0x08ee2520 __fpscr_values=0x09a61230 */
#include "CISPosIo.h"

extern const char s_file[] __asm__("s_09918084");
extern const char s_uturn[] __asm__("s_099180d4");
extern const char s_speed[] __asm__("s_099180e8");
extern const char s_frcLimited[] __asm__("s_099180fc");
extern const char s_frcLocked[] __asm__("s_09918120");
extern const char s_frcActive[] __asm__("s_09918144");
extern const char s_restingArea[] __asm__("s_0991815c");
extern const char s_parking[] __asm__("s_0991816c");
extern const char s_tunnel[] __asm__("s_0991817c");
extern const char s_onewayInit[] __asm__("s_09918190");
extern const char s_onewayKill[] __asm__("s_099181b0");
extern const char s_onewayActive[] __asm__("s_099181cc");
extern const char s_autoRoute[] __asm__("s_099181e8");
extern const short posCityLimits[] __asm__("d_099181fc");
extern const short posRoadLimits[] __asm__("d_0991820e");
extern const short posSpeedCategories[] __asm__("d_09918220");

void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");
float absolute(float value) __asm__("FUN_08049f68");

void CISPosRoadPossibility::check()
{
    if (m_falt) {
        if (m_falt->getPath()->getAttributes()->getState() || m_falt->getPath()->getAttributes()->getClass())
            m_12 = 0;
        else if (m_form || m_class)
            m_12 = 0;
        else if (m_12 <= 0 && m_falt->getPath()->getAttributes()->get28() && !m_20)
            m_12 = 300;
        else {
            m_12 -= getVehicle()->m_speed;
            if (m_12 < 0)
                m_12 = 0;
        }
    }
    if (getVehicle()->m_carSpeed < 80.0f && m_12 > 0)
        m_state = 2;
    else
        m_state = 0;
}

void CISPosTunnelPossibility::update()
{
    if (!m_falt)
        assertFailed(0, s_file, 248);
    if (m_falt->getPath()->getAttributes()->get56()) {
        switch (m_state) {
        case 0:
            m_state = 1;
            break;
        case 1:
            if (m_12 > 50) {
                m_state = 2;
                m_12 = 0;
            } else {
                m_12 += getVehicle()->m_speed;
            }
            break;
        case 2:
            if (m_falt->m_offset < 50.0f) {
                CISPosJunctionPointer junction(m_falt->getPath()->getTwid());
                IPathJunction *paths = junction.get();
                if (!paths || !paths->getAmount()) {
                    m_state = 3;
                    m_12 = 0;
                } else {
                    for (int i = 1; i < paths->getAmount(); i++) {
                        if (paths->getPath(i)->getAttributes()->getClass() <= m_falt->getPath()->getAttributes()->getClass()) {
                            if (!paths->getPath(i)->getAttributes()->get56()) {
                                m_state = 3;
                                m_12 = 0;
                                break;
                            }
                        }
                    }
                }
            }
            break;
        case 3:
            if (m_falt->isNearStart())
                m_state = 0;
            break;
        }
    }
    CISPosFaltMan &falts = getPosition()->m_falts;
    if (m_state == 2)
        falts.m_flags |= 0x100;
}

void CISPosTunnelPossibility::inherit(const CISPosTunnelPossibility *other, int isKept)
{
    CISPosPossibility::inherit(other, isKept);
    if (isKept) {
        if (other) {
            m_12 = other->m_12;
            return;
        }
    }
    m_12 = 0;
}

void CISPosUturnPossibility::check()
{
    if (m_falt && m_falt->m_uturn.m_state) {
        switch (m_state) {
        case 1:
            m_state = 2;
            break;
        case 2:
            if (m_falt->m_distance.m_heading > 135) {
                m_state = 3;
            } else if (m_falt->m_distance.m_heading <= 44) {
                if (m_falt->m_state == CISPosFalt::State_54)
                    m_falt->m_state = CISPosFalt::State_53;
                m_falt->m_84 = 0;
                m_state = 0;
            }
            if (absolute(getVehicle()->m_turn) > 0.05)
                m_falt->m_84 = 0;
            if (m_falt->m_84 > 5)
                m_falt->reduceMatch(m_falt->m_84 - 5, s_uturn);
            break;
        case 3:
            m_state = 0;
            break;
        }
    }
}

void CISPosSpeedPossibility::check()
{
    if (!m_falt)
        return;
    const short *limits = posSpeedCategories;
    int speed = m_falt->getPath()->getAttributes()->get8();
    int index = 0;
    int i = 0;
    while (limits[i]) {
        index = i;
        if (speed >= limits[i])
            break;
        i++;
    }
    if (index < 1 || index > 7)
        return;
    CISPosFaltMan &falts = getPosition()->m_falts;
    if (((falts.m_flags >> 4) & 1) || !m_falt->getPath()->getAttributes()->getState() || m_falt->getPath()->getAttributes()->get52() || m_falt->getPath()->getAttributes()->getClass() <= 1)
        limits = posCityLimits;
    else
        limits = posRoadLimits;
    int excess = static_cast<int>(getVehicle()->m_carSpeed) - limits[index];
    if (excess > 0) {
        if (falts.m_active == 1) {
            int difference = excess - m_12;
            if (difference > 0) {
                m_12 = excess;
                m_falt->reduceMatch(difference, s_speed);
            }
        } else {
            m_12 = excess;
            excess >>= 3;
            if (excess)
                m_falt->reduceMatch(excess, s_speed);
        }
    }
}

void CISPosFrcPossibility::check()
{
    if (!m_falt)
        return;
    switch (m_state) {
    case 0:
        m_state = 2;
        switch (m_falt->getPath()->getAttributes()->getClass()) {
        case 9:
            m_falt->reduceMatch(50, s_frcLimited);
            break;
        case 10:
            m_falt->reduceMatch(75, s_frcLocked);
            break;
        }
        break;
    case 2:
        if (getPosition()->m_falts.m_active > 1) {
            if (m_falt->getPath()->getAttributes()->getClass() > 9)
                m_falt->reduceMatch(5, s_frcActive);
            else if (m_falt->getPath()->getAttributes()->getClass() == 9)
                m_falt->reduceMatch(1, s_frcActive);
        }
        break;
    }
}

void CISPosRestingAreaPossibility::check()
{
    if (!m_falt)
        assertFailed(0, s_file, 681);
    int excess = (static_cast<int>(getVehicle()->m_carSpeed) - 100) >> 1;
    if (excess > 0) {
        if (m_falt->getPath()->getAttributes()->get52())
            m_falt->reduceMatch(excess, s_restingArea);
        else
            m_falt->decreaseMatch(excess, s_restingArea);
    }
}

void CISPosParkingPossibility::update()
{
    if (!m_falt)
        assertFailed(0, s_file, 577);
    int state = m_state;
    if (m_falt->getPath()->getAttributes()->get40() || m_falt->getPath()->getAttributes()->get44()) {
        switch (m_state) {
        case 0:
            if (m_falt->getPath()->getAttributes()->get40() || m_falt->getPath()->getAttributes()->get44()) {
                m_state = 2;
            } else if (!(m_falt->getPath()->getLength() < 5.0f)) {
                if (!(m_falt->m_offset > m_falt->getPath()->getLength() - 5.0f))
                    m_state = 1;
            } else if (!(m_falt->m_offset > 0.0f)) {
                m_state = 1;
            }
            break;
        case 1:
            if (m_falt->m_offset < 35.0f) {
                CISPosJunctionPointer junction(m_falt->getPath()->getTwid());
                IPathJunction *paths = junction.get();
                if (!paths || !paths->getAmount()) {
                    m_state = 2;
                } else {
                    for (int i = 1; i < paths->getAmount(); i++) {
                        if (paths->getPath(i)->getAttributes()->getClass() <= m_falt->getPath()->getAttributes()->getClass()) {
                            if (paths->getPath(i)->getAttributes()->get40() || paths->getPath(i)->getAttributes()->get44()) {
                                m_state = 2;
                                break;
                            }
                        }
                    }
                }
            }
            break;
        case 3:
            m_state = 0;
            break;
        }
    } else {
        m_state = 0;
    }
    CISPosFaltMan &falts = getPosition()->m_falts;
    if ((m_state == 2) & (state != 2)) {
        falts.m_flags |= 0x1000;
        m_falt->m_state = CISPosFalt::State_56;
        m_falt->m_84 = 0;
        m_falt->m_geometry.estimate(m_falt->getPath());
    }
}

void CISPosParkingPossibility::check()
{
    CISPosFaltMan &falts = getPosition()->m_falts;
    if (m_state == 2 || ((falts.m_flags >> 12) & 1)) {
        int excess = (static_cast<int>(getVehicle()->m_carSpeed) - 25) >> 1;
        if (excess > 0) {
            if (m_falt->getPath()->getAttributes()->get40() || m_falt->getPath()->getAttributes()->get44())
                m_falt->reduceMatch(excess, s_parking);
            else
                m_falt->decreaseMatch(excess, s_parking);
        }
    }
}

void CISPosTunnelPossibility::check()
{
    CISPosFaltMan &falts = getPosition()->m_falts;
    if (m_state == 2 || ((falts.m_flags >> 8) & 1)) {
        if ((getPosition()->m_car.getSatellites()->m_fix & 3) > 2) {
            if (m_state == 2 && falts.m_active > 1)
                m_falt->reduceMatch(2, s_tunnel);
            else if (!m_falt->getPath()->getAttributes()->get56())
                m_falt->decreaseMatch(2, s_tunnel);
        } else {
            if (m_state == 2 && falts.m_active > 1)
                m_falt->decreaseMatch(2, s_tunnel);
            else if (!m_falt->getPath()->getAttributes()->get56())
                m_falt->reduceMatch(2, s_tunnel);
        }
    }
}

void CISPosOnewayPossibility::check()
{
    if (!m_falt)
        return;
    switch (m_state) {
    case 0:
        m_state = 2;
        if (getPosition()->isClosed(m_falt->getPath())) {
            m_falt->reduceMatch(50, s_onewayInit);
            IPathAttributes *attributes = m_falt->getPath()->getAttributes();
            if (attributes->getState() == 5 || attributes->getState() == 3 || attributes->getState() == 1 || attributes->getState() == 0)
                m_falt->kill(s_onewayKill, 0);
        }
        break;
    case 2:
        if (getPosition()->m_falts.m_active > 1 && getPosition()->isClosed(m_falt->getPath()))
            m_falt->reduceMatch(5, s_onewayActive);
        break;
    }
}

void CISPosSpeedPossibility::inherit(const CISPosSpeedPossibility *other, int isKept)
{
    CISPosPossibility::inherit(other, isKept);
    if (isKept) {
        if (other) {
            m_12 = other->m_12;
            return;
        }
    }
    m_12 = 0;
}

void CISPosAutoRoutePossibility::check()
{
    if (!m_falt)
        return;
    switch (m_state) {
    case 0:
        m_state = 1;
        break;
    case 1:
        if (!m_falt->getPath()->getAttributes()->getState() && m_falt->isBest())
            m_state = 2;
        break;
    case 2:
        if (m_falt->getPath()->getAttributes()->getState()) {
            int excess = static_cast<int>(getVehicle()->m_carSpeed) - 150;
            if (excess > 0)
                m_falt->reduceMatch((excess >> 3) + 1, s_autoRoute);
            if (m_falt->isBest())
                m_state = 3;
        }
        break;
    case 3:
        m_state = 0;
        break;
    }
}

void CISPosRoadPossibility::inherit(const CISPosRoadPossibility *other, int isKept)
{
    CISPosPossibility::inherit(other, isKept);
    if (isKept) {
      if (other) {
        m_12 = other->m_12;
        m_form = other->m_falt->getPath()->getAttributes()->getState();
        m_class = other->m_falt->getPath()->getAttributes()->getClass();
        m_20 = other->m_falt->getPath()->getAttributes()->get28();
        return;
      }
    }
    m_12 = 0;
    m_form = 7;
    m_class = 11;
    m_20 = 0;
}
