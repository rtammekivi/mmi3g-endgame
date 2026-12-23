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
    short m_areas[18];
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
    SAreaList m_areas;
    short m_unknown78;
};

struct SKdvTroubleList {
    short m_count;
    short m_next;
    int m_twids[64];
};

struct SKdvUnblockInfo {
    int m_state;
    int m_way;
    int m_values[6];
};

struct SKdvNavOption {
    char m_unknown0;
    char m_unknown1;
    char m_unknown2;
    char m_unknown3;
    char m_unknown4[9];
    char m_ferryKind;
    char m_unknown14;
    char m_routeKind;
    char m_streetKind;
    char m_unknown17[6];
};

struct SKdvGuidance {
    int m_values[8];
};

struct SKdvTimestamp {
    int m_state;
    char m_name[16];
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

struct SKdvAttributes {
    unsigned m_twid;
    int m_unknown4[3];
    unsigned m_class;
    unsigned m_kind;
    unsigned m_access;
    unsigned m_traffic;
    int m_unknown32[3];
    int m_length;
    int m_duration;
    short m_heading;
    signed char m_direction;
    char m_unknown55;
};

struct SKdvTwidInfo {
    SKdvPoint m_point;
    SKdvAttributes m_attributes;
};

struct SKdvWayInfo {
    int m_length;
    int m_duration;
    int m_turnCost;
    int m_distance;
    SKdvAttributes m_first;
    SKdvAttributes m_last;
    unsigned short m_count;
    unsigned short m_motorwayCount;
    unsigned short m_kind10Count;
    unsigned short m_oneWayCount;
    unsigned short m_timeWarningCount;
    unsigned short m_timeBlockedCount;
    unsigned short m_kind9Count;
    unsigned short m_viaDfCount;
    unsigned short m_viaScCount;
    unsigned short m_kind27Count;
    unsigned short m_kind16Count;
    unsigned short m_class18Count;
    unsigned short m_rampCount;
    unsigned short m_class26Count;
    int m_motorwayLength;
    int m_kind10Length;
    int m_oneWayLength;
    int m_timeWarningLength;
    int m_timeBlockedLength;
    int m_kind9Length;
    int m_viaDfLength;
    int m_viaScLength;
    int m_kind27Length;
    int m_kind16Length;
    int m_class18Length;
    int m_rampLength;
    int m_class26Length;
};

struct SKdvMetaArrayHeader {
    unsigned short m_first;
    unsigned short m_last;
    int m_count;
};

struct SKdvMetaArrayPos {
    unsigned short m_subArray;
    short m_index;
    int m_position;
};

struct SKdvWay {
    int m_state;
    int m_id;
    int m_journey;
    int m_unknown12;
    SKdvWayInfo m_info;
    SKdvMetaArrayHeader m_twids;
};

struct SKdvWayPos {
    SKdvWay *m_way;
    int m_id;
    short m_error;
    SKdvMetaArrayPos m_position;
    int m_offset;
    int m_remaining;
    int m_remainingDuration;
    int m_start;
    int m_startDuration;
    short m_isValid;
    SKdvMetaArrayPos m_savedPosition;
    int m_cachedOffset;
    SKdvWayInfo m_infos[4];
};

struct SKdvSubArray {
    unsigned short m_previous;
    unsigned short m_next;
    unsigned short m_count;
    SKdvWayInfo m_info;
    unsigned m_twids[128];
};

struct SKdvData {
    unsigned m_magic;
    SKdvData *m_base;
    int m_journey;
    int m_way;
    SKdvGuidance m_guidance;
    short m_hasGuidance;
    int m_target;
    int m_start;
    int m_viaList;
    int m_navOption;
    int m_currentWay;
    SKdvNameTarget m_nameTargets[60];
    SKdvTarget m_targets[115];
    SKdvNavOption m_navOptions[60];
    SKdvTroubleList m_troubleLists[2];
    SKdvWayPos m_routes[2];
    SKdvTimestamp m_timestamps[2];
    SKdvWay m_ways[40];
    unsigned m_references[115];
    char m_unknown40728[61924];
    int m_currentTrip;
    SKdvTrip m_trips[8];
    SKdvJob m_jobs[50];
    SKdvJobPointList m_jobPointLists[4];
    int m_wayUsages[16];
    SKdvUnblockInfo m_unblockInfos[16];
    int m_wayOptions[16];
    SKdvSubArray m_subArrays[2000];
    unsigned short m_freeSubArray;
    unsigned short m_unknown1665814;
    unsigned m_bigTwids[60][256];
    unsigned m_smallTwids[5][16];
    unsigned m_singleTwids[50][1];
    unsigned m_endMagic;
};

enum { KDV_MAGIC = 0x75574334, KDV_END_MAGIC = 0x8aa8bccb };

#define KDV_OFFSET(member) ((unsigned)&((SKdvData *)0)->member)

typedef char kdvNameTargetSize[sizeof(SKdvNameTarget) == 300 ? 1 : -1];
typedef char kdvTargetSize[sizeof(SKdvTarget) == 80 ? 1 : -1];
typedef char kdvTripSize[sizeof(SKdvTrip) == 988 ? 1 : -1];
typedef char kdvReferenceOffset[KDV_OFFSET(m_references) == 0x9d4c ? 1 : -1];
typedef char kdvTripOffset[KDV_OFFSET(m_trips) == 0x19100 ? 1 : -1];
typedef char kdvPoolOffset[KDV_OFFSET(m_bigTwids) == 0x196b1c ? 1 : -1];
typedef char kdvDataSize[sizeof(SKdvData) == 0x1a5d28 ? 1 : -1];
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
