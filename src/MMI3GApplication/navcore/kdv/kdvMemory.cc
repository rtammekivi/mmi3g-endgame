/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc */
#include "kdvAreas.h"
#include "kdvNavOptions.h"
#include "kdvTargets.h"
#include "kdvTrace.h"

enum { KDV_REGION = 10, AREA_REGION = 9, WAY_COUNT = 40, FIRST_FREE_WAY = 4, FIRST_SPARE_WAY = 20 };

struct SAreaMemory {
    unsigned m_magic;
    SAreaList m_areas;
    unsigned m_endMagic;
};

struct SNavDatabaseConfiguration {
    char m_unknown0[20];
    int m_memoryKind;
};

extern const SNavDatabaseConfiguration ndlConfig __asm__("d_098749e8");
extern SAreaMemory *s_areaMemory __asm__("d_09a5bf9c");
extern int s_isSmallMemory __asm__("d_09d2aa00");
extern SNavMutex kdvMutex __asm__("d_09d2aa04");
extern SNavMutex areaMemoryMutex __asm__("d_09d2aa0c");
extern signed char s_isInitializing __asm__("d_09a5bfd4");
extern STraceChannel traceKdvState __asm__("d_09a5bfb4");
extern const char s_dataAt[] __asm__("s_098a129c");
extern const char s_initBecause[] __asm__("s_098a12bc");
extern const char s_noData[] __asm__("s_098a12fc");
extern const char s_illegalNumber[] __asm__("s_098a137c");
extern const char s_initAreas[] __asm__("s_098a1694");
extern const char s_noAreas[] __asm__("s_098a16f4");

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

int sharedRegion(int region, void **address, unsigned *size) __asm__("FUN_08e82a30");
int prepareMutex(SNavMutex *mutex) __asm__("FUN_08e88e3c");
int isTraceActive(STraceChannel *channel) __asm__("FUN_08e8319c");
void initSubArrays() __asm__("FUN_08ed68a8");
void initTarget(SKdvTarget *target, int capacity, unsigned *twids) __asm__("FUN_08ecb88c");
void initJobs(SKdvJob *jobs) __asm__("FUN_08ecffb4");
void initTroubleLists(SKdvData *data) __asm__("FUN_08ed1e2e");
void initRoute(SKdvWayPos *route) __asm__("FUN_08eccc1c");
void initWay(SKdvWay *way, int state) __asm__("FUN_08ecc294");
void clearTimestampName(char *name) __asm__("FUN_08e84354");
void moveNameTarget(SKdvNameTarget *target, int distance) __asm__("FUN_08ecbf60");
void moveTarget(SKdvTarget *target, int distance) __asm__("FUN_08ecb924");
void moveJobs(SKdvJob *jobs, int distance) __asm__("FUN_08ed0040");
void moveTroubleLists(SKdvData *data) __asm__("FUN_08ed1e20");
void moveRoute(SKdvWayPos *route, int distance) __asm__("FUN_08eccb34");
int optionNumber(int number) __asm__("FUN_08ed6034");

void initMemoryKind() __asm__("FUN_08ed5a20");
void initKdvData(SKdvData *data) __asm__("FUN_08ed5a80");
void traceKdvMemory(const char *keyword) __asm__("FUN_08ed6360");
int fillNumbers(int *numbers, int count) __asm__("FUN_08ed6424");
SAreaList *openAreaMemory() __asm__("FUN_08ed6468");

void initMemoryKind()
{
    s_isSmallMemory = ndlConfig.m_memoryKind == 2;
}

void initKdvData(SKdvData *data)
{
    int i;
    unsigned *twids = 0;
    memset(data, 0, sizeof(*data));
    data->m_journey = 0;
    data->m_hasGuidance = 0;
    data->m_guidance.m_values[0] = 0;
    data->m_guidance.m_values[1] = 0;
    data->m_guidance.m_values[2] = 0;
    data->m_guidance.m_values[3] = 0;
    data->m_guidance.m_values[4] = 0;
    data->m_guidance.m_values[5] = 0;
    data->m_guidance.m_values[6] = 0;
    data->m_guidance.m_values[7] = 0;
    data->m_target = -1;
    data->m_start = -1;
    data->m_viaList = -1;
    data->m_navOption = -1;
    data->m_currentWay = -1;
    data->m_currentTrip = -1;
    data->m_way = 0;
    initSubArrays();
    for (i = 0; i < NAME_TARGET_COUNT; i++)
        clearNameTarget(&data->m_nameTargets[i]);
    twids = data->m_bigTwids[0];
    for (i = 0; i < TARGET_COUNT; i++) {
        initTarget(&data->m_targets[i], i < 60 ? 256 : i < 65 ? 16 : 1, twids);
        if (i >= 60) {
            if (i < 65)
                twids += 16;
            else
                twids++;
        } else
            twids += 256;
        data->m_references[i] = 0;
    }
    initJobs(data->m_jobs);
    for (i = 0; i < NAV_OPTION_COUNT; i++)
        initNavOption(&data->m_navOptions[i]);
    initTroubleLists(data);
    for (i = 0; i < 2; i++)
        initRoute(&data->m_routes[i]);
    for (i = 0; i < FIRST_FREE_WAY; i++)
        initWay(&data->m_ways[i], 0);
    for (i = FIRST_FREE_WAY; i < FIRST_SPARE_WAY; i++) {
        data->m_wayUsages[i - FIRST_FREE_WAY] = 0;
        data->m_unblockInfos[i - FIRST_FREE_WAY].m_way = -1;
        data->m_wayOptions[i - FIRST_FREE_WAY] = 0;
        initWay(&data->m_ways[i], 0);
    }
    for (i = FIRST_SPARE_WAY; i < WAY_COUNT; i++)
        initWay(&data->m_ways[i], 0);
    for (i = 0; i < 2; i++) {
        memset(data->m_timestamps[i].m_name, 0, 14);
        clearTimestampName(data->m_timestamps[i].m_name);
        data->m_timestamps[i].m_state = 0;
    }
    data->m_base = data;
    data->m_endMagic = KDV_END_MAGIC;
    data->m_magic = KDV_MAGIC;
}

