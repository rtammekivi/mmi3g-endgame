/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"
#include "navLists.h"

enum { STREET_PARTS = 72, START_PARTS = 88, ALL_PARTS = 0x13d8, FIRST_LAYER = 1 };

int loadLayers(int chunk, int part, int required, int optional) __asm__("FUN_08eb6678");
void findStartChunk(int isForced, int isTraced) __asm__("FUN_08eabf58");
int prepareStartChunks(const SChunkList *list, int isTraced) __asm__("FUN_08eac1cc");

extern short startChunk __asm__("d_09d22b98");
extern SChunkList startChunks __asm__("d_09d22b9a");

extern const char acdbmPrepareStartFeText[] __asm__("s_09886644");
extern const char prepareStartFeKeineStartText[] __asm__("s_09886660");
extern const char loadingFeInSurroundingFailedText[] __asm__("s_09886684");

int prepareStartChunks(const SChunkList *list, int isTraced)
{
    int result = 0;
    const CNavTraceChannel *channel = &navInfo;
    if (!isTraced)
        channel = 0;
    int start;
    navTrace(*channel, acdbmPrepareStartFeText);
    if (list) {
        copyChunkList(&navDatabase->m_visited, list);
        start = -1;
    } else {
        copyChunkList(&navDatabase->m_visited, &startChunks);
        findStartChunk(1, isTraced);
        start = startChunk;
        if (start < 0) {
            navTrace(*channel, prepareStartFeKeineStartText);
            result = -1;
        } else {
            result = loadLayers(start, FIRST_LAYER, START_PARTS, ALL_PARTS);
        }
        list = &startChunks;
    }
    SListIndex i = { 0 };
    for (; i.m_value < list->m_count; i.m_value++) {
        int chunk = list->m_chunks[i.m_value];
        if (chunk != start) {
            int required = START_PARTS;
            if (getChunkCount(list) > 1)
                required = STREET_PARTS;
            int error = loadLayers(chunk, FIRST_LAYER, required, ALL_PARTS);
            if (error)
                XAC_TRACE(loadingFeInSurroundingFailedText, error, 533, chunk);
        }
    }
    initChunkList(&navDatabase->m_visited);
    return result;
}
