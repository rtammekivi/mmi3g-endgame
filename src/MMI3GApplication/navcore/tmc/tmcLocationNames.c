/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/navcore/tmc */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc */
#include "tmcData.h"
#include "tmcLocations.h"

enum { TMC_LOCATION_SILENT = 0xfffd, TMC_LOCATION_ALL = 0xfffe };
enum { TMC_CLASS_POINT = 1, TMC_CLASS_LINE, TMC_CLASS_AREA };
enum { TMC_RANK_WEAK = 2 };
enum { TMC_BITS_DIRECTION = 2, TMC_BITS_EXTENT = 0xf80000 };

enum {
    TMC_POINT_SECOND = 1,
    TMC_POINT_JUNCTION = 2,
    TMC_POINT_SECOND_JUNCTION = 4
};

extern TmcTraceChannel s_tmcTrace __asm__("d_09c90980");
extern const char s_impossiblePoint[] __asm__("s_09427efc");

void *memcpy(void *to, const void *from, unsigned size);
void *memset(void *to, int value, unsigned size);
int tmcReadLocationName(unsigned country, unsigned table, unsigned location, TmcLocationName *name, int mode)
    __asm__("FUN_0824dab8");
int tmcLocationRank(const TmcLocationName *name) __asm__("FUN_0824db38");
void tmcMarkSecondName(TmcLocationName *names, unsigned count) __asm__("FUN_0824dc28");
void tmcMergeLines(TmcLocationName *left, unsigned leftCount, TmcLocationName *right, unsigned rightCount, int second)
    __asm__("FUN_0824dc70");
void tmcRemoveRepeatedNames(TmcLocationName *names, unsigned count, unsigned options) __asm__("FUN_0824dd34");
void tmcFollowLine(TmcLocationName *name) __asm__("FUN_0824de2c");
int tmcReadLine(unsigned country, unsigned table, unsigned location, TmcLocationName *name, int mode)
    __asm__("FUN_0824dee8");
unsigned tmcReadLines(unsigned country, unsigned table, TmcLocationName *names, unsigned capacity, unsigned *count)
    __asm__("FUN_0824df3c");
int tmcPointDirection(const TmcLocationName *name) __asm__("FUN_0824e02c");
void tmcHideJunctions(TmcLocationName *names, unsigned count) __asm__("FUN_0824e0dc");
unsigned tmcDetailNames(const TmcMessage *message, TmcLocationName *names, unsigned capacity, const TmcLocationName *const first,
                        TmcLocationName *second, unsigned options) __asm__("FUN_0824e11c");

static __inline__ int areBoth(const int first, const int second)
{
    return (first != 0) & (second != 0);
}

static __inline__ int areBothSet(const void *first, const void *second)
{
    return (first != 0) & (second != 0);
}

static __inline__ unsigned junctionNames(const TmcMessage *message, TmcLocationName *names, unsigned capacity,
                                         const TmcLocationName *const first)
{
    unsigned count = 1;
    unsigned location;
    memcpy(names, first, sizeof(*names));
    if (names->m_previous) {
        TmcLocationName line;
        if (!tmcReadLocationName(message->m_countryCode, message->m_tableNumber, names->m_previous, &line, 0)) {
            line.m_name = 0;
            line.m_secondName = 0;
            if (names->m_reserved20) {
                line.m_reserved20 = names->m_reserved20;
                names->m_reserved20 = 0;
            }
            if (names->m_roadNumber) {
                line.m_roadNumber = names->m_roadNumber;
                names->m_roadNumber = 0;
            }
            if (line.m_roadNumber || line.m_reserved20) {
                if (count >= capacity)
                    return 0;
                memcpy(&names[count++], &line, sizeof(*names));
            }
        }
    }
    location = names->m_next;
    while (location) {
        if (count >= capacity)
            return 0;
        if (tmcReadLocationName(message->m_countryCode, message->m_tableNumber, location, &names[count], 0))
            return 0;
        if (tmcLocationRank(&names[count]) > TMC_RANK_WEAK) {
            count++;
            break;
        }
        location = names[count].m_next;
    }
    tmcMarkSecondName(names, 1);
    return count;
}

