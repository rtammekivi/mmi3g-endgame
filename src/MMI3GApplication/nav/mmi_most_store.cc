/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: .rodata=0x09919298 __movstrSI12_i4=0x0804d180 strcmp=0x0804bcd4 strcpy=0x08048cd0 strlen=0x0804cc08 strncmp=0x0804b0cc memset=0x0804b7cc strtol=0x0804a400 _ZN14CMostWaySearchC1ERK12STmcPositioniPKc=0x08210cc4 _ZN14CMostWaySearchD1Ev=0x0820e4e4 _ZN19CMostCrossingSearchC1Ev=0x08ef37c8 _ZN21CMostCrossingIteratorD1Ev=0x08272068 */
#include "mmiMostLocin.h"

extern "C" {
int strcmp(const char *first, const char *second);
char *strcpy(char *target, const char *source);
unsigned strlen(const char *text);
int strncmp(const char *first, const char *second, unsigned size);
void *memset(void *target, int value, unsigned size);
int strtol(const char *text, char **end, int base);
}

enum { NoName = 0x3ffff, Unlimited = 0x7fffffff };
enum { PoiMask = 0xc0000000 };
enum { FullTextSize = 224, PoiTextSize = 220 };

struct SMostNames {
    short m_count;
    unsigned m_names[32];
};

struct SMostNameTarget {
    SMostNames m_names;
    SMostNames m_crossings;
    int m_houseNumber;
    STmcPosition m_position;
    unsigned m_way;
    int m_kind;
    int m_mode;
    int m_292[2];
};

struct SMostStoredTarget {
    int m_kind;
    STmcPosition m_center;
    int m_count;
    int m_capacity;
    const unsigned *m_ways;
    STmcPosition m_position;
    int m_40[10];
};

struct SMostCategories {
    int m_0[14];
    int m_kinds[8];
    int m_count;
};

struct SMostPoiSearch {
    int m_0[10];
};

struct SMostWayAttributes {
    STmcPosition m_position;
    int m_12[13];
    short m_heading;
    int m_68;
};

struct SMostRouteStart {
    int m_0;
    int m_amount;
    unsigned m_segment;
    int m_12[4];
    unsigned m_names[1];
};

class CMostWayName {
public:
    void set(const char *text, int *kind, int *size) __asm__("FUN_0820e344");

    int m_kind;
    int m_size;
};

class CMostWayArea {
public:
    void clearName() { m_name.set(0, &m_name.m_kind, &m_name.m_size); }
    int getKind() const { return m_name.m_kind; }

private:
    int m_0[6];
    CMostWayName m_name;
    int m_32[77];
};

class CMostWaySearch {
public:
    CMostWaySearch(const STmcPosition &center, int radius, const char *name);
    ~CMostWaySearch();
    int search(unsigned *way, int *distance) __asm__("FUN_08211d14");
    void clearName() { m_area.clearName(); }
    int getKind() const { return m_area.getKind(); }

private:
    int m_0[49];
    CMostWayArea m_area;
};

class CMostCrossingIterator {
public:
    ~CMostCrossingIterator();

private:
    int m_0[5];
};

class CMostCrossingWays {
public:
    void setStreet(unsigned street) { m_street = street; }

private:
    unsigned m_street;
    int m_4[34];
    CMostCrossingIterator m_iterator;
};

class CMostCrossingSearch {
public:
    CMostCrossingSearch();
    int setText(const char *text, int *kind, int *size) __asm__("FUN_08ef2a6c");
    void setPosition(const STmcPosition *position) __asm__("FUN_08ef29bc");
    int findNext(int *first, int *second) __asm__("FUN_08ef3b18");
    unsigned getCrossing() const __asm__("FUN_08ef29d4");
    void setStreet(const char *text) { setText(text, &m_kind, &m_size); }
    void setCrossing(const char *text) { setText(text, &m_crossingKind, &m_crossingSize); }

private:
    int m_kind;
    int m_size;
    int m_8[33];
    int m_crossingKind;
    int m_crossingSize;
    int m_148[22];

public:
    CMostCrossingWays m_ways;

private:
    int m_396[2];
};

typedef int (*FMostNameFilter)(int name);

