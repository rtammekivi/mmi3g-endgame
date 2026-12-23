/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"

enum { DUMP_SIZE = 260, GLOBAL_PLACES = 128, TABLE_COUNT = 100, NO_GLOBALS_LINE = 1384 };

int formatText(char *text, const char *format, ...) __asm__("FUN_08e85900");
void navTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int getFreeMemory(int *total) __asm__("FUN_08ebe7b4");
void writeDumpText(const char *format, ...) __asm__("FUN_08eb7108");
void updateDumpChecksum(int value) __asm__("FUN_08eb7280");
void startDumpLine(const char *name) __asm__("FUN_08eb74b8");
void addDumpNumber(int number) __asm__("FUN_08eb74e0");
void endDumpLine() __asm__("FUN_08eb75a0");
int findNamePage(int chunk, int part) __asm__("FUN_08ea37c4");
SMemoryBlock *getLocationTable(int index) __asm__("FUN_08eaaa30");
SMemoryBlock *getPositionTable(int index) __asm__("FUN_08eaa9c4");
SMemoryBlock *getBorderTable(int index) __asm__("FUN_08eaa958");
int getGeneralViews() __asm__("FUN_08eac4b4");
int getFeatureViews() __asm__("FUN_08eac4c4");
int hasViews(int views, int wanted) __asm__("FUN_08ead3b0");
void dumpMemoryStatus(char *buffer, int size, const char *text, int total) __asm__("FUN_08eb75f8");

extern char *dumpBuffer __asm__("d_09a5be10");
extern short dumpCount __asm__("d_09a5be14");
extern int dumpChecksum __asm__("d_09d2306c");
extern char dumpGuard __asm__("d_09d23070");
extern char *dumpCursor __asm__("d_09d23074");
extern int dumpSize __asm__("d_09d23078");
extern short memoryStatus __asm__("d_09d22c10");

extern const char memoryDumpZumStichwortText[] __asm__("s_0988f958");
extern const char noMemoryText[] __asm__("s_0988f97c");
extern const char dBDBEGText[] __asm__("s_0988f988");
extern const char bLKText[] __asm__("s_0988f9a0");
extern const char zFNText[] __asm__("s_0988f9a4");
extern const char zENText[] __asm__("s_0988f9ac");
extern const char zEMText[] __asm__("s_0988f9b0");
extern const char hNRText[] __asm__("s_0988f9b4");
extern const char pOIText[] __asm__("s_0988f9b8");
extern const char rASText[] __asm__("s_0988f9bc");
extern const char l2RText[] __asm__("s_0988f9c0");
extern const char gORTText[] __asm__("s_0988f9c4");
extern const char gPOIText[] __asm__("s_0988f9cc");
extern const char gPLZText[] __asm__("s_0988f9d4");
extern const char gL3RText[] __asm__("s_0988f9dc");
extern const char g3L4Text[] __asm__("s_0988f9e4");
extern const char tLTText[] __asm__("s_0988f9ec");
extern const char tLXText[] __asm__("s_0988f9f0");
extern const char tLBText[] __asm__("s_0988f9f4");
extern const char tLOText[] __asm__("s_0988f9f8");
extern const char tLCText[] __asm__("s_0988f9fc");
extern const char gLOBText[] __asm__("s_0988fa00");
extern const char atLeastOneGlobDataText[] __asm__("s_0988fa08");
extern const char dBDSTATText[] __asm__("s_0988fa90");
extern const char bLVSText[] __asm__("s_0988faa4");
extern const char bLVFSText[] __asm__("s_0988faac");
extern const char dBDENDText[] __asm__("s_0988fab4");

inline void openDump(char *buffer, int size, char guard)
{
    dumpBuffer = buffer;
    dumpSize = size;
    dumpCursor = buffer;
    dumpGuard = guard;
}

inline void dumpChunkRecords(const char *name, const EXacRecord record)
{
    startDumpLine(name);
    if (xacChunks) {
        for (short chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
            if (xacChunks[chunk].m_records[record].m_data)
                addDumpNumber(chunk);
        }
    }
    endDumpLine();
}

inline void dumpTable(SMemoryBlock *table)
{
    if (table && table->m_data) {
        addDumpNumber(table->m_id);
        addDumpNumber(table->m_part);
    }
}

