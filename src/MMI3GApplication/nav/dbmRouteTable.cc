/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc */
#include "dbmRouteTable.h"
#include "navLists.h"

char *allocatePool(SMemoryBlock *block, int size) __asm__("FUN_08ec43cc");
void requestRouteMemory(const char *name, int size) __asm__("FUN_08ec4408");
char *shrinkBlock(SMemoryBlock *block, int size) __asm__("FUN_08eae910");
void xacGetGroupRange(unsigned int block, short *chunk, short *layer) __asm__("FUN_08ea4174");
char *growBlock(SMemoryBlock *block, int size) __asm__("FUN_08eba504");
void requestMemory(const char *name, int size) __asm__("FUN_08eb4fa8");
int readWayBuffer(int way, char *buffer, int size, int *length) __asm__("FUN_0827b84c");
int storeRouteTable(SRouteTable *table, int index) __asm__("FUN_08ebf504");
extern "C" void *memset(void *target, int value, unsigned int size);

int findStreetPart(int chunk, int part) __asm__("FUN_08ea3760");
int firstNeighbour(int chunk, int *cursor) __asm__("FUN_08278188");
int nextNeighbour(int *cursor) __asm__("FUN_08278138");
void finishRouteVectors(SRouteTable *table) __asm__("FUN_08ebedd8");

extern const char closeRouteLock[] __asm__("d_09895d3c");

enum { FIRST_RING = 0x7d01, LAST_RING = 0x7d05, OUTSIDE_RINGS = 0x7d64 };

extern const char ltInitHandlePtrIsText[] __asm__("s_09894550");
extern const char ltAllocRouteMemoryHandleText[] __asm__("s_098945d0");
extern const char illegalPhaseText[] __asm__("s_0989465c");
extern const char ltRouteText[] __asm__("s_098946d0");
extern const char ltAllocNoMemoryForText[] __asm__("s_098946dc");
extern const char dBMLTLtAllocMemoryText[] __asm__("s_09894768");
extern const char ltStoreVectorHandlePtrText[] __asm__("s_098949a8");
extern const char fatalRouteIndexText[] __asm__("s_09894a2c");
extern const char dBMLTLtStoreVectorText[] __asm__("s_09894aa8");
extern const char ltAllVectorsStoredHandleText[] __asm__("s_0989479c");
extern const char dBMLTLtAllVectorsText[] __asm__("s_09894828");
extern const char nurVonTWIDsGespeichertText[] __asm__("s_09894848");
extern const char ltAllVectorsStoredProtectsText[] __asm__("s_098948cc");
extern const char ltAllVectorsStoredMissesText[] __asm__("s_09894904");
extern const char ltStoreViaFlagsHandleText[] __asm__("s_09894ae0");
extern const char ltAllTablesStoredHandleText[] __asm__("s_09894b68");
extern const char shrinkFailedText[] __asm__("s_09894bf4");
extern const char dBMLTLtAllTablesText[] __asm__("s_09894c64");
extern const char ltGetVectorHandlePtrText[] __asm__("s_09894d18");
extern const char ltGetVectorTwidDataText[] __asm__("s_09894d9c");
extern const char dBMLTLtGetVectorText[] __asm__("s_09894e28");
extern const char dBMLTLtGetVectorText2[] __asm__("s_09894e4c");
extern const char ltGetFeAndLayerText[] __asm__("s_09894e94");
extern const char ltGetFeAndLayerText2[] __asm__("s_09894f20");
extern const char dBMLTLtGetFeText[] __asm__("s_09894fbc");
extern const char ltGetViaFlagsHandleText[] __asm__("s_09894fec");
extern const char dBMLTLtExitText[] __asm__("s_098950c4");
extern const char ltExitHandlePtrIsText[] __asm__("s_098950d8");
extern const char ltRequestMemoryHandlePtrText[] __asm__("s_0989537c");
extern const char ltRequestMemoryZurZeitText[] __asm__("s_09895404");
extern const char dBMLTReallocateFailedRequestText[] __asm__("s_09895468");
extern const char ltRequestMemoryText[] __asm__("s_098954a4");
extern const char fatalReallocateMemoryFailedText[] __asm__("s_098954b8");
extern const char dBMLTLtRequestMemoryText[] __asm__("s_09895538");
extern const char ltRequestMemoryByteFailedText[] __asm__("s_09895578");
extern const char ltRequestMemoryOKSizeText[] __asm__("s_09895610");
extern const char storeOneTableHandlePtrText[] __asm__("s_09895154");
extern const char dBMLTStoreOneTableText[] __asm__("s_098951d8");
extern const char storeTableCalledTwiceForText[] __asm__("s_09895210");
extern const char allocateMemoryFailedText[] __asm__("s_09895298");
extern const char ltTableText[] __asm__("s_09895310");
extern const char getLayer1TableOfText[] __asm__("s_0989531c");
extern const char ltStoreVectorRunsOutText[] __asm__("s_0989565c");
extern const char ltStoreTablesHandlePtrText[] __asm__("s_098956e4");
extern const char storeOneTableFailedIndexText[] __asm__("s_09895768");
extern const char noRouteText[] __asm__("s_098958ec");
extern const char databaseInvalidText[] __asm__("s_09895958");
extern const char blocknrInvalidText[] __asm__("s_098959cc");
extern const char errorText[] __asm__("s_09895a40");
extern const char ltGetKorridorBlockInfoText[] __asm__("s_09895aa8");
extern const char ltSetKorridorBlockInfoText[] __asm__("s_09895b38");
extern const char illegalHandleText[] __asm__("s_09895bc8");
extern const char illegalFeNumText[] __asm__("s_09895c38");
extern const char illegalParameterFeNumLayerText[] __asm__("s_09895cac");

