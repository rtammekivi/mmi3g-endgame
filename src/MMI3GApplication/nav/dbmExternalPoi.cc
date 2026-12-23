/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: strcmp=0x0804bcd4 strcpy=0x08048cd0 strlen=0x0804cc08 memcpy=0x08049910 */
#include "dbmMemory.h"

struct SCdmIterator {
    int m_0[13];
};

enum { POI_PARTS = 0x800000 };

const char *readDatabaseBlock(SMemoryBlock *block, const char *file, int offset, int size, int *error) __asm__("FUN_08ec05c8");
int distributeBlock(int parts, SMemoryBlock *block, int size, short group, short chunk, short layer) __asm__("FUN_08eb9ec0");
const char *getExternalPoiData(const SExternalPoi *poi, unsigned int offset, unsigned int end) __asm__("FUN_08ea4b34");
void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
int isNavCdUsed() __asm__("FUN_08eb1710");
int openNavCd(SCdmIterator *iterator) __asm__("FUN_08eb17f4");
int getFilePath(SCdmIterator *iterator, char *path, const char *name) __asm__("FUN_08eb1820");
int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int checkExternalPoiId(const char *active, const char *requested) __asm__("FUN_08eb6d54");
short loadExternalPoiIndex(SExternalPoi *poi) __asm__("FUN_08eb6dd8");
short loadExternalPoiBlock(SExternalPoi *poi, int offset, int size) __asm__("FUN_08eb6ea8");
int findFile(const char *name, char *file, int *offset, int *size) __asm__("FUN_08eb2574");
void clearFile(char *file) __asm__("FUN_08eb19d0");
int initExternalPoi(SExternalPoi *poi, const char *id) __asm__("FUN_08eb6bb8");
int removeExternalPoi(SExternalPoi *poi) __asm__("FUN_08eb6f90");
extern "C" unsigned int strlen(const char *text);
extern "C" void *memcpy(void *target, const void *source, unsigned int size);
extern "C" int strcmp(const char *left, const char *right);
extern "C" char *strcpy(char *target, const char *source);

extern const char dropBlockLock[] __asm__("d_0988f884");
extern const char keepBlockLock[] __asm__("d_0988f890");
extern const char removePoiLock[] __asm__("d_0988f8b4");
extern const char noPoiId[] __asm__("d_0988f838");

extern const char initPoiLock[] __asm__("d_0988f85c");

extern const char mappingDBMIOERRTToText[] __asm__("s_0988f36c");
extern const char acdbmExtPoiInitIdText[] __asm__("s_0988f148");
extern const char acdbmExtPoiInitExtText[] __asm__("s_0988f1cc");
extern const char externPOIIDStrlenText[] __asm__("s_0988f258");
extern const char ePIText[] __asm__("s_0988f2dc");
extern const char fileNotFoundExtpoiIndexText[] __asm__("s_0988f2e4");
extern const char ePDText[] __asm__("s_0988f394");
extern const char eXTPOIFileNotFoundExtpoiText[] __asm__("s_0988f39c");
extern const char acdbmExtPoiCheckIdText[] __asm__("s_0988f3d4");
extern const char acdbmExtPoiCheckIdText2[] __asm__("s_0988f460");
extern const char requestedEpdActiveEpiText[] __asm__("s_0988f4ec");
extern const char acdbmExtPoiLoadIndexText[] __asm__("s_0988f574");
extern const char loadExtpoiIndexIdFailedText[] __asm__("s_0988f604");
extern const char distributeExtpoiIndexIdFailedText[] __asm__("s_0988f68c");
extern const char acdbmExtPoiLoadBlockText[] __asm__("s_0988f718");
extern const char acdbmExtPoiRemoveExtText[] __asm__("s_0988f7a8");
extern const char eXTPOIFileNotRemovedText[] __asm__("s_0988f83c");

inline int mapFileError(int error)
{
    int result = error == -101 ? -101 : -1;
    navTrace(navInfo, mappingDBMIOERRTToText, error, result);
    return result;
}

