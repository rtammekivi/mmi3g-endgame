/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CManeuverWayC1Ev=0x08227294 _ZN12CWayPositionC1Ev=0x0820e17c memcpy=0x08049910 */
#include "CWayPosition.h"

enum { NO_WAY = 0x3ffff };

struct CWayFlagEntry {
    int m_way;
    int m_values[6];
    unsigned char m_direction;
    int m_values2[6];
};

struct CWayFlagData {
    int m_values[17];
    short m_count;
    CWayFlagEntry m_entries[12];
};

struct CWayVectors {
    short m_count;
    int m_ways[36];
};

class CWayFlagList {
private:
    int m_values[17];
};

class CWayFlagMask {
public:
    int isSet(int index) const __asm__("FUN_08226894");

private:
    unsigned int m_flags;
};

class CManeuverWay {
public:
    CManeuverWay();
    void set(const CWayPosition &start, const CWayPosition &current, const CWayPosition &end, int level, int count,
             int direction) __asm__("FUN_082272d0");

private:
    int m_values[12];
};

class CManeuverWays {
public:
    unsigned int getCount() __asm__("FUN_0820f234");
    CManeuverWay *getWay(unsigned int index) __asm__("FUN_082226c8");
};

int isEntrySelected(const CWayFlagList *list, int index) __asm__("FUN_08226960");

class CWayFlagReader {
public:
    void selectEntry(int way, const CWayFlagData &data, const CWayFlagList &list, unsigned int &count,
                     CManeuverWays &target) __asm__("FUN_08226d80");
    int readWays(const CWayFlagEntry &entry, CWayVectors *vectors, int *isHidden) __asm__("FUN_08226b54");
    void append(int way, int road, int type, int isHidden, unsigned int &count, CManeuverWays &ways)
        __asm__("FUN_08226c30");

private:
    int m_values[3];
    CWayFlagMask m_mask;
};

void CWayFlagReader::selectEntry(int way, const CWayFlagData &data, const CWayFlagList &list, unsigned int &count,
                                 CManeuverWays &target)
{
    for (int i = 0; i < data.m_count && count < target.getCount(); i++) {
        if (!isEntrySelected(&list, i))
            continue;
        const CWayFlagEntry &entry = data.m_entries[i];
        CWayVectors vectors;
        int isHidden = 0;
        if (!readWays(entry, &vectors, &isHidden))
            continue;
        for (int j = 0; j < vectors.m_count && count < target.getCount(); j++)
            append(vectors.m_ways[j], way, m_mask.isSet(3), isHidden, count, target);
        if (isHidden && !count) {
            CManeuverWay next;
            next.set(CWayPosition(), CWayPosition(), CWayPosition(), NO_WAY, entry.m_direction, entry.m_way);
            *target.getWay(count++) = next;
        }
    }
}
