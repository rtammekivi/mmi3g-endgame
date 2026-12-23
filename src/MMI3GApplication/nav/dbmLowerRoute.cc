/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmRouteTable.h"

struct SWayHandle {
    void *m_way;
};

struct SWayStream {
    int m_values[138];
};

enum { TRACE_ROUTE = 6, ROUTE_WAYS = 0xffff7ffe };

int getTraceLevel(int kind) __asm__("FUN_08e854cc");
void openWayHandle(SWayHandle *handle, void *way) __asm__("FUN_08ecc730");
void closeWayHandle(SWayHandle *handle) __asm__("FUN_08ecda50");
int setWayFlags(SWayHandle *handle, unsigned int flags) __asm__("FUN_08ecdaa4");
int addWay(SWayHandle *handle, unsigned int id) __asm__("FUN_08ece6dc");
void xacGetGroupRange(unsigned int block, short *chunk, short *layer) __asm__("FUN_08ea4174");
const char *getChunkName(int chunk) __asm__("FUN_08eb5ba4");
int findStreet(int chunk, int part) __asm__("FUN_08ea36f0");
int openWayStream(SWayStream *stream, const char *data, int size, unsigned int id, int isReverse, unsigned int *way,
    char *isWayReverse) __asm__("FUN_0827c114");
int readNextWay(SWayStream *stream, unsigned int *way, char *isReverse) __asm__("FUN_0827be2c");
int storeLowerRoute(SRouteTable *table, void *way) __asm__("FUN_08ea687c");

extern const CNavTraceChannel navError __asm__("d_09a5be58");

extern const char storeLayer1RouteText[] __asm__("s_0988187c");
extern const char kdvStwSetViaflagsFailedText[] __asm__("s_09881894");
extern const char ltGetVectorFailedText[] __asm__("s_09881924");
extern const char storeLayer1RouteEndeText[] __asm__("s_0988199c");
extern const char ltGetFeFailedText[] __asm__("s_098819b8");
extern const char gotVectorFeLayerDataText[] __asm__("s_09881a2c");
extern const char stwAddTeilwegFailedTwidText[] __asm__("s_09881a70");
extern const char getFirstLayer1VectorText[] __asm__("s_09881ab0");
extern const char addTeilwegFeLayerText[] __asm__("s_09881b3c");

int storeLowerRoute(SRouteTable *table, void *way)
{
    SWayStream stream;
    char isReverse;
    short chunk;
    short layer;
    SWayHandle handle;
    int size;
    unsigned int id;
    const char *data;
    unsigned int part;
    int index;
    int level = getTraceLevel(TRACE_ROUTE);
    navTrace(navInfo, storeLayer1RouteText);
    openWayHandle(&handle, way);
    int error = setWayFlags(&handle, getViaFlags(table));
    if (error)
        navTrace(xacTraceChannel, kdvStwSetViaflagsFailedText, error, 4515);
    for (index = 0;; index++) {
        error = getRouteVector(table, index, &id, &data, &size);
        if (error) {
            navTrace(xacTraceChannel, ltGetVectorFailedText, error, 4525);
            closeWayHandle(&handle);
            return error;
        }
        if (!id) {
            closeWayHandle(&handle);
            navTrace(navInfo, storeLayer1RouteEndeText);
            return 0;
        }
        error = getRouteChunk(table, index, &chunk, &layer);
        if (error) {
            navTrace(xacTraceChannel, ltGetFeFailedText, error, 4541);
            closeWayHandle(&handle);
            return error;
        }
        navTrace(*(const CNavTraceChannel *)0, gotVectorFeLayerDataText, id, chunk, layer, data, size);
        if (size <= 0 || layer == 1 || !findStreet(chunk, 1)) {
            error = addWay(&handle, id);
            if (error) {
                short failedChunk;
                short failedLayer;
                xacGetGroupRange(id >> 16, &failedChunk, &failedLayer);
                navTrace(navError, stwAddTeilwegFailedTwidText, id, getChunkName(failedChunk), failedChunk, failedLayer);
                closeWayHandle(&handle);
                closeRouteTable(table);
                return error;
            }
        } else {
            int isEnd = openWayStream(&stream, data, size, id & ROUTE_WAYS, id & 1, &part, &isReverse);
            if (isEnd)
                navTrace(xacTraceChannel, getFirstLayer1VectorText, -1, 4576);
            while (!isEnd) {
                if (level > 2) {
                    short partChunk;
                    short partLayer;
                    xacGetGroupRange(part >> 16, &partChunk, &partLayer);
                    navTrace(*(const CNavTraceChannel *)0, addTeilwegFeLayerText, part | (isReverse == 1), partChunk, partLayer);
                }
                error = addWay(&handle, part | (isReverse == 1));
                if (error) {
                    unsigned int failedPart = part | (isReverse == 1);
                    short failedChunk;
                    short failedLayer;
                    xacGetGroupRange(failedPart >> 16, &failedChunk, &failedLayer);
                    navTrace(navError, stwAddTeilwegFailedTwidText, failedPart, getChunkName(failedChunk), failedChunk, failedLayer);
                    closeWayHandle(&handle);
                    closeRouteTable(table);
                    return error;
                }
                isEnd = readNextWay(&stream, &part, &isReverse);
            }
        }
    }
}
