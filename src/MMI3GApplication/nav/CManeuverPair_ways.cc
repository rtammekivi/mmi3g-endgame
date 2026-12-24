/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CWaySignC1ERK13CWayFlagEntry=0x08229752 memcpy=0x08049910 */

enum { NO_WAY = 0x3ffff };

extern const char s_noCurrent[] __asm__("s_09422f50");
extern const int shortDistance __asm__("d_09424890");
extern const int openDistance __asm__("d_0942488c");
extern const int crossingDistance __asm__("d_09424888");
extern const int unnamedDistance __asm__("d_09424884");
extern const int majorDistance __asm__("d_09424880");
extern const int closedDistance __asm__("d_0942487c");

void traceError(int channel, const char *format, ...) __asm__("FUN_08e832b0");

struct CWayFlagEntry {
    int m_values[14];
};

struct CWayRecord {
    int m_values[3];
    CWayFlagEntry m_entry;

    int isMinor() const { return ((unsigned int)m_entry.m_values[4] >> 5 & 7) > 3; }
    int isRamp() const { return m_entry.m_values[5] & 1024; }
};

class CWaySign {
public:
    CWaySign(const CWayFlagEntry &entry);
    int isOpen() __asm__("FUN_08229794");
    int isClosed() __asm__("FUN_082297b0");
    int isCrossing() __asm__("FUN_08229948");

private:
    int m_value;
};

class CManeuverRoad {
public:
    int isValid() const __asm__("FUN_082274a0");
    int isUnnamed() const __asm__("FUN_082275fc");
    int isLink() const __asm__("FUN_08227630");
    int isSpecial() const __asm__("FUN_08227664");
    int getName() const __asm__("FUN_082273ec");

private:
    int m_values[12];
};

class CManeuver {
public:
    int isInvalid() __asm__("FUN_082229c4");
    int isValid() __asm__("FUN_082229b0");
    const CManeuverRoad *getRoad() __asm__("FUN_0821e95c");
};

int isSameRoad(const CManeuverRoad *road, const CManeuverRoad *other) __asm__("FUN_082274c4");

class CManeuverPair {
public:
    bool isSameTurn(const CManeuverRoad *road, const CManeuverRoad *next, int distance, const CWayRecord &previous,
                    const CWayRecord &current) __asm__("FUN_08224970");
    bool isSameWay(const CManeuverRoad *road, CManeuverRoad *next, int distance, const CWayRecord &previous,
                   const CWayRecord &current) __asm__("FUN_08224be4");
    int isSameSide(const CManeuverRoad *road, const CWayRecord &previous, const CManeuverRoad *next,
                   const CWayRecord &current, const CManeuverRoad *following) __asm__("FUN_08224894");
    int isSameLevel(const CManeuverRoad *road, const CWayRecord &previous, const CManeuverRoad *next,
                    const CWayRecord &current, const CManeuverRoad *following) __asm__("FUN_08224918");
    int isLinkContinued(const CManeuverRoad *road, const CManeuverRoad *next, const CManeuverRoad *following)
        __asm__("FUN_0822481c");
    int hasSideChanged(const CWayRecord &previous, const CWayRecord &current) __asm__("FUN_08224868") __attribute__((pure));
    int hasLevelChanged(const CWayRecord &previous, const CWayRecord &current) __asm__("FUN_082248ec") __attribute__((pure));
    int getLength(int distance, const CWayRecord &current) __asm__("FUN_08224744");
    int hasFlag(unsigned int flag) const { return (m_flags & flag) != 0; }
    CManeuver *getCurrent() __asm__("FUN_082240b4");
    CManeuver *getFollowing() __asm__("FUN_082240cc");

private:
    int m_value;
    unsigned int m_flags;
};

int CManeuverPair::isSameSide(const CManeuverRoad *road, const CWayRecord &previous, const CManeuverRoad *next,
                              const CWayRecord &current, const CManeuverRoad *following)
{
    if (hasSideChanged(previous, current))
        return isLinkContinued(road, next, following);
    return 0;
}

int CManeuverPair::isSameLevel(const CManeuverRoad *road, const CWayRecord &previous, const CManeuverRoad *next,
                               const CWayRecord &current, const CManeuverRoad *following)
{
    if (hasLevelChanged(previous, current))
        return isLinkContinued(road, next, following);
    return 0;
}

bool CManeuverPair::isSameTurn(const CManeuverRoad *road, const CManeuverRoad *next, int distance,
                               const CWayRecord &previous, const CWayRecord &current)
{
    if (getCurrent()->isInvalid() || getFollowing()->isInvalid())
        return false;
    const CManeuverRoad *following = getFollowing()->getRoad();
    if (!isSameRoad(next, following))
        return false;
    if (hasFlag(2) && road->isLink())
        return true;
    if (hasFlag(0x8000) && road->isSpecial())
        return true;
    if (hasFlag(128) && isSameSide(road, previous, next, current, following))
        return true;
    if (hasFlag(512) && isSameLevel(road, previous, next, current, following))
        return true;
    int length = getLength(distance, current);
    CWaySign sign(previous.m_entry);
    if (hasFlag(8)) {
        if (shortDistance > length)
            return true;
        if (sign.isOpen() && openDistance > length)
            return true;
        if (sign.isCrossing() && crossingDistance > length)
            return true;
        if (sign.isClosed() && !road->isValid() && closedDistance > length)
            return true;
    }
    if (hasFlag(16) && !road->isValid()) {
        if (unnamedDistance > length)
            return true;
        if (sign.isClosed() && closedDistance > length)
            return true;
        if ((!current.isMinor() || !previous.isMinor()) && majorDistance > length)
            return true;
    }
    if (hasFlag(0x40000) && following->isUnnamed() && road->isUnnamed() && next->isUnnamed() &&
        road->getName() == NO_WAY)
        return true;
    return false;
}

bool CManeuverPair::isSameWay(const CManeuverRoad *road, CManeuverRoad *next, int distance, const CWayRecord &previous,
                              const CWayRecord &current)
{
    if (getCurrent()->isInvalid()) {
        traceError(0, s_noCurrent);
        return false;
    }
    if (hasFlag(8192))
        return true;
    if (hasFlag(0x8000) && road->isSpecial() && !next->isSpecial())
        return true;
    if (hasFlag(4) && road->isLink() && !next->isLink()) {
        if (hasFlag(2))
            return true;
        if (getFollowing()->isValid() && !isLinkContinued(road, next, getFollowing()->getRoad()))
            return true;
    }
    if (hasFlag(128) && hasSideChanged(previous, current) && next->isUnnamed())
        return true;
    if (hasFlag(512) && hasLevelChanged(previous, current) && next->isUnnamed())
        return true;
    int length = getLength(distance, current);
    CWaySign sign(previous.m_entry);
    if (hasFlag(32)) {
        if (shortDistance > length)
            return true;
        if (sign.isOpen() && openDistance > length)
            return true;
        if (sign.isCrossing() && crossingDistance > length)
            return true;
    }
    if (hasFlag(16) && !road->isValid()) {
        if (unnamedDistance > length)
            return true;
        if (sign.isClosed() && closedDistance > length)
            return true;
        if ((!current.isMinor() || !previous.isMinor()) && majorDistance > length)
            return true;
    }
    if (hasFlag(4096) && previous.isRamp() && current.isRamp()) {
        *next = *road;
        return true;
    }
    if (isSameRoad(road, next))
        return true;
    return false;
}
