/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-mv2trace/hb */
/* asmtree-syms:  */
#include "CHBList.h"

struct CHBListHeader {
    int m_count;
    int m_capacity;
};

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
    return index >= 0 && index <= ((const CHBListHeader *)list)->m_count && values != 0;
}

int hbListCheckRemove(const void *list, int first, int last, int line)
{
    return first >= 0 && last < ((const CHBListHeader *)list)->m_count && first <= last;
}

int hbListCheckResize(const void *list, int count, int line)
{
    return count >= 0;
}

int hbListCheckIndex(const void *list, int index, int line)
{
    return index >= 0 && index < ((const CHBListHeader *)list)->m_count;
}

int hbListGrow(const void *list, int count)
{
    int capacity = ((const CHBListHeader *)list)->m_capacity;
    if (capacity < count) {
        if (capacity <= 0)
            capacity = 1;
    again:
        if (capacity < count) {
            capacity += capacity;
            goto again;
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
