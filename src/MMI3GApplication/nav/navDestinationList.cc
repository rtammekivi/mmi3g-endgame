/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"

struct STargetList {
    unsigned int m_count;
    int m_targets[1];
};

void initDestinationList(SDestinationList *list) __asm__("FUN_08ea9724");
void addDestination(SDestinationList *list, const SChunkList *chunks) __asm__("FUN_08ea9784");
void addDestinations(SDestinationList *list, const STargetList *targets) __asm__("FUN_08ea9808");
void initDestinationList(SDestinationList *list, const STargetList *targets) __asm__("FUN_08ea987c");
int isChunkInDestinations(const SDestinationList *list, short chunk, int count) __asm__("FUN_08ea9904");
void printDestinationList(const SDestinationList *list, char *buffer, int size, const char *name)
    __asm__("FUN_08ea997c");
void getTargetChunks(int target, SChunkList *chunks) __asm__("FUN_08ecbbf0");

extern const char dbmDestListInitDestText[] __asm__("s_0988427c");
extern const char dbmDestListAddZielText[] __asm__("s_098843a0");
extern const char dbmDestListAddZielText2[] __asm__("s_09884438");
extern const char dbmDestListAddZielText3[] __asm__("s_098844d0");
extern const char dbmDestListAddZielnrText[] __asm__("s_09884738");
extern const char dbmDestListInitWithText[] __asm__("s_098847d0");
extern const char dbmDestListSubsetContainsText[] __asm__("s_098848e8");
extern const char dbmDestPrintListDestText[] __asm__("s_09884aac");
extern const char destListDumpText[] __asm__("s_09884b3c");
extern const char listeText[] __asm__("s_09884b50");

void initDestinationList(SDestinationList *list)
{
    if (!list) {
        navTrace(xacTraceChannel, dbmDestListInitDestText, -1, 746);
        return;
    }
    list->m_count = 0;
    for (short i = 0; i < MAX_DESTINATIONS; i++)
        initChunkList(&list->m_lists[i]);
}

void addDestination(SDestinationList *list, const SChunkList *chunks)
{
    if (!list) {
        navTrace(xacTraceChannel, dbmDestListAddZielText, -1, 870);
        return;
    }
    if (!chunks) {
        navTrace(xacTraceChannel, dbmDestListAddZielText2, -1, 875);
        return;
    }
    if (list->m_count >= MAX_DESTINATIONS) {
        navTrace(xacTraceChannel, dbmDestListAddZielText3, -1, 881);
        return;
    }
    copyChunkList(&list->m_lists[list->m_count++], chunks);
}

void addDestinations(SDestinationList *list, const STargetList *targets)
{
    SChunkList chunks;
    if (!targets) {
        navTrace(xacTraceChannel, dbmDestListAddZielnrText, -1, 897);
        return;
    }
    for (unsigned int i = 0; i < targets->m_count; i++) {
        getTargetChunks(targets->m_targets[i], &chunks);
        addDestination(list, &chunks);
    }
}

void initDestinationList(SDestinationList *list, const STargetList *targets)
{
    SChunkList chunks;
    if (!targets) {
        navTrace(xacTraceChannel, dbmDestListInitWithText, -1, 841);
        return;
    }
    initDestinationList(list);
    addDestinations(list, targets);
    if (!list->m_count) {
        copyChunkList(&chunks, &navJob.m_chunks);
        addDestination(list, &chunks);
    }
    if (list->m_count == 1)
        addDestination(list, &list->m_lists[0]);
}

int isChunkInDestinations(const SDestinationList *list, short chunk, int count)
{
    int result = 0;
    if (!list) {
        navTrace(xacTraceChannel, dbmDestListSubsetContainsText, -1, 991);
        return -1;
    }
    for (short i = 0; i < count; i++) {
        if (isChunkListed(&list->m_lists[i], chunk)) {
            result = 1;
            break;
        }
    }
    return result;
}

void printDestinationList(const SDestinationList *list, char *buffer, int size, const char *name)
{
    if (__builtin_expect(!list || !buffer, 0)) {
        navTrace(xacTraceChannel, dbmDestPrintListDestText, -1, 1040);
        return;
    }
    navTrace(navInfo, destListDumpText, name);
    for (int i = 0; i < list->m_count; i++)
        navTrace(navInfo, listeText, i, getChunkListText(&list->m_lists[i], buffer, size));
}
