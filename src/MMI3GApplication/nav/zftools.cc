/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcmp=0x0804b44c */
#include "CRGRouteList.h"
#include "CRGSegInfo.h"
#include "rgTrace.h"

extern "C" int memcmp(const void *a, const void *b, unsigned int n);

struct SGuidanceData {
    int m_0;
    int m_4;
    int m_jamOffset;
    int m_12[5];
};

struct SGuidanceState {
    int m_status;
};

struct SRouteState {
    int m_active;
    int m_4[63];
    int m_twid;
};

struct SDistanceEntry {
    int m_twid;
    int m_4;
    int m_distance;
    int m_12[6];
};

struct SIdList {
    int m_0[4];
    int m_count;
    int m_20;
    int *m_ids;
};

struct SMutex;

extern SMutex guidanceDataMutex __asm__("d_09cafd10");
extern int tripId __asm__("d_09cb8910");
extern CRGSegInfo currentSegment __asm__("d_09cafd44");
extern short isMainRoad __asm__("d_09cafe4c");
extern short hasNoPosition __asm__("d_09cafd40");
extern int currentElement __asm__("d_09cafe60");
extern int currentOffset __asm__("d_09cafe58");
extern int currentDistance __asm__("d_09cafe54");
extern int highestElement __asm__("d_09cafe5c");
extern int requestedElement __asm__("d_09a32d70");
extern short distanceCount __asm__("d_09cafed4");
extern SDistanceEntry distances[] __asm__("d_09caff1c");
extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern SRouteState routeState __asm__("d_09cb0444");
extern const char s_noData[] __asm__("s_0945daa8");
extern const char s_oldTrip[] __asm__("s_0945dae4");
extern const char s_current[] __asm__("s_0945db2c");

int lockInit(SMutex *mutex) __asm__("FUN_08e88e3c");
int lock(SMutex *mutex, int timeout) __asm__("FUN_08e88eec");
int unlock(SMutex *mutex) __asm__("FUN_08e88ea8");
int kdv_read_zf_daten(SGuidanceData *data) __asm__("FUN_08ed62e0");
void kdv_write_zf_daten(const SGuidanceData *data) __asm__("FUN_08ed6270");
CRGRouteList *routeList() __asm__("FUN_0829908c");
int distanceTo(CRGRouteList *list, int index) __asm__("FUN_0829899c");
int currentSpeed() __asm__("FUN_0829d4d4");
void *profileData(void *profile) __asm__("FUN_0829b24c");
int isOnRoute(void *route, int twid) __asm__("FUN_08ecba3c");

short accessGuidanceData(SGuidanceData *data, unsigned int part) __asm__("FUN_0829c170");
int zftools_get_old_zf_phase() __asm__("FUN_0829c354");
void readCurrentSegment(int id) __asm__("FUN_0829c7cc");
void setCurrentElement(const char *caller, int index, int offset) __asm__("FUN_0829ca38");
int firstElement() __asm__("FUN_0829c5f0");
short findId(const SIdList *list, int id) __asm__("FUN_0829c108");
int speedDistance(int seconds) __asm__("FUN_0829c138");
int isProfileChanged(const void *data, void *profile) __asm__("FUN_0829b25c");
int isRouteTwid(void *route, int twid, int forward) __asm__("FUN_0829e664");

int isProfileChanged(const void *data, void *profile)
{
    return memcmp(profileData(profile), data, 23) != 0;
}

short findId(const SIdList *list, int id)
{
    const int *entry = list->m_ids;
    for (int i = 0; i < list->m_count; i++, entry++)
        if (*entry == id)
            return i;
    return -1;
}

int speedDistance(int seconds)
{
    int speed = currentSpeed();
    if (speed > 150)
        speed = 150;
    return (seconds * speed * 182) >> 16;
}

short accessGuidanceData(SGuidanceData *data, unsigned int part)
{
    SGuidanceData stored;
    if (!data)
        return -1;
    lockInit(&guidanceDataMutex);
    if (lock(&guidanceDataMutex, 10))
        return -1;
    int result = kdv_read_zf_daten(&stored);
    if (result < 0)
        memset(&stored, 0, sizeof(stored));
    const int *source = (const int *)&stored;
    int *target = (int *)data;
    for (unsigned int i = 0; i <= 7; i++, source++, target++)
        if (!((part >> i) & 1))
            *target = *source;
    if (part) {
        kdv_write_zf_daten(data);
        result = 0;
    }
    unlock(&guidanceDataMutex);
    return result;
}

int zftools_get_old_zf_phase()
{
    SGuidanceData data;
    if (accessGuidanceData(&data, 0)) {
        rgTrace(&traceDebug, s_noData);
        return 0;
    }
    if (data.m_0 != tripId) {
        rgTrace(&traceDebug, s_oldTrip);
        return 0;
    }
    rgTrace(&traceDebug, s_current);
    return data.m_4;
}

int firstElement()
{
    int index = currentElement;
    if (index < requestedElement)
        index = requestedElement;
    if (index < highestElement)
        index = highestElement;
    return index;
}

void readCurrentSegment(int id)
{
    SSegmentAnswer answer;
    if (querySegment(id, 0, &answer))
        return;
    isMainRoad = answer.m_query.m_type == 0 || answer.m_query.m_type == 5;
    hasNoPosition = !answer.m_query.m_noPosition;
    readSegment(&answer.m_query, &currentSegment);
}

void setCurrentElement(const char *caller, int index, int offset)
{
    currentElement = index;
    if (offset < 0)
        offset = 0;
    currentOffset = offset;
    currentDistance = distanceTo(routeList(), currentElement) + offset;
    readCurrentSegment(routeList()->streetId(currentElement));
    if (currentElement > highestElement)
        highestElement = currentElement;
}

int isRouteTwid(void *route, int twid, int forward)
{
    int result = 0;
    if ((guidanceState.m_status < 2 || guidanceState.m_status > 4) && (twid & 0x7ffe)) {
        if (routeState.m_active) {
            int active = routeState.m_twid;
            if (forward == 1 ? (twid | 1) == active : twid == active)
                return 1;
        }
        result = isOnRoute(route, twid | (forward == 1));
    }
    return result;
}
