/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#include "xacEndian.h"
#include "xacTrace.h"

extern char g_borderMutex[] __asm__("d_09929b08");

unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
const char *xacGetBorderChunk(void) __asm__("FUN_08eb3954");
int xacGetBorderIndex(int area) __asm__("FUN_08f496ec");
int xacFindBorderCode(int first, int second, int code, int *found) __asm__("FUN_08f49760");

int xacGetBorderIndex(int area)
{
    const char *chunk;
    const char *data;
    int i, count;

    if (!area)
        return -1;
    chunk = xacGetBorderChunk();
    if (!chunk)
        return -1;
    data = chunk + xacReadLong(chunk + 28);
    count = xacReadLong(chunk + 24);
    for (i = 0; i < count; i++) {
        if (area == XAC_SIZE(data))
            return i;
        data += 2;
    }
    return -1;
}

static inline short xacReadBorder(int first, int second, int code, int *found)
{
    const char *chunk;
    const char *data;
    int row, column, count;
    int firstIndex, secondIndex;
    short value;

    if (first <= 0)
        return -1;
    if (second <= 0)
        return -1;
    *found = found == 0;
    firstIndex = xacGetBorderIndex(first);
    if (firstIndex < 0)
        return -1;
    secondIndex = xacGetBorderIndex(second);
    if (secondIndex < 0)
        return -1;
    chunk = xacGetBorderChunk();
    if (!chunk)
        return -1;
    count = xacReadLong(chunk + 24);
    data = chunk + xacReadLong(chunk + 32);
    value = XAC_SHORT(data);
    for (row = 0; row < count; row++) {
        for (column = row; column >= 0; column--) {
            if (((row == firstIndex) & (column == secondIndex)) || ((row == secondIndex) & (column == firstIndex))) {
                while (value != -1) {
                    if (value == code) {
                        *found = 1;
                        return 0;
                    }
                    data += 2;
                    value = XAC_SHORT(data);
                }
                *found = 0;
                return 0;
            }
            while (value != -1) {
                data += 2;
                value = XAC_SHORT(data);
            }
            data += 2;
            value = XAC_SHORT(data);
        }
    }
    return -1;
}

int xacFindBorderCode(int first, int second, int code, int *found)
{
    int mark;

    if (!first)
        return -1;
    if (!second)
        return -1;
    if (code == -1)
        return -1;
    if (!found)
        return -1;
    *found = 0;
    xacLock(g_borderMutex);
    mark = xacCheckMark();
    if (mark < 0)
        goto failed;
    if (xacReadBorder(first, second, code, found))
        goto failed;
    if (mark != xacCheckMark())
        goto failed;
    xacUnlock(g_borderMutex, 210);
    return 0;
failed:
    xacUnlock(g_borderMutex, 215);
    return -1;
}
