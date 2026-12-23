/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "kdvData.h"
#include "kdvTrace.h"

enum { TROUBLE_LIST_COUNT = 2, TROUBLE_COUNT = 64 };

extern const char s_invalidList[] __asm__("s_098a03bc");

void initTroubleLists(SKdvData *data) __asm__("FUN_08ed1e2e");
SKdvTroubleList *troubleList(unsigned list) __asm__("FUN_08ed1e60");
int clearTroubleList(unsigned list) __asm__("FUN_08ed1ea4");
int addTrouble(unsigned list, int twid) __asm__("FUN_08ed1efc");
int readTroubleList(unsigned list, const int **twids, short *count) __asm__("FUN_08ed1fa8");
int countTrouble(unsigned list, int twid) __asm__("FUN_08ed200c");

void initTroubleLists(SKdvData *data)
{
    for (unsigned i = 0; i < TROUBLE_LIST_COUNT; i++) {
        data->m_troubleLists[i].m_count = 0;
        data->m_troubleLists[i].m_next = 0;
    }
}

SKdvTroubleList *troubleList(unsigned list)
{
    SKdvData *data = kdvData();
    if (list >= TROUBLE_LIST_COUNT)
        return 0;
    return &data->m_troubleLists[list];
}

int clearTroubleList(unsigned list)
{
    SKdvTroubleList *current = troubleList(list);
    if (!current) {
        kdvTrace(&traceKdvError, s_invalidList, -1, 70, list);
        return -1;
    }
    current->m_count = 0;
    current->m_next = 0;
    kdvChanged();
    return 0;
}

int addTrouble(unsigned list, int twid)
{
    SKdvTroubleList *current = troubleList(list);
    if (!current) {
        kdvTrace(&traceKdvError, s_invalidList, -1, 91, list);
        return -1;
    }
    current->m_twids[current->m_next] = twid;
    current->m_next++;
    if (current->m_next > current->m_count)
        current->m_count = current->m_next;
    if (current->m_next >= TROUBLE_COUNT)
        current->m_next = 0;
    kdvChanged();
    return 0;
}

int readTroubleList(unsigned list, const int **twids, short *count)
{
    SKdvTroubleList *current = troubleList(list);
    if (!current) {
        kdvTrace(&traceKdvError, s_invalidList, -1, 141, list);
        return -1;
    }
    if (twids)
        *twids = current->m_twids;
    if (count)
        *count = current->m_count;
    return 0;
}

int countTrouble(unsigned list, int twid)
{
    SKdvTroubleList *current = troubleList(list);
    if (!current) {
        kdvTrace(&traceKdvError, s_invalidList, -1, 173, list);
        return 0;
    }
    short count = 0;
    for (short i = 0; i < current->m_count; i++)
        if (twid == current->m_twids[i])
            count++;
    return count;
}
