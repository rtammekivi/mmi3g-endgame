/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin-memset -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc __divdi3_i4=0x0804ab70 __sdivsi3_i4=0x08048e3c */
#include "kdvWay.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

void setWayFlags(SKdvWayFlags *flags, const SKdvWayInfo *info)
{
    flags->m_isValid = 1;
    flags->m_hasMotorway = info->m_motorwayCount != 0;
    flags->m_hasKind10 = info->m_kind10Count != 0;
    flags->m_hasOneWay = info->m_oneWayCount != 0;
    flags->m_hasTimeWarning = info->m_timeWarningCount != 0;
    flags->m_hasTimeBlocked = info->m_timeBlockedCount != 0;
    flags->m_hasKind9 = info->m_kind9Count != 0;
    flags->m_hasViaDf = info->m_viaDfCount != 0;
    flags->m_hasViaSc = info->m_viaScCount != 0;
    flags->m_hasKind27 = info->m_kind27Count != 0;
    flags->m_hasKind16 = info->m_kind16Count != 0;
    flags->m_hasClass18 = info->m_class18Count != 0;
    flags->m_hasRamp = info->m_rampCount != 0;
    flags->m_hasClass26 = info->m_class26Count != 0;
}

SKdvWayFlags wayPosFlags(SKdvWayPos *pos, int (*check)(SKdvWayPos *pos))
{
    SKdvWayFlags flags;
    memset(&flags, 0, sizeof(flags));
    flags.m_isValid = 0;
    if (check(pos))
        return flags;
    setWayFlags(&flags, &pos->m_way->m_info);
    return flags;
}

int readWayInfo(const SKdvWay *way, SKdvWayInfo *info)
{
    if (info) {
        if (way && way->m_journey == currentJourney() && way->m_state == WAY_VALID) {
            *info = way->m_info;
            return 0;
        }
        memset(info, 0, sizeof(*info));
    }
    return -1;
}

static inline int difference(int count, int other)
{
    int result = count - other;
    return result >= 0 ? result : 0;
}

void subtractCounts(SKdvWayInfo *info, const SKdvWayInfo *other)
{
    info->m_count = difference(info->m_count, other->m_count);
    info->m_motorwayCount = difference(info->m_motorwayCount, other->m_motorwayCount);
    info->m_kind10Count = difference(info->m_kind10Count, other->m_kind10Count);
    info->m_oneWayCount = difference(info->m_oneWayCount, other->m_oneWayCount);
    info->m_timeWarningCount = difference(info->m_timeWarningCount, other->m_timeWarningCount);
    info->m_timeBlockedCount = difference(info->m_timeBlockedCount, other->m_timeBlockedCount);
    info->m_kind9Count = difference(info->m_kind9Count, other->m_kind9Count);
    info->m_viaScCount = difference(info->m_viaScCount, other->m_viaScCount);
    info->m_kind27Count = difference(info->m_kind27Count, other->m_kind27Count);
    info->m_kind16Count = difference(info->m_kind16Count, other->m_kind16Count);
    info->m_class18Count = difference(info->m_class18Count, other->m_class18Count);
    info->m_rampCount = difference(info->m_rampCount, other->m_rampCount);
    info->m_class26Count = difference(info->m_class26Count, other->m_class26Count);
}

void subtractLengths(SKdvWayInfo *info, const SKdvWayInfo *other)
{
    info->m_motorwayLength -= other->m_motorwayLength;
    info->m_kind10Length -= other->m_kind10Length;
    info->m_oneWayLength -= other->m_oneWayLength;
    info->m_timeWarningLength -= other->m_timeWarningLength;
    info->m_timeBlockedLength -= other->m_timeBlockedLength;
    info->m_kind9Length -= other->m_kind9Length;
    info->m_viaDfLength -= other->m_viaDfLength;
    info->m_viaScLength -= other->m_viaScLength;
    info->m_kind27Length -= other->m_kind27Length;
    info->m_kind16Length -= other->m_kind16Length;
    info->m_class18Length -= other->m_class18Length;
    info->m_rampLength -= other->m_rampLength;
    info->m_class26Length -= other->m_class26Length;
}

SKdvWayFlags wayFlags(const SKdvWay *way)
{
    SKdvWayFlags flags;
    memset(&flags, 0, sizeof(flags));
    flags.m_isValid = 0;
    if (!way)
        return flags;
    if (way->m_journey != currentJourney())
        return flags;
    if (way->m_state != WAY_VALID)
        return flags;
    setWayFlags(&flags, &way->m_info);
    return flags;
}
