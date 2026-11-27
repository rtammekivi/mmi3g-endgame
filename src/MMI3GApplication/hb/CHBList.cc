/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sprintf=0x0804bf58 */
#include "CHBList.h"

struct CHBListHeader {
    int m_count;
    int m_capacity;
};

extern "C" int sprintf(char *buf, const char *fmt, ...);

void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
extern const char sourceFileVector[] __asm__("s_093d64d4");
extern const char msgCheckResize[] __asm__("s_093d6540");
extern const char msgCheckGet[] __asm__("s_093d6558");
extern const char msgCheckInsertPos[] __asm__("s_093d64b1");
extern const char msgCheckInsertNull[] __asm__("s_093d64e4");
extern const char msgCheckRemoveRange[] __asm__("s_093d64f8");
extern const char msgCheckRemoveOrder[] __asm__("s_093d6520");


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

void hbListSwap(void *a, void *b)
{
    CHBListHeader *x = (CHBListHeader *)a;
    CHBListHeader *y = (CHBListHeader *)b;
    int t = x->m_count;
    x->m_count = y->m_count;
    y->m_count = t;
    t = x->m_capacity;
    x->m_capacity = y->m_capacity;
    y->m_capacity = t;
}
