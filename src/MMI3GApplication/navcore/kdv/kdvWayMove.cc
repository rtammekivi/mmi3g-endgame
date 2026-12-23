/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin-memset -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc _ZN16CKdvMetaArrayPosC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderP16SKdvMetaArrayPos=0x08ed69a6 _ZN16CKdvMetaArrayPosD1Ev=0x08ed6994 _ZN13CKdvMetaArrayC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeader=0x08ed7124 _ZN13CKdvMetaArrayC1EP16CKdvSubArrayPoolPK19SKdvMetaArrayHeader=0x08ed713a _ZN13CKdvMetaArrayD1Ev=0x08ed7150 _ZN21CKdvMetaArrayIteratorC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderi=0x08ed743c */
#include "kdvWay.h"
#include "kdvTrace.h"

enum { WAY_COUNT = 40, CACHE_FORWARD = 0, CACHE_BACK = 1 };

struct SKdvFactors {
    short m_drive;
    short m_turn;
    short m_start;
    short m_traffic;
};

extern const char s_isAtStart[] __asm__("s_0989f9a4");
extern const char s_isAtEnd[] __asm__("s_0989f994");
extern const char s_updateFailed[] __asm__("s_0989f980");
extern const char s_notValid[] __asm__("s_0989f9b4");
extern const char s_trafficDelay[] __asm__("s_0989f974");

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

void readFactors(SKdvFactors *factors) __asm__("FUN_08e84dac");
int applyFactor(int value, short factor) __asm__("FUN_08ecd588");
int trafficDelay(SKdvWayPos *pos) __asm__("FUN_0824d4c8");
int hasTime(const char *time) __asm__("FUN_08e84250");
int readTime(const char *time) __asm__("FUN_08e8436c");
void writeTime(char *time, int seconds) __asm__("FUN_08e84340");
int wayDuration(SKdvWayPos *pos) __asm__("FUN_08ecf7fc");
int updateFullCache(SKdvWayPos *pos) __asm__("FUN_08ecf93c");
void toWayStart(SKdvWayPos *pos) __asm__("FUN_08ecd44c");
int moveBy(SKdvWayPos *pos, int distance) __asm__("FUN_08ecfcac");
void toWayEnd(SKdvWayPos *pos) __asm__("FUN_08ecd430");
int moveBackBy(SKdvWayPos *pos, int distance) __asm__("FUN_08ecfd30");
unsigned wayNumber(int number) __asm__("FUN_08ecfdb4");
int addDuration(char *time, SKdvWayPos *pos) __asm__("FUN_08ecf814");

int stepCache(CKdvMetaArrayPos *target, SKdvWayPos *pos, CKdvMetaArrayPos *position, int direction)
{
    if (direction == CACHE_FORWARD) {
        SKdvWayInfo info = pos->m_infos[0];
        position->advance();
        int result = readTwidInfo(position, &pos->m_infos[0]);
        if (result)
            return result;
        subtractWayInfo(1, &pos->m_infos[1], &info, &pos->m_infos[0]);
    } else if (direction == CACHE_BACK) {
        position->stepBack();
        int result = readTwidInfo(position, &pos->m_infos[0]);
        if (result)
            return result;
        mergeWayInfo(1, &pos->m_infos[1], &pos->m_infos[0]);
    }
    pos->m_cachedOffset = NOT_FOUND;
    return 0;
}

int updateWayCache(SKdvWayPos *pos, SKdvCheck check)
{
    int result = check(pos);
    if (result)
        return result;
    CKdvMetaArrayPos position(subArrayPool(), &pos->m_way->m_twids, &pos->m_position);
    return updateCache(&position, pos);
}

