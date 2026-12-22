#ifndef KDVDATA_H
#define KDVDATA_H

struct SNavMutex;

struct SKdvPoint {
    int m_x;
    int m_y;
    short m_layer;
    short m_scale;
};

struct SAreaList {
    short m_count;
    short m_areas[1];
};

struct SNameList {
    int m_count;
    unsigned m_names[32];
};

struct SKdvNameTarget {
    SNameList m_names;
    SNameList m_crossings;
    int m_houseNumber;
    SKdvPoint m_position;
    int m_radius;
    int m_kind;
    SKdvPoint m_center;
};

struct SKdvTarget {
    int m_kind;
    SKdvPoint m_center;
    int m_count;
    int m_capacity;
    unsigned *m_twids;
    SKdvPoint m_position;
    char m_areas[40];
};

struct SKdvTroubleList {
    short m_count;
    short m_next;
    int m_twids[64];
};

struct SKdvUnblockInfo {
    int m_values[8];
};

struct SKdvTripSegment {
    int m_target;
    int m_viaList;
    int m_navOption;
    int m_unknown12;
};

struct SKdvTrip {
    int m_segmentCount;
    int m_segment;
    int m_job;
    int m_travelledSegment;
    int m_unknown16;
    unsigned m_isValid : 1;
    unsigned m_isUsed : 1;
    SKdvTripSegment m_segments[60];
    int m_revision;
};

struct SKdvJobPoint {
    int m_values[6];
};

struct SKdvJobFlags {
    signed char m_bits;

    int isMissing(int bit) const { return (((unsigned)m_bits >> bit) ^ 1) & 1; }
    void set(int bit) { m_bits |= 1 << bit; }
};

struct SKdvJob {
    SKdvJobPoint m_start;
    SKdvJobPoint m_end;
    SKdvJobFlags m_flags;
    signed char m_list;
};

struct SKdvJobPointList {
    int m_count;
    SKdvJobPoint m_points[1000];
};

struct SKdvWay {
    int m_usage;
    char m_unknown4[228];
};

struct SKdvData {
    unsigned m_magic;
    SKdvData *m_base;
    int m_journey;
    char m_unknown12[40];
    int m_nextTarget;
    int m_currentTarget;
    char m_unknown60[12];
    SKdvNameTarget m_nameTargets[60];
    SKdvTarget m_targets[115];
    char m_unknown27272[1380];
    SKdvTroubleList m_troubleLists[2];
    char m_handles[2][888];
    char m_unknown30948[40];
    SKdvWay m_ways[20];
    char m_unknown35628[4640];
    unsigned m_references[115];
    char m_unknown40728[61924];
    int m_currentTrip;
    SKdvTrip m_trips[8];
    SKdvJob m_jobs[50];
    SKdvJobPointList m_jobPointLists[4];
    int m_wayUsages[16];
    SKdvUnblockInfo m_unblockInfos[16];
    int m_wayOptions[16];
};

#define KDV_OFFSET(member) ((unsigned)&((SKdvData *)0)->member)

typedef char kdvNameTargetSize[sizeof(SKdvNameTarget) == 300 ? 1 : -1];
typedef char kdvTargetSize[sizeof(SKdvTarget) == 80 ? 1 : -1];
typedef char kdvTripSize[sizeof(SKdvTrip) == 988 ? 1 : -1];
typedef char kdvReferenceOffset[KDV_OFFSET(m_references) == 0x9d4c ? 1 : -1];
typedef char kdvTripOffset[KDV_OFFSET(m_trips) == 0x19100 ? 1 : -1];
typedef char kdvJobOffset[KDV_OFFSET(m_jobs) == 0x1afe0 ? 1 : -1];
typedef char kdvUsageOffset[KDV_OFFSET(m_wayUsages) == 0x33118 ? 1 : -1];
typedef char kdvOptionOffset[KDV_OFFSET(m_wayOptions) == 0x33358 ? 1 : -1];

extern SKdvData *s_kdvData __asm__("d_09a5bfa0");
extern SNavMutex tripMutex __asm__("d_09d297c8");

SKdvData *openKdvData() __asm__("FUN_08ed5c9c");
void kdvChanged() __asm__("FUN_08ed5ef4");
int targetNumber(int number) __asm__("FUN_08ed5f04");
int lockMutex(SNavMutex *mutex) __asm__("FUN_08e88f4c");
int unlockMutex(SNavMutex *mutex) __asm__("FUN_08e88ed8");

inline SKdvData *kdvData()
{
    return s_kdvData ? s_kdvData : openKdvData();
}

#endif
