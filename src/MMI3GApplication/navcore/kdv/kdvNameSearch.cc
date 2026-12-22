/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fdefer-pop */
#include "kdvSort.h"
#include "kdvWay.h"

struct SKdvNameInfo {
    unsigned m_name;
    int m_values[66];
};

struct SKdvNameIterator {
    int m_values[17];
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

struct SCrossingWay {
    unsigned m_twid;
    int m_unknown4[3];
    unsigned m_flags;
    unsigned m_attributes;
    char m_unknown24[30];
    char m_direction;
};

enum { STOP_FOUND = 1, SKIP_WAY = 2, FOLLOW_WAY = 3 };

int firstName(SKdvNameIterator *iterator, SKdvNameInfo *info, unsigned segment) __asm__("FUN_082740a4");
int nextName(SKdvNameIterator *iterator, SKdvNameInfo *info) __asm__("FUN_08273dc4");
int readWayLevel(unsigned segment, int *level) __asm__("FUN_0827a0f0");
int addWay(STwidSort *sort, const SKdvTwidInfo *info, int level, int rank, int flags) __asm__("FUN_08ed3e6c");
int hasName(unsigned name, unsigned segment) __asm__("FUN_08ed3ce4");
int addSegment(STwidSort *sort, unsigned segment) __asm__("FUN_08ed48c0");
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
