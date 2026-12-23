/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#include "xacEndian.h"
#include "xacTrace.h"

extern const char s_areaCodeSource[] __asm__("s_09929e7c");
#define XAC_SOURCE_FILE s_areaCodeSource
extern char g_availableMutex[] __asm__("d_09929ed0");
extern char g_containsMutex[] __asm__("d_09929ef0");
extern char g_listMutex[] __asm__("d_09929f10");

const char *xacGetAreaCodeChunk(void) __asm__("FUN_08eb3b9c");
short xacReadAreaCodes(const char *chunk, int area, int *codes, int size, int *count) __asm__("FUN_08f4a830");
int xacHasAreaCodes(void) __asm__("FUN_08f4a7ec");
int xacLacksAreaCode(int area, int code) __asm__("FUN_08f4a8fc");
int xacGetAreaCodes(int area, int *codes, int size, int *count) __asm__("FUN_08f4a9a8");

int xacHasAreaCodes(void)
{
    int result;

    xacLock(g_availableMutex);
    if (xacGetAreaCodeChunk())
        result = 1;
    else
        result = 0;
    xacUnlock(g_availableMutex, 246);
    return result;
}

short xacReadAreaCodes(const char *chunk, int area, int *codes, int size, int *count)
{
    int i, bits;
    unsigned start, mask;
    int *next;
    int left, rows;
    int result;

    if (!chunk)
        return -1;
    if (!codes)
        return -1;
    if (!count)
        return -1;
    if (XAC_SIZE(chunk + 20) != 2)
        return -1;
    *count = count == 0;
    next = codes;
    left = size;
    rows = XAC_BE16(*(const short *)(chunk + 22));
    if ((area < 0) | (area >= rows)) {
        result = -1;
    } else {
        chunk += 24;
        bits = XAC_BE16(*(const short *)chunk);
        chunk += 2;
        start = area * bits;
        chunk += start >> 3;
        mask = 1 << (start & 7);
        for (i = 1; i <= bits && left > 0; i++) {
            if ((unsigned char)*chunk & mask) {
                *next++ = i;
                left--;
                (*count)++;
            }
            mask <<= 1;
            if (!(mask & 0xfe)) {
                chunk++;
                mask = 1;
            }
        }
        result = 0;
    }
    return result;
}

int xacGetAreaCodes(int area, int *codes, int size, int *count)
{
    const char *chunk = 0;

    XAC_ASSERT(codes, 96);
    XAC_ASSERT(size > 0, 97);
    XAC_ASSERT(area >= 0, 98);
    XAC_ASSERT(count, 99);
    if (!codes)
        return -1;
    if (size <= 0)
        return -1;
    if (area < 0)
        return -1;
    if (!count)
        return -1;
    *count = 0;
    xacLock(g_listMutex);
    chunk = xacGetAreaCodeChunk();
    if (chunk && xacReadAreaCodes(chunk, area, codes, size, count) >= 0) {
        xacUnlock(g_listMutex, 143);
        return 0;
    }
    xacUnlock(g_listMutex, 148);
    return -1;
}

int xacLacksAreaCode(int area, int code)
{
    int codes[16];
    int count;
    int i;
    int found;
    const char *chunk;
    int result = -1;

    if (code > 0) {
        if (area >= 0) {
            xacLock(g_containsMutex);
            found = 0;
            chunk = xacGetAreaCodeChunk();
            if (chunk) {
                int read = xacReadAreaCodes(chunk, area, codes, 16, &count);
                if (read < 0) {
                    found = read;
                } else {
                    found = 1;
                    for (i = 0; i < count && i < 16; i++) {
                        if (codes[i] == code) {
                            found = 0;
                            break;
                        }
                    }
                }
            }
            xacUnlock(g_containsMutex, 213);
            result = found;
        }
    }
    return result;
}