extern const char s_file[] __asm__("s_09918dc0");
extern const char s_noPoi[] __asm__("s_09919030");
extern const char s_failed[] __asm__("s_09919040");
extern const char s_prepGlobalPoi[] __asm__("s_09919054");
extern const char s_empty[] __asm__("s_09919064");
extern const char s_searchPoi[] __asm__("s_09919068");
extern const char s_searchLoaded[] __asm__("s_0991908c");
extern const char s_prepLocalPoi[] __asm__("s_099190a8");
extern const char s_noStreet[] __asm__("s_099190b8");
extern const char s_unknownStreet[] __asm__("s_099190d0");
extern const char s_searchStreet[] __asm__("s_099190ec");
extern const char s_searchNameless[] __asm__("s_09919110");
extern const char s_noStreetHere[] __asm__("s_0991913c");
extern const char s_prepStreet[] __asm__("s_09919154");
extern const char s_searchFailed[] __asm__("s_09919160");
extern const char s_noConnections[] __asm__("s_09919178");
extern const char s_noSimilar[] __asm__("s_099191a0");
extern const char s_streetWithNumber[] __asm__("s_099191c8");
extern const char s_noVectorInfo[] __asm__("s_099191dc");
extern const char s_noHousePosition[] __asm__("s_099191f4");
extern const char s_numberNotFound[] __asm__("s_0991921c");
extern const char s_noNumber[] __asm__("s_09919238");
extern const char s_streetWithJunction[] __asm__("s_09919250");
extern const char s_noJunction[] __asm__("s_09919268");
extern const char s_noCityCenter[] __asm__("s_09919378");
extern const char s_searchCenter[] __asm__("s_09919388");
extern const char s_prepCenter[] __asm__("s_099193a0");
extern const char s_searchAnyCenter[] __asm__("s_099193a8");
extern const char s_noCenterHere[] __asm__("s_099193c0");
extern const char s_searchLoadedCenter[] __asm__("s_099193d4");
extern const char s_noPlace[] __asm__("s_099193ec");
extern const char s_noRoute[] __asm__("s_09919400");
extern const char s_noSource[] __asm__("s_09919420");
extern const char s_store[] __asm__("s_0991942c");
extern const char s_available[] __asm__("s_09919448");
extern const char s_twid[] __asm__("s_0991945c");
extern const char s_position[] __asm__("s_09919464");
extern const char s_twidAndPosition[] __asm__("s_0991946c");
extern const char s_attemptFailed[] __asm__("s_0991947c");
extern const char s_noPosition[] __asm__("s_099194a8");
extern char keepsStartPosition __asm__("d_09874977");
extern const char usesTripWays __asm__("d_09874975");

int findFreeNumbers(int trip, int *target, int *viaList, int *option) __asm__("FUN_08ed1628");
int deleteNameTarget(int number) __asm__("FUN_08ecbf08");
int clearDestination(int number) __asm__("FUN_08ecb8b0");
void clearNameTarget(SMostNameTarget *target) __asm__("FUN_08ecbe94");
int writeNameTarget(int number, const SMostNameTarget *target) __asm__("FUN_08ecbca8");
int twidsOfNames(int targetNumber, int number, const STmcPosition *position) __asm__("FUN_08ed4bfc");
int tripSegmentCount(int trip) __asm__("FUN_08ed1098");
int removeSegment(unsigned trip, int position, void *segment) __asm__("FUN_08ed1c3c");
int readTarget(int number, SMostStoredTarget *target) __asm__("FUN_08ecb728");
unsigned readCarPosition(int *way, STmcPosition *position) __asm__("FUN_08eabf3c");
int readStart(SMostRouteStart **start) __asm__("FUN_08ef7120");
int xacFirstAttribute(unsigned segment, unsigned direction, SMostWayAttributes *attributes) __asm__("FUN_082731a4");
void clearNames(SMostNames *names) __asm__("FUN_08ea9454");
void addName(SMostNames *names, unsigned name) __asm__("FUN_08ea94ec");
int isNameId(unsigned name) __asm__("FUN_08282790");
int readFullName(unsigned name, char *text) __asm__("FUN_08279de8");
int readCategories(SMostCategories *categories, int kind) __asm__("FUN_0938c80c");
int getCurrentArea() __asm__("FUN_09390b28");
int getCountry() __asm__("FUN_09390b4c");
int startPoiSearch(int mode, int area, int kind, int country, const STmcPosition *position, int radius, SMostPoiSearch *search)
    __asm__("FUN_082833d8");
