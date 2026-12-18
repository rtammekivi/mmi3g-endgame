/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
#include "CHBList.h"

struct CHBListHeader {
    int m_count;
    int m_capacity;
};

extern "C" int sprintf(char *buf, const char *fmt, ...);

void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_08042ffc");
extern const char sourceFileVector[] __asm__("s_0807326c");
extern const char msgCheckResize[] __asm__("s_080732d8");
extern const char msgCheckGet[] __asm__("s_080732f0");
extern const char msgCheckInsertPos[] __asm__("s_08073249");
extern const char msgCheckInsertNull[] __asm__("s_0807327c");
extern const char msgCheckRemoveRange[] __asm__("s_08073290");
extern const char msgCheckRemoveOrder[] __asm__("s_080732b8");


void hbListInit(void *list, int capacity)
{
    CHBListHeader *header = (CHBListHeader *)list;
    header->m_count = 0;
    header->m_capacity = capacity;
    if (capacity <= 0)
        header->m_capacity = 1;
}

int hbListCheckInsert(const void *list, int index, const void *values, int line)
{
    char text[256];
    const CHBListHeader *header = (const CHBListHeader *)list;
    int ok = 1;
    if (index < 0 || index > header->m_count) {
        sprintf(text, msgCheckInsertPos + 3, index, header->m_count);
        hbCheckFailed(line, sourceFileVector, text);
        ok = 0;
    } else if (values == 0) {
        hbCheckFailed(line, sourceFileVector, msgCheckInsertNull);
        ok = 0;
    }
    return ok;
}

int hbListCheckRemove(const void *list, int first, int last, int line)
{
    char text[256];
    const CHBListHeader *header = (const CHBListHeader *)list;
    int ok = 1;
    if (first < 0 || last >= header->m_count) {
        sprintf(text, msgCheckRemoveRange, first, last, header->m_count);
        hbCheckFailed(line, sourceFileVector, text);
        ok = 0;
    } else if (first > last) {
        sprintf(text, msgCheckRemoveOrder, first, last);
        hbCheckFailed(line, sourceFileVector, text);
        ok = 0;
    }
    return ok;
}

int hbListCheckResize(const void *list, int count, int line)
{
    int ok = count >= 0;
    if (!ok)
        hbCheckFailed(line, sourceFileVector, msgCheckResize);
    return ok;
}

int hbListCheckIndex(const void *list, int index, int line)
{
    char text[256];
    int ok = 0;
    if (index >= 0 && index < ((const CHBListHeader *)list)->m_count) {
        ok = 1;
    } else {
        sprintf(text, msgCheckGet, index, ((const CHBListHeader *)list)->m_count);
        hbCheckFailed(line, sourceFileVector, text);
    }
    return ok;
}

int hbListGrow(const void *list, int count)
{
    int capacity = ((const CHBListHeader *)list)->m_capacity;
    if (capacity < count) {
        if (capacity <= 0)
            capacity = 1;
        if (capacity < count) {
            do
                capacity += capacity;
            while (capacity < count);
        }
    }
    return capacity;
}

void hbListSwap(void *a, void *b)
{
    CHBListHeader *x = (CHBListHeader *)a;
    CHBListHeader *y = (CHBListHeader *)b;
    int count = x->m_count;
    x->m_count = y->m_count;
    y->m_count = count;
    int capacity = x->m_capacity;
    x->m_capacity = y->m_capacity;
    y->m_capacity = capacity;
}
