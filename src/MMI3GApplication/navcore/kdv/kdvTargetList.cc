/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "kdvTrace.h"

enum { LIST_SIZE = 20 };

struct SKdvTargetList {
    unsigned m_count;
    int m_numbers[LIST_SIZE];
};

extern const char s_initNoList[] __asm__("s_0989ebcc");
extern const char s_addNoList[] __asm__("s_0989eeec");
extern const char s_listIsFull[] __asm__("s_0989ef88");

void initTargetList(SKdvTargetList *list) __asm__("FUN_08ecb414");
void addTargetNumber(SKdvTargetList *list, int number) __asm__("FUN_08ecb4a0");

void initTargetList(SKdvTargetList *list)
{
    if (!list) {
        kdvTrace(&traceKdvError, s_initNoList, -1, 51);
        return;
    }
    list->m_count = 0;
    for (short i = 0; i < LIST_SIZE; i++)
        list->m_numbers[i] = -1;
}

void addTargetNumber(SKdvTargetList *list, int number)
{
    if (!list) {
        kdvTrace(&traceKdvError, s_addNoList, -1, 153);
        return;
    }
    if (list->m_count >= LIST_SIZE) {
        kdvTrace(&traceKdvError, s_listIsFull, -1, 159);
        return;
    }
    list->m_numbers[list->m_count++] = number;
}