int initExternalPoi(SExternalPoi *poi, const char *id)
{
    char indexFile[20];
    char blockFile[20];
    char name[24];
    if (!id) {
        navTrace(xacTraceChannel, acdbmExtPoiInitIdText, -1, 90);
        return -1;
    }
    if (!poi) {
        navTrace(xacTraceChannel, acdbmExtPoiInitExtText, -1, 95);
        return -1;
    }
    if (strlen(id) + 5 > sizeof(name)) {
        XAC_TRACE(externPOIIDStrlenText, -1, 102, id, sizeof(name) - 5);
        return -106;
    }
    navPrint(name, sizeof(name), ePIText, id);
    short error = findFile(name, indexFile, 0, 0);
    if (error) {
        XAC_TRACE(fileNotFoundExtpoiIndexText, error, 112, name);
        return (short)mapFileError(error);
    }
    navPrint(name, sizeof(name), ePDText, id);
    error = findFile(name, blockFile, 0, 0);
    if (error) {
        navTrace(navInfo, eXTPOIFileNotFoundExtpoiText, name);
        clearFile(blockFile);
    }
    lockNdl(initPoiLock);
    strcpy(poi->m_id, id);
    memcpy(poi->m_indexFile, indexFile, sizeof(indexFile));
    memcpy(poi->m_blockFile, blockFile, sizeof(blockFile));
    unlinkBlock(&poi->m_index);
    unlinkBlock(&poi->m_block);
    poi->m_offset = 0;
    poi->m_size = 0;
    unlockNdl(initPoiLock, 161);
    return 0;
}

int checkExternalPoiId(const char *active, const char *requested)
{
    if (!active) {
        navTrace(xacTraceChannel, acdbmExtPoiCheckIdText, -1, 177);
        return -1;
    }
    if (!requested) {
        navTrace(xacTraceChannel, acdbmExtPoiCheckIdText2, -1, 182);
        return -1;
    }
    if (!strcmp(active, requested))
        return 0;
    XAC_TRACE(requestedEpdActiveEpiText, -1, 188, requested, active);
    return -1;
}

short loadExternalPoiIndex(SExternalPoi *poi)
{
    int error;
    if (!poi) {
        navTrace(xacTraceChannel, acdbmExtPoiLoadIndexText, -1, 206);
        return -1;
    }
    if (!readDatabaseBlock(&navDatabase->m_transfer, poi->m_indexFile, 0, -1, &error)) {
        if (error)
            XAC_TRACE(loadExtpoiIndexIdFailedText, error, 214, poi->m_id);
        return error;
    }
    error = distributeBlock(POI_PARTS, &navDatabase->m_transfer, 0, -1, -1, -1);
    if (error) {
        XAC_TRACE(distributeExtpoiIndexIdFailedText, error, 222, poi->m_id);
        return error;
    }
    return 0;
}

short loadExternalPoiBlock(SExternalPoi *poi, int offset, int size)
{
    int error = 0;
    if (!poi) {
        navTrace(xacTraceChannel, acdbmExtPoiLoadBlockText, -1, 241);
        return -1;
    }
    if (getExternalPoiData(poi, offset, offset + size))
        return error;
    SMemoryBlock *block = &poi->m_block;
    lockNdl(dropBlockLock);
    unlinkBlock(block);
    unlockNdl(dropBlockLock, 261);
    const char *data = readDatabaseBlock(block, poi->m_blockFile, offset, size, &error);
    if (!data)
        return error;
    lockNdl(keepBlockLock);
    poi->m_offset = offset - (data - block->m_memory);
    poi->m_size = block->m_size;
    resetData(block);
    unlockNdl(keepBlockLock, 280);
    return 0;
}

int removeExternalPoi(SExternalPoi *poi)
{
    SCdmIterator iterator;
    char path[20];
    char name[24];
    int size = 0;
    if (!poi) {
        navTrace(xacTraceChannel, acdbmExtPoiRemoveExtText, -1, 326);
        return -1;
    }
    if (strcmp(poi->m_id, noPoiId)) {
        if (isNavCdUsed() && !openNavCd(&iterator)) {
            printText(name, 24, ePIText, poi->m_id);
            if (!getFilePath(&iterator, path, name)) {
                navTrace(navInfo, eXTPOIFileNotRemovedText, poi->m_id);
                return 0;
            }
        }
        size = poi->m_index.m_size + poi->m_block.m_size;
        lockNdl(removePoiLock);
        unlinkBlock(&poi->m_index);
        unlinkBlock(&poi->m_block);
        strcpy(poi->m_id, noPoiId);
        poi->m_size = 0;
        poi->m_offset = 0;
        unlockNdl(removePoiLock, 365);
    }
    return size;
}
