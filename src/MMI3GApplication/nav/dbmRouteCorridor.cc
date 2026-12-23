/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN11CWayVectorsC1EPv=0x08ecc730 */
#include "navLists.h"
#include "navDatabase.h"

struct SNavWay;
struct SCorridorHandle;

class CRouteWay {
public:
    void copy(const CRouteWay *source) __asm__("FUN_08eccc34");
    int getPosition() __asm__("FUN_08eccd98");
    int getMode() __asm__("FUN_08ecd548");
    unsigned int getNextLink() __asm__("FUN_08ecd2a8");
    int updateCache() __asm__("FUN_08ecf93c");

    int m_data[222];
};

class CWayVectors {
public:
    CWayVectors(void *way);

    int add(unsigned int link) __asm__("FUN_08ece6dc");
    int setMode(int mode) __asm__("FUN_08ecdaa4");
    void close() __asm__("FUN_08ecda50");

    void *m_way;
};

struct SCdState {
    int m_0[11];
    int m_state;
    short m_error;
};

struct SDatabaseTask {
    int m_kind;
    char m_4[360];
    unsigned short m_flags;
};

enum ECdState { CD_NOT_USED = 1, CD_UNKNOWN, CD_USED };

int getCorridorState(SCorridorHandle *corridor) __asm__("FUN_08ec20fc");
int startCorridor(SCorridorHandle *corridor, const CRouteWay *way) __asm__("FUN_08ec2194");
int getFreeMemory(int *total) __asm__("FUN_08ebe7b4");
int allocateCorridor(SCorridorHandle *corridor, int count, SMemoryBlock *block) __asm__("FUN_08ec226c");
void updateStartChunk() __asm__("FUN_08ec144c");
int initCorridor(SCorridorHandle *corridor) __asm__("FUN_08ec26c8");
void addNeighbours(SCorridorHandle *corridor, int count) __asm__("FUN_08ec28d8");
void updateRouteChunk(SCorridorHandle *corridor, int index) __asm__("FUN_08ec29f0");
int updateCorridorState(SCorridorHandle *corridor) __asm__("FUN_08ec2478");
int updateCorridorLevel(SCorridorHandle *corridor) __asm__("FUN_08ec2be8");
void rewindCorridor(SCorridorHandle *corridor) __asm__("FUN_08ec2eb4");
void sortCorridor(SCorridorHandle *corridor) __asm__("FUN_08ec3018");
int reduceCorridor(SCorridorHandle *corridor) __asm__("FUN_08ec2d4c");
int getJobTime() __asm__("FUN_08eb1994");
int isLongJourney() __asm__("FUN_08ea78f4");
void setTaskState(int state) __asm__("FUN_08ea9ba8");
void getTaskState(int *state, short *error, int *time) __asm__("FUN_08ea9c48");
int checkCorridor() __asm__("FUN_08ea9c88");
void updateCorridor(const CRouteWay *way) __asm__("FUN_08ea9d38");
void storeFirstLayerRoute(const CRouteWay *source, SNavWay *target) __asm__("FUN_08ea9e6c");

extern SDatabaseTask databaseTask __asm__("d_09d22aa4");
extern SCdState cdState __asm__("d_09d22b60");
extern SCorridorHandle routeCorridor __asm__("d_09a5bdb0");
extern const CNavTraceChannel corridorTrace __asm__("d_09a5be18");

extern const char zlfCdStatusChangedFromText[] __asm__("s_09884c5c");
extern const char zlfCdStatusChangedFromText2[] __asm__("s_09884c90");
extern const char zlfCdStatusNOTChangedText[] __asm__("s_09884cc0");
extern const char zlfCdStatusChangedFromText3[] __asm__("s_09884d00");
extern const char wgl1InternalErrorText[] __asm__("s_09884d30");
extern const char wgl1SeriousProblemText[] __asm__("s_09884da4");
extern const char wgl1KdvRwHandleUpdateText[] __asm__("s_09884e1c");
extern const char zielfeBisherText[] __asm__("s_09884e40");
extern const char zielfeJetztText[] __asm__("s_09884e54");
extern const char wgl1KdvRwHandleStoreText[] __asm__("s_09884e68");

int isLongJourney()
{
    int result = 0;
    if (databaseTask.m_kind == 53 && databaseTask.m_flags >> 8 & 1)
        result = 1;
    return result;
}

void setTaskState(int state)
{
    int previous = cdState.m_state;
    if (state == previous)
        return;
    switch (state) {
    case CD_NOT_USED:
        navTrace(navInfo, zlfCdStatusChangedFromText, previous, CD_NOT_USED);
        cdState.m_state = state;
        break;
    case CD_UNKNOWN:
        if (previous != CD_USED) {
            navTrace(navInfo, zlfCdStatusChangedFromText2, previous, CD_UNKNOWN);
            cdState.m_state = state;
        } else {
            navTrace(navInfo, zlfCdStatusNOTChangedText, CD_USED, CD_UNKNOWN);
        }
        break;
    case CD_USED:
        navTrace(navInfo, zlfCdStatusChangedFromText3, previous, CD_USED);
        cdState.m_state = state;
        break;
    }
}

void getTaskState(int *state, short *error, int *time)
{
    if (state)
        *state = cdState.m_state;
    if (error)
        *error = cdState.m_error;
    if (time)
        *time = getJobTime();
}

int checkCorridor()
{
    if (navDatabase->m_96 != 3) {
        navTrace(xacTraceChannel, wgl1InternalErrorText, -1, 92);
        return -1;
    }
    switch (getCorridorState(&routeCorridor)) {
    case 0:
        navTrace(xacTraceChannel, wgl1InternalErrorText, -1, 99);
        return -1;
    case 1:
        return -1;
    case 2:
        navTrace(xacTraceChannel, wgl1SeriousProblemText, -1, 110);
        return 0;
    case 3:
        return 0;
    case 5:
        reduceCorridor(&routeCorridor);
        return 0;
    default:
        return -1;
    }
}

void updateCorridor(const CRouteWay *way)
{
    char text[40];
    unsigned int total;
    navTrace(corridorTrace, wgl1KdvRwHandleUpdateText);
    startCorridor(&routeCorridor, way);
    getFreeMemory((int *)&total);
    int limit = total / 2;
    int count = xacHeader->m_chunkCount * 2 + 1;
    if (count > limit)
        count = limit;
    allocateCorridor(&routeCorridor, count, &navDatabase->m_3868);
    navTrace(navInfo, zielfeBisherText, getChunkListText(&navDatabase->m_kept, text, sizeof(text)));
    updateStartChunk();
    navTrace(navInfo, zielfeJetztText, getChunkListText(&navDatabase->m_kept, text, sizeof(text)));
    initCorridor(&routeCorridor);
    addNeighbours(&routeCorridor, 0);
    updateRouteChunk(&routeCorridor, 0);
    updateCorridorState(&routeCorridor);
    updateCorridorLevel(&routeCorridor);
    rewindCorridor(&routeCorridor);
    sortCorridor(&routeCorridor);
}

void storeFirstLayerRoute(const CRouteWay *source, SNavWay *target)
{
    CRouteWay way;
    way.copy(source);
    navTrace(corridorTrace, wgl1KdvRwHandleStoreText, way.getPosition());
    unsigned int link = way.getNextLink();
    way.updateCache();
    CWayVectors vectors(target);
    vectors.setMode(way.getMode());
    while (link) {
        vectors.add(link);
        link = way.getNextLink();
    }
    vectors.close();
}
