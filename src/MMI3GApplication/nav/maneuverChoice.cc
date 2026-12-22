/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CSegmentKindC1EPKi=0x082c2ecc _ZN13CSegmentFlagsC1Ev=0x08295d98 */
#include "CRGRouteList.h"
#include "segmentPosition.h"

struct SRoad {
    int attributes() const { return m_attributes; }
    int properties() const { return m_properties; }

    short m_length;
    short m_2;
    int m_4[3];
    int m_attributes;
    int m_properties;
    int m_24[13];
    char m_76;
    char m_isRoundabout;
    char m_isExit;
    char m_79;
    int m_80;
};

struct STurnShape {
    char m_0[5];
    char m_isJunction;
    char m_6[16];
    char m_isTurning;
    char m_23[4];
    char m_isStraight;
    char m_28;
    char m_isHidden;
    char m_30[12];
    char m_isLeft;
    char m_43[14];
    char m_isDoubleTurn;
    char m_58[54];
    short m_distance;
    short m_offset;
    int m_116;
    int m_side;
    int m_124;
};

struct SExitSearch {
    int m_0[3];
    int m_nearest;
    int m_isActive;
};

class CManeuverStreet {
public:
    void reset(int isValid) __asm__("FUN_082963a8");

    int m_id;
};

struct SManeuver {
    char m_0[636];
    int m_route;
    int m_640[5];
    short m_id;
    short m_662;
    int m_664[210];
    int m_kind;
    int m_1508[6];
    int m_announcement;
    CManeuverStreet m_street;
    int m_1540[67];
    int m_repeatedTurn;
    int m_isSpoken;
    int m_1816[358];
    int m_first;
    int m_3252[3];
    SSegmentPart m_from;
    int m_3320[2];
    int m_last;
    SSegmentPart m_to;
    int m_3388[2];
    int m_exitDistance;
};

class CSegmentKind {
public:
    CSegmentKind(const int *attributes);

    int name() const __asm__("FUN_082c2f7c");
    int isNamed() const { return ((unsigned int)m_part->m_restrictions >> 7) & 1; }

    const SSegmentPart *m_part;
};

class CSegmentFlags {
public:
    CSegmentFlags();

    int isEmpty() const __asm__("FUN_0828c558");

    int m_flags;
};

struct SGuidanceOptions;
struct SPriority;
struct SZone;

SGuidanceOptions *currentOptions() __asm__("FUN_0829ab84");
int isExitGuided(const SGuidanceOptions *options) __asm__("FUN_0829acf0");
SGuidanceOptions *navigationOptions() __asm__("FUN_0829ad48");
void setExit(SGuidanceOptions *options, const int *position) __asm__("FUN_0829b040");
SPriority *priorityOf(SManeuver *maneuver) __asm__("FUN_0828c430");
void setPriority(SPriority *priority, int value) __asm__("FUN_0828b5d4");
int isActive(const SManeuver *maneuver) __asm__("FUN_0821e930");
short nextManeuverId() __asm__("FUN_0828b364");
int countryOption(int option) __asm__("FUN_082b31e0");
int isKnownStreet(CRGRouteList *list, int first, int street) __asm__("FUN_08297340");

