/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CISPosTwidC1Eii=0x08ee22d8 _ZN10CISPosTwidC1ERKS_=0x08ee60da _ZN21CISPosJunctionPointerC1Eii=0x08ee24dc _ZN21CISPosJunctionPointerC1E10CISPosTwid=0x08ee616c _ZN21CISPosJunctionPointerD1Ev=0x08ee2520 __movstrSI12_i4=0x0804d180 __fpscr_values=0x09a61230 _ZN10CISPosTwidC1Ev=0x08ee60c6 _ZN8CISPosXYC1Ev=0x08ee22bc */
#include "CISPos.h"

extern const char s_newFalt[] __asm__("s_09917a14");
extern const char s_goBack[] __asm__("s_09917a24");
extern const char s_offRoad[] __asm__("s_09917a34");

int hasClass(IPath *path, int *maximum) __asm__("FUN_08ee62bc");
int isDrivingLeft(CISPosMainObj *position, IPath *path) __asm__("FUN_08ee6120");

int CISPosConnector::hasFalt(int vid, int isReverse)
{
    CISPosTwid twid(vid, isReverse);
    for (CISPosFalt *falt = m_man->m_used; falt; falt = falt->m_next) {
        if (falt->m_state != CISPosFalt::State_50 && falt->getPath()->getTwid() == twid)
            return 1;
    }
    return 0;
}

int hasClass(IPath *path, int *maximum)
{
    if (!maximum)
        return 1;
    if (path->getAttributes()->getClass() > *maximum)
        return 0;
    return 1;
}

int CISPosConnector::isPossible(IPath *path)
{
    int isReverse = getPosition()->m_car.isDrivingLeft() ^ 1;
    if (path->getAttributes()->isClosed(isReverse)) {
        if (path->getAttributes()->getState() == 1 || path->getAttributes()->getState() == 3 || path->getAttributes()->getState() == 0 ||
            path->getAttributes()->getState() == 5 || path->getAttributes()->get20() || path->getAttributes()->get48() ||
            path->getAttributes()->get40() || path->getAttributes()->get44())
            return 0;
    }
    return 1;
}

CISPosFalt *CISPosConnector::follow(IPath *path, CISPosFalt *falt)
{
    if (!falt)
        return 0;
    if (!isPossible(path))
        return 0;
    if (path->getAttributes()->get48() && falt->getPath()->getAttributes()->get48())
        return 0;
    CISPosFalt *next = succeed(path->getTwid(), falt);
    if (next) {
        if (falt->m_state == CISPosFalt::State_52)
            next->m_baseTolerance = falt->m_offset;
        else if (falt->m_state == CISPosFalt::State_53)
            next->m_baseTolerance = falt->m_offset;
        next->m_state = CISPosFalt::State_51;
    }
    return next;
}

void CISPosConnector::connect(CISPosFalt *falt)
{
    short i;
    int isMoved = 0;
    int isConnected = 0;
    if (!falt)
        return;
    if (m_man->m_serpentine > 0 || m_man->m_state == CISPosFalt::State_61) {
        int maximum = falt->getPath()->getAttributes()->getClass();
        if (maximum <= 3)
            maximum = 4;
        falt->enumerate(hasClass, &maximum);
    }
    for (i = 1; i < falt->getSuccessorAmount(); i++) {
        IPath *path = falt->getSuccessor(i);
        if (path->getTwid().getVid() == falt->getPath()->getTwid().getVid() || !isPossible(path))
            continue;
        int isFollowing = 0;
        int limit = path->getAttributes()->get52() ? 45 : 15;
        short heading = static_cast<short>(toHeading(path->getStartAngle()) + 0.5f);
        if (getPosition()->m_history.getDifference(getVehicle()->m_direction, heading) <= 14)
            isFollowing = 1;
        else if (falt->getTurnDifference(path) < limit)
            isFollowing = 1;
        else if (falt->getPath()->getAttributes()->get48() && path->getAttributes()->get48())
            isFollowing = 1;
        else if (m_man->m_serpentine > 0)
            isFollowing = 1;
        else if (m_man->m_state == CISPosFalt::State_61)
            isFollowing = 1;
        else if (!(falt->m_offset > 0.0f) && !falt->m_88)
            isFollowing = 1;
        if (!(falt->m_offset > 0.0f) || falt->m_88) {
            if (isFollowing && !getPosition()->isClosed(path)) {
                CISPosFalt *next = succeed(path->getTwid(), falt);
                if (next) {
                    next->m_offset += falt->m_offset;
                    isMoved = 1;
                    int state = falt->m_state;
                    next->m_state = state;
                    if (state == CISPosFalt::State_62)
                        next->m_state = CISPosFalt::State_53;
                }
            } else {
                if (hasFalt(path->getTwid().getVid(), 1))
                    continue;
                follow(path, falt);
            }
            isConnected = 1;
        } else if (!isFollowing) {
            if (!hasFalt(path->getTwid().getVid(), 1)) {
                follow(path, falt);
                isConnected = 1;
            }
        }
    }
    if (isConnected)
        falt->m_88 = 1;
    if (isMoved)
        falt->kill(s_newFalt, 0);
}

