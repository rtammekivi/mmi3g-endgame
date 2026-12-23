/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: labs=0x08049574 __fpscr_values=0x09a61230 */
#include "CISPos.h"

extern const char s_noMode[] __asm__("s_099183f4");

int headingDifference(short left, short right) __asm__("FUN_08e80d30");
int turnAngle(short from, short to) __asm__("FUN_08e80cf8");
int cosine(short angle) __asm__("FUN_08e80c3c");
extern "C" int abs(int value) __asm__("FUN_0804cdac");
extern "C" long labs(long value);

void CISPosMover::adjust(CISPosFalt *falt)
{
    if (!falt || (!getLastPosition()->m_x && !getLastPosition()->m_y))
        return;
    int difference = headingDifference(falt->m_heading, getVehicle()->m_direction);
    if (difference > 60)
        return;
    short weight = difference / 5 + 1;
    short direction = getVehicle()->m_direction;
    float offset = falt->getPath()->getHeadingOffset(toMap(*getLastPosition()), toHeading(direction));
    float delta = falt->getPath()->getLength() - offset - falt->m_offset;
    if (delta == 0.0f)
        return;
    float step;
    if (delta < 0.0f && m_falts->m_serpentine > 0) {
        step = 0.0f;
    } else {
        step = delta / weight;
        if (step == 0.0f)
            step = delta > 0.0f ? 1.0f : -1.0f;
    }
    if (falt->m_offset >= 0.0f) {
        if (!(falt->m_offset > falt->getPath()->getLength())) {
            if (falt->m_offset + step < 0.0f)
                step = -falt->m_offset;
        } else if (step > 0.0f) {
            step = 0.0f;
        }
    } else {
        if (step < 0.0f)
            step = 0.0f;
        else if (falt->m_offset + step > falt->getPath()->getLength())
            step = falt->getPath()->getLength() - falt->m_offset;
    }
    falt->m_offset += step;
}

void CISPosMover::checkRoad(CISPosFalt *falt, int difference)
{
    if (!falt)
        return;
    if (falt->m_offset < 0.0f && !falt->m_distance.m_20 && m_falts->m_amount == 1 && falt->m_state == CISPosFalt::State_53) {
        if (!falt->m_100) {
            falt->m_100 = getVehicle()->m_direction + 90;
            if (!falt->m_100)
                falt->m_100 = 360;
        }
        difference = headingDifference(getVehicle()->m_direction, falt->m_100);
    } else {
        falt->m_100 = 0;
    }
    if (difference >= 65 && difference <= 115 && falt->m_rank <= 1 && falt->m_state == CISPosFalt::State_53) {
        falt->m_96 += getVehicle()->m_speed;
        if (falt->getPath()->getAttributes()->getClass() == 1)
            return;
        if (getVehicle()->m_carSpeed >= 30.0f)
            return;
        int limit = 9999;
        switch (falt->getPath()->getAttributes()->getState()) {
        case 1:
            limit = 32;
            break;
        case 2:
            limit = 22;
            break;
        case 3:
            limit = 17;
            break;
        case 4:
            limit = 12;
            break;
        }
        if (labs(falt->m_96) > limit) {
            for (int i = 0; i < m_falts->m_amount; i++) {
                if (i != falt->m_rank) {
                    CISPosFalt *other = m_falts->m_order.m_falts[i];
                    if (other && (other->getState() == CISPosFalt::State_53 || other->getState() == CISPosFalt::State_52 || other->getState() == CISPosFalt::State_56))
                        return;
                }
            }
            getPosition()->m_flash.reset();
            int isNew = falt->getPath()->getAttributes()->getState() == 0;
            int isForced = getPosition()->m_car.isTurning() ^ 1;
            if (!getPosition()->m_flash.search(isForced, isNew, 0))
                leaveRoad(falt);
        }
    } else if (falt->m_96) {
        if (falt->m_96 > 0) {
            falt->m_96 -= abs(getVehicle()->m_speed);
            if (falt->m_96 < 0)
                falt->m_96 = 0;
        } else {
            falt->m_96 += abs(getVehicle()->m_speed);
            if (falt->m_96 > 0)
                falt->m_96 = 0;
        }
    }
}