unsigned findPoi(int mode, int area, const char *name, int flags, int country) __asm__("FUN_08285414");
int startAreaSearch(void *names, int first, int kind, const STmcPosition *position, int distance, SMostPoiSearch *search)
    __asm__("FUN_08285680");
unsigned firstAreaName(void *names, SMostPoiSearch *search, const char *text, int flags) __asm__("FUN_08285a50");
unsigned findNearestName(void *names, const STmcPosition *position, int distance, int kind, const char *text, int *nearest)
    __asm__("FUN_08ed9e78");
unsigned findNearestPlace(const STmcPosition *position, int distance, const char *name, int *nearest) __asm__("FUN_08ed9bd0");
unsigned nearestListName(void *names, const STmcPosition *position, const char *text) __asm__("FUN_08ed9c20");
unsigned targetName(void *names, const char *text, int options) __asm__("FUN_08ed82bc");
unsigned nearestWay(const STmcPosition *position, int distance) __asm__("FUN_08ed8f84");
int positionOfPoi(STmcPosition *position, unsigned *way, unsigned poi) __asm__("FUN_08ed8cb8");
unsigned parentName(unsigned name, int level, int language, int flags) __asm__("FUN_08eda128");
int readGroupNames(const unsigned *areas, int areaCount, unsigned group, unsigned char *flags, unsigned *names, int size)
    __asm__("FUN_08eda6c0");
int readSimilarNames(int list, FMostNameFilter filter, unsigned name, unsigned *names, int size) __asm__("FUN_08eda904");
int findSelection(const unsigned *names, int count, int number) __asm__("FUN_08ed871c");
int positionOfHouse(unsigned name, int number, int letter, unsigned *way, STmcPosition *position, char *side) __asm__("FUN_08ed78ec");
void movePoint(STmcPosition *position, int distance, short heading) __asm__("FUN_0827c5d4");
int fillNames(void *list, const char *text, unsigned *names, int count, FMostNameFilter filter) __asm__("FUN_08ed8a30");
int findAnyVector(STmcPosition *position, unsigned *way, int *kindIndex, int *valueIndex, const unsigned *kinds, int kindCount,
    const unsigned *values, int valueCount) __asm__("FUN_08ed8de4");

int mostReadMode(const SMostLocation *location, int *mode, const SMostLocationEntry **entry, const char **addition)
    __asm__("FUN_08ef736c");
const char *mostGetText(const SMostDestination *destination, int kind, const SMostLocationEntry **entry, const char **addition)
    __asm__("FUN_08ef2b90");
int mostIsStreet(int name) __asm__("FUN_08ef3034");
int mostSelectName(SMostLocin *locin, const char *name, const char *expanded, unsigned *id) __asm__("FUN_08ef3154");
int mostFindName(SMostOwner *owner, const char *name, const char *expanded, unsigned *id, int mode) __asm__("FUN_08ef32d4");
unsigned mostSearchPoint(unsigned *way, int kind, const char *text, int level, int limit) __asm__("FUN_08ef3864");
unsigned mostSearchNearest(unsigned *way, const STmcPosition *first, const STmcPosition *second, int kind, int level, int limit)
    __asm__("FUN_08ef39ec");
int mostStoreDestination(SMostOwner *owner, int number) __asm__("FUN_08ef3b48");

#define IS_POSITION(position) ((position).m_x || (position).m_y)

static int prepareGlobalPoi(SMostNameTarget *target, const SMostLocationEntry *entry)
{
    SMostCategories categories;
    SMostPoiSearch search;
    if (readCategories(&categories, entry->m_kind)) {
        navTrace(&mostWarning, s_file, 942, entry->m_kind);
        categories.m_kinds[0] = -1;
    }
    if (!startPoiSearch(2, getCurrentArea(), categories.m_kinds[0], getCountry(), &tmcNoPosition, -1, &search)) {
        unsigned name = findPoi(2, getCurrentArea(), entry->m_text, 0, getCountry());
        if (isNameId(name) && (name & PoiMask) == PoiMask) {
            char text[PoiTextSize];
            if (readFullName(name, text)) {
                navTrace(&mostWarning, s_file, 952, name);
                text[0] = 0;
            }
            if (!strcmp(text, entry->m_text)) {
                target->m_names.m_count = 1;
                target->m_names.m_names[0] = name;
                return 0;
            }
        }
    }
    navTrace(&mostWarning, s_file, 962, -1);
    return -1;
}