int CISPosConnector::goBack(CISPosFalt *falt)
{
    if (!falt)
        return 0;
    int isMoved = 0;
    int isReverse = falt->getPath()->getTwid().isReverse() ^ 1;
    CISPosJunctionPointer junction(falt->getPath()->getTwid().getVid(), isReverse);
    if (!junction.isValid())
        return 0;
    IPathJunction *paths = junction.get();
    for (int i = 1; i < paths->getAmount(); i++) {
        IPath *path = paths->getPath(i);
        if (path->getAttributes()->getClass() > 9)
            continue;
        if (path->getTwid().getVid() == paths->getPath(0)->getTwid().getVid())
            continue;
        isMoved = 1;
        CISPosFalt *next = succeed(path->getTwid().getVid(), path->getTwid().isReverse() ^ 1, falt);
        if (!next)
            break;
        next->m_offset = falt->m_offset - static_cast<int>(falt->getPath()->getLength() + 0.5f);
        if (next->m_offset < 0.0f)
            next->m_offset = 1.0f;
        if (next->m_offset >= path->getLength())
            next->m_offset = path->getLength() - 1.0f;
        next->m_state = CISPosFalt::State_53;
    }
    if (isMoved) {
        falt->kill(s_goBack, 0);
        return 1;
    }
    return 0;
}

void CISPosConnector::turn(CISPosFalt *falt)
{
    if (!falt)
        return;
    CISPosFalt *next = succeed(falt->getPath()->getTwid(), falt);
    if (next) {
        next->m_position = falt->m_position;
        next->m_offset = falt->m_offset;
        next->m_uturn.m_state = 2;
        next->m_state = CISPosFalt::State_54;
        next->m_flags |= 1;
        falt->m_flags |= 1;
    }
}

void CISPosConnector::checkTurn(CISPosFalt *falt)
{
    if (!falt)
        return;
    if (falt->m_uturn.m_state) {
        turnAround(falt);
    } else if (falt->isBest()) {
        if (falt->m_flags & 1)
            return;
        IPath *path = falt->getPath();
        if (!isDrivingLeft(getPosition(), path) && path->getAttributes()->getState() && !path->getAttributes()->get48() && falt->m_distance.m_heading > 119)
            turn(falt);
    }
}

void CISPosConnector::leaveRoad(CISPosFalt *falt)
{
    if (!falt)
        return;
    navTrace(&posNoticeTrace, s_offRoad);
    CISPosFalt *next = succeed(falt->getPath()->getTwid(), falt);
    if (next) {
        int value = next->m_match.getMatchValue() * 10 / 11 + 1;
        if (value > 199)
            value = 199;
        next->m_match.reset();
        next->m_match.add(value);
        next->m_state = CISPosFalt::State_64;
    }
}

int absolute(int value) __asm__("FUN_08049574");
int getTurnAngle(short from, short to) __asm__("FUN_08e80cf8");

static inline int both(int a, int b)
{
    return a & b;
}

void CISPosConnector::turnAround(CISPosFalt *falt)
{
    if (!falt)
        return;
    IPath *path = falt->getPath();
    if (!hasFalt(path->getTwid().getVid(), path->getTwid().isReverse() ^ 1)) {
        CISPosFalt *next = succeed(path->getTwid().getVid(), path->getTwid().isReverse() ^ 1, falt);
        if (next) {
            next->m_offset = static_cast<int>(path->getLength() + 0.5f) - falt->m_offset;
            next->m_turn = next->m_heading;
            next->updateEndTurn();
            next->m_state = CISPosFalt::State_53;
        }
    }
    CISPosTwid target;
    float nearest = 0.0f;
    int turn = 0;
    IPath *start = falt->getPath();
    CISPosTwid twid(start->getTwid());
    float angle = start->getEndAngle();
    float way = falt->m_offset;
    if (way < 80.0f) {
        int isLeft = getTurnAngle(falt->m_endTurn, falt->m_turn) < 0;
        while (way < 80.0f) {
            CISPosJunctionPointer junction(twid);
            if (!junction.isValid())
                return;
            IPath *next = 0;
            IPathJunction *paths = junction.get();
            int best = 0;
            for (int i = 1; i < paths->getAmount(); i++) {
                if (paths->getPath(i)->getTwid().getVid() == twid.getVid())
                    continue;
                short from = static_cast<short>(toHeading(paths->getPath(i)->getStartAngle()) + 0.5f);
                short to = static_cast<short>(toHeading(angle) + 0.5f);
                int difference = getTurnAngle(from, to);
                if (both(isLeft != 0, difference > best) || both(!isLeft, difference < best) || !next) {
                    best = difference;
                    next = paths->getPath(i);
                }
            }
            if (!next)
                break;
            way += absolute(static_cast<int>(next->getLength() + 0.5f));
            turn += best;
            twid = next->getTwid();
            angle = next->getEndAngle();
            CISPosXY foot;
            float distance;
            next->getOffset(toMap(*getLastPosition()), foot, -1.0f, distance);
            if (distance < 25.0f && ((!isLeft && turn < -135 && turn > -170) || (isLeft && turn > 135 && turn < 170))) {
                if (distance < nearest || !target.getVid()) {
                    nearest = distance;
                    target = next->getTwid();
                }
            }
        }
        if (target.getVid()) {
            CISPosFalt *next = succeed(target, falt);
            if (next) {
                IPath *path = next->getPath();
                float offset = path->getNearestOffset(toMap(*getLastPosition()));
                next->m_offset = path->getLength() - offset;
                next->m_turn = next->m_heading;
                next->updateEndTurn();
                next->m_state = CISPosFalt::State_53;
            }
        }
    }
}
