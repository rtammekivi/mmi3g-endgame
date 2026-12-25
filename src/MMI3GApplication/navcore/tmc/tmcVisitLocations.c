/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc __sdivsi3_i4=0x08048e3c */
#include "tmcData.h"
#include "tmcLocations.h"
#include "tmcScoutJobs.h"

extern char s_usesRamps __asm__("d_0987498a");
extern char s_isActive __asm__("d_0987498b");

void *memset(void *data, int value, unsigned size);

enum {
    MAX_LOCATIONS = 32,
    TYPE_JUNCTION = 37,
    SCALE = 1024
};

enum {
    VISIT_WEIGHT = 1,
    VISIT_ENDS = 2
};

enum {
    REPORT_ALL = 1,
    REPORT_FIRST = 2,
    REPORT_ENTRY = 4,
    REPORT_EXIT = 8
};

typedef struct TmcLocationCode {
    unsigned m_location : 16;
    unsigned m_kind : 3;
    unsigned m_reserved19 : 1;
    unsigned m_countryCode : 4;
    unsigned m_tableNumber : 6;
    unsigned m_reserved30 : 1;
    unsigned m_isArea : 1;
} TmcLocationCode;

typedef int (*TmcLocationVisitor)(void *data, TmcLocationCode code, int handle, unsigned quantifier, int weight,
                                   int distance, unsigned pass);

void tmcVisitLocations(const TmcScoutJob *job, unsigned mode, TmcLocationVisitor visitor, void *data, unsigned *length)
    __asm__("FUN_0824b684");

#define hasDuration(job) (((job)->m_argument & 0xf8000000) != 0)

static __inline__ int hasFlag(const unsigned flags, const unsigned flag)
{
    return (flags & flag) != 0;
}

static __inline__ unsigned directionOf(const TmcScoutJob *const job)
{
    const unsigned direction = job->m_diversion;
    return direction;
}

static __inline__ int lacksFlag(const unsigned flags, const unsigned flag)
{
    return (flags & flag) == 0;
}

static __inline__ int contains(const unsigned mask, const unsigned classes)
{
    return mask & classes;
}

static __inline__ unsigned reportOf(unsigned flags, const unsigned mode)
{
    if (hasFlag(mode, VISIT_ENDS) && hasFlag(flags, REPORT_FIRST)) {
        flags &= ~REPORT_FIRST;
        flags |= REPORT_ALL;
    }
    return flags;
}

static __inline__ int isLocalClass(const unsigned eventClass)
{
    if (eventClass <= 18) {
        const unsigned mask = 1 << eventClass;
        if (contains(mask, 0x71fdf))
            return 1;
        if (contains(mask, 0x6000))
            return 1;
    }
    return 0;
}

static __inline__ int isWholeRoad(const TmcScoutJob *const job)
{
    unsigned i;
    for (i = 0; i <= job->m_lastEvent; i++) {
        if (job->m_events[i].m_length)
            return 0;
        if (isLocalClass(job->m_events[i].m_kind))
            return 0;
    }
    return 1;
}

static __inline__ void initCode(TmcLocationCode *const code, const TmcScoutJob *const job)
{
    memset(code, 0, sizeof(*code));
    code->m_tableNumber = job->m_tableNumber;
    code->m_countryCode = job->m_countryCode;
}

