/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CWaySignC1ERK13CWayFlagEntry=0x08229752 */
enum { NO_WAY = 0x3ffff };

struct CWayFlagEntry {
    int m_values[14];
};

struct CWayRecord {
    int m_values[3];
    CWayFlagEntry m_entry;

    int getWay() const { return m_entry.m_values[0]; }
    int getLevel() const { return ((unsigned int)m_values2() >> 9) & 3; }
    int m_values2() const { return m_entry.m_values[7]; }
};

class CWaySign {
public:
    CWaySign(const CWayFlagEntry &entry);
    int isValid() __asm__("FUN_08229762");

private:
    int m_value;
};

class CManeuverWay {
public:
    void clear() __asm__("FUN_08227304");
};

class CManeuverWays {
public:
    unsigned int getCount() __asm__("FUN_0820f234");
    CManeuverWay *getWay(unsigned int index) __asm__("FUN_082226c8");

private:
    int m_values[97];
};

class CManeuver {
public:
    int getRoad() __asm__("FUN_0821e95c");
    void setNextWay(int way) __asm__("FUN_08224068");

    int m_values[61];
    CManeuverWays m_ways;
};

class CWayFlagReader {
public:
    bool read(const CWayRecord *source, int way, CManeuverWays *target) __asm__("FUN_082270cc");

private:
    int m_values[8];
};

int findOtherWay(int way) __asm__("FUN_08223bdc");
int isSameWay(int first, int second) __asm__("FUN_082235cc");

inline int isOptionSet(int options, int option)
{
    return (options & option) != 0;
}

inline int isEither(bool first, bool second)
{
    return first | second;
}

class CManeuverWayCheck {
public:
    int isManeuver(int distance, int type, int angle, const CWayRecord &previous, const CWayRecord &next)
        __asm__("FUN_08224f68");
    CManeuver *getCurrent() __asm__("FUN_082240b4");

private:
    int m_value;
    int m_options;
    int m_values[3510];
    CWayFlagReader m_reader;
};

int CManeuverWayCheck::isManeuver(int distance, int type, int angle, const CWayRecord &previous,
                                  const CWayRecord &next)
{
    CWaySign sign(previous.m_entry);
    if (isOptionSet(m_options, 256)) {
        int nextWay = findOtherWay(next.getWay());
        int previousWay = findOtherWay(previous.getWay());
        if (nextWay != previousWay) {
            if (previousWay != NO_WAY) {
                if (!isSameWay(nextWay, previousWay)) {
                    if (nextWay == NO_WAY)
                        return 1;
                    if (previousWay != nextWay)
                        return 1;
                }
            } else {
                getCurrent()->setNextWay(previousWay);
            }
        }
    }
    if (isOptionSet(m_options, 0x10000)) {
        int previousLevel = previous.getLevel();
        int nextLevel = next.getLevel();
        if (previousLevel != nextLevel && isEither(previousLevel == 1, nextLevel == 1))
            return 1;
    }
    if (isOptionSet(m_options, 64)) {
        CManeuverWays *ways = &getCurrent()->m_ways;
        return m_reader.read(&previous, getCurrent()->getRoad(), ways);
    }
    if (isOptionSet(m_options, 0x20000) && sign.isValid()) {
        CManeuverWays *ways = &getCurrent()->m_ways;
        if (m_reader.read(&previous, getCurrent()->getRoad(), ways)) {
            unsigned int count = getCurrent()->m_ways.getCount();
            if (count > 1)
                for (unsigned int i = 1; i < count; i++)
                    getCurrent()->m_ways.getWay(i)->clear();
            return 1;
        }
    }
    return 0;
}