SKdvWayFlags remainingFlags(SKdvWayPos *pos, SKdvCheck check)
{
    SKdvWayFlags flags;
    memset(&flags, 0, sizeof(flags));
    flags.m_isValid = 0;
    if (updateWayCache(pos, check))
        return flags;
    flags.m_isValid = 1;
    flags.m_hasMotorway = pos->m_infos[2].m_motorwayCount > pos->m_infos[3].m_motorwayCount;
    flags.m_hasKind10 = pos->m_infos[2].m_kind10Count > pos->m_infos[3].m_kind10Count;
    flags.m_hasOneWay = pos->m_infos[2].m_oneWayCount > pos->m_infos[3].m_oneWayCount;
    flags.m_hasTimeWarning = pos->m_infos[2].m_timeWarningCount > pos->m_infos[3].m_timeWarningCount;
    flags.m_hasTimeBlocked = pos->m_infos[2].m_timeBlockedCount > pos->m_infos[3].m_timeBlockedCount;
    flags.m_hasKind9 = pos->m_infos[2].m_kind9Count > pos->m_infos[3].m_kind9Count;
    flags.m_hasViaDf = pos->m_infos[2].m_viaDfCount > pos->m_infos[3].m_viaDfCount;
    flags.m_hasViaSc = pos->m_infos[2].m_viaScCount > pos->m_infos[3].m_viaScCount;
    flags.m_hasKind27 = pos->m_infos[2].m_kind27Count > pos->m_infos[3].m_kind27Count;
    flags.m_hasKind16 = pos->m_infos[2].m_kind16Count > pos->m_infos[3].m_kind16Count;
    flags.m_hasClass18 = pos->m_infos[2].m_class18Count > pos->m_infos[3].m_class18Count;
    flags.m_hasRamp = pos->m_infos[2].m_rampCount > pos->m_infos[3].m_rampCount;
    flags.m_hasClass26 = pos->m_infos[2].m_class26Count > pos->m_infos[3].m_class26Count;
    return flags;
}

int durationOf(SKdvWayPos *pos, unsigned parts, SKdvCheck check)
{
    SKdvFactors buffer;
    const SKdvFactors *factors = 0;
    if (parts >> 5 & 1) {
        factors = &buffer;
        readFactors(&buffer);
    }
    int total = 0;
    int value;
    if (updateWayCache(pos, check)) {
        if (pos && pos->m_isValid) {
            if (parts >> 4 & 1) {
                value = pos->m_remainingDuration;
                if (factors)
                    total += applyFactor(value, factors->m_start);
                else
                    total += value;
            }
            if (parts >> 1 & 1) {
                value = pos->m_startDuration;
                if (factors)
                    total += applyFactor(value, factors->m_start);
                else
                    total += value;
            }
            return total;
        }
        return -1;
    }
    if (parts >> 4 & 1) {
        value = pos->m_remainingDuration;
        if (factors)
            total += applyFactor(value, factors->m_start);
        else
            total += value;
    }
    if (parts >> 1 & 1) {
        value = pos->m_startDuration;
        if (factors)
            total += applyFactor(value, factors->m_start);
        else
            total += value;
    }
    if (pos->m_infos[2].m_length >= pos->m_infos[3].m_length) {
        if (parts & 1) {
            value = pos->m_infos[2].m_duration - pos->m_infos[3].m_duration;
            if (factors)
                total += applyFactor(value, factors->m_drive);
            else
                total += value;
        }
        if (parts >> 3 & 1) {
            value = pos->m_infos[2].m_turnCost + pos->m_infos[2].m_distance - pos->m_infos[3].m_turnCost -
                    pos->m_infos[3].m_distance;
            if (factors)
                total += applyFactor(value, factors->m_turn);
            else
                total += value;
        }
        if (parts >> 2 & 1) {
            value = trafficDelay(pos);
            kdvTrace(&traceKdv, s_trafficDelay, value);
            if (value > 0) {
                if (factors)
                    total += applyFactor(value, factors->m_traffic);
                else
                    total += value;
            } else if (!total & (value < 0))
                return -1;
        }
    }
    return total;
}

int addDuration(char *time, SKdvWayPos *pos)
{
    if (hasTime(time) < 0)
        return -1;
    int seconds = readTime(time);
    if (seconds < 0)
        return -2;
    int duration = wayDuration(pos);
    if (duration < 0)
        return -3;
    writeTime(time, seconds + duration / 1000);
    return 0;
}

