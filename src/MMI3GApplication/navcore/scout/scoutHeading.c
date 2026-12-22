/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "scoutTraffic.h"

typedef struct CrossingLink {
    unsigned m_link;
    unsigned m_reserved4;
    unsigned m_reserved8 : 7;
    unsigned m_reserved8b : 25;
    int m_reserved12[11];
} CrossingLink;

typedef struct Crossing {
    char m_reserved0[68];
    short m_count;
    char m_reserved70[22];
    struct {
        unsigned m_options;
        int m_reserved4[13];
    } m_links[1];
} Crossing;

typedef struct WayPart {
    int m_reserved0[5];
    unsigned m_options;
} WayPart;

enum { CROSSING_PLAIN = 1, CROSSING_MARKED = 2, WAY_HAS_DIRECTION = 0x2000000 };

extern short s_heading __asm__("d_09c43f7c");

int scoutCrossingKind(const Crossing *crossing) __asm__("FUN_082425e0");
int scoutIsAgainstHeading(const WayPart *part, int angle, int isReverse) __asm__("FUN_0824261c");

int scoutCrossingKind(const Crossing *crossing)
{
    int i;
    for (i = 0; i < crossing->m_count; i++) {
        if ((crossing->m_links[i].m_options >> 24) & 1)
            return CROSSING_MARKED;
    }
    return CROSSING_PLAIN;
}

int scoutIsAgainstHeading(const WayPart *part, int angle, int isReverse)
{
    if (part && hasOption(part->m_options, WAY_HAS_DIRECTION)) {
        if (isReverse ? angle > 179 : angle <= 179) {
            if (s_heading >= 226 && s_heading <= 734)
                return 1;
        } else {
            if (s_heading < 255)
                return 1;
            if (s_heading > 705)
                return 1;
        }
    }
    return 0;
}
