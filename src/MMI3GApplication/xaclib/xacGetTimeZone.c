/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacEndian.h"
#include "xacTrace.h"

extern const char s_vectorSource[] __asm__("s_09432a7c");
#define XAC_SOURCE_FILE s_vectorSource
#define XAC_NO_NAME 0x3ffff
#define ZONE_NAME 13

extern char g_zoneLock[] __asm__("d_094333cc");
extern const char s_locked[] __asm__("s_09433220");
extern const char s_changed[] __asm__("s_09433258");
extern const char s_zone[] __asm__("s_09433290");
extern const char s_summer[] __asm__("s_09433294");
const unsigned char *xacGetPartHeader(int part) __asm__("FUN_08eb3bb0");
void xacGetPartPlace(int part, short *place, short *layer) __asm__("FUN_08ea4174");
unsigned xacReadLong(const unsigned char *data) __asm__("FUN_08277f0a");
int xacGetVectorNames(unsigned vector, int kinds, int size, short *count, unsigned *names,
                      int *types) __asm__("FUN_08274558");
int xacReadName(unsigned name, char *text) __asm__("FUN_08279de8");
int xacCompare(const char *first, const char *second, int size) __asm__("FUN_08277c08");

int xacGetTimeZone(unsigned vector, unsigned *zone, unsigned *summer) __asm__("FUN_082754d0");

int xacGetTimeZone(unsigned vector, unsigned *zone, unsigned *summer)
{
    unsigned names[32];
    int types[32];
    short count;
    short place;
    short layer;
    char text[224];
    int mark;
    int part;
    int i;
    const unsigned char *header;
    unsigned value;
    unsigned char flags;

    XAC_ASSERT(zone, 4825);
    XAC_ASSERT(summer, 4826);
    if (!zone)
        return -1;
    if (!summer)
        return -1;
    *zone = XAC_NO_NAME;
    *summer = XAC_NO_NAME;
    xacLock(g_zoneLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_locked, vector);
        xacUnlock(g_zoneLock, 4841);
        goto failed;
    }
    part = vector >> 16;
    header = xacGetPartHeader(part);
    if (!header) {
        xacUnlock(g_zoneLock, 4850);
        goto failed;
    }
    if (xacSwap16(*(const short *)(header + 20)) <= 2) {
        xacUnlock(g_zoneLock, 4857);
        goto failed;
    }
    xacGetPartPlace(part, &place, &layer);
    value = xacReadLong(header + 68) & 0xffff;
    *zone = (place & 0xfff) << 16 | value | (layer & 3) << 28 | 0x40000000;
    value = xacReadLong(header + 72) & 0xffff;
    *summer = (place & 0xfff) << 16 | value | (layer & 3) << 28 | 0x40000000;
    flags = header[61];
    if (mark != xacCheckMark()) {
        xacTrace(s_changed, vector);
        xacUnlock(g_zoneLock, 4872);
        return -1;
    }
    xacUnlock(g_zoneLock, 4876);
    if (!(flags >> 2 & 1)) {
        if (xacGetVectorNames(vector, 2, 32, &count, names, types))
            goto failed;
        if (count > 0) {
            for (i = 0; i < count; i++) {
                if (types[i] == ZONE_NAME) {
                    if (xacReadName(names[i], text))
                        goto failed;
                    if (!xacCompare(text, s_zone, 3))
                        *zone = names[i];
                    else if (!xacCompare(text, s_summer, 4))
                        *summer = names[i];
                }
            }
        }
    }
    return 0;
failed:
    return -1;
}
