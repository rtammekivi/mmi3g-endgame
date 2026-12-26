/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 __sdivsi3_i4=0x08048e3c __fpscr_values=0x09a61230 memcpy=0x08049910 strncmp=0x0804b0cc sqrtf=0x08049788 */
#include "navDatabase.h"

enum { RASTER_TEXT_LENGTH = 16, RASTER_HEADER_SIZE = 36, RASTER_DATA = 56, RASTER_PARTS = 16, LAST_FORCED = 9999, MAX_POSITION_NODES = 16 };

struct SLayerBox {
    int m_left;
    int m_right;
    int m_top;
    int m_bottom;
};

struct SPositionNodes {
    short m_count;
    int m_4[2];
    int m_nodes[MAX_POSITION_NODES];
};

int xacIsInChunk(int longitude, int latitude, int column, int row, int chunk) __asm__("FUN_08280040");
short xacGetGridLayer(int longitude, int latitude, int column, int row) __asm__("FUN_0827faa8");
int xacGetNodes(int chunk, SPositionNodes *nodes) __asm__("FUN_0828066c");
short xacGetChunkOfNode(int node) __asm__("FUN_082827ec");
const unsigned char *xacGetRaster(int chunk) __asm__("FUN_08235a6c");
int xacReadLong(const unsigned char *data) __asm__("FUN_08277f0a");
int findPoi(int chunk) __asm__("FUN_08ea397c");
int checkChunk(int chunk) __asm__("FUN_08eb5bf4");
const char *getChunkName(int chunk) __asm__("FUN_08eb5ba4");
int loadLayers(int chunk, int part, int required, int optional) __asm__("FUN_08eb6678");
int hasNeighbour(int chunk) __asm__("FUN_08eac808");
int getLayerBox(int chunk, int layer, SLayerBox *box) __asm__("FUN_08eac87c");
int getExtendedMode() __asm__("FUN_08eac8a8");
int getSingleChunk(const SChunkList *list) __asm__("FUN_08ea9308");
void addChunk(SChunkList *list, int chunk) __asm__("FUN_08ea9118");
int findChunksOfPosition(SDatabasePosition position, SChunkList *list, int isForced) __asm__("FUN_08eac8fc");

extern "C" int strncmp(const char *first, const char *second, unsigned size);
extern "C" float sqrtf(float value);

extern const CNavTraceChannel navWarning __asm__("d_09a5be48");
extern const CNavTraceChannel navError __asm__("d_09a5be58");

extern const char feRasterTabFeText[] __asm__("s_0988681c");
extern const char rastertabelleKoordText[] __asm__("s_098868dc");
extern const char noChunkOfPositionText[] __asm__("s_09886914");
extern const char extendedModeNullPointerText[] __asm__("s_098869a4");
extern const char extendedModeInvalidFeText[] __asm__("s_098869e0");
extern const char extendedModeNoNeighbourText[] __asm__("s_09886a24");
extern const char extendedModeHasNeighbourText[] __asm__("s_09886a6c");
extern const char extendedModeUseCaseText[] __asm__("s_09886ac0");
extern const char extendedModeExtendText[] __asm__("s_09886b08");
extern const char extendedModeNoRectangleText[] __asm__("s_09886b48");
extern const char extendedModeNeighbourNoRectangleText[] __asm__("s_09886b8c");
extern const char gridDistanceNoDataText[] __asm__("s_09886bd8");
extern const char rasterInfosText[] __asm__("s_09886c18");
extern const char gridDistanceNoRasterText[] __asm__("s_09886c2c");
extern const char gridDistanceDeltaText[] __asm__("s_09886c70");
extern const char gridDistanceRangeText[] __asm__("s_09886cb4");
extern const char gridDistanceLengthText[] __asm__("s_09886d00");
extern const char gridDistanceText[] __asm__("s_09886d38");
extern const char extendedModeAddText[] __asm__("s_09886d70");
extern const char noChunkListText[] __asm__("s_09886db8");
extern const char addFeToFelistText[] __asm__("s_09886e54");
extern const char felistAtCoordText[] __asm__("s_09886e74");

static inline int isOverlapping(SLayerBox first, SLayerBox second)
{
    if (first.m_left > first.m_right || second.m_top > second.m_bottom)
        return -1;
    if (first.m_left > second.m_right || second.m_left > first.m_right || first.m_top > second.m_bottom || second.m_top > first.m_bottom)
        return 0;
    return 1;
}