static int prepareLocalPoi(SMostNameTarget *target, void *names, const STmcPosition *position, const SMostLocationEntry *entry,
    const char *addition)
{
    SMostCategories categories;
    SMostPoiSearch search;
    unsigned found = NoName;
    const char *name = addition && *addition ? addition : entry->m_text;
    if (readCategories(&categories, entry->m_kind)) {
        navTrace(&mostWarning, s_file, 980, entry->m_kind);
        categories.m_kinds[0] = -1;
    }
    if (IS_POSITION(*position)) {
        int distance;
        switch (categories.m_kinds[0]) {
        case 18:
            distance = 2000;
            break;
        case 1:
            distance = 500;
            break;
        case 2:
            distance = 5000;
            break;
        case 73:
            distance = 500;
            break;
        case 40:
        case 44:
            distance = 300;
            break;
        default:
            distance = 200;
        }
        for (int attempt = 0; !isNameId(found) && attempt < 2; attempt++) {
            const char *text = attempt ? s_empty : name;
            const SMostCategories *list;
            for (int i = 0; list = &categories, i < list->m_count; i++) {
                int nearest;
                int limit = Unlimited;
                navTrace(&mostInfo, s_searchPoi, text, list->m_kinds[i], position->m_x, position->m_y);
                unsigned id = findNearestName(names, position, distance, list->m_kinds[i], text, &nearest);
                if (isNameId(id) && nearest < limit)
                    found = id;
            }
        }
        if (isNameId(found) && (found & PoiMask) == PoiMask) {
            target->m_names.m_count = 1;
            target->m_names.m_names[0] = found;
            return 0;
        }
        target->m_way = nearestWay(position, 50);
        if (target->m_way & 0x7ffe) {
            target->m_kind = 5;
            target->m_position = *position;
            return 0;
        }
    }
    if (!startAreaSearch(names, 0, categories.m_kinds[0], &tmcNoPosition, -1, &search)) {
        navTrace(&mostInfo, s_searchLoaded, name);
        found = firstAreaName(names, &search, name, 0);
        if (isNameId(found) && (found & PoiMask) == PoiMask) {
            char text[PoiTextSize];
            if (readFullName(found, text)) {
                navTrace(&mostWarning, s_file, 1052, found);
                text[0] = 0;
            }
            if (!strcmp(text, name)) {
                target->m_names.m_count = 1;
                target->m_names.m_names[0] = found;
                return 0;
            }
        }
    }
    navTrace(&mostWarning, s_file, 1062, -1);
    return -1;
}

static int preparePoi(SMostOwner *owner, STmcPosition *position, SMostNameTarget *target)
{
    SMostContext *context = owner->m_context;
    void *names = context->m_2988;
    SMostDestination *destination = &context->m_destination;
    int mode;
    const SMostLocationEntry *entry;
    const char *addition;
    if (!mostReadMode(&destination->m_location, &mode, &entry, &addition)) {
        navTrace(&mostDebug, s_noPoi);
        return 1;
    }
    if (mode == 3) {
        if (prepareGlobalPoi(target, entry)) {
            navTrace(&mostWarning, s_failed, s_prepGlobalPoi);
            return -2;
        }
    } else {
        if (prepareLocalPoi(target, names, &destination->m_position, entry, addition)) {
            navTrace(&mostWarning, s_failed, s_prepLocalPoi);
            return -3;
        }
    }
    if (!IS_POSITION(target->m_position)) {
        if (positionOfPoi(position, 0, target->m_names.m_names[0]))
            navTrace(&mostError, s_file, 1105, 0);
    }
    return 0;
}