static __inline__ unsigned joinedNames(const TmcMessage *message, TmcLocationName *names, unsigned capacity,
                                       const TmcLocationName *const first, const TmcLocationName *const second)
{
    TmcLocationName *line;
    unsigned count = 1;
    unsigned location;
    TmcLocationName *other;
    memcpy(names, first, sizeof(*names));
    if (count >= capacity)
        return 0;
    other = &names[1];
    memcpy(other, second, sizeof(*names));
    count++;
    if (names[0].m_roadNumber == other->m_roadNumber) {
        if (names[0].m_reserved20 && other->m_reserved20) {
            const int road = other->m_reserved20;
            if (names[0].m_reserved20 == other->m_name) {
                other->m_name = road;
                other->m_reserved20 = names[0].m_reserved20;
            } else if (names[0].m_reserved20 == other->m_secondName) {
                other->m_secondName = road;
                other->m_reserved20 = names[0].m_reserved20;
            }
        }
    }
    line = 0;
    if (names->m_previous) {
        if (count >= capacity)
            return 0;
        if (tmcReadLine(message->m_countryCode, message->m_tableNumber, names->m_previous, &names[count], 0)) {
            line = &names[count];
            count++;
        }
    }
    location = names->m_next;
    while (location) {
        int direction;
        if (count >= capacity)
            return 0;
        if (tmcReadLocationName(message->m_countryCode, message->m_tableNumber, location, &names[count], 0))
            return 0;
        location = names[count].m_next;
        direction = tmcPointDirection(&names[count]);
        if (direction > 0) {
            const int rank = tmcLocationRank(&names[count]);
            count++;
            if (rank > TMC_RANK_WEAK)
                break;
        }
        if (!direction)
            break;
    }
    if (line) {
        if (message->m_bits & TMC_BITS_DIRECTION) {
            line->m_name = other->m_reserved20;
            line->m_secondName = names[0].m_reserved20;
        } else {
            line->m_name = names[0].m_reserved20;
            line->m_secondName = other->m_reserved20;
        }
        other->m_reserved20 = 0;
        names[0].m_reserved20 = 0;
        if (line->m_name == line->m_secondName)
            line->m_secondName = 0;
    }
    tmcRemoveRepeatedNames(names, count, 0);
    tmcMarkSecondName(names, 1);
    tmcMarkSecondName(other, 1);
    return count;
}

static __inline__ unsigned junctionPairNames(const TmcMessage *message, TmcLocationName *names, unsigned capacity,
                                             const TmcLocationName *const first, TmcLocationName *const second)
{
    int isFirstRead = 0;
    int isSecondRead = 0;
    int state = -1;
    unsigned from = first->m_next;
    unsigned to = second->m_next;
    TmcLocationName firstNext;
    TmcLocationName secondNext;
    while (areBoth(from, to)) {
        if (!isFirstRead) {
            if (tmcReadLocationName(message->m_countryCode, message->m_tableNumber, from, &firstNext, 1)) {
                state = -1;
                break;
            }
            if (!tmcPointDirection(&firstNext)) {
                state = 0;
                break;
            }
            isFirstRead = 1;
        }
        if (!isSecondRead) {
            if (tmcReadLocationName(message->m_countryCode, message->m_tableNumber, to, &secondNext, 2)) {
                state = -1;
                break;
            }
            if (!tmcPointDirection(&secondNext)) {
                state = 0;
                break;
            }
            isSecondRead = 1;
        }
        if (from == to || from == secondNext.m_next || firstNext.m_next == to) {
            state = 1;
            break;
        }
        if ((short)firstNext.m_type > (short)secondNext.m_type) {
            from = firstNext.m_next;
            isFirstRead = 0;
        } else if ((short)firstNext.m_type < (short)secondNext.m_type) {
            to = secondNext.m_next;
            isSecondRead = 0;
        } else {
            to = secondNext.m_next;
            isSecondRead = 0;
            from = firstNext.m_next;
            isFirstRead = 0;
        }
    }
    if (state == 1)
        return joinedNames(message, names, capacity, first, second);
    if (state == 0)
        return tmcDetailNames(message, names, capacity, first, second, 0x23);
    return 0;
}

static __inline__ unsigned placeNames(const TmcMessage *message, TmcLocationName *names, unsigned capacity,
                                      const TmcLocationName *const first)
{
    const unsigned count = tmcDetailNames(message, names, capacity, first, 0, 0x1c);
    unsigned i;
    for (i = 0; i < count; i++) {
        if (names[i].m_flags == 5)
            names[i].m_flags = 0;
    }
    return count;
}

static __inline__ unsigned junctionDetailNames(const TmcMessage *message, TmcLocationName *names, unsigned capacity,
                                               const TmcLocationName *const first, TmcLocationName *second, unsigned options)
{
    const unsigned count = tmcDetailNames(message, names, capacity, first, second, options);
    tmcHideJunctions(names, count);
    return count;
}

