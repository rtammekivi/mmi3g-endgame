/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fdefer-pop -fno-cse-skip-blocks */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 */
#include "kdvSort.h"
#include "kdvWay.h"

struct SKdvNameInfo {
    unsigned m_name;
    int m_values[66];
};

struct SKdvNameIterator {
    int m_values[17];
};

struct SCrossingWay {
    unsigned m_twid;
    int m_unknown4[3];
    unsigned m_flags;
    unsigned m_attributes;
    char m_unknown24[30];
    char m_direction;
};

struct SNameSearch {
    unsigned m_name;
    int m_mode;
    unsigned m_ownTwid;
    char m_isNameOnly;
    char m_isFound;
    char m_hasJunction;
    int m_count;
    STwidSort *m_sort;
};

struct SCrossingBuffer {
    int m_values[200];
};

enum { CROSSING_SIZE = 200, SEARCH_ALL = 7 };
enum { STOP_FOUND = 1, SKIP_WAY = 2, FOLLOW_WAY = 3 };

extern "C" void *memset(void *to, int value, unsigned size);
int searchWays(unsigned twid, int direction, int mode, int limit,
    int (*check)(SNameSearch *search, const SCrossingWay *way), SNameSearch *search, SCrossingBuffer *buffer, int size)
    __asm__("FUN_0827040c");
void clearPoint(SKdvPoint *point) __asm__("FUN_0827c2cc");
int isNameId(unsigned name) __asm__("FUN_08282790");
int addCrossingWay(const SKdvTwidInfo *info, unsigned name, SKdvPoint *point, int kind, STwidSort *sort)
    __asm__("FUN_08ed3fdc");
int firstName(SKdvNameIterator *iterator, SKdvNameInfo *info, unsigned segment) __asm__("FUN_082740a4");
int nextName(SKdvNameIterator *iterator, SKdvNameInfo *info) __asm__("FUN_08273dc4");
int readWayLevel(unsigned segment, int *level) __asm__("FUN_0827a0f0");
int addWay(STwidSort *sort, const SKdvTwidInfo *info, int level, int rank, int flags) __asm__("FUN_08ed3e6c");
int addTwid(STwidSort *sort, const SKdvTwidInfo *info, int distance, int rank) __asm__("FUN_08ed3fc0");
int hasName(unsigned name, unsigned segment) __asm__("FUN_08ed3ce4");
int addSegment(STwidSort *sort, unsigned segment) __asm__("FUN_08ed48c0");
int findNamedWay(SNameSearch *search, const SCrossingWay *way) __asm__("FUN_08ed4904");
int findSmallWay(STwidSort *sort, const SCrossingWay *way) __asm__("FUN_08ed4a38");

static inline int hasBits(int value, int bits)
{
    return value & bits;
}

int hasName(unsigned name, unsigned segment)
{
    SKdvNameIterator iterator;
    SKdvNameInfo info;
    int level;
    int error = firstName(&iterator, &info, segment);
    while (!error) {
        if (!readWayLevel(info.m_name, &level)) {
            if (info.m_name == name)
                return 1;
            error = nextName(&iterator, &info);
        }
    }
    return 0;
}

int addSegment(STwidSort *sort, unsigned segment)
{
    SKdvTwidInfo info;
    if (secondAttribute(segment, 1, &info))
        return -1;
    return addWay(sort, &info, 0, 3, 0);
}

int findSmallWay(STwidSort *sort, const SCrossingWay *way)
{
    if (hasBits(way->m_attributes, 0x80)) {
        switch (way->m_flags >> 10 & 7) {
        case 0:
        case 5:
            addSegment(sort, way->m_twid);
        }
        return FOLLOW_WAY;
    }
    return SKIP_WAY;
}