static int prepareStreet(SMostOwner *owner, STmcPosition *position, SMostNameTarget *target)
{
    int list = 0;
    SMostDestination *destination = &owner->m_context->m_destination;
    unsigned way = 0;
    unsigned name = NoName;
    int distance;
    const char *expanded;
    char pattern[128];
    volatile char unused;
    const char *text = mostGetText(destination, 3, 0, &expanded);
    int isPartial = 0;
    if (!text) {
        navTrace(&mostDebug, s_noStreet);
        return 1;
    }
    if (!*text)
        navTrace(&mostDebug, s_unknownStreet);
    CMostWaySearch search(destination->m_position, 200, text);
    *position = tmcNoPosition;
    if (IS_POSITION(destination->m_position)) {
        navTrace(&mostInfo, s_searchStreet, text, destination->m_position.m_x, destination->m_position.m_y);
        if (!*text || !search.search(&way, &distance) || !(way & 0x7ffe)) {
            navTrace(&mostNotice, s_searchNameless, destination->m_position.m_x, destination->m_position.m_y);
            search.clearName();
            if (search.search(&way, &distance) != 1) {
                navTrace(&mostError, s_file, 1166, -200);
                return -200;
            }
        }
        if (IS_POSITION(destination->m_firstCorner) && IS_POSITION(destination->m_secondCorner))
            name = mostSearchNearest(&way, &destination->m_firstCorner, &destination->m_secondCorner, search.getKind(), -1, -1);
        else {
            const char *city = mostGetText(destination, 2, 0, 0);
            name = mostSearchPoint(&way, search.getKind(), city, -1, -1);
        }
        if (isNameId(name))
            *position = destination->m_position;
        else
            navTrace(&mostNotice, s_noStreetHere, s_prepStreet);
    } else {
        SMostLocin locin;
        if (mostInitLocin(&owner->m_context->m_location, owner->m_context->m_2988, &locin, 3)) {
            navTrace(&mostError, s_file, 1189, -100);
            return -100;
        }
        locin.m_100 = isPartial;
        list = locin.m_list;
        if (!isNameId(name)) {
            if (mostSelectName(&locin, text, expanded, &name) <= 0) {
                navTrace(&mostWarning, s_searchFailed, s_prepStreet);
                mostCloseLocin(&locin);
                return -2;
            }
        }
        mostCloseLocin(&locin);
    }
    target->m_names.m_count = 0;
    if (!list && isNameId(name)) {
        unsigned parent = parentName(name, destination->m_120 > 0 ? destination->m_120 : 8, -1, 0);
        target->m_names.m_names[0] = name;
        target->m_names.m_count = 1;
        if (isNameId(parent)) {
            target->m_names.m_count += readGroupNames(&parent, 1, name, 0, &target->m_names.m_names[1], 31);
            if (target->m_names.m_count <= 0) {
                navTrace(&mostWarning, s_noConnections, s_prepStreet);
                target->m_names.m_count = 1;
            }
        }
    }
    if (!target->m_names.m_count) {
        if (IS_POSITION(destination->m_position)) {
            target->m_names.m_names[0] = name;
            target->m_names.m_count = 1;
        } else {
            target->m_names.m_count = readSimilarNames(list, mostIsStreet, name, target->m_names.m_names, 32);
            if (target->m_names.m_count < 0) {
                navTrace(&mostWarning, s_noSimilar, s_prepStreet);
                target->m_names.m_count = 1;
            }
        }
    }
    const char *crossingAddition;
    const char *house = mostGetText(destination, 5, 0, 0);
    const char *crossing = mostGetText(destination, 4, 0, &crossingAddition);
    if (house && *house) {
        char *end;
        navTrace(&mostInfo, s_streetWithNumber, house);
        int number = strtol(house, &end, 10);
        if (end && end != house) {
            int index = findSelection(target->m_names.m_names, target->m_names.m_count, number);
            if (index >= 0) {
                if (index > 0)
                    target->m_names.m_names[0] = target->m_names.m_names[index];
                target->m_names.m_count = 1;
                target->m_houseNumber = number;
                if (usesTripWays && !*end) {
                    char side;
                    if (!positionOfHouse(target->m_names.m_names[0], number, 0, &way, &target->m_position, &side) && (side == 'L' || side == 'R') != 0) {
                        SMostWayAttributes attributes;
                        if (!xacFirstAttribute(way, 1, &attributes)) {
                            short heading = attributes.m_heading;
                            movePoint(&target->m_position, 10, side == 'L' ? heading + 90 : heading - 90);
                            target->m_kind = 3;
                        } else {
                            navTrace(&mostWarning, s_noVectorInfo, way);
                        }
                    } else {
                        navTrace(&mostWarning, s_noHousePosition, number, target->m_names.m_names[index]);
                    }
                }
            } else {
                navTrace(&mostNotice, s_numberNotFound, number);
                target->m_houseNumber = number;
            }
        } else {
            navTrace(&mostNotice, s_noNumber);
        }
    } else if (crossing && *crossing && !(isPartial = crossing[strlen(crossing) - 1] == '*')) {
        unsigned names[50];
        int index;
        navTrace(&mostInfo, s_streetWithJunction, crossing);
        if (keepsStartPosition)
            target->m_mode = 2;
        int count = fillNames(owner->m_context->m_2988, crossing, names, 50, mostIsStreet);
        if (count > 0 && !findAnyVector(position, 0, 0, &index, target->m_names.m_names, target->m_names.m_count, names, count)) {
            target->m_crossings.m_names[0] = names[index];
            target->m_crossings.m_count = 1;
            target->m_kind = 4;
        } else {
            navTrace(&mostWarning, s_noJunction, crossing);
        }
    } else if (IS_POSITION(destination->m_position)) {
        if (isPartial) {
            target->m_position = destination->m_position;
            if (keepsStartPosition)
                target->m_mode = 2;
            if (isNameId(name) && crossing) {
                strcpy(pattern, crossing);
                if (*crossing)
                    pattern[strlen(crossing) - 1] = 0;
                const char *second = pattern;
                char street[FullTextSize] = "";
                if (readFullName(target->m_names.m_names[0], street)) {
                    navTrace(&mostWarning, s_file, 1361, 0);
                    street[0] = 0;
                }
                if (!strncmp(street, pattern, strlen(pattern)))
                    second = s_empty;
                CMostCrossingSearch crossings;
                int first;
                int last;
                crossings.setStreet(second);
                crossings.setCrossing(street);
                crossings.m_ways.setStreet(target->m_names.m_names[0]);
                crossings.setPosition(&destination->m_position);
                if (crossings.findNext(&first, &last)) {
                    target->m_crossings.m_names[0] = crossings.getCrossing();
                    target->m_crossings.m_count = 1;
                    target->m_kind = 4;
                }
            }
        } else if (house || crossing) {
            target->m_position = destination->m_position;
            target->m_kind = 5;
        }
    }
    return 0;
}

