/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcmp=0x0804bcd4 strncpy=0x0804b1ac memcpy=0x08049910 strcpy=0x08048cd0 strchr=0x0804ce00 */
#include "mmiMostOrder.h"

typedef struct SMostDetailPage {
    int m_kind;
    char m_event[16];
    int m_color[4];
    int m_value;
    int m_error;
} SMostDetailPage;

typedef struct SCityPath {
    char m_0[2952];
    short m_areas[16];
} SCityPath;

typedef struct SNameSearch {
    int m_name;
    int m_type;
    int m_8[65];
} SNameSearch;

enum { TEXT_SIZE = 224, REFINEMENT_SIZE = 128, AREA_AMOUNT = 16, EVENT_ANSWER = 15, ANY_NAME = 0x3ffff };
enum { NO_NAME = 0x3ffff, LEVEL_AMOUNT = 8, NAME_PLACE = 8, NAME_LAST_PLACE = 10 };
enum { ENTRY_COUNTRY = 1, ENTRY_CITY, ENTRY_STREET };
enum { AREA_LOADED = 1, CITY_FOUND = 2, STREET_GIVEN = 4, STREETS_LOADED = 8, NAMES_VALID = 16 };
enum { LOAD_STREETS = 8, LOAD_NAMES = 128, LOAD_CROSSINGS = 256, LOAD_ALL = 512 };

extern const char s_file[] __asm__("s_09a20a5c");
extern const char s_none[] __asm__("s_09a20ac8");
extern const char s_search[] __asm__("s_09a20ad0");
extern const char s_noText[] __asm__("s_09a20af4");
extern const char s_placeName[] __asm__("s_09a20b14");
extern const char s_noType[] __asm__("s_09a20b24");
extern const char s_refinement[] __asm__("s_09a20b44");
extern const SMostDetailPage searchPage __asm__("s_09a20b7c");
extern const char s_text[] __asm__("s_09a20ba8");
extern const char s_noCountry[] __asm__("s_09a20bb0");
extern const char s_unknownCountry[] __asm__("s_09a20bbc");
extern const char s_noPlace[] __asm__("s_09a20bd4");
extern const char s_event[] __asm__("s_09a20be0");
extern const char s_findPlace[] __asm__("s_09a20bec");
extern const char s_patched[] __asm__("s_09a20bfc");
extern const char s_noPlaceId[] __asm__("s_09a20c24");
extern const char s_ambiguous[] __asm__("s_09a20c34");
extern const char s_unknownStreet[] __asm__("s_09a20c48");
extern const char s_noNames[] __asm__("s_09a20c74");
extern const char s_mixError[] __asm__("s_09a20c88");
extern const char s_noStreet[] __asm__("s_09a20c98");
extern const char s_mixValid[] __asm__("s_09a20cc4");
extern const char s_mixWasValid[] __asm__("s_09a20cd8");
extern const char *functionName __asm__("d_09a60534");