void dumpMemoryStatus(char *buffer, int size, const char *text, int total)
{
    char local[DUMP_SIZE];
    unsigned short block;
    int index;
    dumpCount++;
    if (!buffer) {
        navTrace((void *)0, memoryDumpZumStichwortText, dumpCount, text);
        openDump(local, sizeof(local), 1);
    } else {
        openDump(buffer, size, 0);
    }
    if (!navDatabase) {
        navTrace((void *)0, noMemoryText);
        return;
    }
    if (total < -1)
        getFreeMemory(&total);
    dumpChecksum = 0;
    writeDumpText(dBDBEGText, 2, dumpCount, text);
    startDumpLine(bLKText);
    if (xacBlocks) {
        for (block = 0; block < xacHeader->m_blockCount; block++) {
            if (xacBlocks[block].m_data)
                addDumpNumber(block);
        }
    }
    endDumpLine();
    for (short part = 1; part <= 4; part++) {
        char name[8];
        formatText(name, zFNText, part);
        startDumpLine(name);
        for (short chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
            if (findNamePage(chunk, part))
                addDumpNumber(chunk);
        }
        endDumpLine();
    }
    dumpChunkRecords(zENText, XAC_CENTER);
    dumpChunkRecords(zEMText, XAC_CITY_CENTER);
    dumpChunkRecords(hNRText, XAC_HOUSE_NUMBER);
    dumpChunkRecords(pOIText, XAC_POI_CATEGORY);
    dumpChunkRecords(rASText, XAC_POI);
    startDumpLine(l2RText);
    if (xacChunks) {
        for (short chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
            if (xacChunks[chunk].m_isSecondLoaded)
                addDumpNumber(chunk);
        }
    }
    endDumpLine();
    startDumpLine(gORTText);
    for (short place = 0; place < GLOBAL_PLACES; place++) {
        if (xacHeader->m_places[place].m_place.m_data)
            addDumpNumber(place);
    }
    endDumpLine();
    startDumpLine(gPOIText);
    for (short place = 0; place < GLOBAL_PLACES; place++) {
        if (xacHeader->m_places[place].m_poi.m_data)
            addDumpNumber(place);
    }
    endDumpLine();
    startDumpLine(gPLZText);
    for (short place = 0; place < GLOBAL_PLACES; place++) {
        if (xacHeader->m_places[place].m_zipCode.m_data)
            addDumpNumber(place);
    }
    endDumpLine();
    startDumpLine(gL3RText);
    for (short group = 0; group < GLOBAL_PLACES; group++) {
        if (xacHeader->m_groupStates[group].m_isThirdLoaded)
            addDumpNumber(group);
    }
    endDumpLine();
    startDumpLine(g3L4Text);
    for (short group = 0; group < GLOBAL_PLACES; group++) {
        if (xacHeader->m_groupStates[group].m_isFourthLoaded)
            addDumpNumber(group);
    }
    endDumpLine();
    startDumpLine(tLTText);
    for (index = 0; index < TABLE_COUNT; index++)
        dumpTable(getLocationTable(index));
    endDumpLine();
    startDumpLine(tLXText);
    for (index = 0; index < TABLE_COUNT; index++)
        dumpTable(getPositionTable(index));
    endDumpLine();
    startDumpLine(tLBText);
    for (index = 0; index < TABLE_COUNT; index++)
        dumpTable(getBorderTable(index));
    endDumpLine();
    startDumpLine(tLOText);
    for (index = 0; index < 4; index++) {
        if (xacHeader->m_overviews[index].m_data) {
            addDumpNumber(xacHeader->m_overviews[index].m_id);
            addDumpNumber(xacHeader->m_overviews[index].m_part);
        }
    }
    endDumpLine();
    startDumpLine(tLCText);
    for (index = 0; index < 4; index++) {
        if (xacHeader->m_centers[index].m_data) {
            addDumpNumber(xacHeader->m_centers[index].m_id);
            addDumpNumber(xacHeader->m_centers[index].m_part);
        }
    }
    endDumpLine();
    startDumpLine(gLOBText);
    if (xacHeader->m_isFourthLayerLoaded)
        addDumpNumber(1);
    if (!xacHeader->m_letters || !xacHeader->m_categories || !xacHeader->m_groups || !xacHeader->m_724 || !xacHeader->m_1140
        || !xacHeader->m_groupInfos) {
        if (isXacLoaded)
            navTrace(xacTraceChannel, atLeastOneGlobDataText, -1, NO_GLOBALS_LINE);
    } else {
        addDumpNumber(2);
        for (int kind = 3; kind < 10; kind++)
            addDumpNumber(kind);
    }
    endDumpLine();
    int status = memoryStatus;
    int bytes = total;
    updateDumpChecksum(status);
    updateDumpChecksum(bytes);
    writeDumpText(dBDSTATText, status, bytes);
    startDumpLine(bLVSText);
    if (xacBlocks) {
        for (block = 0; block < xacHeader->m_blockCount; block++) {
            if (hasViews(xacBlocks[block].m_id, getGeneralViews()))
                addDumpNumber(block);
        }
    }
    endDumpLine();
    startDumpLine(bLVFSText);
    if (xacBlocks) {
        for (block = 0; block < xacHeader->m_blockCount; block++) {
            if (hasViews(xacBlocks[block].m_id, getFeatureViews()))
                addDumpNumber(block);
        }
    }
    endDumpLine();
    writeDumpText(dBDENDText, dumpChecksum, dumpCount, text);
}