void initRouteTable(SRouteTable *table, SMemoryBlock *route, SMemoryBlock *tables)
{
    if (!table) {
        navTrace(xacTraceChannel, ltInitHandlePtrIsText, -1, 108);
        return;
    }
    table->m_route = route;
    table->m_tables = tables;
    table->m_count = 0;
    table->m_limit = 0;
    table->m_upperCount = 0;
    table->m_numberOffset = 0;
    table->m_nextNumber = 2;
    table->m_blockOffset = 0;
    table->m_size = 0;
    table->m_viaFlags = 0;
    table->m_phase = ROUTE_IDLE;
}

int allocateRoute(SRouteTable *table, int count)
{
    if (!table) {
        navTrace(xacTraceChannel, ltAllocRouteMemoryHandleText, -1, 145);
        return -1;
    }
    if (table->m_phase)
        XAC_TRACE(illegalPhaseText, -1, 150, table->m_phase);
    table->m_numberOffset = count * sizeof(SRouteVector);
    table->m_blockOffset = table->m_numberOffset + xacHeader->m_chunkCount * 2;
    int size = table->m_blockOffset + ((unsigned short)xacHeader->m_blockCount + 1U) / 2;
    table->m_layerOffset = size;
    size += (xacHeader->m_chunkCount + 1U) / 2;
    char *memory = allocatePool(table->m_route, size);
    if (!memory) {
        requestRouteMemory(ltRouteText, size);
        memory = allocatePool(table->m_route, size);
        if (!memory) {
            XAC_TRACE(ltAllocNoMemoryForText, -1, 179, count, size);
            return -1;
        }
    }
    memset(memory, 0, size);
    table->m_limit = count;
    disableMemoryBlock(table->m_route);
    resetData(table->m_route);
    table->m_phase = ROUTE_STORING;
    navTrace(*(const CNavTraceChannel *)0, dBMLTLtAllocMemoryText, count, table->m_route->m_size);
    return 0;
}