static __inline__ unsigned pointNames(const TmcMessage *message, TmcLocationName *names, unsigned capacity,
                                      const TmcLocationName *const first, TmcLocationName *second)
{
    unsigned count;
    unsigned what = 0;
    if (first->m_reserved14)
        what = TMC_POINT_JUNCTION;
    if (second->m_reserved40) {
        what |= TMC_POINT_SECOND;
        if (second->m_reserved14)
            what |= TMC_POINT_SECOND_JUNCTION;
    }
    switch (what) {
    case 0:
        count = placeNames(message, names, capacity, first);
        break;
    case 1:
        count = tmcDetailNames(message, names, capacity, first, second, 0xc);
        break;
    case 2:
        count = junctionNames(message, names, capacity, first);
        break;
    case 3:
        count = junctionDetailNames(message, names, capacity, first, second, 0x25);
        break;
    case 5:
        count = junctionDetailNames(message, names, capacity, first, second, 0x26);
        break;
    case 7:
        count = junctionPairNames(message, names, capacity, first, second);
        break;
    default:
        tmcTrace(&s_tmcTrace, s_impossiblePoint, what);
        return 0;
    }
    return count;
}

static __inline__ unsigned roadNames(const TmcMessage *message, TmcLocationName *names, unsigned capacity,
                                     TmcLocationName *first, TmcLocationName *second)
{
    unsigned count;
    unsigned firstCount;
    unsigned secondCount;
    int options;
    TmcLocationName *right = second;
    first->m_flags &= ~3;
    tmcFollowLine(first);
    memcpy(names, first, sizeof(*names));
    count = 1;
    if (!tmcReadLines(message->m_countryCode, message->m_tableNumber, names, capacity, &count))
        return 0;
    options = 0;
    firstCount = count;
    secondCount = 0;
    if (second->m_reserved40) {
        if (count >= capacity)
            return 0;
        second->m_flags &= ~3;
        tmcFollowLine(second);
        memcpy(&names[count], second, sizeof(*names));
        right = &names[count];
        secondCount = 1;
        if (!tmcReadLines(message->m_countryCode, message->m_tableNumber, right, capacity - count, &secondCount))
            return 0;
        count += secondCount;
        if (names->m_reserved20 != right->m_reserved20)
            options = 1;
    }
    tmcMergeLines(names, firstCount, right, secondCount, message->m_bits >> 1 & 1);
    tmcRemoveRepeatedNames(names, count, options);
    return count;
}

static __inline__ unsigned lineNames(const TmcMessage *message, TmcLocationName *names, unsigned capacity,
                                     TmcLocationName *first, TmcLocationName *second)
{
    if (!second->m_reserved40) {
        switch ((short)first->m_type) {
        case 0:
        case 1: {
            TmcLocationName *name;
            unsigned lines;
            first->m_flags &= ~3;
            tmcFollowLine(first);
            memcpy(names, first, sizeof(*names));
            name = names;
            lines = 1;
            while (lines < capacity && tmcLocationRank(name) <= TMC_RANK_WEAK && name->m_previous) {
                if (tmcReadLocationName(message->m_countryCode, message->m_tableNumber, name->m_previous, &names[lines], 0))
                    break;
                name = &names[lines];
                lines++;
            }
            tmcRemoveRepeatedNames(names, lines, 1);
            return lines;
        }
        case 2:
            first->m_flags &= ~3;
            tmcFollowLine(first);
            memcpy(names, first, sizeof(*names));
            return 1;
        }
    }
    return roadNames(message, names, capacity, first, second);
}

static __inline__ unsigned areaNames(const TmcMessage *message, TmcLocationName *names, unsigned capacity,
                                     TmcLocationName *first)
{
    unsigned count;
    TmcLocationName *name = first;
    name->m_flags &= ~3;
    memcpy(names, name, sizeof(*names));
    count = 1;
    name = names;
    while (name->m_next && tmcLocationRank(name) <= TMC_RANK_WEAK) {
        if (count >= capacity)
            return 0;
        if (tmcReadLocationName(message->m_countryCode, message->m_tableNumber, name->m_next, &names[count], 0))
            return 0;
        if (tmcLocationRank(&names[count]) > TMC_RANK_WEAK) {
            count++;
            break;
        }
        name = &names[count];
    }
    return count;
}

static __inline__ void markOppositeNames(TmcLocationName *names, int count)
{
    TmcLocationName *second = 0;
    TmcLocationName *first = 0;
    int i;
    for (i = count - 1; i >= 0; i--) {
        if (names[i].m_reserved40) {
            switch (names[i].m_flags & 3) {
            case 2:
                if (second)
                    return;
                second = &names[i];
                break;
            case 1:
                if (first)
                    return;
                first = &names[i];
                break;
            }
        }
    }
    if (areBothSet(second, first) && (short)second->m_class == TMC_CLASS_POINT && (short)first->m_class == TMC_CLASS_POINT
        && *(const int *)&second->m_type == *(const int *)&first->m_type && second->m_roadNumber == first->m_roadNumber
        && second->m_reserved20 == first->m_reserved20 && second->m_name == first->m_name
        && second->m_secondName != first->m_secondName) {
        second->m_flags |= 8;
        first->m_flags |= 8;
    }
}

