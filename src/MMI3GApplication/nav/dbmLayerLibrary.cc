/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"

struct SXacReader {
    int m_0[6];
};

enum { XAC_TASK_RUNNING = 2 };

int getLoadError(int error) __asm__("FUN_08ebdc9c");
int waitForDisc(const char *name) __asm__("FUN_08ec1580");
int openXacReader(SXacReader *reader, int layers, int b, int c, int layer) __asm__("FUN_08eb9b24");
int readXacFile(SMemoryBlock *block, const char *file, int (*read)(void *), SXacReader *reader) __asm__("FUN_08ec0050");
int closeXacReader(SXacReader *reader, SMemoryBlock *block) __asm__("FUN_08eb9e6c");
int readXacLayer(void *) __asm__("FUN_08eaf608");
int checkChunk(int chunk) __asm__("FUN_08eb5bf4");
int getLoadedLayers(int parts, int chunk, int layer) __asm__("FUN_08ebd3ec");
int releaseChunkPages(int chunk) __asm__("FUN_08eb6550");
void setDatabaseEvent(int event) __asm__("FUN_08ec0ad8");
void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
int findFile(const char *name) __asm__("FUN_08ebfc84");
int getLibraryState(int type) __asm__("FUN_08eaf97c");
void setLibraryState(int type, int state) __asm__("FUN_08eaf574");
int loadLayerLibrary(const char *file, int layer) __asm__("FUN_08eaf658");
int getMissingLayers(short chunk, short layer, int parts, const CNavTraceChannel *channel) __asm__("FUN_08eaf808");
int freeChunkPages() __asm__("FUN_08eaf88c");
int freePageRecords() __asm__("FUN_08eaf908");
int findLibrary(int type, const char *name) __asm__("FUN_08eaf9c8");

extern const char freePagesLock[] __asm__("d_0988a1a8");

extern const char dbmSetExistenceOfLayerText[] __asm__("s_098898c8");
extern const char dbmIsLoadedFeNumText[] __asm__("s_09889c04");
extern const char searchForFileFailureIsText[] __asm__("s_09889c4c");

void setLibraryState(int type, int state)
{
    int previous = -1;
    if (!isXacLoaded)
        return;
    switch (type) {
    case 0:
        previous = xacHeader->m_firstLibrary;
        break;
    case 1:
        previous = xacHeader->m_secondLibrary;
        break;
    }
    if (previous == state)
        return;
    XAC_INFO(dbmSetExistenceOfLayerText, type, state, previous);
    switch (type) {
    case 0:
        xacHeader->m_firstLibrary = state;
        break;
    case 1:
        xacHeader->m_secondLibrary = state;
        break;
    }
}

int getMissingLayers(short chunk, short layer, int parts, const CNavTraceChannel *channel)
{
    int missing = -2;
    if (layer >= 1 && layer <= 4) {
        missing = checkChunk(chunk);
        if (!missing)
            missing = ~getLoadedLayers(-1, chunk, layer) & parts;
    }
    if (__builtin_expect(missing && channel, 1)) {
        do {
            navTrace(*channel, dbmIsLoadedFeNumText, missing, chunk, layer);
        } while (0);
    }
    return missing;
}

int freeChunkPages()
{
    int size = 0;
    lockNdl(freePagesLock);
    for (short chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
        size += releaseChunkPages(chunk);
        if (size > 0)
            setDatabaseEvent(1);
    }
    unlockNdl(freePagesLock, 923);
    return size;
}

int freePageRecords()
{
    int size = 0;
    for (short chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
        if (xacChunks[chunk].m_records[XAC_PAGE].m_memory) {
            size += xacChunks[chunk].m_records[XAC_PAGE].m_size;
            releaseBlock((SMemoryBlock *)&xacChunks[chunk].m_records[XAC_PAGE]);
        }
    }
    return size;
}

int getLibraryState(int type)
{
    int state = -1;
    if (!isXacLoaded)
        return -1;
    switch (type) {
    case 0:
        state = xacHeader->m_firstLibrary;
        break;
    case 1:
        state = xacHeader->m_secondLibrary;
        break;
    }
    return state;
}

int findLibrary(int type, const char *name)
{
    if (!isXacLoaded)
        return -1;
    int state = getLibraryState(type);
    if (state < 0) {
        navTrace(navInfo, searchForFileFailureIsText, name);
        if (findFile(name)) {
            state = 1;
            setLibraryState(type, 1);
        }
    }
    return state;
}
