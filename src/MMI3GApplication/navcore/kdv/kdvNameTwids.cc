/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memset=0x0804b7cc strlen=0x0804cc08 _ZN13CVectorLookupC1EPKciS1_P13SVectorSearch=0x082720ac _ZN13CVectorLookupD1Ev=0x08272068 _ZN10CTwidFlagsC1Ev=0x08ed3792 _ZN10CTwidFlagsC1Ej=0x08ed3894 */
#include "kdvSort.h"

enum { NO_NAME = 0x3ffff, NO_DISTANCE = 0x7fffffff, ANY_SIDE = 0, RIGHT_SIDE = 1, LEFT_SIDE = 2 };
enum { TARGET_STREET = 1, TARGET_HOUSE = 2, TARGET_HOUSE_RANGE = 3, TARGET_CROSSING = 4, TARGET_NEAREST = 5,
    TARGET_OFF_ROAD = 6, TARGET_POI = 7, TARGET_JUNCTION = 8, TARGET_REST_AREA = 9, TARGET_AREA = 10, TARGET_PLACE = 11,
    TARGET_ENTRANCE = 12, TARGET_NAME_KIND = 15, TARGET_RADIUS = 16 };
enum { SKIP_FREE_ACCESS = 1, SKIP_ONE_WAY = 32, SKIP_DEFAULT = 63 };
enum { WAYS_ALL = 0, WAYS_NEAREST = 1, WAYS_CROSSING = 2 };
enum { MAX_POI_WAYS = 256, MIN_NEAREST = 50, NEAR_DISTANCE = 0x8000, FAR_DISTANCE = 0x40000 };

struct SKdvArea {
    SKdvPoint m_point;
    int m_unknown12;
    short m_unknown16;
    short m_kind;
    char m_unknown20;
    unsigned char m_wayCount;
};

struct SNameIndex {
    short m_value;
};

struct SPointSums {
    int m_values[5];
};

struct SHouseIterator {
    int m_values[32];
};

struct SVectorSearch {
    int m_values[17];
};

struct SCrossingWay;

class CVectorLookup {
public:
    CVectorLookup(const char *file, int line, const char *name, SVectorSearch *search);
    ~CVectorLookup();

private:
    const char *const m_file;
    int m_values[4];
};

class CTwidFlags {
public:
    CTwidFlags();
    CTwidFlags(unsigned value);

private:
    unsigned m_value;
};

struct STwidFilter {
    int (*m_isAccepted)(const SKdvTwidInfo *info);
    const SNameList *m_names;
    CTwidFlags m_flags;
};

extern STraceChannel traceKdvState __asm__("d_09a5bfb4");
extern int s_isSmallMemory __asm__("d_09d2aa00");
extern const unsigned short s_nearRadius __asm__("d_098749c0");
extern const char s_kdvCalc[] __asm__("s_098a08b0");
extern const char s_addNames[] __asm__("s_098a1270");
extern const char s_noTarget[] __asm__("s_098a0764");
extern const char s_nameList[] __asm__("s_098a09f0");
extern const char s_crossList[] __asm__("s_098a0a10");
extern const char s_house[] __asm__("s_098a0a20");
extern const char s_kind[] __asm__("s_098a0a40");
extern const char s_nameKind[] __asm__("s_098a0a54");
extern const char s_radius[] __asm__("s_098a0a68");
extern const char s_center[] __asm__("s_098a0a7c");
extern const char s_needsCenter[] __asm__("s_098a0a9c");
extern const char s_severalCenters[] __asm__("s_098a0adc");
extern const char s_noNameKind[] __asm__("s_098a0af8");
extern const char s_badNameKind[] __asm__("s_098a0b74");
extern const char s_noFirstVector[] __asm__("s_098a0bf8");
extern const char s_noHouseVector[] __asm__("s_098a0c7c");
extern const char s_noVector[] __asm__("s_098a0cfc");
extern const char s_noHouse[] __asm__("s_098a0d78");
extern const char s_noPoi[] __asm__("s_098a0d90");
extern const char s_junctionSuffix[] __asm__("s_098a0e18");
extern const char s_isJunction[] __asm__("s_098a0e20");
extern const char s_noPoiVector[] __asm__("s_098a0e44");
extern const char s_badName[] __asm__("s_098a0ecc");
extern const char s_isArea[] __asm__("s_098a0f48");
extern const char s_nameFailed[] __asm__("s_098a0f6c");
extern const char s_notReachable[] __asm__("s_098a0fe0");
extern const char s_setPosition[] __asm__("s_098a1004");
extern const char s_majorRoad[] __asm__("s_098a102c");
extern const char s_onlyPosition[] __asm__("s_098a104c");
extern const char s_noTwids[] __asm__("s_098a1070");
extern const char s_sides[] __asm__("s_098a10d8");
extern const char s_finishFailed[] __asm__("s_098a1164");
extern const char s_noTwidsOfKind[] __asm__("s_098a11d8");

