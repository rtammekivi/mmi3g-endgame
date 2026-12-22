/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSignPosts.h"

struct SHeadingEntry {
    int m_0[13];
    short m_heading;
};

struct CHeadingRef {
    SHeadingEntry *m_entry;
};

short normalizeHeading(int heading) __asm__("FUN_082c0794");
int headingSector(int heading) __asm__("FUN_082c07d0");
int hasHeadingFlag(const void *entry, unsigned int flags, int value) __asm__("FUN_082c08dc");
int headingDifference(CHeadingRef *self, SHeadingEntry *other) __asm__("FUN_082c2edc");
short positiveHeading(int heading) __asm__("FUN_082c2ff8");

short normalizeHeading(int heading)
{
    return (heading + 3600) % 360;
}

int headingSector(int heading)
{
    return (heading * 16 + 179) / 360 & 15;
}

int hasHeadingFlag(const void *entry, unsigned int flags, int value)
{
    int hasFlag = 0;
    if (entry)
        hasFlag = (flags & (1 << ((value & 255) >> 5))) ? 1 : 0;
    return hasFlag;
}

int headingDifference(CHeadingRef *self, SHeadingEntry *other)
{
    int difference = (short)(other->m_heading - self->m_entry->m_heading);
    if (difference > 180)
        return (short)(difference - 360);
    if (difference < -179)
        return (short)(difference + 360);
    return difference;
}

short positiveHeading(int heading)
{
    heading %= 360;
    if (heading < 0)
        heading += 360;
    return heading;
}
