/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navManeuvers.h"

struct CRouteOwner {
    virtual void v0();
    virtual void v1();
    virtual int attach(void *listener);
};

struct SSpeedClass {
    SSpeedClass(const SSpeedClass &other);
    int m_class;
};

struct CRGManeuverTimeCalc {
    const void *m_methods;
    CRouteOwner *m_owner;
    void *m_route;
    char m_c[3020];
    short m_mode;
    short m_first;
    short m_last;
    short m_step;
    short m_done;
    short m_next;
    short m_be4;
    short m_be6;
    int m_isSpeedChecked;
    int m_isPending;
    int m_isFast;
    short m_limit;
};


int routeMode(CRouteOwner *owner, int kind) __asm__("FUN_0829ac84");
int isTunnelAt(void *route, int index) __asm__("FUN_08298600");
int isBridgeAt(void *route, int index) __asm__("FUN_082983c0");
int isJunctionAt(void *route, int index) __asm__("FUN_08298924");
SSpeedClass speedClassAt(void *route, int index) __asm__("FUN_082988b8");
int speedOf(int speedClass) __asm__("FUN_08296f6c");
int isTownAt(void *route, int index) __asm__("FUN_082985bc");
int isCrossingAt(void *route, int index) __asm__("FUN_0829827c");
int isEntryAt(void *route, int index) __asm__("FUN_0829865c");

void updateRouteMode(CRGManeuverTimeCalc *const self, CRouteOwner *owner) __asm__("FUN_082c6fcc");
void setShownDistance(CRGManeuverTimeCalc *const self, int unused, SManeuver *maneuver, short *isShown, short *isChanged, char isShort, short step, short rest) __asm__("FUN_082c7004");
int takeStep(CRGManeuverTimeCalc *const self, int step) __asm__("FUN_082c71fc");
int isSpeedStop(CRGManeuverTimeCalc *const self, int index, SManeuver *maneuver) __asm__("FUN_082c724c");
int checkStep(CRGManeuverTimeCalc *const self, int index, int isForced, SManeuver *maneuver, short limit) __asm__("FUN_082c72ac");
void checkAhead(CRGManeuverTimeCalc *const self, SManeuver *maneuver, int index) __asm__("FUN_082c7368");

void updateRouteMode(CRGManeuverTimeCalc *const self, CRouteOwner *owner)
{
    if (owner == self->m_owner) {
        short mode = routeMode(owner, 7);
        if (self->m_mode != mode)
            self->m_mode = mode;
    }
}

void setShownDistance(CRGManeuverTimeCalc *const self, int unused, SManeuver *maneuver, short *isShown, short *isChanged, char isShort, short step, short rest)
{
    self->m_step = step;
    if (self->m_be6 + step > self->m_last) {
        self->m_last = self->m_be6 + step;
        if (self->m_first <= self->m_last)
            self->m_first = self->m_last + 1;
    }
    if (self->m_done + rest > step)
        rest = step - self->m_done;
    if (rest < 0)
        rest = 0;
    maneuver->m_shownRest = rest;
    maneuver->m_shownFlags = 0;
    maneuver->m_shownDistance = maneuver->m_distance + self->m_step;
    maneuver->m_shownStep = self->m_step;
    if (isShort && self->m_step > 250)
        maneuver->m_shownRest = 80;
    maneuver->m_isAnnounced = 1;
    *isChanged = 1;
    *isShown = 1;
    maneuver->m_isRepeated = 0;
}

int takeStep(CRGManeuverTimeCalc *const self, int step)
{
    if (self->m_first < step) {
        self->m_next = step;
        return 1;
    }
    if (self->m_last < step) {
        self->m_first = self->m_last + 1;
        self->m_next = step - 1;
        if (self->m_first >= self->m_next)
            self->m_next = self->m_first + 1;
        return 1;
    }
    return 0;
}

int isSpeedStop(CRGManeuverTimeCalc *const self, int index, SManeuver *maneuver)
{
    switch (maneuver->m_action) {
    case 7:
    case 11:
        if (isTunnelAt(self->m_route, index) && !isBridgeAt(self->m_route, index))
            return 0;
        if (!isJunctionAt(self->m_route, index))
            return 0;
    }
    return 1;
}

int checkStep(CRGManeuverTimeCalc *const self, int index, int isForced, SManeuver *maneuver, short limit)
{
    if (self->m_isPending) {
        if (self->m_isSpeedChecked && (isForced || !isSpeedStop(self, index, maneuver)))
            return takeStep(self, self->m_limit) ? 1 : 2;
        if (!self->m_isFast)
            self->m_isFast = speedOf(speedClassAt(self->m_route, index).m_class) > 1;
        if (self->m_isFast && isTownAt(self->m_route, index) && takeStep(self, self->m_limit))
            return 1;
    }
    self->m_limit = limit;
    return 0;
}

void checkAhead(CRGManeuverTimeCalc *const self, SManeuver *maneuver, int index)
{
    if (maneuver->m_isAhead) {
        if (isCrossingAt(self->m_route, index))
            maneuver->m_isAhead = 0;
        else if (((maneuver->m_action == 21 || maneuver->m_action == 14) != 0 || maneuver->m_action == 8) && index < maneuver->m_start && isEntryAt(self->m_route, index))
            maneuver->m_isAhead = 0;
    }
}