int storeRouteVector(SRouteTable *table, unsigned int id)
{
    if (!table) {
        navTrace(xacTraceChannel, ltStoreVectorHandlePtrText, -1, 333);
        return -1;
    }
    if (table->m_phase != ROUTE_STORING) {
        XAC_TRACE(illegalPhaseText, -1, 339, table->m_phase);
        table->m_phase = ROUTE_STORING;
    }
    if (table->m_count >= table->m_limit) {
        XAC_TRACE(fatalRouteIndexText, -1, 356, table->m_count);
        return -1;
    }
    if (table->m_count < 0) {
        XAC_TRACE(fatalRouteIndexText, -1, 363, table->m_count);
        return -1;
    }
    SRouteVector *vector = (SRouteVector *)table->m_route->m_data + table->m_count;
    vector->m_id = id;
    vector->m_offset = -1;
    vector->m_size = 0;
    xacGetGroupRange(id >> 16, &vector->m_chunk, &vector->m_layer);
    short *number = (short *)(table->m_route->m_data + table->m_numberOffset) + vector->m_chunk;
    if (vector->m_layer == 1) {
        *number = 1;
    } else {
        table->m_upperCount++;
        if (!*number)
            *number = table->m_nextNumber++;
    }
    navTrace(*(const CNavTraceChannel *)0, dBMLTLtStoreVectorText, id, vector->m_chunk, vector->m_layer);
    table->m_count++;
    return 0;
}

void finishRouteVectors(SRouteTable *table)
{
    if (!table) {
        navTrace(xacTraceChannel, ltAllVectorsStoredHandleText, -1, 199);
        return;
    }
    if (table->m_phase != ROUTE_STORING)
        XAC_TRACE(illegalPhaseText, -1, 205, table->m_phase);
    table->m_phase = ROUTE_TABLES;
    navTrace(*(const CNavTraceChannel *)0, dBMLTLtAllVectorsText);
    if (table->m_count < table->m_limit) {
        XAC_TRACE(nurVonTWIDsGespeichertText, -1, 223, table->m_count, table->m_limit);
        table->m_limit = table->m_count;
    }
    short *numbers = (short *)(table->m_route->m_data + table->m_numberOffset);
    SListIndex i;
    for (i.m_value = 0; i.m_value < navDatabase->m_kept.m_count; i.m_value++) {
        short chunk = navDatabase->m_kept.m_chunks[i.m_value];
        if (!numbers[chunk]) {
            if (findStreetPart(chunk, 1)) {
                navTrace(navInfo, ltAllVectorsStoredProtectsText, chunk);
                numbers[chunk] = 1;
            } else {
                XAC_TRACE(ltAllVectorsStoredMissesText, -1, 252, chunk);
            }
        }
    }
    numbers = (short *)(table->m_route->m_data + table->m_numberOffset);
    short chunk;
    for (short ring = FIRST_RING; ring <= LAST_RING; ring++) {
        for (chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
            int number = numbers[chunk];
            if (number
                && ((ring == FIRST_RING && (unsigned short)(numbers[chunk] - 1) <= FIRST_RING - 3)
                    || (ring > FIRST_RING && ring - 1 == number))) {
                int cursor;
                for (int next = firstNeighbour(chunk, &cursor); next != -1; next = nextNeighbour(&cursor)) {
                    if (!numbers[next])
                        numbers[next] = ring;
                }
            }
        }
    }
    for (chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
        if (!numbers[chunk])
            numbers[chunk] = OUTSIDE_RINGS;
    }
}

void storeViaFlags(SRouteTable *table, unsigned int flags)
{
    if (!table) {
        navTrace(xacTraceChannel, ltStoreViaFlagsHandleText, -1, 408);
        return;
    }
    if (table->m_phase != ROUTE_STORING) {
        XAC_TRACE(illegalPhaseText, -1, 413, table->m_phase);
        table->m_phase = ROUTE_STORING;
    }
    table->m_viaFlags = flags;
}

void finishRouteTables(SRouteTable *table)
{
    if (!table) {
        navTrace(xacTraceChannel, ltAllTablesStoredHandleText, -1, 620);
        return;
    }
    if (table->m_phase != ROUTE_TABLES)
        XAC_TRACE(illegalPhaseText, -1, 626, table->m_phase);
    table->m_phase = ROUTE_READY;
    char *memory = shrinkBlock(table->m_tables, table->m_size);
    if (!memory) {
        navTrace(xacTraceChannel, shrinkFailedText, -1, 633);
        return;
    }
    do {
        navTrace(*(const CNavTraceChannel *)0, dBMLTLtAllTablesText, table->m_tables->m_size);
    } while (0);
}

