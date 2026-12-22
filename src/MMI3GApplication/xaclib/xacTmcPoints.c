/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */

#include "xacEndian.h"
#include "xacTrace.h"

typedef struct {
    int m_x;
    int m_y;
    int m_value;
} SXacPlacePoint;

typedef struct {
    unsigned m_info : 1;
    unsigned m_points : 1;
    unsigned m_locations : 1;
    unsigned m_reserved : 29;
} SXacTmcContents;

extern const SXacPlacePoint g_noPlace __asm__("d_0943586c");
extern char g_pointLock[] __asm__("d_09433844");
extern char g_contentLock[] __asm__("d_09433868");
extern const char s_pointLocked[] __asm__("s_0943367c");
extern const char s_pointChanged[] __asm__("s_094336b4");

const char *xacFindTmcTable(unsigned char country, unsigned char table) __asm__("FUN_08eb3cbc");
const char *xacFindTmcPoints(unsigned char country, unsigned char table) __asm__("FUN_08eb3cd0");
const char *xacFindTmcDetails(unsigned char country, unsigned char table) __asm__("FUN_08eb3cf8");
int xacReadTmcInfo(const char *table, unsigned short location, void *info) __asm__("FUN_0827659c");
int xacReadTmcPoints(const char *table, int kind, unsigned short location, SXacPlacePoint *first,
                     SXacPlacePoint *second) __asm__("FUN_08276e2c");
int xacGetTmcPoints(unsigned country, unsigned table, unsigned location, void *info, SXacPlacePoint *first,
                    SXacPlacePoint *second) __asm__("FUN_082775e4");
int xacGetTmcContents(unsigned country, unsigned table, SXacTmcContents wanted,
                      SXacTmcContents *contents) __asm__("FUN_08277748");

int xacGetTmcPoints(unsigned country, unsigned table, unsigned location, void *info, SXacPlacePoint *first,
                    SXacPlacePoint *second)
{
    const char *data;
    int mark;

    xacLock(g_pointLock);
    if (country > 15)
        goto failed;
    if (table > 63)
        goto failed;
    if (location > 0xffff)
        goto failed;
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_pointLocked, country, table);
        goto failed;
    }
    data = xacFindTmcTable(country, table);
    if (!data)
        goto failed;
    if (info)
        if (xacReadTmcInfo(data + 24, location, info))
            goto failed;
    if (first || second) {
        if (first)
            *first = g_noPlace;
        if (second)
            *second = g_noPlace;
        if (xacReadTmcPoints(data + 24, 16, location, first, second)) {
            data = xacFindTmcPoints(country, table);
            if (!data)
                goto failed;
            if (xacReadTmcPoints(data + 24, 16, location, first, second))
                goto failed;
        }
    }
    if (mark != xacCheckMark()) {
        xacTrace(s_pointChanged, country, table);
        goto failed;
    }
    xacUnlock(g_pointLock, 3533);
    return 0;
failed:
    xacUnlock(g_pointLock, 3538);
    return -1;
}

int xacGetTmcContents(unsigned country, unsigned table, SXacTmcContents wanted, SXacTmcContents *contents)
{
    const char *data;
    int mark;

    if (country > 15 || table > 63)
        return -1;
    if (!contents)
        return -1;
    *(unsigned *)contents = 0;
    xacLock(g_contentLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_pointLocked, country, table);
        goto failed;
    }
    if (wanted.m_locations) {
        data = xacFindTmcDetails(country, table);
        if (data)
            if (XAC_BE32(*(const unsigned *)(data + 48))) {
                wanted.m_locations = 0;
                contents->m_locations = 1;
            }
    }
    if (wanted.m_points) {
        data = xacFindTmcPoints(country, table);
        if (data)
            if (!xacReadTmcPoints(data + 24, 16, 0, 0, 0)) {
                wanted.m_points = 0;
                contents->m_points = 1;
            }
    }
    if (wanted.m_info || wanted.m_points || wanted.m_locations) {
        data = xacFindTmcTable(country, table);
        if (data) {
            if (wanted.m_info)
                if (!xacReadTmcInfo(data + 24, 0, 0)) {
                    wanted.m_info = 0;
                    contents->m_info = 1;
                }
            if (wanted.m_points)
                if (!xacReadTmcPoints(data + 24, 16, 0, 0, 0)) {
                    wanted.m_points = 0;
                    contents->m_points = 1;
                }
            if (wanted.m_locations)
                if (XAC_BE32(*(const unsigned *)(data + 48)))
                    contents->m_locations = 1;
        }
    }
    if (mark != xacCheckMark()) {
        xacTrace(s_pointChanged, country, table);
        goto failed;
    }
    xacUnlock(g_contentLock, 3633);
    return 0;
failed:
    xacUnlock(g_contentLock, 3638);
    *(unsigned *)contents = 0;
    return -1;
}
