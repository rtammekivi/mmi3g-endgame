/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CNameReaderC1EiPv=0x08edcf18 _ZN12CWayPositionC1Ev=0x0820e17c _ZN8CWaySignC1EPKi=0x08229752 __movstrSI12_i4=0x0804d180 */
#include "CWayPosition.h"

enum { NO_WAY = 0x3ffff };

extern int nameLanguage __asm__("d_09a32a48");
extern bool hasNameTable __asm__("d_09b9e6c0");
extern void *nameTable __asm__("d_09b9e6c8");

struct CWayNames {
    int m_start;
    int m_startOffset;
    int m_values[2];
    int m_current;
    int m_value;
    int m_level;
    int m_value2;
    int m_end;
    int m_values2[3];
};

class CNameReader {
public:
    CNameReader(int type, void *database);
    int read(char *text, int size, const int *way, int language, CWayNames *names) __asm__("FUN_08edd750");

private:
    int m_values[2];
};

class CWaySign {
public:
    CWaySign(const int *way);
    int isClosed() __asm__("FUN_082297b0");

private:
    int m_value;
};

class CManeuverWay {
public:
    void set(const CWayPosition &start, const CWayPosition &current, const CWayPosition &end, int level, int count,
             int direction) __asm__("FUN_082272d0");
};

void *getNameDatabase() __asm__("FUN_08edb268");
void *createNameTable(int type, int size) __asm__("FUN_08edb474");
int getNameSegment(int name, int *segment) __asm__("FUN_0827a0f0");
int readNameWays(int way, int type, int size, short *count, int *ways, int *segments) __asm__("FUN_08274558");
int findNameWay(const int *ways, const int *segments, short count, const int *type, int hasName, void *table,
                CWayPosition *position) __asm__("FUN_082237cc");
bool getWayName(const int *way, CManeuverWay &name, int isShort, int isLong, CManeuverWay *other)
    __asm__("FUN_0822384c");

inline int areBoth(int first, int second)
{
    return first & second;
}

bool getWayName(const int *way, CManeuverWay &name, int isShort, int isLong, CManeuverWay *other)
{
    int language = 0;
    int hasCurrent = 0;
    bool hasStart = false;
    int hasEnd = 0;
    if (!isShort)
        language = nameLanguage;
    CNameReader reader(5, getNameDatabase());
    CWayNames names;
    char text[224];
    if (!reader.read(text, sizeof(text), way, language, &names)) {
        CWayPosition start;
        CWayPosition current;
        CWayPosition end;
        if (names.m_start != NO_WAY) {
            start.m_wayId = names.m_start;
            getNameSegment(names.m_start, &start.m_segment);
            start.m_offset = names.m_startOffset;
            hasStart = true;
            CWaySign sign(way);
            if (!hasNameTable) {
                nameTable = createNameTable(5, 224);
                hasNameTable = true;
            }
            short count = 0;
            int ways[32];
            int segments[32];
            if (!readNameWays(way[0], 2, 32, &count, ways, segments) && sign.isClosed() && !start.m_segment) {
                int type = 3;
                findNameWay(ways, segments, count, &type, hasStart, nameTable, &start);
            }
        }
        if (names.m_current != NO_WAY) {
            hasCurrent = 1;
            current.m_wayId = names.m_current;
            getNameSegment(names.m_current, &current.m_segment);
        }
        if (names.m_end != NO_WAY) {
            hasEnd = 1;
            end.m_wayId = names.m_end;
            getNameSegment(names.m_end, &end.m_segment);
        }
        if (areBoth(hasEnd, !hasStart))
            start = end;
        name.set(start, current, end, names.m_level, *(const unsigned char *)&way[7], way[0]);
    } else if (names.m_level != NO_WAY) {
        name.set(CWayPosition(), CWayPosition(), CWayPosition(), names.m_level, *(const unsigned char *)&way[7],
                  way[0]);
    }
    return hasCurrent || hasStart;
}