inline int isVector(const SRouteTable *table, int index)
{
    if (index >= 0 && index < table->m_limit)
        return 1;
    return 0;
}

int getRouteVector(SRouteTable *table, int index, unsigned int *id, const char **data, int *size)
{
    if (!table) {
        navTrace(xacTraceChannel, ltGetVectorHandlePtrText, -1, 702);
        return -1;
    }
    if (__builtin_expect(!id || !data || !size, 0)) {
        navTrace(xacTraceChannel, ltGetVectorTwidDataText, -1, 708);
        return -1;
    }
    if (table->m_phase != ROUTE_TABLES && table->m_phase != ROUTE_READY) {
        XAC_TRACE(illegalPhaseText, -1, 714, table->m_phase);
        table->m_phase = ROUTE_READY;
    }
    if (isVector(table, index) <= 0) {
        navTrace(*(const CNavTraceChannel *)0, dBMLTLtGetVectorText, index);
        *id = 0;
        *data = 0;
        *size = -1;
        return 0;
    }
    const SRouteVector *vector = (const SRouteVector *)table->m_route->m_data;
    vector += index;
    *id = vector->m_id;
    if (vector->m_offset < 0) {
        *data = 0;
        if (vector->m_layer == 1)
            *size = 0;
        else
            *size = -1;
    } else {
        *data = table->m_tables->m_memory + vector->m_size;
        *size = vector->m_offset;
    }
    navTrace(*(const CNavTraceChannel *)0, dBMLTLtGetVectorText2, index, vector->m_id, vector->m_chunk, vector->m_layer, vector->m_offset);
    return 0;
}

int getRouteChunk(SRouteTable *table, int index, short *chunk, short *layer)
{
    if (!table) {
        navTrace(xacTraceChannel, ltGetFeAndLayerText, -1, 774);
        return -1;
    }
    if (__builtin_expect(!chunk || !layer, 0)) {
        navTrace(xacTraceChannel, ltGetFeAndLayerText2, -1, 780);
        return -1;
    }
    if (table->m_phase != ROUTE_TABLES && table->m_phase != ROUTE_READY) {
        XAC_TRACE(illegalPhaseText, -1, 786, table->m_phase);
        table->m_phase = ROUTE_READY;
    }
    if (!isVector(table, index)) {
        navTrace(*(const CNavTraceChannel *)0, dBMLTLtGetFeText, index);
        *chunk = -1;
        *layer = 0;
        return -1;
    }
    const SRouteVector *vector = (const SRouteVector *)table->m_route->m_data + index;
    *chunk = vector->m_chunk;
    *layer = vector->m_layer;
    return 0;
}

unsigned int getViaFlags(SRouteTable *table)
{
    if (!table) {
        navTrace(xacTraceChannel, ltGetViaFlagsHandleText, -1, 820);
        return 0;
    }
    if (table->m_phase != ROUTE_TABLES && table->m_phase != ROUTE_READY) {
        XAC_TRACE(illegalPhaseText, -1, 825, table->m_phase);
        table->m_phase = ROUTE_READY;
    }
    return table->m_viaFlags;
}

void closeRouteTable(SRouteTable *table)
{
    navTrace(*(const CNavTraceChannel *)0, dBMLTLtExitText);
    if (!table) {
        navTrace(xacTraceChannel, ltExitHandlePtrIsText, -1, 840);
        return;
    }
    table->m_phase = ROUTE_CLOSED;
    lockNdl(closeRouteLock);
    unlinkBlock(table->m_route);
    unlinkBlock(table->m_tables);
    unlockNdl(closeRouteLock, 853);
}

