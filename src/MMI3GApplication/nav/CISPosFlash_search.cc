/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CISPosHitC1Eiiff=0x08ee232c _ZN10CISPosHitsC1Eiiiiiii=0x08ee238c _ZN8CISPosXYC1Ev=0x08ee22bc _ZN10CISPosTwidC1Eii=0x08ee22d8 _ZN21CISPosJunctionPointerC1Eii=0x08ee24dc _ZN21CISPosJunctionPointerD1Ev=0x08ee2520 sqrtf=0x08049788 __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 */
#include "CISPos.h"

extern SPosTrace posDetailTrace __asm__("d_09d2ab18");
extern const char s_result[] __asm__("s_099176bc");
extern const char s_noFalt[] __asm__("s_099176e0");
extern const char s_noMap[] __asm__("s_099176ec");
extern UInt16 posSearchTime __asm__("d_09a5b284");
extern UInt16 posRepeatTime __asm__("d_09a5b286");
extern UInt16 posRepeatWay __asm__("d_09a5b288");

int xacCheckMark() __asm__("FUN_08235cbc");
int isMapAvailable() __asm__("FUN_08ee8898");
void movePosition(CISPosGeo *position, int x, int y) __asm__("FUN_0827c5a4");
float squareRoot(float value) __asm__("FUN_08049788");

class CISPosJunctionPointer {
public:
    CISPosJunctionPointer(int vid, int isReverse);
    ~CISPosJunctionPointer();
    IPathJunction *get() const __asm__("FUN_08ee253c");

private:
    IPathJunction *m_junction;
};