static inline const unsigned char *getRaster(int chunk, int *box, int *columns, int *rows, int *width, int *height,
                                             int *size)
{
    if (checkChunk(chunk))
        return 0;
    const unsigned char *data = xacGetRaster(chunk);
    if (!data)
        return 0;
    if (strncmp((const char *)data, rasterInfosText, RASTER_TEXT_LENGTH))
        return 0;
    int length = xacReadLong(data + 16) - RASTER_HEADER_SIZE;
    if (length <= 0)
        return 0;
    *size = length;
    if (box) {
        box[0] = xacReadLong(data + 24);
        box[2] = xacReadLong(data + 28);
        box[1] = xacReadLong(data + 32);
        box[3] = xacReadLong(data + 36);
    }
    *columns = xacReadLong(data + 40);
    *rows = xacReadLong(data + 44);
    *width = xacReadLong(data + 48);
    *height = xacReadLong(data + 52);
    return data;
}

static inline int getGridDistance(SDatabasePosition position, int chunk)
{
    int box[4];
    int width;
    int height;
    int columns;
    int rows;
    int size;
    if (checkChunk(chunk)) {
        navTrace(navWarning, gridDistanceNoDataText, chunk);
        return -1;
    }
    loadLayers(chunk, 1, RASTER_PARTS, 0);
    const unsigned char *data = getRaster(chunk, box, &columns, &rows, &width, &height, &size);
    if (!data) {
        navTrace(navWarning, gridDistanceNoRasterText, chunk);
        return -1;
    }
    if (width <= 0 || height <= 0) {
        navTrace(navError, gridDistanceDeltaText, width, height);
        return -1;
    }
    float minimum = -1;
    int x = (position.m_longitude - box[0]) / width;
    int y = (position.m_latitude - box[2]) / height;
    data += RASTER_DATA;
    float horizontal = (float)width / (float)height;
    float vertical = (float)height / (float)width;
    for (int column = 0; column < columns; column++) {
        for (int row = 0; row < rows;) {
            if (size <= 0) {
                navTrace(navError, gridDistanceLengthText, size);
                return -1;
            }
            unsigned int run = data[0] << 8 | data[1];
            data += 2;
            size -= 2;
            if (!NAV_BIT(run, 15)) {
                int end = row + (run & 0x7fff);
                int distance = 0;
                if (y >= row && y <= end) {
                    distance = 0;
                } else if (y < row) {
                    distance = row - y;
                } else if (y > end) {
                    distance = end - y;
                } else {
                    navTrace(navError, gridDistanceRangeText, row, end, y);
                    return -1;
                }
                float deltaX = x - column;
                float deltaY = distance;
                float square = horizontal * deltaX * deltaX + vertical * deltaY * deltaY;
                if (minimum < 0)
                    minimum = square;
                if (square < minimum)
                    minimum = square;
            }
            row += run & 0x7fff;
        }
    }
    int result = !(minimum < 0) ? (int)sqrtf(minimum) : (int)minimum;
    navTrace(navInfo, gridDistanceText, getChunkName(chunk), chunk, position.m_longitude, position.m_latitude, result);
    return result;
}

static inline void addNextNeighbour(SDatabasePosition position, SChunkList *list)
{
    SChunkList chunks;
    SLayerBox box;
    SLayerBox neighbourBox;
    int state = -1;
    if (getExtendedMode() <= 0)
        return;
    if (!list) {
        navTrace(navWarning, extendedModeNullPointerText);
        return;
    }
    initChunkList(&chunks);
    for (SListIndex i = { 0 }; i.m_value < list->m_count; i.m_value++) {
        int chunk = list->m_chunks[i.m_value];
        switch (hasNeighbour(chunk)) {
        case -1:
            navTrace(navInfo, extendedModeInvalidFeText, chunk);
            break;
        case 0:
            state = 1;
            navTrace(navInfo, extendedModeNoNeighbourText, chunk);
            addChunk(&chunks, chunk);
            break;
        case 1:
            if (state == 1)
                navTrace(navInfo, extendedModeHasNeighbourText, chunk);
            state = 0;
            break;
        }
    }
    if (state == 0)
        return;
    if (state == -1) {
        navTrace(navWarning, extendedModeUseCaseText);
    } else if (state == 1) {
        int next = -1;
        int minimum = -1;
        int single = getSingleChunk(&chunks);
        navTrace(navInfo, extendedModeExtendText, single);
        if (getLayerBox(single, 1, &box)) {
            navTrace(navError, extendedModeNoRectangleText, single);
            return;
        }
        for (short chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
            if (getLayerBox(chunk, 1, &neighbourBox)) {
                navTrace(navWarning, extendedModeNeighbourNoRectangleText, chunk);
                continue;
            }
            int isAdjacent = isOverlapping(box, neighbourBox) > 0;
            if (isAdjacent && hasNeighbour(chunk) == 1) {
                int distance = getGridDistance(position, chunk);
                if (((minimum < 0) & (distance >= 0)) != 0) {
                    minimum = distance;
                    next = chunk;
                }
                if ((minimum > distance) & (distance >= 0)) {
                    minimum = distance;
                    next = chunk;
                }
            }
        }
        if (minimum >= 0 && hasNeighbour(next) == 1) {
            navTrace(navInfo, extendedModeAddText, next);
            addChunk(list, next);
        }
    }
}