static int prepareCityCenter(SMostOwner *owner, SMostNameTarget *target)
{
    SMostDestination *destination = &owner->m_context->m_destination;
    unsigned name = NoName;
    const char *text = mostGetText(destination, 16, 0, 0);
    if (!text || !*text) {
        navTrace(&mostDebug, s_noCityCenter);
        return 1;
    }
    if (IS_POSITION(destination->m_position)) {
        navTrace(&mostInfo, s_searchCenter, s_prepCenter, text);
        name = findNearestPlace(&destination->m_position, 200, text, 0);
        if (!isNameId(name)) {
            navTrace(&mostNotice, s_searchAnyCenter, s_prepCenter);
            name = findNearestPlace(&destination->m_position, 200, s_empty, 0);
        }
        if (!isNameId(name))
            navTrace(&mostNotice, s_noCenterHere, s_prepCenter);
    }
    if (!isNameId(name)) {
        navTrace(&mostInfo, s_searchLoadedCenter, s_prepCenter);
        if (mostFindName(owner, text, 0, &name, 16)) {
            navTrace(&mostWarning, s_searchFailed, s_prepCenter);
            return -2;
        }
    }
    target->m_names.m_names[0] = name;
    target->m_names.m_count = 1;
    return 0;
}

static int preparePlace(SMostOwner *owner, SMostNameTarget *target)
{
    void *names = owner->m_context->m_2988;
    SMostDestination *destination = &owner->m_context->m_destination;
    unsigned name;
    const char *text = mostGetText(destination, 2, 0, 0);
    if (!text || !*text) {
        navTrace(&mostDebug, s_noPlace);
        return 1;
    }
    if (IS_POSITION(destination->m_position)) {
        name = nearestListName(names, &destination->m_position, text);
        if (!isNameId(name)) {
            char part[FullTextSize];
            int i;
            for (i = 0; i < FullTextSize - 1 && text[i] && text[i] != ',' && text[i] != ';'; i++)
                part[i] = text[i];
            part[i] = 0;
            if (text[i])
                name = nearestListName(names, &destination->m_position, part);
        }
        if (!isNameId(name))
            name = nearestListName(names, &destination->m_position, s_empty);
    } else {
        name = targetName(names, text, 7);
    }
    if (!isNameId(name))
        return -2;
    target->m_names.m_names[0] = name;
    target->m_names.m_count = 1;
    return 0;
}

