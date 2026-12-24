/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc strlen=0x0804cc08 qsort=0x08049718 _ZN10CWayStreamC1Ev=0x08ecdb84 _ZN12CWayPositionC1ERK9CWayPoint=0x08208230 __movstrSI12_i4=0x0804d180 */
#include "CWayPosition.h"

struct CSegmentDetails {
    CWayPoint m_start;
    int m_value;
    CWayPoint m_end;
    int m_values[10];
};

int readSegmentDetails(int way, int segment, CSegmentDetails *details) __asm__("FUN_08220da0");
int getSegmentEnd(int way, int segment, int isEnd, CWayPosition *position) __asm__("FUN_08220db8");

int getSegmentEnd(int way, int segment, int isEnd, CWayPosition *position)
{
    CSegmentDetails details;
    int isRead = readSegmentDetails(way, segment, &details);
    if (isRead) {
        switch (isEnd) {
        case 0:
            *position = CWayPosition(details.m_start);
            break;
        case 1:
            *position = CWayPosition(details.m_end);
            break;
        }
    }
    return isRead;
}

extern const CWayPoint noWayPoint __asm__("d_0943586c");

class CRoutePart {
public:
    void getEnds(CWayPosition *start, CWayPosition *end) __asm__("FUN_0822b350");
    void readPoint(const CWayPoint *points, int count, int index, CWayPoint *point) __asm__("FUN_0827c844");

private:
    int m_values[4];
    CWayPoint m_points[1];
    int m_values2[7];
    int m_count;
};

void CRoutePart::getEnds(CWayPosition *start, CWayPosition *end)
{
    CWayPoint point = noWayPoint;
    if (m_count > 20)
        readPoint(m_points, m_count, m_count - 20, &point);
    else
        point = m_points[0];
    *start = CWayPosition(point);
    *end = CWayPosition(point);
}

struct CWayNameEntry {
    int m_way;
    unsigned int m_length;
    int m_values[2];
};

struct CNamedWay {
    int m_way;
    int m_type;
};

extern "C" void *memset(void *data, int value, unsigned int size);
extern "C" unsigned int strlen(const char *text);
extern "C" void qsort(void *data, unsigned int count, unsigned int size,
                      int (*compare)(const void *first, const void *second));
int compareNameLength(const void *first, const void *second) __asm__("FUN_08223cc0");
int readWayName(int way, char *name, int size) __asm__("FUN_08279acc");
int findNamedWay(const int *ways, const int *types, int count, int type, unsigned int length, CNamedWay &result)
    __asm__("FUN_08223644");
bool findNamedWay(const int *ways, const int *types, int count, const int *searchTypes, unsigned int typeCount,
                  unsigned int length, CNamedWay &result) __asm__("FUN_082237cc");

int findNamedWay(const int *ways, const int *types, int count, int type, unsigned int length, CNamedWay &result)
{
    int isFound = 0;
    if (((ways != 0) & (types != 0)) != 0) {
        CWayNameEntry entries[32];
        char name[224];
        int entryCount = 0;
        memset(entries, 0, sizeof(entries));
        for (int i = 0; i < count; i++) {
            if (types[i] == type && !readWayName(ways[i], name, sizeof(name)) && entryCount < 32) {
                entries[entryCount].m_way = ways[i];
                entries[entryCount].m_length = strlen(name);
                entryCount++;
            }
        }
        if (entryCount > 0) {
            if (entryCount == 1) {
                result.m_way = entries[0].m_way;
                isFound = 1;
            } else {
                qsort(entries, entryCount, sizeof(CWayNameEntry), compareNameLength);
                for (int i = 0; i < entryCount; i++) {
                    if (entries[i].m_length == length) {
                        result.m_way = entries[i].m_way;
                        isFound = 1;
                        break;
                    }
                    if (entries[i].m_length < length && i == entryCount - 1) {
                        result.m_way = entries[i].m_way;
                        isFound = 1;
                        break;
                    }
                    if (entries[i].m_length > length) {
                        if (i > 0) {
                            result.m_way = entries[i - 1].m_way;
                            isFound = 1;
                            break;
                        }
                    }
                }
            }
            if (isFound)
                result.m_type = type;
        }
    }
    return isFound;
}

bool findNamedWay(const int *ways, const int *types, int count, const int *searchTypes, unsigned int typeCount,
                  unsigned int length, CNamedWay &result)
{
    bool isFound = false;
    if (((types != 0) & (searchTypes != 0)) != 0) {
        for (unsigned int i = 0; i < typeCount; i++) {
            if (findNamedWay(ways, types, count, searchTypes[i], length, result)) {
                isFound = true;
                break;
            }
        }
    }
    return isFound;
}

class CWayStream {
public:
    CWayStream();
    int open() __asm__("FUN_08ecce40");
    int hasWays() __asm__("FUN_08ecd214");
    int getPosition() __asm__("FUN_08ecf904");
    int getWay() __asm__("FUN_08ecd2a8");

private:
    int m_values[222];
};

int getWayLength(int way) __asm__("FUN_08223ce4");
bool getWayRange(int *start, int *end) __asm__("FUN_08223da8");

bool getWayRange(int *start, int *end)
{
    CWayStream stream;
    if (stream.open())
        return false;
    if (!stream.hasWays()) {
        *start = -1;
        *end = -1;
        return false;
    }
    *start = stream.getPosition();
    if (*start < 0) {
        *end = *start;
        return true;
    }
    int length = getWayLength(stream.getWay());
    *end = stream.getPosition() + length;
    return true;
}
