/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"
#include "tmcPriorityList.h"

extern const char dbmGetFirstTmcPrioText[] __asm__("s_09884ea0");
extern const char dbmGetLastTmcPrioText[] __asm__("s_09884f50");
extern const char dbmGetNextTmcPrioText[] __asm__("s_09885000");
extern const char dbmGetReverseNextTmcText[] __asm__("s_098850b0");
extern const char dbmAddEntryToTmcText[] __asm__("s_09885338");

int getFirstTable(const STmcPriorityList *list, unsigned int *index, STmcTableRequest *request)
{
    if (__builtin_expect(!list || !index || !request, 0)) {
        navTrace(xacTraceChannel, dbmGetFirstTmcPrioText, -1, 48);
        return -1;
    }
    if (!list->m_count)
        return -1;
    *index = 0;
    *request = list->m_requests[0];
    return 0;
}

int getLastTable(const STmcPriorityList *list, unsigned int *index, STmcTableRequest *request)
{
    if (__builtin_expect(!list || !index || !request, 0)) {
        navTrace(xacTraceChannel, dbmGetLastTmcPrioText, -1, 77);
        return -1;
    }
    if (!list->m_count)
        return -1;
    *index = list->m_count - 1;
    *request = list->m_requests[*index];
    return 0;
}

int getNextTable(const STmcPriorityList *list, unsigned int *index, STmcTableRequest *request)
{
    if (__builtin_expect(!list || !index || !request, 0)) {
        navTrace(xacTraceChannel, dbmGetNextTmcPrioText, -1, 109);
        return -1;
    }
    unsigned int next = *index + 1;
    if (next < MAX_REQUESTS && next < list->m_count) {
        *index = next;
        *request = list->m_requests[next];
        return 0;
    }
    return -1;
}

int getPreviousTable(const STmcPriorityList *list, unsigned int *index, STmcTableRequest *request)
{
    if (__builtin_expect(!list || !index || !request, 0)) {
        navTrace(xacTraceChannel, dbmGetReverseNextTmcText, -1, 139);
        return -1;
    }
    if (*index) {
        unsigned int previous = *index - 1;
        *index = previous;
        if (previous < MAX_REQUESTS && previous < list->m_count) {
            *request = list->m_requests[previous];
            return 0;
        }
    }
    return -1;
}

int hasTable(const STmcPriorityList *list, int country, int table, int parts)
{
    unsigned int index;
    STmcTableRequest request;
    if (isPriorityListEmpty(list) == 1)
        return 0;
    for (int result = getFirstTable(list, &index, &request); !result;
        result = getNextTable(list, &index, &request)) {
        if (request.m_country == country && request.m_table == table) {
            if (parts == -1)
                return 1;
            if (request.m_parts & parts)
                return 1;
        }
        if (isLastTable(list, &index))
            return 0;
    }
    return -1;
}

int dbmJobAdd(STmcPriorityList *list, const STmcTableRequest *request)
{
    if (__builtin_expect(!list || !request, 0)) {
        navTrace(xacTraceChannel, dbmAddEntryToTmcText, -1, 343);
        return -1;
    }
    if (list->m_count >= MAX_REQUESTS)
        return -1;
    list->m_requests[list->m_count] = *request;
    list->m_count++;
    return 0;
}

void initPriorityList(STmcPriorityList *list)
{
    if (list) {
        list->m_count = 0;
        for (int i = 0; i < MAX_REQUESTS; i++) {
            list->m_requests[i].m_country = -1;
            list->m_requests[i].m_table = -1;
            list->m_requests[i].m_parts = -1;
        }
    }
}