static __inline__ void hideRepeatedNames(TmcLocationName *names, unsigned count)
{
    unsigned i;
    unsigned j;
    for (i = 0; i < count; i++) {
        if (names[i].m_reserved40) {
            for (j = i + 1; j < count; j++) {
                if (names[j].m_reserved40 && *(const int *)&names[i] == *(const int *)&names[j]) {
                    names[j].m_flags &= ~3;
                    names[i].m_reserved40 = 0;
                    break;
                }
            }
        }
    }
}

static __inline__ void hideRepeatedAreas(TmcLocationName *names, unsigned count)
{
    unsigned i;
    unsigned j;
    for (i = 0; i < count; i++) {
        if (names[i].m_reserved40 && (short)names[i].m_class == TMC_CLASS_AREA) {
            for (j = i + 1; j < count; j++) {
                if (names[j].m_reserved40 && (short)names[j].m_class == TMC_CLASS_AREA && names[i].m_name == names[j].m_name)
                    names[i].m_reserved40 = 0;
            }
        }
    }
}

static __inline__ void hideEmptyNames(TmcLocationName *names, unsigned count)
{
    unsigned i;
    for (i = 0; i < count; i++) {
        if (names[i].m_reserved40 && !names[i].m_roadNumber && !names[i].m_name && !names[i].m_secondName
            && !names[i].m_reserved20)
            names[i].m_reserved40 = 0;
    }
}

static __inline__ unsigned packNames(TmcLocationName *names, unsigned count)
{
    unsigned visible;
    unsigned i;
    visible = 0;
    for (i = 0; i < count; i++) {
        if (names[i].m_reserved40) {
            if (visible != i) {
                memcpy(&names[visible], &names[i], sizeof(*names));
                names[i].m_reserved40 = 0;
            }
            visible++;
        }
    }
    return visible;
}

int tmcLocationNames(const TmcMessage *message, TmcLocationName *names, unsigned capacity)
{
    TmcLocationName first;
    TmcLocationName second;
    unsigned count;
    if (!message)
        return -1;
    if (!names)
        return -1;
    if (!capacity)
        return -1;
    memset(names, 0, capacity * sizeof(*names));
    switch (message->m_location) {
    case TMC_LOCATION_SILENT:
        names->m_reserved40 = 255;
        names->m_country = message->m_countryCode;
        names->m_table = message->m_tableNumber;
        names->m_code = message->m_location;
        return 1;
    case TMC_LOCATION_ALL:
        names->m_reserved40 = 254;
        names->m_country = message->m_countryCode;
        names->m_table = message->m_tableNumber;
        names->m_code = message->m_location;
        return 1;
    }
    if (tmcReadLocationName(message->m_countryCode, message->m_tableNumber, message->m_location, &first, 1))
        return -1;
    if (!first.m_reserved40)
        return -1;
    second.m_reserved40 = 0;
    second.m_class = 0;
    if (message->m_bits & TMC_BITS_EXTENT) {
        int steps = 0;
        int extent;
        memcpy(&second, &first, sizeof(second));
        second.m_flags = 2;
        extent = message->m_bits >> 19 & 31;
        while (areBoth(second.m_reserved40, extent)) {
            unsigned location;
            if (message->m_bits & TMC_BITS_DIRECTION)
                location = second.m_negative;
            else
                location = second.m_positive;
            if (!location)
                break;
            if (tmcReadLocationName(message->m_countryCode, message->m_tableNumber, location, &second, 2))
                return -1;
            extent--;
            steps++;
        }
        if (!steps)
            second.m_reserved40 = 0;
    }
    switch ((short)second.m_class * 8 + (short)first.m_class) {
    case TMC_CLASS_POINT:
    case TMC_CLASS_POINT * 8 + TMC_CLASS_POINT:
        count = pointNames(message, names, capacity, &first, &second);
        break;
    case TMC_CLASS_LINE:
    case TMC_CLASS_LINE * 8 + TMC_CLASS_LINE:
        count = lineNames(message, names, capacity, &first, &second);
        break;
    case TMC_CLASS_AREA:
        count = areaNames(message, names, capacity, &first);
        break;
    default:
        return -1;
    }
    if (!count)
        return 0;
    hideRepeatedNames(names, count);
    hideRepeatedAreas(names, count);
    hideEmptyNames(names, count);
    count = packNames(names, count);
    if (count)
        markOppositeNames(names, count);
    return count;
}