static int prepareRoute(SMostOwner *owner, SMostNameTarget *target, STmcPosition *position)
{
    const char *text = mostGetText(&owner->m_context->m_destination, 272, 0, 0);
    if (!text || !*text) {
        navTrace(&mostDebug, s_noRoute);
        return 1;
    }
    SMostRouteStart *start;
    readStart(&start);
    clearNames(&target->m_names);
    for (int i = 0; i < start->m_amount; i++)
        addName(&target->m_names, start->m_names[i]);
    target->m_way = start->m_segment;
    target->m_kind = 1;
    SMostWayAttributes attributes;
    if (xacFirstAttribute(start->m_segment & 0xffff7ffe, start->m_segment & 1, &attributes) != -1)
        *position = attributes.m_position;
    else
        *position = tmcNoPosition;
    return 0;
}

int mostStoreDestination(SMostOwner *owner, int number)
{
    SMostNameTarget target;
    SMostStoredTarget stored;
    STmcPosition carPosition;
    SMostDestination *destination = &owner->m_context->m_destination;
    STmcPosition position = tmcNoPosition;
    int carWay[2];
    if (number != 60) {
        if (number == -1 && findFreeNumbers(0, &number, 0, 0)) {
            navTrace(&mostError, s_file, 1855, 0);
            return -1;
        }
        if (number == -1) {
            navTrace(&mostError, s_file, 1858, -1);
            return -1;
        }
    }
    if (number != -1) {
        deleteNameTarget(number);
        clearDestination(number);
    }
    clearNameTarget(&target);
    int result = preparePoi(owner, &position, &target);
    if (result > 0)
        result = prepareStreet(owner, &position, &target);
    if (result > 0)
        result = prepareCityCenter(owner, &target);
    if (result > 0)
        result = preparePlace(owner, &target);
    if (result > 0)
        result = prepareRoute(owner, &target, &position);
    unsigned sources = readCarPosition(carWay, &carPosition);
    switch (sources) {
    case 0:
        navTrace(&mostWarning, s_noSource, s_store);
        break;
    case 1:
        navTrace(&mostInfo, s_available, s_store, s_twid);
        break;
    case 2:
        navTrace(&mostInfo, s_available, s_store, s_position);
        break;
    case 3:
        navTrace(&mostInfo, s_available, s_store, s_twidAndPosition);
        break;
    }
    for (int attempt = 0; attempt < 2; attempt++) {
        if (result && IS_POSITION(destination->m_position) && !IS_POSITION(target.m_position)) {
            target.m_position = destination->m_position;
            result = 0;
            for (target.m_names.m_count = 0; target.m_names.m_count < destination->m_54; target.m_names.m_count++)
                target.m_names.m_names[target.m_names.m_count] = ((unsigned *)destination->m_56)[target.m_names.m_count];
        } else if (result) {
            navTrace(&mostError, s_file, 1899, 2);
            return -2;
        }
        if (writeNameTarget(number, &target) < 0) {
            navTrace(&mostError, s_file, 1901, 3);
            return -3;
        }
        result = twidsOfNames(number, number, (sources / 2) % 2 ? &carPosition : 0);
        if (result >= 0)
            break;
        navTrace(&mostWarning, s_attemptFailed, attempt);
    }
    int trip = (mostGlobals.m_memory->m_434636 & 0xff) - 1;
    int segment = tripSegmentCount(trip) - 1;
    if (result < 0) {
        navTrace(&mostError, s_file, 1915, 4);
        removeSegment(trip, segment, 0);
        return -4;
    }
    if (readTarget(number, &stored) < 0) {
        navTrace(&mostError, s_file, 1919, 5);
    } else {
        if (IS_POSITION(stored.m_position)) {
            destination->m_position = stored.m_position;
            return 0;
        }
        if (!IS_POSITION(destination->m_position) && stored.m_count > 0) {
            SMostWayAttributes attributes;
            if (xacFirstAttribute(*stored.m_ways & 0xffff7ffe, *stored.m_ways & 1, &attributes))
                navTrace(&mostError, s_file, 1932, *stored.m_ways);
            destination->m_position = attributes.m_position;
        }
    }
    if (!IS_POSITION(destination->m_position)) {
        if (IS_POSITION(position))
            destination->m_position = position;
        else
            navTrace(&mostNotice, s_noPosition);
    }
    if (result < 0)
        removeSegment(trip, segment, 0);
    return result;
}
