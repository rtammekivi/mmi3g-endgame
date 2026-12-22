/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: memset=0x0804b7cc */

#include "xacEndian.h"
#include "xacTrace.h"

extern const char s_nameSource[] __asm__("s_09433b14");
#define XAC_SOURCE_FILE s_nameSource

typedef struct {
    short m_area;
    int m_size;
    const unsigned char *m_data;
    int m_12;
    int m_16;
    const char *m_names;
    int m_24;
} SXacGroupTable;

extern char g_groupLock[] __asm__("d_09435308");
extern char g_partLock[] __asm__("d_09435334");
extern const char s_groupLocked[] __asm__("s_094345f0");
extern const char s_groupTooLong[] __asm__("s_0943462c");
extern const char s_groupChanged[] __asm__("s_09434668");

void *memset(void *data, int value, unsigned size);
int xacIsNameId(unsigned name) __asm__("FUN_08282790");
int xacGetNumber(unsigned name) __asm__("FUN_082827ec");
int xacNameIndex(unsigned name) __asm__("FUN_08282844");
int xacGetGroupTable(int area, SXacGroupTable *table) __asm__("FUN_0827fa10");
int xacGetIdBits(void) __asm__("FUN_08280774");
unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
void xacPutLong(char *key, unsigned value) __asm__("FUN_08277edc");
int xacCompareRanks(const unsigned char *a, const unsigned char *b) __asm__("FUN_0827a1ec");
const char *xacFindSorted(const void *key, const void *data, int count, int size,
                          int (*compare)(const unsigned char *, const unsigned char *)) __asm__("FUN_08049600");
int xacGetGroupNames(unsigned name, char *kind, unsigned *names, int size, short *count) __asm__("FUN_0827a254");
int xacGetGroupPart(unsigned name, char *kind, unsigned *names, int size, short first, short *count,
                    short *total) __asm__("FUN_0827a564");

int xacGetGroupNames(unsigned name, char *kind, unsigned *names, int size, short *count)
{
    SXacGroupTable table;
    char key[8];
    int mark;
    const char *entry;
    const char *data;
    const char *start;
    const char *end;
    int bits;
    int length;
    short i;

    memset(&table, 0, sizeof(table));
    table.m_area = -1;
    entry = 0;
    XAC_ASSERT(names, 3807);
    XAC_ASSERT(count, 3808);
    if (!names || !count)
        return -1;
    *count = 0;
    if (!xacIsNameId(name))
        return -1;
    if ((name & 0xf0000000) != 0x80000000)
        return -1;
    xacLock(g_groupLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_groupLocked, name);
        goto failed;
    }
    if (xacGetGroupTable(xacGetNumber(name), &table))
        goto failed;
    xacPutLong(key, xacNameIndex(name));
    entry = xacFindSorted(key, table.m_data, table.m_size, 8, xacCompareRanks);
    if (entry) {
        bits = xacGetIdBits();
        if (bits <= 0)
            bits = 32;
        data = entry + 4;
        start = table.m_names;
        start += xacReadLong(data) & 0xffffff;
        end = table.m_names;
        end += xacReadLong(entry + 12) & 0xffffff;
        length = end - start;
        if (bits <= 32) {
            *count = length / 4;
            if (*count > size) {
                xacTrace(s_groupTooLong, name, *count);
                *count = size;
            }
            for (i = 0; i < *count; i++) {
                names[i] = xacReadLong(start);
                start += 4;
            }
        } else {
            *count = length / 5;
            if (*count > size) {
                xacTrace(s_groupTooLong, name, *count);
                *count = size;
            }
            for (i = 0; i < *count; i++) {
                short number;
                int index;
                number = XAC_SHORT(start);
                start += 2;
                index = (unsigned char)*start++;
                index = index << 8 | (unsigned char)*start++;
                index = index << 8 | (unsigned char)*start++;
                names[i] = (number & 4095) << 16 | (index & 0xffff) | 0x80000000;
                if (number != xacGetNumber(names[i]) || index != xacNameIndex(names[i]))
                    xacAssertFailed(0, XAC_SOURCE_FILE, 3918);
            }
        }
        if (kind)
            *kind = *data;
    }
    if (mark != xacCheckMark()) {
        xacTrace(s_groupChanged, name);
        goto failed;
    }
    xacUnlock(g_groupLock, 3934);
    return 0;
failed:
    xacUnlock(g_groupLock, 3939);
    return -1;
}

int xacGetGroupPart(unsigned name, char *kind, unsigned *names, int size, short first, short *count, short *total)
{
    SXacGroupTable table;
    char key[8];
    int mark;
    const char *entry;
    const char *data;
    const char *start;
    const char *end;
    int bits;
    int length;
    short i;

    memset(&table, 0, sizeof(table));
    table.m_area = -1;
    XAC_ASSERT(names, 3983);
    XAC_ASSERT(count, 3984);
    if (!names || !count)
        return -1;
    *count = 0;
    if (first < 0) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 3988);
        first = 0;
    }
    if (total)
        *total = 0;
    if (!xacIsNameId(name))
        return -1;
    if ((name & 0xf0000000) != 0x80000000)
        return -1;
    xacLock(g_partLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_groupLocked, name);
        goto failed;
    }
    if (xacGetGroupTable(xacGetNumber(name), &table))
        goto failed;
    xacPutLong(key, xacNameIndex(name));
    entry = xacFindSorted(key, table.m_data, table.m_size, 8, xacCompareRanks);
    if (entry) {
        bits = xacGetIdBits();
        if (bits <= 0)
            bits = 32;
        data = entry + 4;
        start = table.m_names;
        start += xacReadLong(data) & 0xffffff;
        end = table.m_names;
        end += xacReadLong(entry + 12) & 0xffffff;
        length = (short)((end - start) / 4);
        if (total)
            *total = length;
        length -= first;
        if (length > size)
            *count = size;
        else
            *count = length;
        if (bits <= 32) {
            start += first * 4;
            for (i = 0; i < *count; i++) {
                names[i] = xacReadLong(start);
                start += 4;
            }
        } else {
            start += first * 5;
            for (i = 0; i < *count; i++) {
                short number;
                int index;
                number = XAC_SHORT(start);
                start += 2;
                index = (unsigned char)*start++;
                index = index << 8 | (unsigned char)*start++;
                index = index << 8 | (unsigned char)*start++;
                names[i] = (number & 4095) << 16 | (index & 0xffff) | 0x80000000;
                if (number != xacGetNumber(names[i]) || index != xacNameIndex(names[i]))
                    xacAssertFailed(0, XAC_SOURCE_FILE, 4096);
            }
        }
        if (kind)
            *kind = *data;
    }
    if (mark != xacCheckMark()) {
        xacTrace(s_groupChanged, name);
        goto failed;
    }
    xacUnlock(g_partLock, 4112);
    return 0;
failed:
    xacUnlock(g_partLock, 4117);
    return -1;
}