short getRouteNumber(const SRouteTable *table, int chunk)
{
    if (chunk < 0 || xacHeader->m_chunkCount <= chunk)
        return 0;
    const char *data;
    if (!table || !table->m_route || !(data = table->m_route->m_data))
        return 0;
    const short *numbers = (const short *)(data + table->m_numberOffset);
    return numbers[chunk];
}

inline int requestTableSpace(SRouteTable *table, int size)
{
    if (!table) {
        navTrace(xacTraceChannel, ltRequestMemoryHandlePtrText, -1, 895);
        return -1;
    }
    int newSize = table->m_tables->m_size + size;
    if (table->m_size + size < table->m_tables->m_size) {
        navTrace(navInfo, ltRequestMemoryZurZeitText, size, newSize, table->m_tables->m_size, table->m_size);
        return 0;
    }
    if (!growBlock(table->m_tables, newSize)) {
        navTrace(navInfo, dBMLTReallocateFailedRequestText);
        requestMemory(ltRequestMemoryText, size);
        if (!growBlock(table->m_tables, newSize)) {
            navTrace(xacTraceChannel, fatalReallocateMemoryFailedText, -1, 918);
            return -1;
        }
    }
    navTrace(*(const CNavTraceChannel *)0, dBMLTLtRequestMemoryText, table->m_tables->m_size);
    if (table->m_tables->m_size < newSize) {
        XAC_TRACE(ltRequestMemoryByteFailedText, -1, 926, size);
        return -1;
    }
    navTrace(navInfo, ltRequestMemoryOKSizeText, size, newSize, table->m_tables->m_size, table->m_size);
    return 0;
}

int storeRouteTable(SRouteTable *table, int index)
{
    if (!table) {
        navTrace(xacTraceChannel, storeOneTableHandlePtrText, -1, 437);
        return -1;
    }
    SRouteVector *vector = (SRouteVector *)table->m_route->m_data;
    vector += index;
    navTrace(*(const CNavTraceChannel *)0, dBMLTStoreOneTableText, vector->m_id, vector->m_chunk, vector->m_layer);
    if (vector->m_offset >= 0) {
        XAC_TRACE(storeTableCalledTwiceForText, -1, 448, vector->m_id);
        return 0;
    }
    if (vector->m_layer == 1) {
        vector->m_offset = 0;
        return 0;
    }
    if (!table->m_tables->m_memory) {
        int size = table->m_upperCount * 16;
        if (size <= 9999)
            size = 10000;
        allocatePool(table->m_tables, size);
        if (!table->m_tables->m_memory) {
            navTrace(xacTraceChannel, allocateMemoryFailedText, -1, 469);
            requestRouteMemory(ltTableText, 10000);
            allocatePool(table->m_tables, 10);
        }
        disableMemoryBlock(table->m_tables);
    }
    int size;
    int limit;
    short error;
    do {
        vector = (SRouteVector *)table->m_route->m_data;
        vector += index;
        limit = table->m_tables->m_size - table->m_size;
        size = limit + 5000;
        if (!readWayBuffer(vector->m_id & 0xffff7ffe, table->m_tables->m_memory + table->m_size, limit, &size)
            && size <= limit) {
            vector->m_offset = size;
            vector->m_size = table->m_size;
            table->m_size += size;
            return 0;
        }
        navTrace(navInfo, getLayer1TableOfText, vector->m_id, limit, size);
        error = requestTableSpace(table, limit + 5000);
    } while (!error);
    navTrace(xacTraceChannel, ltStoreVectorRunsOutText, -1, 512);
    return -1;
}

int storeRouteTables(SRouteTable *table)
{
    if (!table) {
        navTrace(xacTraceChannel, ltStoreTablesHandlePtrText, -1, 568);
        return -1;
    }
    if (table->m_phase != ROUTE_TABLES) {
        XAC_TRACE(illegalPhaseText, -1, 574, table->m_phase);
        table->m_phase = ROUTE_TABLES;
    }
    for (int i = 0; i < table->m_limit; i++) {
        const SRouteVector *vector = (const SRouteVector *)table->m_route->m_data + i;
        if (vector->m_offset < 0) {
            if (xacChunks[vector->m_chunk].m_records[XAC_PAGE].m_data && xacChunks[vector->m_chunk].m_records[XAC_PAGE].m_part == vector->m_layer
                && storeRouteTable(table, i)) {
                XAC_TRACE(storeOneTableFailedIndexText, -1, 602, i);
                return -1;
            }
        }
    }
    return 0;
}