void CISPosMover::move(CISPosFalt *falt)
{
    if (!falt)
        return;
    int speed = getVehicle()->m_speed;
    if (!falt->getPath()->getAttributes()->get48() && m_falts->m_serpentine <= 0 && m_falts->m_state != CISPosFalt::State_61) {
        int difference = headingDifference(getVehicle()->m_direction, falt->m_heading);
        checkRoad(falt, difference);
        if ((falt->m_state == CISPosFalt::State_54 || falt->isInside()) && difference > 59) {
            int way = ((speed * cosine(difference + 90) >> 7) + 1) >> 1;
            speed = way;
            if (way != getVehicle()->m_speed) {
                falt->m_92 += labs(way - getVehicle()->m_speed);
            }
        }
    }
    falt->m_offset -= speed;
    if (speed)
        adjust(falt);
    if (getVehicle()->m_speed < 0 && falt->m_offset > falt->getPath()->getLength()) {
        if (goBack(falt))
            return;
    }
    if (!falt->m_88 && falt->m_offset < 12.0f && getVehicle()->m_speed > 0) {
        connect(falt);
        return;
    }
    if (!falt->m_88 && falt->m_offset < 25.0f && getVehicle()->m_speed > 0 && headingDifference(getVehicle()->m_direction, falt->m_heading) > 45) {
        connect(falt);
        return;
    }
    if (falt->m_offset <= 0.0f) {
        connect(falt);
        if (falt->m_state != CISPosFalt::State_50 && falt->m_offset < -falt->m_tolerance)
            falt->kill(0, 0);
    }
}

void CISPosMover::moveOnParking(CISPosFalt *falt)
{
    if (!falt)
        return;
    if (falt->m_geometry.getDistance(getLastPosition()) > 150 || getVehicle()->m_carSpeed > 50.0f)
        falt->kill(0, 0);
}

void CISPosMover::moveWaiting(CISPosFalt *falt)
{
    if (!falt)
        return;
    int heading = falt->m_distance.m_heading;
    falt->m_baseTolerance -= getVehicle()->m_speed;
    if (heading > 39) {
        if (!falt->m_distance.m_lastWay && !falt->m_distance.m_way)
            return;
        if (falt->m_distance.m_way <= falt->m_distance.m_lastWay)
            return;
        if (falt->getPath()->getAttributes()->get40() || falt->getPath()->getAttributes()->get44() || (falt->getPath()->getLength() >= 35.0f && !falt->getPath()->getAttributes()->get20())) {
            if (heading > 64)
                return;
            short road = falt->m_heading;
            int turn = turnAngle(getVehicle()->m_direction, road);
            int side = falt->getPath()->getAttributes()->get32();
            if (turn < 0) {
                if (!side)
                    goto done;
            }
            if (turn > 0) {
                if (side)
                    goto done;
            }
            return;
done:;
        }
    }
    falt->m_state = CISPosFalt::State_53;
    falt->m_baseTolerance = 0.0f;
    falt->m_84 = 0;
    falt->updateTolerance(1);
    CISPosFalt *best = m_falts->best();
    if (best && falt->m_match.getMean() < best->m_match.getMean()) {
        falt->inheritGeometry(best);
        falt->m_match.raise(1);
    }
    adjust(falt);
}

void CISPosMover::update(CISPosFalt *falt)
{
    if (!falt)
        return;
    falt->m_84 += abs(getVehicle()->m_speed);
    switch (falt->m_state) {
    case CISPosFalt::State_50:
        break;
    case CISPosFalt::State_52:
    case CISPosFalt::State_53:
        if (falt->m_distance.m_heading > 70 && m_falts->m_serpentine <= 0 && m_falts->m_state != CISPosFalt::State_61)
            checkTurn(falt);
        move(falt);
        break;
    case CISPosFalt::State_62:
        move(falt);
        moveZombie(falt);
        break;
    case CISPosFalt::State_54:
        if (falt->m_uturn.m_state == 3) {
            checkTurn(falt);
            falt->kill(0, 0);
        } else {
            move(falt);
        }
        break;
    case CISPosFalt::State_56:
        moveOnParking(falt);
        break;
    case CISPosFalt::State_51:
        moveWaiting(falt);
        break;
    case CISPosFalt::State_64:
        moveOffRoad(falt);
        break;
    default:
        navTrace(&posStateTrace, s_noMode, falt->m_state);
        falt->m_state = CISPosFalt::State_50;
        break;
    }
}
