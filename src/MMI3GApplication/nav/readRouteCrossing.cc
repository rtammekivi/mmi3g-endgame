/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#include "segmentPosition.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

int isDatabaseOpen(int region) __asm__("FUN_08eb3bb0");
int readRegion(int region, short *type, short *isExternal) __asm__("FUN_08ea4174");
int readRouteCrossing(unsigned int from, unsigned int to, int isBothWays, SCrossing *crossing) __asm__("FUN_0829be48");

static inline void setCount(SCrossing *crossing, short count)
{
    crossing->m_count = count;
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

int readRouteCrossing(unsigned int from, unsigned int to, int isBothWays, SCrossing *const crossing)
{
    int result = readCrossing(from, crossing);
    if (result) {
        if (isBothWays) {
            if (to) {
                unsigned int fromTwid = from & 0xffff7ffe;
                unsigned int toTwid = to & 0xffff7ffe;
                int direction = from & 1;
                if (toTwid == fromTwid) {
                    result = readPosition(toTwid, direction, crossing);
                    if (!result) {
                        int kind = crossing->m_part.m_attributes & 0x1c00;
                        if (kind != 0x1400 && areBoth(kind != 0x400, kind != 0xc00) && kind) {
                            SSegmentPosition opposite;
                            result = readPosition(toTwid, direction ^ 1, &opposite);
                            if (!result) {
                                setCount(crossing, 1);
                                memcpy(&crossing->m_parts[0], &opposite.m_part, sizeof(crossing->m_parts[0]));
                            }
                        } else {
                            result = -1;
                        }
                    }
                } else {
                    int fromRegion = from >> 16;
                    int toRegion = to >> 16;
                    if (fromRegion != toRegion && isDatabaseOpen(fromRegion) && !isDatabaseOpen(toRegion)) {
                        result = -23;
                    } else {
                        short type;
                        short isFromExternal = 0;
                        short isToExternal = 0;
                        readRegion(from >> 16, &type, &isFromExternal);
                        readRegion(to >> 16, &type, &isToExternal);
                        if (isFromExternal == 1 && isToExternal != 1)
                            result = -23;
                    }
                }
            }
        }
    }
    return result;
}