int isRouteBlock(const SRouteTable *table, int block)
{
    if (!table) {
        navTrace(xacTraceChannel, noRouteText, -1, 951);
        return 0;
    }
    if (!isXacLoaded) {
        navTrace(xacTraceChannel, databaseInvalidText, -1, 961);
        return 0;
    }
    if (block >= 0 && xacHeader->m_blockCount > block)
        return 1;
    XAC_TRACE(blocknrInvalidText, -1, 966, block);
    return 0;
}

int getRouteBlockLayer(const SRouteTable *table, int block)
{
    if (!isRouteBlock(table, block)) {
        navTrace(xacTraceChannel, errorText, -1, 991);
        return 7;
    }
    if (!table) {
        navTrace(xacTraceChannel, ltGetKorridorBlockInfoText, -1, 997);
        return 7;
    }
    int index = block / 2;
    const char *blocks = table->m_route->m_data + table->m_blockOffset;
    int layers = blocks[index];
    if (block & 1)
        layers >>= 4;
    return layers & 15;
}

int setRouteBlockLayer(SRouteTable *table, int block, int layer)
{
    if (!isRouteBlock(table, block)) {
        navTrace(xacTraceChannel, errorText, -1, 1039);
        return -1;
    }
    if (!table) {
        navTrace(xacTraceChannel, ltSetKorridorBlockInfoText, -1, 1045);
        return -1;
    }
    char *blocks = table->m_route->m_data + table->m_blockOffset;
    int index = block / 2;
    char layers = blocks[index];
    switch (block & 1) {
    case 0:
        layers &= ~15;
        layer &= 15;
        layer |= layers;
        layers = layer;
        break;
    default:
        layers &= 15;
        layer <<= 4;
        layer |= layers;
        layers = layer;
        break;
    }
    blocks[index] = layers;
    return 0;
}

int getRouteChunkLayer(const SRouteTable *table, int chunk)
{
    int layers = 0;
    const char *data;
    if (!table || !table->m_route || !(data = table->m_route->m_data)) {
        navTrace(xacTraceChannel, illegalHandleText, -1, 1094);
    } else if (table->m_phase != ROUTE_READY) {
        XAC_TRACE(illegalPhaseText, -1, 1098, table->m_phase);
    } else if (chunk < 0 || xacHeader->m_chunkCount <= chunk) {
        XAC_TRACE(illegalFeNumText, -1, 1102, chunk);
    } else {
        const char *chunks = data + (short)(chunk / 2);
        layers = chunks[table->m_layerOffset];
        if (chunk & 1)
            layers >>= 4;
    }
    return layers & 15;
}

int setRouteChunkLayer(SRouteTable *table, int chunk, int layer)
{
    int result = -1;
    char *data;
    if (!table || !table->m_route || !(data = table->m_route->m_data)) {
        navTrace(xacTraceChannel, illegalHandleText, -1, 1131);
        return result;
    }
    if (table->m_phase != ROUTE_STORING) {
        XAC_TRACE(illegalPhaseText, -1, 1135, table->m_phase);
    } else if (chunk < 0 || __builtin_expect(chunk >= xacHeader->m_chunkCount || layer <= 0, 0) || layer > 4) {
        XAC_TRACE(illegalParameterFeNumLayerText, -1, 1139, chunk, layer);
    } else {
        char *layers = data + table->m_layerOffset + (short)(chunk / 2);
        layer &= 15;
        if (chunk & 1) {
            layer <<= 4;
            layer |= *layers & 15;
        } else {
            layer = (short)(layer | (*layers & 240));
        }
        *layers = layer;
        result = 0;
    }
    return result;
}