int strcmp(const char *first, const char *second);
char *strcpy(char *target, const char *source);
char *strchr(const char *text, int character);
char *strncpy(char *target, const char *source, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
int getCurrentArea(void) __asm__("FUN_09390b28");
int getCountry(void) __asm__("FUN_09390b4c");
int findFirstName(int area, const char *text, int flags, SNameSearch *search, int country) __asm__("FUN_08283350");
int findNextName(int name, int country, int *next) __asm__("FUN_0827b1b8");
int readNameType(int name, int *type) __asm__("FUN_0827a0f0");
int isNameInside(int name, int other) __asm__("FUN_08278f28");
int parentName(int name, int level, int language, int flags) __asm__("FUN_08eda128");
int findParentName(int name, const char *text, int flags, int *parent, char *parentText, int size) __asm__("FUN_08ed893c");
int readFirstListName(void *list, const char *text, int flags, int *name) __asm__("FUN_08f48984");
int nextListName(void *list, int (*filter)(int name)) __asm__("FUN_08ed8894");
int isStreet(int name) __asm__("FUN_08ef3034");
int isValidId(int id) __asm__("FUN_08282790");
int readFullName(int name, char *text) __asm__("FUN_08279de8");
short getAreaNumber(int area) __asm__("FUN_082827ec");

int xacNameId(unsigned kind, int area, int number) __asm__("FUN_082828dc");
int getCountryCode(void) __asm__("FUN_09390b04");
int findCountryLanguage(const char *name) __asm__("FUN_09390c50");
int selectCountry(const char *name, int language) __asm__("FUN_09390d78");
int findCity(const char *name, const char *refinement, int *id, int amount) __asm__("FUN_09396620");
int readCityPath(void *path, int name) __asm__("FUN_08ed856c");
int openCityNames(void *list, void *path) __asm__("FUN_08ed86b4");
int readListAreas(void *list, int *areas, short *count) __asm__("FUN_08f48220");
int openNameList(void *list, const int *names, int count) __asm__("FUN_08ed8208");
int showDetail(SMostOwner *owner, const SMostDetailPage *page) __asm__("FUN_0938d238");
int mostStartAreaLoad(SMostOwner *owner, SMostEvent *event, const char *name) __asm__("FUN_08ef99fc");
int mostStartSearch(SMostOwner *owner, SMostEvent *event, const char *name, const short *areas, int amount, int size, int isShort)
    __asm__("FUN_08ef9ac8");
const char *mostFindDestinationEntry(const SMostDestination *destination, int kind, const SMostLocationEntry **entry,
    const SMostLocationEntry **addition) __asm__("FUN_08ef2b90");
void mostSetCountry(SMostDestination *destination, const char *text, int value) __asm__("FUN_08ef2bac");
int mostSetCity(SMostDestination *destination, const char *text, const SMostLocationEntry *addition, int value)
    __asm__("FUN_08ef2bec");
int mostCutDestination(SMostDestination *destination, int kind, int isComplete) __asm__("FUN_08ef2c60");

int findStreetFEs(void *list, const char *street, const char *refinement, short *areas) __asm__("FUN_09396a24");
int mostSearchLocation(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_09396c38");

int findCity(const char *place, const char *refinement, int *name, int maximum)
{
    char text[TEXT_SIZE];
    char other[TEXT_SIZE];
    char parentText[TEXT_SIZE];
    SNameSearch search;
    int amount = 0;
    int level;
    if (!place) {
        navTrace(&mostError, s_file, 127, -100);
        return -100;
    }
    if (!name) {
        navTrace(&mostError, s_file, 128, -101);
        return -101;
    }
    strcpy(text, place);
    char *end = strchr(text, '[');
    if (end) {
        refinement = end + 1;
        *end = 0;
        end = strchr(refinement, ']');
        if (end)
            *end = 0;
    }
    level = 0;
    *name = NO_NAME;
    if (findFirstName(getCurrentArea(), text, 0, &search, getCountry()) == -1) {
        navTrace(&mostWarning, s_search, place, refinement ? refinement : s_none, *name, maximum);
        return -1;
    }
    do {
        int id;
        int error;
        amount = 0;
        id = search.m_name;
        if (search.m_type >= NAME_PLACE && search.m_type <= NAME_LAST_PLACE) {
            if (refinement) {
                int parent;
                if (level == 0) {
                    other[0] = 0;
                    findParentName(id, text, 0, &parent, parentText, TEXT_SIZE);
                } else {
                    parent = parentName(id, level, -1, 0);
                    if (isValidId(parent) && readFullName(parent, parentText) == -1) {
                        navTrace(&mostError, s_file, 174, parent);
                        parentText[0] = 0;
                    }
                }
                if (!strcmp(refinement, parentText)) {
                    *name = search.m_name;
                    amount = 1;
                }
            } else {
                *name = search.m_name;
                amount = 1;
            }
        }
        for (error = findNextName(id, getCountry(), &id); !error && isValidId(id); error = findNextName(id, getCountry(), &id)) {
            int type;
            if (readFullName(id, other) == -1) {
                navTrace(&mostNotice, s_noText, s_placeName, id);
                continue;
            }
            if (strcmp(other, text))
                break;
            if (readNameType(id, &type) == -1) {
                navTrace(&mostNotice, s_noType, s_placeName, id);
                continue;
            }
            if (type < NAME_PLACE || type > NAME_LAST_PLACE)
                continue;
            if (refinement) {
                int parent;
                if (level == 0) {
                    findParentName(id, other, 0, &parent, parentText, TEXT_SIZE);
                } else {
                    parent = parentName(id, level, -1, 0);
                    if (isValidId(parent) && readFullName(parent, parentText) == -1) {
                        navTrace(&mostError, s_file, 225, parent);
                        parentText[0] = 0;
                    }
                }
                if (strcmp(refinement, parentText))
                    continue;
            }
            if (!isValidId(*name)) {
                *name = id;
            } else if (isNameInside(*name, id)) {
                *name = id;
                continue;
            }
            if (maximum > 0 && ++amount >= maximum)
                break;
        }
        level++;
        if (amount > 0)
            break;
    } while (level <= LEVEL_AMOUNT);
    if (amount != 1)
        navTrace(&mostNotice, s_search, place, refinement ? refinement : s_none, *name, maximum);
    return amount;
}

int findStreetFEs(void *list, const char *street, const char *refinement, short *areas)
{
    char name[TEXT_SIZE];
    char text[TEXT_SIZE];
    int id;
    int i;
    for (i = 0; street[i] && i < TEXT_SIZE - 1; i++) {
        if (street[i] == '[') {
            text[i] = 0;
            refinement = &text[i + 1];
        } else if (street[i] == ']') {
            break;
        } else {
            text[i] = street[i];
        }
    }
    text[i] = 0;
    if (refinement)
        navTrace(&mostDebug, s_refinement, refinement);
    if (readFirstListName(list, text, 0, &id)) {
        navTrace(&mostWarning, s_file, 307, -1);
        return -1;
    }
    if (!isStreet(id))
        id = nextListName(list, isStreet);
    if (!isValidId(id)) {
        navTrace(&mostWarning, s_file, 312, -2);
        return -2;
    }
    if (readFullName(id, name)) {
        navTrace(&mostWarning, s_file, 314, id);
        return -3;
    }
    if (strcmp(text, name)) {
        navTrace(&mostWarning, s_file, 316, -4);
        return -4;
    }
    areas[0] = getAreaNumber(id);
    int amount = 1;
    while (amount < AREA_AMOUNT) {
        id = nextListName(list, isStreet);
        if (!isValidId(id))
            break;
        if (readFullName(id, name)) {
            navTrace(&mostWarning, s_file, 327, id);
            break;
        }
        if (strcmp(name, text))
            break;
        areas[amount] = getAreaNumber(id);
        for (i = 0; i < amount && areas[i] != areas[amount]; i++)
            ;
        if (i == amount)
            amount++;
    }
    return amount;
}

static inline int isFlagSet(unsigned flags, const int flag)
{
    return (flags >> flag) & 1;
}

static inline int isFlagClear(unsigned flags, const int flag)
{
    return !((flags >> flag) & 1);
}

static inline void cutRefinement(char *text)
{
    char *current = text;
    while (*current) {
        while (*current && *current != '(')
            current++;
        char *start = current;
        if (*current) {
            int hasDigit = 0;
            current++;
            while (*current && *current != ')') {
                switch ((unsigned char)(*current - '0')) {
                case 0 ... 9:
                    hasDigit = 1;
                    break;
                default:
                    hasDigit = hasDigit != 0;
                }
                current++;
            }
            if (*current && !current[1]) {
                if (hasDigit) {
                    while (start != text && *start != ' ')
                        start--;
                    *start = 0;
                    break;
                }
            }
        }
    }
}

static inline void setAreas(const SCityPath *path, SMostDestination *destination)
{
    int i;
    for (i = 0; i < AREA_AMOUNT && path->m_areas[i] != -1; i++)
        ((int *)destination->m_56)[i] = xacNameId(0x80000000, path->m_areas[i], ANY_NAME);
    destination->m_54 = i;
}

static inline void filterAreas(short *count, int *ids, const short *areas, int amount)
{
    short found = 0;
    int size = *count;
    for (int i = 0; i < size; i++) {
        int area = getAreaNumber(ids[i]);
        int j;
        for (j = 0; area != areas[j] && j < amount; j++)
            ;
        if (j < amount)
            ids[found++] = ids[i];
    }
    *count = found;
}

int mostSearchLocation(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    short areas[AREA_AMOUNT];
    SMostDetailPage page;
    char refinement[REFINEMENT_SIZE];
    const SMostLocationEntry *countryEntry;
    const SMostLocationEntry *cityEntry;
    const SMostLocationEntry *addition;
    const SMostLocationEntry *oldEntry;
    const SMostLocationEntry *oldAddition;
    int cityId;
    SMostContext *context = owner->m_context;
    memcpy(&page, &searchPage, sizeof(page));
    memcpy(page.m_event, *(const char **)event, sizeof(page.m_event));
    if (answer) {
        if (answer->m_kind == EVENT_ANSWER) {
            switch (mostCheckAnswer(owner, answer)) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
                return 1;
            default:
                owner->m_context->m_searchState = 0;
                page.m_error = -1;
                showDetail(owner, &page);
                return -4;
            }
        }
    } else {
        owner->m_context->m_searchState &= ~(AREA_LOADED | STREET_GIVEN | STREETS_LOADED);
        mostCutDestination(&owner->m_context->m_destination, ENTRY_CITY, 1);
    }
    const char *country = mostFindEntry(&owner->m_context->m_location, ENTRY_COUNTRY, &countryEntry, 0);
    if (!country) {
        navTrace(&mostWarning, s_text, functionName, s_noCountry);
        page.m_error = -1;
        showDetail(owner, &page);
        return -3;
    }
    if (findCountryLanguage(country)) {
        if (!mostFindDestinationEntry(&owner->m_context->m_destination, ENTRY_COUNTRY, 0, 0))
            mostSetCountry(&owner->m_context->m_destination, country, getCountryCode());
    } else {
        if (selectCountry(country, 0) < 0) {
            navTrace(&mostError, s_unknownCountry, functionName, country);
            page.m_error = -1;
            showDetail(owner, &page);
            return -3;
        }
        mostSetCountry(&owner->m_context->m_destination, country, getCountryCode());
        owner->m_context->m_searchState &= ~31;
    }
    const char *city = mostFindEntry(&owner->m_context->m_location, ENTRY_CITY, &cityEntry, &addition);
    if (!city) {
        navTrace(&mostNotice, s_text, functionName, s_noPlace);
        showDetail(owner, &page);
        return 0;
    }
    const char *oldCity = mostFindDestinationEntry(&owner->m_context->m_destination, ENTRY_CITY, &oldEntry, &oldAddition);
    if (!oldCity || strcmp(oldCity, city) || (oldAddition && addition && strcmp(oldAddition->m_text, addition->m_text))) {
        mostSetCity(&owner->m_context->m_destination, city, addition, ANY_NAME);
        owner->m_context->m_searchState &= ~31;
    }
    if (isFlagClear(owner->m_context->m_searchState, 0)) {
        owner->m_context->m_searchState = AREA_LOADED;
        if (mostStartAreaLoad(owner, event, s_event)) {
            page.m_error = -1;
            showDetail(owner, &page);
            return -1;
        }
        return 0;
    }
    if (isFlagClear(owner->m_context->m_searchState, 1)) {
        cityId = cityEntry->m_value;
        if (!cityId || !isValidId(cityId)) {
            navTrace(&mostInfo, s_text, functionName, s_findPlace);
            int amount;
            if (addition) {
                strncpy(refinement, addition->m_text, sizeof(refinement));
                cutRefinement(refinement);
                navTrace(&mostInfo, s_patched, addition, refinement);
                amount = findCity(city, refinement, &cityId, 2);
            } else {
                amount = findCity(city, 0, &cityId, 2);
            }
            if (amount <= 0) {
                navTrace(&mostWarning, s_text, functionName, s_noPlaceId);
                page.m_error = -1;
                showDetail(owner, &page);
                return -4;
            }
            if (amount > 1)
                navTrace(&mostNotice, s_text, functionName, s_ambiguous);
        }
        int id = readCityPath(owner->m_context->m_4, cityId);
        if (!isValidId(id)) {
            owner->m_context->m_searchState = 0;
            page.m_error = -1;
            showDetail(owner, &page);
            return -4;
        }
        owner->m_context->m_searchState |= CITY_FOUND;
        mostSetCity(&owner->m_context->m_destination, city, addition, id);
        setAreas((const SCityPath *)owner->m_context->m_4, &owner->m_context->m_destination);
        owner->m_context->m_searchState &= ~(STREET_GIVEN | STREETS_LOADED | NAMES_VALID);
    }
    int amount;
    const char *street = mostFindEntry(&context->m_location, ENTRY_STREET, 0, 0);
    if (street && *street && (isFlagSet(owner->m_context->m_9364, 9) || isFlagSet(owner->m_context->m_9364, 3))
        && isFlagClear(owner->m_context->m_searchState, 2) && owner->m_context->m_destination.m_54 > 1) {
        owner->m_context->m_searchState &= ~(STREETS_LOADED | NAMES_VALID);
        owner->m_context->m_searchState |= STREET_GIVEN;
        if (isFlagClear(owner->m_context->m_9364, 7)) {
            navTrace(&mostNotice, s_file, 556, owner->m_context->m_9364);
            owner->m_context->m_9364 |= LOAD_NAMES;
        }
        if (isFlagClear(owner->m_context->m_9364, 8)) {
            navTrace(&mostNotice, s_file, 557, owner->m_context->m_9364);
            owner->m_context->m_9364 |= LOAD_CROSSINGS;
        }
        if (mostStartSearch(owner, event, s_event, 0, 0, LOAD_NAMES | LOAD_CROSSINGS, 1)) {
            page.m_error = -1;
            showDetail(owner, &page);
            return -1;
        }
        return 0;
    }
    if (isFlagClear(owner->m_context->m_searchState, 3)) {
        owner->m_context->m_searchState &= ~NAMES_VALID;
        owner->m_context->m_searchState |= STREETS_LOADED;
        owner->m_context->m_9364 |= LOAD_NAMES | LOAD_CROSSINGS;
        if (isFlagSet(owner->m_context->m_searchState, 2)) {
            openCityNames(owner->m_context->m_2988, owner->m_context->m_4);
            amount = findStreetFEs(owner->m_context->m_2988, street, 0, areas);
            if (amount <= 0)
                navTrace(&mostWarning, s_unknownStreet, street, owner->m_context->m_streetAmount);
            if (mostStartSearch(owner, event, s_event, areas, amount, 0, 0)) {
                page.m_error = -1;
                showDetail(owner, &page);
                return -1;
            }
            return 0;
        }
        if (mostStartSearch(owner, event, s_event, 0, 0, 0, 0)) {
            page.m_error = -1;
            showDetail(owner, &page);
            return -1;
        }
        return 0;
    }
    if (isFlagClear(owner->m_context->m_searchState, 1)) {
        navTrace(&mostFailure, s_text, functionName, s_noNames);
        page.m_error = -1;
        showDetail(owner, &page);
        return -4;
    }
    if (isFlagClear(owner->m_context->m_searchState, 4)) {
        if (openCityNames(owner->m_context->m_2988, owner->m_context->m_4)) {
            navTrace(&mostFailure, s_text, functionName, s_mixError);
            page.m_error = -1;
            showDetail(owner, &page);
            return -4;
        }
        owner->m_context->m_searchState |= NAMES_VALID;
        if (readListAreas(owner->m_context->m_2988, (int *)owner->m_context->m_destination.m_56, &owner->m_context->m_destination.m_54)) {
            navTrace(&mostWarning, s_file, 639, -1);
            owner->m_context->m_destination.m_54 = 0;
        }
        if (isFlagSet(owner->m_context->m_searchState, 2)) {
            amount = findStreetFEs(owner->m_context->m_2988, street, 0, areas);
            if (amount > 0) {
                filterAreas(&owner->m_context->m_destination.m_54, (int *)owner->m_context->m_destination.m_56, areas, amount);
                if (owner->m_context->m_destination.m_54 <= 0)
                    navTrace(&mostError, s_file, 648, -1);
                if (openNameList(owner->m_context->m_2988, (const int *)owner->m_context->m_destination.m_56, owner->m_context->m_destination.m_54))
                    navTrace(&mostWarning, s_file, 649, -1);
            } else {
                navTrace(&mostWarning, s_noStreet, functionName, street);
            }
        }
        navTrace(&mostDebug, s_text, functionName, s_mixValid);
        page.m_value = 1;
        showDetail(owner, &page);
        return 0;
    }
    navTrace(&mostDebug, s_text, functionName, s_mixWasValid);
    page.m_value = 2;
    showDetail(owner, &page);
    return 0;
}