static inline void relocateKdvData(SKdvData *data)
{
    if (data->m_base) {
        int distance = (char *)data - (char *)data->m_base;
        if (distance) {
            int i;
            for (i = 0; i < NAME_TARGET_COUNT; i++)
                moveNameTarget(&data->m_nameTargets[i], distance);
            for (i = 0; i < TARGET_COUNT; i++)
                moveTarget(&data->m_targets[i], distance);
            moveJobs(data->m_jobs, distance);
            moveTroubleLists(data);
            for (i = 0; i < 2; i++)
                moveRoute(&data->m_routes[i], distance);
            data->m_base = data;
        }
    }
}

SKdvData *openKdvData()
{
    if (!s_kdvData) {
        prepareMutex(&kdvMutex);
        lockMutex(&kdvMutex);
        if (!s_kdvData) {
            void *address = 0;
            unsigned size = 0;
            int result = sharedRegion(KDV_REGION, &address, &size);
            if (!result && address && size >= sizeof(SKdvData)) {
                s_kdvData = (SKdvData *)address;
                kdvTrace(&traceKdv, s_dataAt, address, sizeof(SKdvData), size);
                SKdvData *data = s_kdvData;
                if (data->m_magic != KDV_MAGIC || data->m_endMagic != KDV_END_MAGIC) {
                    kdvTrace(&traceKdv, s_initBecause, data->m_magic, KDV_MAGIC, data->m_endMagic, KDV_END_MAGIC);
                    s_isInitializing = 1;
                    initKdvData(s_kdvData);
                    s_isInitializing = 0;
                } else
                    relocateKdvData(data);
            } else
                kdvTrace(&traceKdvError, s_noData, -1, 371, address, sizeof(SKdvData), size);
        }
        unlockMutex(&kdvMutex);
    }
    signed char isInitializing = s_isInitializing;
    if (!isInitializing && s_kdvData &&
        (s_kdvData->m_magic != KDV_MAGIC || s_kdvData->m_endMagic != KDV_END_MAGIC)) {
        prepareMutex(&kdvMutex);
        lockMutex(&kdvMutex);
        s_isInitializing = 1;
        initKdvData(s_kdvData);
        s_isInitializing = isInitializing;
        unlockMutex(&kdvMutex);
    }
    return s_kdvData;
}

int targetNumber(int number)
{
    if (number < -1) {
        if (number == -3)
            return kdvData()->m_start;
        if (number == -2)
            return kdvData()->m_target;
        kdvTrace(&traceKdvError, s_illegalNumber, -1, 627, number);
        return -1;
    }
    return number;
}

SKdvNavOption *navOptionOf(int number)
{
    SKdvData *data = kdvData();
    number = optionNumber(number);
    if ((unsigned)number >= NAV_OPTION_COUNT)
        return 0;
    return &data->m_navOptions[number];
}

int fillNumbers(int *numbers, int count)
{
    int i = 0;
    if (numbers) {
        for (; (i < count) & (i < NAV_OPTION_COUNT); i++)
            numbers[i] = i;
        if (i < count)
            numbers[i] = -1;
    }
    int result = NAV_OPTION_COUNT;
    if (result > count)
        result = count;
    return result;
}

static inline void initAreaMemory()
{
    memset(s_areaMemory, 0, sizeof(*s_areaMemory));
    clearAreas(&s_areaMemory->m_areas);
    s_areaMemory->m_endMagic = KDV_END_MAGIC;
    s_areaMemory->m_magic = KDV_MAGIC;
}

SAreaList *openAreaMemory()
{
    if (!s_areaMemory) {
        prepareMutex(&areaMemoryMutex);
        lockMutex(&areaMemoryMutex);
        if (!s_areaMemory) {
            void *address;
            unsigned size;
            int result = sharedRegion(AREA_REGION, &address, &size);
            if (!result && address && size >= sizeof(SAreaMemory)) {
                s_areaMemory = (SAreaMemory *)address;
                kdvTrace(&traceKdv, s_dataAt, address, sizeof(SAreaMemory), size);
                if (s_areaMemory->m_magic != KDV_MAGIC || s_areaMemory->m_endMagic != KDV_END_MAGIC) {
                    kdvTrace(&traceKdv, s_initAreas, s_areaMemory->m_magic ^ KDV_MAGIC,
                             s_areaMemory->m_endMagic ^ KDV_END_MAGIC);
                    initAreaMemory();
                }
            } else
                kdvTrace(&traceKdvError, s_noAreas, -1, 1045, address, sizeof(SAreaMemory), size);
        }
        unlockMutex(&areaMemoryMutex);
    }
    if (!s_areaMemory)
        return 0;
    if (s_areaMemory->m_magic != KDV_MAGIC || s_areaMemory->m_endMagic != KDV_END_MAGIC) {
        prepareMutex(&areaMemoryMutex);
        lockMutex(&areaMemoryMutex);
        initAreaMemory();
        unlockMutex(&areaMemoryMutex);
    }
    return &s_areaMemory->m_areas;
}
