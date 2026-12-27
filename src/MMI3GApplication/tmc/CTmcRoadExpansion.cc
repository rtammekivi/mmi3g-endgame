/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-memset */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc __movstrSI12_i4=0x0804d180 */
#pragma interface
#include "CTmcRoadExpansion.h"
#include "tmcTrace.h"

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" void *memcpy(void *target, const void *source, unsigned size);

extern const char textNoSpace[] __asm__("s_0942fd10");
extern const char textStopLayer[] __asm__("s_0942fd30");
extern const char textStopFailed[] __asm__("s_0942fd5c");

int navPathSegment(CTmcPath *path) __asm__("FUN_08eccd98");
int navPathIsStarted(CTmcPath *path) __asm__("FUN_08eccfe4");
int navPathIsFinished(CTmcPath *path) __asm__("FUN_08eccf7c");
int navPathDistance(CTmcPath *path) __asm__("FUN_08ecf904");
int navPathDone(CTmcPath *path, int *time) __asm__("FUN_08ecf9b4");
int navPathTime(CTmcPath *path, int kind) __asm__("FUN_08ecf7e0");
unsigned navPathFirstLink(CTmcPath *path) __asm__("FUN_08ecd0d4");
unsigned navPathCurrentLink(CTmcPath *path) __asm__("FUN_08ecd214");
unsigned navPathNextLink(CTmcPath *path) __asm__("FUN_08ecd2a8");
int navLinkIsConnected(unsigned from, unsigned to) __asm__("FUN_08277a30");
int navLinkLayer(unsigned area) __asm__("FUN_08ea44cc");
int tmcLinkRoads(unsigned link, int isReverse, int kind, int maximum, short *count, STmcRoadKey *roads) __asm__("FUN_082757ec");

void CTmcRoadExpansion::reset()
{
    m_isLimited = 1;
    m_needed = 0;
    m_last = -1;
    m_link = 0;
    m_segment = -2;
    for (unsigned i = 0; i < 10; i++)
        m_roads[i].reset();
}

static inline int hasAny(bool a, bool b)
{
    return a | b;
}

int CTmcRoadExpansion::move(const STmcPathPosition *const position, int count, const STmcRoadKey *roads)
{
    char isKept[10];
    char isKnown[10];
    int lowest = -1;
    int i;
    int j;
    memset(isKept, 0, sizeof isKept);
    for (i = 0; i < count; i++) {
        char found = 0;
        for (j = 0; j <= m_last; j++) {
            if (roads[i].m_location == m_roads[j].m_road.m_location
                && roads[i].direction() == m_roads[j].m_road.m_direction
                && roads[i].country() == m_roads[j].m_road.country()
                && roads[i].m_table == m_roads[j].m_road.m_table) {
                found = 1;
                isKept[j] = 1;
                break;
            }
        }
        isKnown[i] = found;
    }
    int needed = 0;
    for (j = 0; j <= m_last; j++)
        needed += isKept[j] == 0;
    if (!m_list->table()->hasRoom(needed))
        return 0;
    int unused = m_last + 1;
    for (j = m_last; j >= 0; j--) {
        if (isKept[j]) {
            m_roads[j].m_end = *position;
        } else {
            if (j == m_last)
                m_last = j - 1;
            m_roads[j].m_end.m_distance = position->m_distance;
            m_roads[j].m_end.m_time = position->m_time;
            finish(&m_roads[j]);
            m_roads[j].reset();
            if (hasAny(lowest < 0, lowest > j))
                lowest = j;
            if (j < unused)
                unused = j;
        }
    }
    for (i = 0; i < count; i++) {
        if (!isKnown[i]) {
            for (j = unused; j < 10; j++) {
                if (!m_roads[j].isUsed()) {
                    m_roads[j].m_road = roads[i];
                    m_roads[j].m_start = *position;
                    m_roads[j].m_end = *position;
                    if (m_last < j) {
                        m_last = j;
                        lowest = -1;
                    }
                    unused = j + 1;
                    break;
                }
            }
            if (unused <= j)
                navTrace(&tmcWarning, textNoSpace, roads[i].m_direction, roads[i].m_country, roads[i].m_table,
                         roads[i].m_location);
        }
    }
    if (lowest >= 0) {
        while (lowest <= m_last) {
            j = m_last;
            if (!m_roads[j].isUsed()) {
                m_last = j - 1;
            } else if (lowest != j && !m_roads[lowest].isUsed()) {
                memcpy(&m_roads[lowest], &m_roads[j], sizeof m_roads[j]);
                m_roads[m_last].reset();
                m_last--;
                lowest++;
            } else {
                lowest++;
            }
        }
    }
    return 1;
}

int CTmcRoadExpansion::close(const STmcPathPosition *position)
{
    STmcRoadKey none;
    memset(&none, 0, sizeof none);
    if (!move(position, 0, &none))
        return 0;
    m_link = 0;
    m_segment = -2;
    m_last = -1;
    return 1;
}

int CTmcRoadExpansion::follow(const STmcPathPosition *position, unsigned link)
{
    int isLimited = m_isLimited;
    m_needed = 0;
    if (m_segment + 1 == position->m_segment && m_link) {
        if ((m_link & 1) == (link & 1) && navLinkIsConnected(m_link, link) > 0) {
            for (int i = m_last; i >= 0; i--)
                m_roads[i].m_end = *position;
            m_segment = position->m_segment;
            m_link = link;
            return 0;
        }
        if (isLimited && m_link >> 16 == link >> 16)
            isLimited = 0;
    }
    if (isLimited) {
        int layer = navLinkLayer(link >> 16);
        if (layer != 1) {
            navTrace(&tmcDebug, textStopLayer, link, layer);
            close(position);
            m_needed = 1025;
            return 2;
        }
    }
    short count;
    STmcRoadKey roads[10];
    if (tmcLinkRoads(link & ~0x8001, link & 1, 1, 10, &count, roads)) {
        navTrace(&tmcWarning, textStopFailed, link);
        close(position);
        m_needed = 1025;
        return -1;
    }
    int moved = move(position, count, roads);
    m_link = link;
    m_segment = position->m_segment;
    if (moved)
        return 0;
    m_needed = m_last + 1;
    return 1;
}

int CTmcRoadExpansion::expand(CTmcPath *path, CTmcPathFilter *filter)
{
    STmcPathPosition position;
    position.m_segment = -1;
    position.m_distance = -1;
    position.m_time = -1;
    unsigned link = 0;
    position.m_segment = navPathSegment(path);
    if (position.m_segment < 0) {
        if (!navPathIsStarted(path))
            return -1;
        position.m_distance = navPathDistance(path);
        position.m_time = navPathTime(path, 1);
        position.m_segment = 0;
        link = navPathFirstLink(path);
    } else {
        int distance = navPathDistance(path);
        position.m_distance = distance + navPathDone(path, &position.m_time);
        position.m_time += navPathTime(path, 1);
        link = navPathCurrentLink(path);
    }
    while (link) {
        int result = follow(&position, link);
        switch (result) {
        case -1:
        case 1:
        case 2:
        case 3:
            return result;
        }
        position.m_distance = navPathDistance(path);
        position.m_time = navPathTime(path, 1);
        position.m_segment++;
        link = navPathNextLink(path);
        if (filter->m_isActive && !filter->accept())
            break;
    }
    if (!navPathIsFinished(path))
        return 0;
    position.m_segment = -1;
    return close(&position) ? 3 : 1;
}