int CISPosFlash::check(CISPosHits &hits, IPath *path)
{
    if (path->getAttributes()->getClass() > hits.getMaximumClass())
        return 0;
    if (path->getAttributes()->isTunnel())
        return 0;
    if (path->getAttributes()->get40() || path->getAttributes()->get44())
        return 0;
    if (path->getAttributes()->get48())
        return 0;
    if (!hits.isForced() && !path->getAttributes()->getState())
        return 0;
    if (hits.isNew() && path->getAttributes()->getState())
        return 0;
    bool isConnected = false;
    if (getKernel()->m_lastVid) {
        if (getKernel()->m_lastVid == path->getTwid().getVid()) {
            isConnected = true;
        } else {
            for (int i = 0; i < 2 && !isConnected; i++) {
                CISPosJunctionPointer junction(getKernel()->m_lastVid, i == 0);
                IPathJunction *paths = junction.get();
                if (paths) {
                    for (int j = 1; j < paths->getAmount(); j++) {
                        if (paths->getPath(j)->getTwid().getVid() == path->getTwid().getVid()) {
                            isConnected = true;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (!isConnected) {
        if (path->getAttributes()->get8() < hits.getMinimumSpeed())
            return 0;
        if (path->getAttributes()->getClass() > 9)
            return 0;
        if (path->getAttributes()->get56())
            return 0;
    }
    float length = path->getLength();
    if (length < hits.getMinimumLength())
        return 0;
    CISPosXY foot;
    float distance;
    float offset = path->getOffset(toMap(*getLastPosition()), foot, distance, -1.0f);
    float rest = length - offset;
    if (rest < 0.0f)
        distance += -2.0f * rest;
    if (rest > length)
        distance += (rest - length) * 2.0f;
    if (distance > hits.getRadius())
        return 0;
    bool isReverse = false;
    float heading = toHeading(getVehicle()->m_direction);
    float difference = angleDifference(heading, path->getAngle(offset));
    if (difference > 90.0f)
        isReverse = true;
    bool isClosed = false;
    if (isReverse) {
        int side = getPosition()->m_car.isDrivingLeft();
        if (path->getAttributes()->isClosed(side))
            isClosed = true;
    }
    bool isOppositeClosed = false;
    if (!isReverse) {
        int side = getPosition()->m_car.isDrivingLeft() ^ 1;
        if (path->getAttributes()->isClosed(side))
            isOppositeClosed = true;
    }
    if (isClosed || isOppositeClosed) {
        if (path->getAttributes()->getState() == 0)
            return 0;
        if (path->getAttributes()->getState() == 1)
            return 0;
        if (path->getAttributes()->getState() == 3)
            return 0;
        if (path->getAttributes()->getState() == 5)
            return 0;
        if (!(path->getAttributes()->getClass() > 1))
            return 0;
    }
    if (!path->getAttributes()->get52()) {
        int angle = hits.getAngle();
        if (distance < hits.getRadius() / 2)
            angle *= 2;
        if (difference > angle && difference < 180 - angle)
            return 0;
    }
    int direction = path->getTwid().isReverse();
    if (isReverse) {
        direction ^= 1;
        rest = length - rest;
    }
    hits.add(CISPosHit(path->getTwid().getVid(), direction, rest, distance));
    return 1;
}

void CISPosFlash::find(CISPosHits &hits)
{
    CISPosGeo minimum = *getLastPosition();
    CISPosGeo maximum = *getLastPosition();
    movePosition(&minimum, -hits.getRadius(), hits.getRadius());
    movePosition(&maximum, hits.getRadius(), -hits.getRadius());
    IPath *path = getPosition()->getMap()->getFirst(toMap(minimum), toMap(maximum));
    while (path) {
        check(hits, path);
        delete path;
        path = getPosition()->getMap()->getNext();
    }
    if (m_96 == 60)
        hits.sortByTunnel();
    else
        hits.sort();
    m_callback.call(*getLastPosition(), hits.getRadius(), hits.getAmount());
    if (hits.getAmount()) {
        CISPosGeo position = *getLastPosition();
        movePosition(&position, hits.getRadius(), hits.getRadius());
        navTrace(&posStartTrace, s_result, position.m_x, position.m_y);
    }
}

static inline int hasFalt(int vid, int isReverse)
{
    CISPosFaltMan &falts = getPosition()->m_falts;
    CISPosTwid twid(vid, isReverse);
    for (CISPosFalt *falt = falts.m_used; falt; falt = falt->m_next) {
        if (falt->getPath()->getTwid() == twid)
            return 1;
    }
    return 0;
}

int CISPosFlash::createFalts(CISPosHits &hits, int maximum, CISPosFalt *parent)
{
    CISPosFaltMan &falts = getPosition()->m_falts;
    short amount = 0;
    for (int i = 0; i < hits.getAmount(); i++) {
        const CISPosHit &hit = hits[i];
        if (hasFalt(hit.getVid(), hit.isReverse()))
            continue;
        CISPosFalt *falt = falts.create(hit.getVid(), hit.isReverse());
        if (!falt) {
            navTrace(&posDetailTrace, s_noFalt);
            return amount;
        }
        falts.start(falt);
        falt->m_offset = hit.getOffset();
        if (falt->updateTolerance(1) < 35.0f)
            falt->m_tolerance = 35.0f;
        if (parent) {
            falt->inheritGeometry(parent);
            falt->setMatchValue(parent->m_match.getMatchValue() >> 1);
        }
        amount++;
        if (amount >= maximum)
            break;
    }
    return amount;
}

int CISPosFlash::isTooEarly()
{
    int age = getVehicle()->m_time - m_wayTime;
    if (age >= 0 && age < posSearchTime)
        return 1;
    int mark = xacCheckMark();
    if (getPosition()->hasFix()) {
        int age = getVehicle()->m_time - m_time;
        if ((mark == m_mark || (age >= 0 && age < posRepeatTime)) && getPosition()->m_car.getWay() - m_way <= posRepeatWay)
            return 1;
    }
    m_way = getPosition()->m_car.getWay();
    m_time = m_wayTime = getVehicle()->m_time;
    m_mark = mark;
    return 0;
}

int CISPosFlash::search(int isForced, int isNew, CISPosFalt *falt)
{
    if (isTooEarly())
        return -1;
    if (!isMapAvailable()) {
        navTrace(&posDetailTrace, s_noMap);
        return 0;
    }
    int speed = static_cast<int>(getVehicle()->m_carSpeed);
    int minimumSpeed;
    if (speed > 170)
        minimumSpeed = 131;
    else if (speed > 140)
        minimumSpeed = 101;
    else if (speed > 130)
        minimumSpeed = 91;
    else if (speed > 110)
        minimumSpeed = 71;
    else if (speed > 90)
        minimumSpeed = 51;
    else if (speed > 70)
        minimumSpeed = 31;
    else if (speed > 50)
        minimumSpeed = 11;
    else
        minimumSpeed = 0;
    int radius = 25;
    if (!(getVehicle()->m_carSpeed < 15.0f)) {
        short extra = (static_cast<int>(getVehicle()->m_carSpeed) * 25 - 375) / 35;
        if (extra > 25)
            extra = 25;
        radius = extra + 25;
    }
    CISPosHits hits(radius, 25, 10, 9, minimumSpeed, isForced, isNew);
    int amount = 0;
    find(hits);
    if (hits.getAmount() > 0)
        amount = createFalts(hits, 2, falt);
    return amount;
}

float CISPosFlash::getWeight(IPath *path, int direction, int radius, CISPosGeo position, int angle, float &offset, int &isReverse)
{
    if (path->getAttributes()->getClass() > 9)
        return -1.0f;
    if (path->getAttributes()->isTunnel())
        return -1.0f;
    if (path->getAttributes()->get40() || path->getAttributes()->get44())
        return -1.0f;
    CISPosXY foot;
    float distance;
    float start = path->getOffset(toMap(position), foot, distance, -1.0f);
    float length = path->getLength();
    offset = length - start;
    if (offset < 0.0f)
        distance += offset * -2.0f;
    if (offset > length)
        distance += (offset - length) * 2.0f;
    if (distance > radius)
        return -1.0f;
    bool isOpposite = false;
    float heading = toHeading(direction);
    float difference = angleDifference(heading, path->getAngle(start));
    if (difference > 90.0f)
        isOpposite = true;
    bool isClosed = false;
    if (isOpposite) {
        int side = getPosition()->m_car.isDrivingLeft();
        if (path->getAttributes()->isClosed(side))
            isClosed = true;
    }
    bool isOppositeClosed = false;
    if (!isOpposite) {
        int side = getPosition()->m_car.isDrivingLeft() ^ 1;
        if (path->getAttributes()->isClosed(side))
            isOppositeClosed = true;
    }
    if (isClosed || isOppositeClosed) {
        if (path->getAttributes()->getState() == 0)
            return -1.0f;
        if (path->getAttributes()->getState() == 1)
            return -1.0f;
        if (path->getAttributes()->getState() == 3)
            return -1.0f;
        if (path->getAttributes()->getState() == 5)
            return -1.0f;
        if (!(path->getAttributes()->getClass() > 1))
            return -1.0f;
    }
    if (!path->getAttributes()->get52()) {
        int limit = angle;
        if (distance < radius / 2)
            limit *= 2;
        if (difference > limit && difference < 180 - limit)
            return -1.0f;
    }
    isReverse = path->getTwid().isReverse();
    if (isOpposite) {
        isReverse ^= 1;
        offset = length - offset;
    }
    if (!(difference < 90.0f))
        difference -= 180.0f;
    return squareRoot(difference * difference + distance * distance);
}

IPath *CISPosFlash::findBest(CISPosGeo position, int direction, int radius, int angle, float &weight, float &offset, int &isReverse)
{
    CISPosGeo minimum = position;
    CISPosGeo maximum = position;
    movePosition(&minimum, -radius, radius);
    movePosition(&maximum, radius, -radius);
    weight = -1.0f;
    IPath *best = 0;
    IPath *path = getPosition()->getMap()->getFirst(toMap(minimum), toMap(maximum));
    while (path) {
        float pathOffset;
        int isPathReverse;
        float pathWeight = getWeight(path, direction, radius, position, angle, pathOffset, isPathReverse);
        if (!(pathWeight < 0.0f) && (weight < 0.0f || pathWeight < weight)) {
            delete best;
            best = path;
            weight = pathWeight;
            offset = pathOffset;
            isReverse = isPathReverse;
        } else {
            delete path;
        }
        path = getPosition()->getMap()->getNext();
    }
    return best;
}