static inline int hasFlag(int flags, int flag)
{
    return flags & flag;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline int isTurnAnnounced(int announcement)
{
    if (isEither(announcement == 8 || announcement == 9, announcement == 14) || announcement == 18)
        return 1;
    return 0;
}

struct SRoadChange {
    CRGRouteList *m_list;
    int m_4[6];
    SRoad m_from;
    SRoad m_to;

    void setKind(SManeuver *maneuver, int kind) const __asm__("FUN_0828c83e");
    void setStraight(SManeuver *maneuver) const __asm__("FUN_0828cbb2");
    void setRepeated(SManeuver *maneuver) const __asm__("FUN_0828cbdc");
    void setTurn(const STurnShape *crossing, SManeuver *maneuver) const __asm__("FUN_0828cd04");
    int findRoundabout(const SExitSearch *search, const SZone *zone, const STurnShape *crossing, SManeuver *maneuver) const
        __asm__("FUN_0828fad4");
    int findExit(const SExitSearch *search, const STurnShape *crossing, SManeuver *maneuver, char isExit) const
        __asm__("FUN_0828ed98");
    int findFork(const STurnShape *crossing, SManeuver *maneuver) const __asm__("FUN_0828e7a8");
    int findJunctionTurn(const STurnShape *crossing, SManeuver *maneuver) const __asm__("FUN_0828d4dc");
    int findTurn(const SZone *zone, const SExitSearch *search, const STurnShape *crossing, SManeuver *maneuver) const
        __asm__("FUN_0828fd38");
    void setRoute(int route, SManeuver *maneuver) const __asm__("FUN_0828f6ec");
    void readRoute(const SZone *zone, const SExitSearch *search, const STurnShape *crossing, SManeuver *maneuver) const
        __asm__("FUN_0828f608");
    int collectFlags(CSegmentFlags *flags) const __asm__("FUN_08291bd0");
    int isInLink(int wasLink) const
    {
        if (wasLink && hasFlag(m_to.properties(), 0x78))
            return 1;
        return 0;
    }

    int chooseManeuver(const SZone *zone, SExitSearch *search, STurnShape *crossing, SManeuver *maneuver) const
        __asm__("FUN_08293a6c");
};

int SRoadChange::chooseManeuver(const SZone *zone, SExitSearch *search, STurnShape *crossing, SManeuver *maneuver) const
{
    int route = maneuver->m_route;
    int isGuided = isExitGuided(currentOptions());
    int isOpen = 1;
    if (isGuided && hasFlag(m_from.attributes(), 0x40000)) {
        if (!hasFlag(m_to.attributes(), 0x40000)) {
            setExit(navigationOptions(), (const int *)this + 8);
            setKind(maneuver, 30);
            maneuver->m_announcement = 0;
            maneuver->m_isSpoken = 0;
        }
    } else if (isGuided && hasFlag(m_to.attributes(), 0x40000)) {
        setKind(maneuver, 28);
        maneuver->m_announcement = 0;
        maneuver->m_isSpoken = 0;
    } else if (m_to.m_isRoundabout && findRoundabout(search, zone, crossing, maneuver)) {
    } else if (m_to.m_isExit && findExit(search, crossing, maneuver, m_to.m_isExit)) {
    } else {
        int wasLink = hasFlag(m_from.properties(), 0x78);
        if (isInLink(wasLink)) {
            isOpen = 0;
        } else if (wasLink && !hasFlag(m_to.properties(), 0x78)) {
            if (crossing->m_isStraight) {
                setStraight(maneuver);
            } else if (crossing->m_distance <= 19) {
                setStraight(maneuver);
            } else {
                if (!crossing->m_isTurning) {
                    if (crossing->m_offset > 0)
                        crossing->m_side = 2;
                    else
                        crossing->m_side = 1;
                }
                setTurn(crossing, maneuver);
            }
        } else if ((hasFlag(m_from.properties(), 0x400) && hasFlag(m_to.properties(), 0x400))
                   || (hasFlag(m_from.properties(), 0x200) && hasFlag(m_to.properties(), 0x200))
                   || (crossing->m_isJunction && hasFlag(m_to.properties(), 4))) {
            isOpen = 0;
        } else if (!findFork(crossing, maneuver)) {
            if (crossing->m_isJunction) {
                if (!findJunctionTurn(crossing, maneuver))
                    setTurn(crossing, maneuver);
            } else if (!findTurn(zone, search, crossing, maneuver)) {
                setTurn(crossing, maneuver);
            }
        }
    }
    if (isOpen) {
        if (maneuver->m_route == 4)
            setRoute(route, maneuver);
        else
            readRoute(zone, search, crossing, maneuver);
        CSegmentKind exit(&maneuver->m_to.m_twid);
        if (isActive(maneuver) && !crossing->m_isHidden && exit.isNamed() && exit.name() != 0x3ffff)
            maneuver->m_street.reset(0);
    }
    if (maneuver->m_route != 4 || maneuver->m_kind == 1) {
        for (;;) {
            if (!hasFlag(m_from.properties(), 0x400) && hasFlag(m_to.properties(), 0x400)) {
                setKind(maneuver, 12);
                maneuver->m_announcement = 0;
                maneuver->m_isSpoken = 0;
                setPriority(priorityOf(maneuver), 16);
                break;
            }
            if (!hasFlag(m_from.properties(), 0x200) && hasFlag(m_to.properties(), 0x200)) {
                setKind(maneuver, 13);
                maneuver->m_announcement = 0;
                maneuver->m_isSpoken = 0;
                setPriority(priorityOf(maneuver), 16);
                break;
            }
            CSegmentFlags flags;
            if (collectFlags(&flags) && !flags.isEmpty()) {
                setKind(maneuver, 16);
                maneuver->m_repeatedTurn = 0;
                maneuver->m_announcement = 0;
                maneuver->m_isSpoken = 0;
                break;
            }
            if (!hasFlag(m_from.properties(), 0x100) && hasFlag(m_to.properties(), 0x100) && (countryOption(3) == 32 || countryOption(3) == 64)
                && isKnownStreet(m_list, 0, m_from.m_24[8])) {
                setKind(maneuver, 19);
                maneuver->m_announcement = 0;
                maneuver->m_isSpoken = 0;
                setPriority(priorityOf(maneuver), 16);
                break;
            }
            if (maneuver->m_repeatedTurn) {
                setRepeated(maneuver);
                break;
            }
            int announcement = maneuver->m_announcement;
            if (announcement) {
                if (isTurnAnnounced(announcement) || announcement == 13)
                    setRepeated(maneuver);
            }
            break;
        }
    }
    if (!maneuver->m_route)
        maneuver->m_route = 1;
    if (maneuver->m_route == 4) {
        maneuver->m_id = nextManeuverId();
        if (search->m_isActive == 1) {
            if (maneuver->m_kind == 23 || maneuver->m_isSpoken) {
                search->m_nearest = 0;
                search->m_isActive = 0;
            } else if (maneuver->m_exitDistance < search->m_nearest) {
                search->m_nearest = maneuver->m_exitDistance;
            }
        }
    }
    return 0;
}