int findChunksOfPosition(SDatabasePosition position, SChunkList *list, int isForced)
{
    short chunks[9];
    char text[40];
    short index;
    short chunk;
    short row;
    short column;
    index = 0;
    for (row = -1; row <= 1; row++) {
        for (column = -1; column <= 1; column++) {
            chunks[index] = -1;
            index++;
        }
    }
    for (chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
        if (findPoi(chunk)) {
            index = 0;
            for (row = -1; row <= 1; row++) {
                for (column = -1; column <= 1; column++) {
                    if (chunks[index] == -1) {
                        int isInside = xacIsInChunk(position.m_longitude, position.m_latitude, row, column, chunk);
                        navTrace(*(const CNavTraceChannel *)0, feRasterTabFeText, position.m_longitude, position.m_latitude, column, row, chunk, isInside);
                        if (isInside == 1)
                            chunks[index] = chunk;
                    }
                    index++;
                }
            }
        }
    }
    row = 0;
    column = 0;
    index = 4;
    if (chunks[index] == -1) {
        chunk = xacGetGridLayer(position.m_longitude, position.m_latitude, row, column);
        chunks[index] = chunk;
        navTrace(*(const CNavTraceChannel *)0, rastertabelleKoordText, position.m_longitude, position.m_latitude, row, column, chunk);
        if (chunk == -1) {
            XAC_TRACE(noChunkOfPositionText, -1, 311);
            return -1;
        }
    }
    chunk = chunks[index];
    if (chunk >= 0 && !isChunkListed(list, chunk))
        addChunk(list, chunk);
    index = 0;
    if (isForced > 0) {
        for (row = -1; row <= 1; row++) {
            for (column = -1; column <= 1; column++) {
                if (chunks[index] == -1) {
                    chunk = xacGetGridLayer(position.m_longitude, position.m_latitude, row, column);
                    chunks[index] = chunk;
                    navTrace(*(const CNavTraceChannel *)0, rastertabelleKoordText, position.m_longitude, position.m_latitude, row, column, chunk);
                    if (chunk == -1) {
                        XAC_TRACE(noChunkOfPositionText, -1, 336);
                        return -1;
                    }
                }
                chunk = chunks[index];
                if (chunk >= 0 && !isChunkListed(list, chunk))
                    addChunk(list, chunk);
                index++;
            }
        }
    }
    if (isForced > 0)
        addNextNeighbour(position, list);
    if (isForced > LAST_FORCED) {
        SPositionNodes nodes;
        SChunkList added;
        initChunkList(&added);
        if (!list) {
            XAC_TRACE(noChunkListText, -1, 384);
            return -1;
        }
        SListIndex i = { 0 };
        for (; i.m_value < list->m_count; i.m_value++) {
            if (!xacGetNodes(list->m_chunks[i.m_value], &nodes)) {
                for (int j = 0; j < nodes.m_count; j++) {
                    chunk = xacGetChunkOfNode(nodes.m_nodes[j]);
                    if (chunk >= 0 && !isChunkListed(list, chunk) && !isChunkListed(&added, chunk)) {
                        navTrace(*(const CNavTraceChannel *)0, addFeToFelistText, chunk);
                        addChunk(&added, chunk);
                    }
                }
            }
        }
        i.m_value = 0;
        for (; i.m_value < added.m_count; i.m_value++)
            addChunk(list, added.m_chunks[i.m_value]);
    }
    navTrace(*(const CNavTraceChannel *)0, felistAtCoordText, getChunkListText(list, text, sizeof(text)), position.m_longitude, position.m_latitude);
    return chunks[4];
}