int distanceOf(SKdvWayPos *pos, SKdvCheck check)
{
    if (updateWayCache(pos, check)) {
        if (pos && pos->m_isValid)
            return pos->m_remaining + pos->m_start;
        return -1;
    }
    return pos->m_infos[2].m_length - pos->m_infos[3].m_length + pos->m_remaining + pos->m_start;
}

int travelledLength(SKdvWayPos *pos)
{
    if (updateFullCache(pos))
        return -1;
    return pos->m_infos[1].m_length;
}

int remainingLength(SKdvWayPos *pos)
{
    if (updateFullCache(pos))
        return -1;
    return pos->m_infos[2].m_length - pos->m_infos[3].m_length;
}

int moveWayPos(SKdvWayPos *pos, int distance)
{
    int result = updateWayPos(pos);
    if (result) {
        kdvTrace(&traceKdvWay, s_notValid);
        return result;
    }
    CKdvMetaArrayPos position(subArrayPool(), &pos->m_way->m_twids, &pos->m_position);
    return movePosition(&position, pos, distance);
}

int moveFromEnd(SKdvWayPos *pos, int distance, SKdvCheck check)
{
    int result = check(pos);
    if (result) {
        kdvTrace(&traceKdvWay, s_notValid);
        return result;
    }
    CKdvMetaArrayPos position(subArrayPool(), &pos->m_way->m_twids, &pos->m_position);
    setPosition(&position, pos, pos->m_way->m_info.m_count);
    if (distance < 0)
        distance = 0;
    return movePosition(&position, pos, -distance);
}

int setEndDistance(SKdvWayPos *pos, int distance)
{
    SKdvWayPos copy = *pos;
    toWayStart(&copy);
    int result = moveBy(&copy, distance);
    if (result)
        return result;
    pos->m_infos[3] = copy.m_infos[2];
    return 0;
}

int setEndPosition(SKdvWayPos *pos, int distance)
{
    SKdvWayPos copy = *pos;
    toWayEnd(&copy);
    int result = moveBackBy(&copy, distance);
    if (result)
        return result;
    pos->m_infos[3] = copy.m_infos[2];
    return 0;
}

SKdvWay *wayOf(int number)
{
    SKdvData *data = kdvData();
    number = wayNumber(number);
    if ((unsigned)number >= WAY_COUNT)
        return 0;
    return &data->m_ways[number];
}

int movePosition(CKdvMetaArrayPos *position, SKdvWayPos *pos, int distance)
{
    int result;
    int step;
    if (distance >= 0)
        step = 1;
    else {
        distance = -distance;
        step = -1;
    }
    while (1) {
        int error = updateCache(position, pos);
        if (error) {
            kdvTrace(&traceKdvWay, s_updateFailed);
            result = error;
            goto failed;
        }
        if (distance <= 0)
            break;
        if (step > 0) {
            if (pos->m_offset > distance) {
                pos->m_offset -= distance;
                break;
            }
            if (pos->m_offset > 0)
                distance -= pos->m_offset;
            else if (pos->m_infos[0].m_length < distance)
                distance -= pos->m_infos[0].m_length;
            else {
                pos->m_offset = pos->m_infos[0].m_length - distance;
                break;
            }
        } else {
            int length = pos->m_infos[0].m_length;
            if (pos->m_offset >= 0) {
                int rest = length - pos->m_offset;
                if (rest > distance) {
                    pos->m_offset += distance;
                    break;
                }
                distance -= rest;
            } else if (length <= distance)
                distance -= length;
            else {
                pos->m_offset = distance;
                break;
            }
        }
        if (step > 0 && position->m_position->m_position == position->m_header->m_count && position->isAfterLast()) {
            kdvTrace(&traceKdvWay, s_isAtEnd);
            result = -1;
            goto failed;
        }
        if (step < 0 && position->m_position->m_position == -1 && position->isBeforeFirst()) {
            kdvTrace(&traceKdvWay, s_isAtStart);
            result = -1;
            goto failed;
        }
        setPosition(position, pos, pos->m_position.m_position + step);
    }
    result = updateCache(position, pos);
failed:
    return result;
}
