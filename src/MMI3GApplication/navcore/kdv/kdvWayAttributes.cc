/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin-memset -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc _ZN16CKdvMetaArrayPosC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderP16SKdvMetaArrayPos=0x08ed69a6 _ZN16CKdvMetaArrayPosD1Ev=0x08ed6994 _ZN13CKdvMetaArrayC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeader=0x08ed7124 _ZN13CKdvMetaArrayC1EP16CKdvSubArrayPoolPK19SKdvMetaArrayHeader=0x08ed713a _ZN13CKdvMetaArrayD1Ev=0x08ed7150 _ZN21CKdvMetaArrayIteratorC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderi=0x08ed743c */
#include "kdvWay.h"
#include "kdvTrace.h"

extern STraceChannel traceKdvState __asm__("d_09a5bfb4");
extern const char s_noAttributes[] __asm__("s_0989f7d0");

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

int headingDifference(int first, int second) __asm__("FUN_08e80cf8");
int scaleTurn(int angle, int layer) __asm__("FUN_0827e49c");

static inline int toDuration(int value)
{
    return (long long)value * 92594 >> 16;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

int readTwidInfo(CKdvMetaArrayPos *position, SKdvWayInfo *info)
{
    if (!position->isAtStart() && !position->isAtEnd()) {
        SKdvTwidInfo twidInfo;
        unsigned twid = position->twid();
        if (secondAttribute(twid & ~0x8001, twid & 1, &twidInfo)) {
            kdvTrace(&traceKdvState, s_noAttributes, twid);
            clearWayInfo(info);
            return -1;
        }
        buildWayInfo(info, &twidInfo.m_attributes);
        return 0;
    }
    clearWayInfo(info);
    return 0;
}

int turnCost(int layer, int traffic, int from, int to)
{
    if (isEither(from < 0, to < 0))
        return 0;
    int isSplit = 0;
    if (traffic > 1)
        isSplit = 1;
    int angle = headingDifference(to, from);
    int cost = scaleTurn(angle < 0 ? -angle : angle, layer);
    if (isSplit)
        cost /= 4;
    return toDuration(cost);
}

void mergeWayInfo(int mode, SKdvWayInfo *info, const SKdvWayInfo *other)
{
    info->m_length += other->m_length;
    info->m_duration += other->m_duration;
    info->m_turnCost += other->m_turnCost;
    if (mode) {
        info->m_turnCost += turnCost(other->m_last.m_class & 7, other->m_last.m_traffic >> 9 & 3,
                                     other->m_last.m_heading, info->m_first.m_heading);
        info->m_distance += linkDistance(&other->m_last, &info->m_first);
        info->m_first = other->m_first;
    } else {
        info->m_turnCost += turnCost(info->m_last.m_class & 7, info->m_last.m_traffic >> 9 & 3,
                                     info->m_last.m_heading, other->m_first.m_heading);
        info->m_distance += linkDistance(&info->m_last, &other->m_first);
        info->m_last = other->m_last;
    }
    info->m_motorwayCount += other->m_motorwayCount;
    info->m_kind10Count += other->m_kind10Count;
    info->m_oneWayCount += other->m_oneWayCount;
    info->m_timeWarningCount += other->m_timeWarningCount;
    info->m_timeBlockedCount += other->m_timeBlockedCount;
    info->m_kind9Count += other->m_kind9Count;
    info->m_viaDfCount += other->m_viaDfCount;
    info->m_viaScCount += other->m_viaScCount;
    info->m_kind27Count += other->m_kind27Count;
    info->m_kind16Count += other->m_kind16Count;
    info->m_class18Count += other->m_class18Count;
    info->m_rampCount += other->m_rampCount;
    info->m_count += other->m_count;
    info->m_class26Count += other->m_class26Count;
    info->m_motorwayLength += other->m_motorwayLength;
    info->m_kind10Length += other->m_kind10Length;
    info->m_oneWayLength += other->m_oneWayLength;
    info->m_timeWarningLength += other->m_timeWarningLength;
    info->m_timeBlockedLength += other->m_timeBlockedLength;
    info->m_kind9Length += other->m_kind9Length;
    info->m_viaDfLength += other->m_viaDfLength;
    info->m_viaScLength += other->m_viaScLength;
    info->m_kind27Length += other->m_kind27Length;
    info->m_kind16Length += other->m_kind16Length;
    info->m_class18Length += other->m_class18Length;
    info->m_rampLength += other->m_rampLength;
    info->m_class26Length += other->m_class26Length;
}

void subtractWayInfo(int mode, SKdvWayInfo *info, const SKdvWayInfo *other, const SKdvWayInfo *neighbor)
{
    info->m_length -= other->m_length;
    info->m_duration -= other->m_duration;
    int cost = info->m_turnCost - turnCost(other->m_last.m_class & 7, other->m_last.m_traffic >> 9 & 3,
                                           other->m_last.m_heading, neighbor->m_first.m_heading);
    info->m_turnCost = cost;
    int distance = info->m_distance - linkDistance(&other->m_last, &neighbor->m_first);
    info->m_distance = distance;
    if (mode) {
        info->m_turnCost = cost - other->m_turnCost;
        info->m_distance = distance - other->m_distance;
        info->m_first = neighbor->m_first;
    } else {
        info->m_turnCost = cost - neighbor->m_turnCost;
        info->m_distance = distance - neighbor->m_distance;
        info->m_last = other->m_last;
    }
    subtractCounts(info, other);
    subtractLengths(info, other);
}