extern "C" void *memset(void *to, int value, unsigned size);
extern "C" int strlen(const char *text);

const char *namesText(const SNameList *names, char *text, int size) __asm__("FUN_08ea9644");
int hasNoNames(const SNameList *names) __asm__("FUN_08ea954c");
int nameCount(const SNameList *names) __asm__("FUN_08ea95dc");
const unsigned *nameIds(const SNameList *names) __asm__("FUN_08ea9610");
int containsName(const SNameList *names, unsigned name) __asm__("FUN_08ea9584");
int isNameId(unsigned name) __asm__("FUN_08282790");
int shortName(unsigned name) __asm__("FUN_082827ec");
int isMajorName(int name) __asm__("FUN_08ea4bc0");
int readNameKind(unsigned name, int *kind) __asm__("FUN_0827a0f0");
int hasNoPoint(const SKdvPoint *point) __asm__("FUN_0827c2f0");
void clearSums(SPointSums *sums) __asm__("FUN_0827cca0");
void addToSums(SPointSums *sums, const SKdvPoint *point) __asm__("FUN_0827ccc4");
int averageOf(const SPointSums *sums, SKdvPoint *point) __asm__("FUN_0827cd34");
int firstVector(SVectorSearch *search, SKdvTwidInfo *info, unsigned name) __asm__("FUN_08272024");
int nextVector(SVectorSearch *search, SKdvTwidInfo *info) __asm__("FUN_08271dbc");
int firstHouse(SHouseIterator *iterator, unsigned name) __asm__("FUN_08f49f9c");
int nextHouse(SHouseIterator *iterator) __asm__("FUN_08f49ec0");
int hasHouseNumber(const SHouseIterator *iterator, int number) __asm__("FUN_08f4a1b4");
int firstHouseVector(SHouseIterator *iterator, unsigned *vector) __asm__("FUN_08f4a6c8");
int nextHouseVector(SHouseIterator *iterator, unsigned *vector) __asm__("FUN_08f4a564");
int houseNumberSide(const SHouseIterator *iterator, int number) __asm__("FUN_08ed7fb4");
int readVector(unsigned twid, int direction, SKdvTwidInfo *info) __asm__("FUN_082731a4");
int readPoi(unsigned poi, SKdvArea *area) __asm__("FUN_082854bc");
int readPoiVectors(unsigned poi, unsigned *vectors, int size) __asm__("FUN_08284240");
int readPoiText(unsigned poi, char *text) __asm__("FUN_08283f84");
int navCompareText(const char *first, const char *second) __asm__("FUN_08e85694");
int searchWays(unsigned twid, int direction, int kinds, int flags,
    int (*check)(STwidSort *sort, const SCrossingWay *way), STwidSort *sort, char *buffer, int size) __asm__("FUN_0827040c");
int findSmallWay(STwidSort *sort, const SCrossingWay *way) __asm__("FUN_08ed4a38");
void setTargetPosition(SKdvTarget *target, const SKdvPoint *position) __asm__("FUN_08ed3834");
void removeFlag(CTwidFlags *flags, unsigned flag) __asm__("FUN_08ed37a4");
void addFlag(CTwidFlags *flags, unsigned flag) __asm__("FUN_08ed3880");
int isSortReduced(const STwidSort *sort) __asm__("FUN_08ed3734");
int sortedCount(const STwidSort *sort) __asm__("FUN_08ed3774");
void clearSort(STwidSort *sort) __asm__("FUN_08ed3802");
int addCrossingWay(const SKdvTwidInfo *info, unsigned name, SKdvPoint *point, int kind, STwidSort *sort)
    __asm__("FUN_08ed3fdc");