void tmcVisitLocations(const TmcScoutJob *job, unsigned mode, TmcLocationVisitor visitor, void *data, unsigned *length)
{
    TmcLocation place;
    unsigned short locations[MAX_LOCATIONS];
    int lengths[5];
    int distances[MAX_LOCATIONS];
    int isRamp[MAX_LOCATIONS];
    TmcLocation other;
    TmcLocationCode code;
    unsigned start;
    unsigned location;
    unsigned end;
    int rest;
    int rampLength;
    int scale;
    int total;
    int isLastRamp;
    int rampKind;
    int isLast;
    unsigned isPositive;
    unsigned first;
    int open;
    unsigned pass;
    unsigned quantifier;
    int isAll;
    const int handle = job->m_handle;
    int remaining;
    int state;
    unsigned count;
    unsigned i;
    unsigned event;
    unsigned index;
    int weight;
    int delays;
    int closures;
    int known;
    int isWhole;
    int isBlocked;
    unsigned flags;
    int sum;
    if (!visitor)
        return;
    start = job->m_location;
    isPositive = directionOf(job);
    isLast = 0;
    if (length)
        *length = 0;
    rampKind = 0;
    rampLength = 0;
    if (s_usesRamps && tmcClassPace(8) > 0) {
        for (i = 0; rampKind >= 0 && i <= job->m_lastEvent; i++) {
            switch (job->m_events[i].m_kind) {
            case 8:
                rampKind = -1;
                break;
            case 16:
            case 17:
            case 18:
                rampKind = 1;
                break;
            }
        }
    }
    quantifier = 0;
    for (i = 0; i <= job->m_lastEvent; i++) {
        if (job->m_events[i].m_quantifier && (!quantifier || quantifier > job->m_events[i].m_quantifier))
            quantifier = job->m_events[i].m_quantifier;
    }
    for (pass = 0; pass <= job->m_urgent; pass++) {
        memset(locations, 0, sizeof(locations));
        count = 0;
        location = start;
        total = 0;
        remaining = job->m_duration;
        state = remaining == 0;
        if (remaining <= 0)
            remaining = 1;
        while (--remaining >= 0) {
            if (tmcReadLocation(job->m_countryCode, job->m_tableNumber, location, &place)) {
                isLast = 1;
                break;
            }
            if (count == 0 && tmcIsRoad(place.m_type)) {
                initCode(&code, job);
                code.m_location = place.m_code;
                code.m_isArea = 1;
                visitor(data, code, handle, 0, 0, 0, 0);
                break;
            }
            if (state) {
                state = 0;
                if (!hasDuration(job) && place.m_type == TYPE_JUNCTION && isWholeRoad(job)
                    && !tmcReadLocation(job->m_countryCode, job->m_tableNumber, job->m_location, &other)
                    && other.m_type == TYPE_JUNCTION)
                    state = 2;
            }
            locations[count] = location;
            isRamp[count] = tmcIsRampClass(place.m_type);
            if (isPositive) {
                distances[count] = place.m_nextDistance;
                total += place.m_nextDistance;
                location = place.m_next;
            } else {
                distances[count] = place.m_previousDistance;
                total += place.m_previousDistance;
                location = place.m_previous;
            }
            count++;
        }
        if (!count)
            return;
        if (length && total > 0) {
            if (*length < total)
                *length = total;
        }
        end = locations[count - 1];
        isLastRamp = isRamp[count - 1];
        if (hasDuration(job) && !tmcReadLocation(job->m_countryCode, job->m_tableNumber, location, &place)) {
            end = location;
            isLastRamp = tmcIsRampClass(place.m_type);
        }
        weight = 1;
        first = 0;
        isAll = 1;
        delays = 0;
        closures = 0;
        known = 0;
        isWhole = state == 2;
        flags = 0;
        isBlocked = 0;
        for (event = 0; isWhole && event <= job->m_lastEvent; event++)
            if (job->m_events[event].m_length)
                isWhole = 0;
        for (event = 0; event <= job->m_lastEvent; event++) {
            switch (job->m_events[event].m_kind) {
            case 1:
            case 2:
            case 3:
            case 4:
                delays++;
                known++;
                break;
            case 8:
                if (s_usesRamps) {
                    delays++;
                    known++;
                }
                break;
            case 16:
            case 17:
            case 18:
                delays++;
                known++;
                break;
            case 7:
                flags |= REPORT_FIRST;
                break;
            case 9:
            case 10:
            case 11:
            case 12:
                flags |= REPORT_FIRST;
                delays++;
                known++;
                break;
            case 5:
                closures++;
                if (isWhole)
                    isBlocked = 1;
                else
                    known++;
                break;
            case 6:
                closures++;
                known++;
                break;
            case 13:
                flags |= REPORT_ENTRY;
                break;
            case 14:
                flags |= REPORT_EXIT;
                break;
            case 15:
                flags |= REPORT_ENTRY | REPORT_EXIT;
                break;
            }
        }
        if (s_isActive && job->m_spoken && closures == 0 && (known || hasDuration(job)))
            flags |= REPORT_ALL;
        else if (closures && delays && hasDuration(job))
            flags |= REPORT_FIRST;
        else if (closures && (known || hasDuration(job)))
            flags |= REPORT_ALL;
        else if (closures && isBlocked)
            flags |= REPORT_ENTRY | REPORT_EXIT;
        flags = reportOf(flags, mode);
        if (hasFlag(flags, REPORT_ENTRY)) {
            initCode(&code, job);
            code.m_location = locations[0];
            code.m_kind = isPositive ? 0 : 6;
            visitor(data, code, handle, 0, -1, 0, pass);
            if (count <= 1)
                weight = 0;
        }
        if (hasFlag(flags, REPORT_EXIT)) {
            initCode(&code, job);
            code.m_location = locations[0];
            code.m_kind = isPositive ? 5 : 7;
            visitor(data, code, handle, 0, -1, 0, pass);
            if (count <= 1)
                weight = 0;
        }
        if (hasFlag(flags, REPORT_ALL)) {
            initCode(&code, job);
            for (index = 0; index < count; index++) {
                const int isSkipped = isRamp[index] && lacksFlag(mode, VISIT_ENDS);
                code.m_location = locations[index];
                if (!isSkipped) {
                    code.m_kind = isPositive ? 1 : 2;
                    visitor(data, code, handle, 0, -1, 0, pass);
                }
                if (isSkipped || hasDuration(job)) {
                    code.m_kind = isPositive ? 3 : 4;
                    visitor(data, code, handle, 0, -1, 0, pass);
                }
            }
            if (locations[count - 1] != end && (!isLastRamp || hasFlag(mode, VISIT_ENDS))) {
                code.m_location = end;
                code.m_kind = isPositive ? 1 : 2;
                visitor(data, code, handle, 0, -1, 0, pass);
            }
        } else {
            if (hasFlag(flags, REPORT_FIRST)) {
                const int isSkipped = isRamp[0] && lacksFlag(mode, VISIT_ENDS);
                initCode(&code, job);
                code.m_location = locations[0];
                if (!isSkipped) {
                    code.m_kind = isPositive ? 1 : 2;
                    visitor(data, code, handle, 0, -1, 0, pass);
                }
                if (isSkipped || hasDuration(job)) {
                    code.m_kind = isPositive ? 3 : 4;
                    visitor(data, code, handle, 0, -1, 0, pass);
                }
                if (count <= 1)
                    weight = 0;
                first = 1;
            }
            if (hasFlag(mode, VISIT_WEIGHT)) {
                if (total <= 0)
                    goto next;
                sum = 0;
                open = 0;
                for (i = 0; i <= job->m_lastEvent; i++) {
                    lengths[i] = 0;
                    if (tmcClassPace(job->m_events[i].m_kind) > 0) {
                        if (job->m_events[i].m_length) {
                            sum += job->m_events[i].m_length;
                            lengths[i] = job->m_events[i].m_length;
                        } else {
                            if (hasDuration(job))
                                open++;
                        }
                    }
                }
                if (s_usesRamps && rampKind == 1)
                    open++;
                scale = SCALE;
                if (total > sum && open && ((s_usesRamps && rampKind > 0) || hasDuration(job))) {
                    rest = total - sum;
                    if (hasDuration(job)) {
                        for (i = 0; i <= job->m_lastEvent; i++) {
                            if (tmcClassPace(job->m_events[i].m_kind) > 0 && !job->m_events[i].m_length) {
                                lengths[i] = rest / open;
                                sum += lengths[i];
                            }
                        }
                    }
                    if (s_usesRamps && rampKind == 1) {
                        rampLength = rest / open;
                        sum += rampLength;
                    }
                } else {
                    open = 0;
                    if (sum > total)
                        scale = total * SCALE / sum;
                }
                if (quantifier) {
                    weight = SCALE;
                    if (sum > 0 && sum < total)
                        weight = (total * SCALE + total / 2 - 1) / sum;
                } else {
                    int covered = 0;
                    int excess = 0;
                    int left;
                    int share;
                    for (i = 0; i <= job->m_lastEvent; i++) {
                        share = scale * lengths[i] / total;
                        excess += tmcClassPace(job->m_events[i].m_kind) * share / SCALE;
                        covered += share;
                    }
                    if (s_usesRamps && rampKind == 1) {
                        share = scale * rampLength / total;
                        excess += tmcClassPace(8) * share / SCALE;
                        covered += share;
                    }
                    left = 0;
                    if (scale == SCALE && open == 0)
                        left = scale - covered;
                    weight = excess + left - SCALE;
                }
            } else {
                isAll = 0;
                if (job->m_xUrgent || count > 1 || (locations[count - 1] != end && hasFlag(mode, VISIT_ENDS)))
                    isAll = 1;
            }
            if (weight > 0) {
                initCode(&code, job);
                for (index = first; index < count; index++) {
                    code.m_location = locations[index];
                    if (isAll) {
                        code.m_kind = isPositive ? 3 : 4;
                        visitor(data, code, handle, quantifier, weight, distances[index], pass);
                    }
                    if (hasFlag(mode, VISIT_ENDS)) {
                        code.m_kind = isPositive ? 1 : 2;
                        visitor(data, code, handle, quantifier, weight, 0, pass);
                    }
                }
                if (locations[count - 1] != end && hasFlag(mode, VISIT_ENDS)) {
                    code.m_location = end;
                    code.m_kind = isPositive ? 1 : 2;
                    visitor(data, code, handle, quantifier, weight, 0, pass);
                }
            }
        }
    next:
        if (isLast)
            return;
        start = end;
        isPositive = !isPositive;
    }
}
