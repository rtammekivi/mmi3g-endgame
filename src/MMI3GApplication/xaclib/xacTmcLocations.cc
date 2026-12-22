/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rtti */

#include "xacEndian.h"
#include "xacTrace.h"

extern char g_locationLock[] __asm__("d_094337a0");

const char *xacFindTmcDetails(unsigned char country, unsigned char table) __asm__("FUN_08eb3cf8");
const char *xacFindTmcTable(unsigned char country, unsigned char table) __asm__("FUN_08eb3cbc");
int xacReadTmcLocations(const char *data, int first, int kind, int a, int b, int c, bool d, int e,
                        bool f) __asm__("FUN_08275ac8");
int xacGetTmcLocations(unsigned country, unsigned table, int first, int kind, int a, int b, int c, bool d, int e,
                       bool f) __asm__("FUN_08275e78");

static inline int xacIsBadTable(unsigned country, unsigned table)
{
    return country > 15 || table > 63;
}

int xacGetTmcLocations(unsigned country, unsigned table, int first, int kind, int a, int b, int c, bool d, int e,
                       bool f)
{
    int result = -1;
    const char *data;
    unsigned offset;

    if (xacIsBadTable(country, table))
        return -1;
    xacLock(g_locationLock);
    data = xacFindTmcDetails(country, table);
    if (!data)
        data = xacFindTmcTable(country, table);
    if (data) {
        offset = XAC_BE32(*(const unsigned *)(data + 48));
        if (offset)
            result = xacReadTmcLocations(data + offset + 24, first, kind, a, b, c, d, e, f);
    }
    xacUnlock(g_locationLock, 2379);
    return result;
}