void addVector(STwidSort *sort, const SKdvTwidInfo *info) __asm__("FUN_08ed4a8c");
void addVectorOfSide(STwidSort *sort, const SKdvTwidInfo *info, int side) __asm__("FUN_08ed4a6c");
int findTwids(STwidSort *sort, int *result, const SKdvPoint *start, const SKdvPoint *side, const SKdvPoint *end,
    int distance, int bestDistance, const STwidFilter *filter) __asm__("FUN_08ed44a4");
int twidsOfNames(int targetNumber, int number, const SKdvPoint *position) __asm__("FUN_08ed4bfc");

struct STwidSortBuffer {
    STwidSort m_sort;
    SSortedTwid m_moreEntries[SORT_DEFAULT_COUNT - 1];
};

static inline int hasBits(int value, int bits)
{
    return value & bits;
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline short addStreet(STwidSort *sort, SKdvTarget *target, const SKdvNameTarget *names, unsigned name,
    SPointSums *sums)
{
    int mode = WAYS_ALL;
    int crossingKind = 0;
    int kind;
    target->m_kind = TARGET_STREET;
    if (!hasNoNames(&names->m_crossings)) {
        target->m_kind = TARGET_CROSSING;
        mode = WAYS_CROSSING;
        if (nameCount(&names->m_crossings) == 1 && containsName(&names->m_crossings, NO_NAME)) {
            mode = WAYS_ALL;
            if (names->m_position.m_x || names->m_position.m_y) {
                setSortOrder(sort, SORT_BY_DISTANCE);
                mode = WAYS_NEAREST;
            }
        }
    } else if (names->m_kind == TARGET_CROSSING && (names->m_position.m_x || names->m_position.m_y)) {
        setSortOrder(sort, SORT_BY_DISTANCE);
        mode = WAYS_NEAREST;
    }
    if (names->m_kind == TARGET_CROSSING)
        crossingKind = names->m_center.m_x;
    if (target->m_kind == TARGET_STREET && !hasNoPoint(&names->m_position)) {
        setSortPosition(sort, &names->m_position);
        target->m_kind = TARGET_NEAREST;
    }
    if (readNameKind(name, &kind) == -1)
        kdvTrace(&traceKdvError, s_noNameKind, -1, 1041, name);
    else if (kind == 10)
        target->m_kind = TARGET_PLACE;
    else if (kind != 11)
        kdvTrace(&traceKdvError, s_badNameKind, -1, 1056, name, kind);
    SVectorSearch search;
    SKdvTwidInfo info;
    CVectorLookup lookup(s_kdvCalc, 1061, s_addNames, &search);
    int error = firstVector(&search, &info, name);
    if (error) {
        kdvTrace(&traceKdvError, s_noFirstVector, -1, 1066);
        return -1;
    }
    while (!error) {
        if (mode != WAYS_CROSSING) {
            addVector(sort, &info);
        } else {
            SNameIndex i;
            for (i.m_value = 0; i.m_value < *(const short *)&names->m_crossings.m_count; i.m_value++) {
                unsigned crossing = names->m_crossings.m_names[i.m_value];
                SKdvPoint point;
                if (addCrossingWay(&info, crossing, &point, crossingKind, sort)) {
                    addToSums(sums, &point);
                    break;
                }
            }
        }
        error = nextVector(&search, &info);
    }
    if (mode == WAYS_NEAREST || target->m_kind == TARGET_NEAREST) {
        if (sortedCount(sort) > 0) {
            int distance = nearestDistance(sort, 2);
            if (distance >= 0) {
                distance++;
                if (areBoth(mode == WAYS_NEAREST, distance < MIN_NEAREST))
                    distance = MIN_NEAREST;
                reduceToNearest(sort, distance, 2);
            }
        }
        setTargetPosition(target, &names->m_position);
    }
    return 0;
}

static inline int sideOf(const SHouseIterator *iterator, int number)
{
    int order = houseNumberSide(iterator, number);
    int side = ANY_SIDE;
    if (order < 0)
        side = LEFT_SIDE;
    else if (order > 0)
        side = RIGHT_SIDE;
    return side;
}

static inline short addHouse(STwidSort *sort, SKdvTarget *target, const SKdvNameTarget *names, unsigned name)
{
    SKdvTwidInfo info;
    SHouseIterator iterator;
    unsigned vector;
    if (target->m_kind != TARGET_HOUSE && target->m_kind != TARGET_HOUSE_RANGE)
        target->m_kind = TARGET_HOUSE;
    int error = firstHouse(&iterator, name);
    if (error)
        kdvTrace(&traceKdv, s_noHouse, name);
    while (!error) {
        if (hasHouseNumber(&iterator, names->m_houseNumber)) {
            if (firstHouseVector(&iterator, &vector)) {
                kdvTrace(&traceKdvError, s_noHouseVector, -1, 1181);
                return -1;
            }
            do {
                if (readVector(vector, 1, &info)) {
                    kdvTrace(&traceKdvError, s_noVector, -1, 1191);
                    return -1;
                }
                addVectorOfSide(sort, &info, sideOf(&iterator, names->m_houseNumber));
            } while (!nextHouseVector(&iterator, &vector));
        }
        error = nextHouse(&iterator);
    }
    return 0;
}

static inline short addPoi(STwidSort *sort, SKdvTarget *target, unsigned name)
{
    SKdvArea area;
    unsigned vectors[MAX_POI_WAYS];
    char isSmall[MAX_POI_WAYS];
    char text[800];
    int smallCount = 0;
    unsigned i;
    setSortState(sort, SORT_CLOSED);
    if (readPoi(name, &area) || readPoiVectors(name, vectors, MAX_POI_WAYS)) {
        kdvTrace(&traceKdvError, s_noPoi, -1, 1289, name);
        return -1;
    }
    memset(isSmall, 0, sizeof isSmall);
    for (i = 0; i < area.m_wayCount; i++) {
        SKdvTwidInfo info;
        if (readVector(vectors[i], 1, &info)) {
            kdvTrace(&traceKdvError, s_noPoiVector, -1, 1302);
            return -1;
        }
        if (hasBits(info.m_attributes.m_kind, 0x80)) {
            smallCount++;
            isSmall[i] = 1;
        }
        addVector(sort, &info);
    }
    if (smallCount && area.m_kind == 2) {
        for (i = 0; i < area.m_wayCount; i++) {
            if (isSmall[i])
                searchWays(vectors[i], -1, 7, 0, findSmallWay, sort, text, 200);
        }
    }
    setTargetPosition(target, &area.m_point);
    target->m_kind = TARGET_AREA;
    switch (area.m_kind) {
    case 1:
    case 73:
        target->m_kind = TARGET_JUNCTION;
        break;
    case 2:
        target->m_kind = TARGET_POI;
        if (!readPoiText(name, text)) {
            int length = strlen(text);
            if (length > 4 && !navCompareText(text + length - 4, s_junctionSuffix)) {
                kdvTrace(&traceKdv, s_isJunction, name, text);
                target->m_kind = TARGET_JUNCTION;
            }
        }
        break;
    case 18:
        target->m_kind = TARGET_REST_AREA;
        break;
    case 39:
    case 40:
    case 44:
    case 74:
        target->m_kind = TARGET_ENTRANCE;
        break;
    }
    return 0;
}

static inline short addName(STwidSort *sort, SKdvTarget *target, const SKdvNameTarget *names, unsigned name,
    SPointSums *sums)
{
    if (!isNameId(name))
        return 0;
    if ((name & 0xf0000000) == 0x80000000) {
        if (names->m_houseNumber < 0)
            return addStreet(sort, target, names, name, sums);
        return addHouse(sort, target, names, name);
    }
    if ((name & 0xc0000000) == 0xc0000000)
        return addPoi(sort, target, name);
    if ((name & 0xc0000000) != 0x40000000 && (name & 0xf0000000) != 0x90000000) {
        kdvTrace(&traceKdvError, s_badName, -1, 1650, name);
        return -1;
    }
    kdvTrace(&traceKdv, s_isArea, name);
    return 0;
}

static inline unsigned firstTwid(const STwidSort *sort)
{
    if (!sort->m_isInitialized || sort->m_count <= 0)
        return 0;
    return sort->m_entries[0].m_twid;
}

static inline int isBelow(unsigned value, unsigned limit)
{
    return value <= limit;
}

static inline int hasMajorName(const SNameList *names)
{
    int result = -1;
    SNameIndex i;
    for (i.m_value = 0; i.m_value < (short)names->m_count; i.m_value++) {
        unsigned name = names->m_names[i.m_value];
        if ((name & 0xc0000000) == 0x40000000 || (name & 0xf0000000) == 0x80000000
            || isBelow((name & 0x30000000) >> 28, 1)) {
            result = isMajorName(shortName(name));
            if (result == 1)
                return result;
        }
    }
    return result;
}

static inline void countSides(STwidSort *sort, short *leftCount, short *rightCount)
{
    short left = 0;
    short right = 0;
    short unknown = 0;
    for (short i = 0; i < sort->m_count; i++) {
        switch (sort->m_entries[i].m_rank) {
        case ANY_SIDE:
            unknown++;
            break;
        case RIGHT_SIDE:
            right++;
            break;
        case LEFT_SIDE:
            left++;
            break;
        }
    }
    if (areBoth(left != 0, right != 0)) {
        kdvTrace(&traceKdvWarning, s_sides, -1, 3060, left, right, unknown);
        left = 0;
        right = 0;
    }
    *leftCount = left;
    *rightCount = right;
}

static inline void finishSides(STwidSort *sort, short *leftCount, short *rightCount)
{
    switch (sort->m_order) {
    case SORT_BY_DISTANCE:
        setSortOrder(sort, SORT_BY_RANK_DISTANCE);
        break;
    case SORT_BY_LEVEL:
        setSortOrder(sort, SORT_BY_RANK_LEVEL);
        break;
    }
    countSides(sort, leftCount, rightCount);
}

int twidsOfNames(int targetNumber, int number, const SKdvPoint *position)
{
    STwidSortBuffer buffer;
    SKdvTwidInfo segment;
    const SKdvPoint *center = 0;
    const SKdvNameTarget *names = nameTargetOf(targetNumber);
    SKdvTarget *target = targetOf(number);
    if (!names) {
        kdvTrace(&traceKdvError, s_noTarget, -1, 671, targetNumber);
        return -1;
    }
    if (!target) {
        kdvTrace(&traceKdvError, s_noTarget, -1, 676, number);
        return -1;
    }
    if (names->m_kind == TARGET_OFF_ROAD && (names->m_center.m_x || names->m_center.m_y))
        center = &names->m_center;
    {
        char text[80];
        kdvTrace(&traceKdv, s_nameList, namesText(&names->m_names, text, sizeof text));
        kdvTrace(&traceKdv, s_crossList, namesText(&names->m_crossings, text, sizeof text));
    }
    kdvTrace(&traceKdv, s_house, names->m_houseNumber, names->m_position.m_x, names->m_position.m_y,
        (signed char)names->m_position.m_layer, (unsigned short)names->m_position.m_scale);
    kdvTrace(&traceKdv, s_kind, names->m_kind, names->m_radius);
    switch (names->m_kind) {
    case TARGET_NAME_KIND:
        kdvTrace(&traceKdv, s_nameKind, names->m_center.m_x);
        break;
    case TARGET_RADIUS:
        kdvTrace(&traceKdv, s_radius, names->m_center.m_x);
        break;
    case TARGET_OFF_ROAD:
        if (center)
            kdvTrace(&traceKdv, s_center, center->m_x, center->m_y, (signed char)center->m_layer,
                (unsigned short)center->m_scale);
        break;
    }
    touchTarget(target);
    clearTarget(target);
    if (names->m_position.m_x || names->m_position.m_y)
        initSort(&buffer.m_sort, &names->m_position, target->m_capacity);
    else if (center)
        initSort(&buffer.m_sort, center, target->m_capacity);
    else
        initSort(&buffer.m_sort, position, target->m_capacity);
    if ((names->m_position.m_x || names->m_position.m_y) && names->m_kind == TARGET_HOUSE_RANGE)
        setSortState(&buffer.m_sort, SORT_REDUCED);
    if (names->m_position.m_x || names->m_position.m_y)
        setTargetPosition(target, &names->m_position);
    if (center) {
        if (target->m_kind != TARGET_OFF_ROAD) {
            kdvTrace(&traceKdvWay, s_needsCenter);
        } else {
            if (target->m_center.m_x || target->m_center.m_y)
                kdvTrace(&traceKdvState, s_severalCenters);
            target->m_center = *center;
        }
    }
    {
        SPointSums sums;
        clearSums(&sums);
        SNameIndex i;
        for (i.m_value = 0; i.m_value < (short)names->m_names.m_count; i.m_value++) {
            unsigned name = names->m_names.m_names[i.m_value];
            if (addName(&buffer.m_sort, target, names, name, &sums))
                kdvTrace(&traceKdvError, s_nameFailed, -1, 764, name);
        }
        if (!target->m_position.m_x && !target->m_position.m_y) {
            SKdvPoint average;
            if (averageOf(&sums, &average) > 0 && (average.m_x || average.m_y))
                setTargetPosition(target, &average);
        }
    }
    if (names->m_radius & 0x7ffe) {
        if (readVector(names->m_radius, 1, &segment)) {
            kdvTrace(&traceKdvError, s_noPoiVector, -1, 788);
            return -1;
        }
        addVector(&buffer.m_sort, &segment);
        if (names->m_kind) {
            target->m_kind = names->m_kind;
            target->m_center = names->m_center;
        }
    }
    if (isSortReduced(&buffer.m_sort) == 1) {
        kdvTrace(&traceKdvState, s_notReachable);
        if (!target->m_position.m_x && !target->m_position.m_y) {
            if (!readVector(firstTwid(&buffer.m_sort) & 0xffff7ffe, 1, &segment)) {
                kdvTrace(&traceKdv, s_setPosition, segment.m_point.m_x, segment.m_point.m_y);
                setTargetPosition(target, &segment.m_point);
            }
        }
        clearSort(&buffer.m_sort);
    }
    if (sortedCount(&buffer.m_sort) <= 0) {
        STwidFilter filter;
        filter.m_names = 0;
        filter.m_flags = CTwidFlags(SKIP_DEFAULT);
        filter.m_isAccepted = 0;
        if (!hasNoNames(&names->m_names)) {
            const unsigned *name = nameIds(&names->m_names);
            for (int count = nameCount(&names->m_names); --count >= 0; name++) {
                if (isNameId(*name)) {
                    filter.m_names = &names->m_names;
                    break;
                }
            }
        }
        int distance = NEAR_DISTANCE;
        if (hasMajorName(&names->m_names) == 1) {
            kdvTrace(&traceKdv, s_majorRoad);
            distance = FAR_DISTANCE;
            removeFlag(&filter.m_flags, SKIP_FREE_ACCESS);
            addFlag(&filter.m_flags, SKIP_ONE_WAY);
        } else if (s_isSmallMemory) {
            distance = FAR_DISTANCE;
        }
        if (target->m_position.m_x || target->m_position.m_y)
            kdvTrace(&traceKdv, s_onlyPosition);
        if (!findTwids(&buffer.m_sort, &target->m_kind, &target->m_position, center, position, distance, s_nearRadius,
                &filter)) {
            kdvTrace(&traceKdvError, s_noTwids, -1, 888);
            goto failed;
        }
        if (sortedCount(&buffer.m_sort) > 0)
            reduceSort(&buffer.m_sort, NO_DISTANCE, 2, buffer.m_sort.m_capacity, 1);
    }
    reduceToNearest(&buffer.m_sort, NO_DISTANCE, 2);
    if (target->m_kind == TARGET_HOUSE || target->m_kind == TARGET_HOUSE_RANGE) {
        closeSort(&buffer.m_sort);
        finishSides(&buffer.m_sort, (short *)&target->m_center.m_x, (short *)&target->m_center.m_x + 1);
    }
    {
        int error = finishSort(&buffer.m_sort, (SSortCallback)addTwid, target);
        if (error) {
            kdvTrace(&traceKdvError, s_finishFailed, error, 924);
            goto failed;
        }
    }
    touchTarget(target);
    kdvChanged();
    if (target->m_count <= 0 && target->m_kind != TARGET_OFF_ROAD) {
        kdvTrace(&traceKdvError, s_noTwidsOfKind, -1, 932, target->m_kind, target->m_count);
        return -1;
    }
    if (names->m_kind == TARGET_NAME_KIND) {
        target->m_kind = names->m_kind;
        target->m_center = names->m_center;
    }
    return 0;
failed:
    finishSort(&buffer.m_sort, 0, 0);
    touchTarget(target);
    kdvChanged();
    return -1;
}
