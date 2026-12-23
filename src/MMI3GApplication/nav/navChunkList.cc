/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"

int initChunkList(SChunkList *list, int count, const short *chunks) __asm__("FUN_08ea8fd0");
void initChunkList(SChunkList *list, short chunk) __asm__("FUN_08ea9080");
void addChunk(SChunkList *list, short chunk) __asm__("FUN_08ea9118");
int hasSameChunks(const SChunkList *first, const SChunkList *second) __asm__("FUN_08ea9208");

extern const char noChunkText[] __asm__("d_09884b60");

extern const char dbmFeListInitFeText[] __asm__("s_0988335c");
extern const char tooMuchFesInFelistText[] __asm__("s_098833e4");
extern const char dbmFeListInitWithText[] __asm__("s_09883460");
extern const char dbmFeListInitWithText2[] __asm__("s_098834f4");
extern const char dbmFeListAddFeText[] __asm__("s_0988362c");
extern const char felistFullText[] __asm__("s_098836b8");
extern const char dbmFeListContainsFeText[] __asm__("s_09883724");

void initChunkList(SChunkList *list)
{
    if (!list) {
        navTrace(xacTraceChannel, dbmFeListInitFeText, -1, 124);
        return;
    }
    list->m_count = 0;
    for (short i = 0; i < MAX_CHUNKS; i++)
        list->m_chunks[i] = -1;
}

int initChunkList(SChunkList *list, int count, const short *chunks)
{
    int result = 0;
    if (count > MAX_CHUNKS) {
        result = -1;
        XAC_TRACE(tooMuchFesInFelistText, -1, 143, count);
        count = MAX_CHUNKS;
    }
    if (__builtin_expect(!list || !chunks, 0)) {
        navTrace(xacTraceChannel, dbmFeListInitWithText, -1, 148);
        return -1;
    }
    list->m_count = count;
    short i;
    for (i = 0; i < count; i++)
        list->m_chunks[i] = chunks[i];
    for (; i < MAX_CHUNKS; i++)
        list->m_chunks[i] = -1;
    return result;
}

void initChunkList(SChunkList *list, short chunk)
{
    if (!list) {
        navTrace(xacTraceChannel, dbmFeListInitWithText2, -1, 169);
        return;
    }
    list->m_count = 1;
    list->m_chunks[0] = chunk;
    for (short i = 1; i < MAX_CHUNKS; i++)
        list->m_chunks[i] = -1;
}

void addChunk(SChunkList *list, short chunk)
{
    if (!list) {
        navTrace(xacTraceChannel, dbmFeListAddFeText, -1, 194);
        return;
    }
    if (list->m_count >= MAX_CHUNKS) {
        navTrace(xacTraceChannel, felistFullText, -1, 200);
        return;
    }
    list->m_chunks[list->m_count++] = chunk;
}

int isChunkListed(const SChunkList *list, short chunk)
{
    SListIndex i;
    if (!list) {
        navTrace(xacTraceChannel, dbmFeListContainsFeText, -1, 256);
        return -1;
    }
    for (i.m_value = 0; i.m_value < list->m_count; i.m_value++) {
        if (list->m_chunks[i.m_value] == chunk)
            return 1;
    }
    return 0;
}

int hasSameChunks(const SChunkList *first, const SChunkList *second)
{
    SListIndex i;
    if (__builtin_expect(!first || !second, 0))
        return -1;
    if (first->m_count != second->m_count)
        return 0;
    for (i.m_value = 0; i.m_value < first->m_count; i.m_value++) {
        if (!isChunkListed(second, first->m_chunks[i.m_value]))
            return 0;
    }
    for (i.m_value = 0; i.m_value < second->m_count; i.m_value++) {
        if (!isChunkListed(first, second->m_chunks[i.m_value]))
            return 0;
    }
    return 1;
}