int findNamedWay(SNameSearch *search, const SCrossingWay *way)
{
    if (hasBits(way->m_flags, 0x300) || hasBits(way->m_attributes, 0x800000))
        return FOLLOW_WAY;
    if (hasBits(way->m_attributes, 0x1700000)) {
        search->m_hasJunction = 1;
        if (search->m_sort) {
            if (search->m_isNameOnly)
                search->m_count += addSegment(search->m_sort, way->m_twid);
        } else if (search->m_ownTwid != way->m_twid && hasName(search->m_name, way->m_twid)) {
            search->m_isFound = 1;
            if (!search->m_mode)
                return STOP_FOUND;
        }
        return FOLLOW_WAY;
    }
    if (search->m_isNameOnly)
        return SKIP_WAY;
    if (search->m_ownTwid == way->m_twid)
        return SKIP_WAY;
    if (!search->m_isFound || search->m_mode <= 1) {
        if (!hasName(search->m_name, way->m_twid))
            goto skip;
        search->m_isFound = 1;
        if (!search->m_mode && !search->m_sort)
            return STOP_FOUND;
    }
    if (search->m_sort) {
        int rank = 3;
        int direction = way->m_flags >> 3 & 3;
        if (way->m_direction + direction != 2) {
            if (direction - way->m_direction != 1)
                rank = way->m_direction ? 1 : 2;
            SKdvTwidInfo info;
            if (!secondAttribute(way->m_twid, way->m_direction, &info))
                search->m_count += addTwid(search->m_sort, &info, 0, rank);
        }
    }
skip:
    return SKIP_WAY;
}

static inline int accessOf(const SKdvAttributes *attributes)
{
    return attributes->m_class >> 3 & 3;
}

static inline int crossingRank(const SKdvAttributes *attributes, int direction)
{
    int rank = 3;
    if (attributes->m_direction == direction) {
        int access = accessOf(attributes);
        if (direction + access == 2)
            rank = 0;
        else if (access - direction != 1)
            rank = direction ? 1 : 2;
    } else {
        int access = accessOf(attributes);
        if (access - attributes->m_direction == 1)
            rank = 0;
        else if (attributes->m_direction + access != 2)
            rank = direction ? 1 : 2;
    }
    return rank;
}

int addCrossingWay(const SKdvTwidInfo *info, unsigned name, SKdvPoint *point, int kind, STwidSort *sort)
{
    SNameSearch search;
    SCrossingBuffer buffer;
    if (point)
        clearPoint(point);
    if (!info)
        return 0;
    if (!isNameId(name))
        return 1;
    int flags = hasBits(info->m_attributes.m_class, 0x300);
    if (flags)
        return 0;
    if (!sort)
        kind = 0;
    memset(&search, 0, sizeof(search));
    search.m_name = name;
    search.m_sort = (STwidSort *)flags;
    search.m_ownTwid = info->m_attributes.m_twid;
    search.m_mode = flags;
    const SKdvAttributes *attributes = &info->m_attributes;
    int direction;
    {
        int access = accessOf(attributes);
        int own = attributes->m_direction;
        if (access - own != 1)
            direction = own;
        else
            direction = !own;
    }
    searchWays(search.m_ownTwid, direction, SEARCH_ALL, 0, findNamedWay, &search, &buffer, CROSSING_SIZE);
    if (!search.m_isFound) {
        direction = !direction;
        searchWays(search.m_ownTwid, direction, SEARCH_ALL, 0, findNamedWay, &search, &buffer, CROSSING_SIZE);
        if (!search.m_isFound)
            return 0;
    }
    if (point)
        *point = !direction ? info->m_point : *(const SKdvPoint *)&info->m_attributes.m_unknown4;
    if (!sort)
        return 1;
    search.m_sort = sort;
    if (search.m_hasJunction) {
        search.m_isNameOnly = 1;
    } else {
        search.m_count += addTwid(sort, info, 0, kind > 1 ? crossingRank(&info->m_attributes, !direction) : 3);
        if (!kind)
            return 1;
        search.m_mode = kind;
    }
    searchWays(search.m_ownTwid, direction, SEARCH_ALL, 0, findNamedWay, &search, &buffer, CROSSING_SIZE);
    return 1;
}
