/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12CLimLocationC1Ev=0x08f09bd8 _ZN12CLimIteratorD1Ev=0x0820ed16 _ZN13CCrossingAreaC1Ev=0x08f0badc _ZN12CHouseSearchC1Ev=0x08f0bb60 _ZN15CCrossingSearchC1Ev=0x08ef37c8 _ZN17CCrossingIteratorD1Ev=0x08272068 __movstrSI12_i4=0x0804d180 memset=0x0804b7cc memcpy=0x08049910 _ZGVZ12findCrossingPKjiPKcS2_RK9SNavPointS5_RS3_PjjE14crossingLoader=0x09d5e710 _ZZ12findCrossingPKjiPKcS2_RK9SNavPointS5_RS3_PjjE14crossingLoader=0x09d5e730 */
#include "CLimLocationSearch.h"

extern "C" {
void *memset(void *target, int value, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
}

enum { Unlimited = 0x7fffffff, NoName = 0x3ffff, NotFound = -1, SearchDistance = 100 };

struct SCrossingLink {
    int m_0[17];
};

struct SCrossingFilter {
    int m_0[20];
};

struct SCrossingStreet {
    int m_kind;
    int m_text;
};

class CCrossingArea {
public:
    CCrossingArea();
    void setArea(const SNavPoint &minimum, SNavPoint maximum) __asm__("FUN_08f0baa8");
    int setStreet(const char *text, int *kind, int *size) __asm__("FUN_08ef2a6c");
    const SNavPoint &getPosition() const __asm__("FUN_08f0bac8");
    unsigned getCrossing() const __asm__("FUN_08ef29d4");
    int search(const unsigned *flags, int amount) __asm__("FUN_0938b81c");

    int m_kind;
    int m_size;
    SNavPoint m_center;
    SNavPoint m_minimum;
    SNavPoint m_maximum;
    int m_44;
    SNavPoint m_position;
    SCrossingLink m_link;
    unsigned m_name;
    unsigned m_crossing;
    int m_distance;
    int m_crossingKind;
    int m_crossingSize;
    SCrossingFilter m_filter;
    int m_228;
    int m_232;
};

class CCrossingIterator {
public:
    ~CCrossingIterator();

private:
    int m_0[5];
};

class CStreetWays {
public:
    CStreetWays();

    unsigned m_street;

private:
    int m_4[34];
    CCrossingIterator m_iterator;
};

class CCrossingSearch : public CCrossingArea {
public:
    CCrossingSearch();
    int findNext(int *first, int *second) __asm__("FUN_08ef3b18");

    CStreetWays m_ways;
    int m_nearest;
    int m_400;
};

class CHouseSearch {
public:
    CHouseSearch();
    int setArea(int minimumX, int minimumY, int maximumX, int maximumY) __asm__("FUN_0938bde4");
    int getDistance(const unsigned *name) __asm__("FUN_0938be30");

private:
    int m_minimumX;
    int m_minimumY;
    int m_maximumX;
    int m_maximumY;
    int m_distance;
    int m_index;
    int m_24;
    SNavPoint m_minimum;
    SNavPoint m_maximum;
    int m_52;
};

extern const SNdlPlace housePlace __asm__("d_0991e614");
extern const SNdlPlace streetPlace __asm__("d_0991e630");
extern const SNdlPlace crossingPlace __asm__("d_0991e650");
extern const SNdlPlace areaPlace __asm__("d_0991e65c");
extern bool hasHouseLoader __asm__("d_09d5e718");
extern bool hasStreetLoader __asm__("d_09d5e720");
extern CNdlSharedLoader *houseLoader __asm__("d_09d5e728");
extern CNdlSharedLoader *streetLoader __asm__("d_09d5e72c");
extern CNdlContext *houseContext __asm__("d_09a5c164");
extern CNdlContext *streetContext __asm__("d_09a5c168");
extern CNdlContext *crossingContext __asm__("d_09a5c16c");

typedef int (*FindLinkFunction)(void *search, void *link, const SNavPoint *minimum, const SNavPoint *maximum);

int findFirstLink(void *search, void *link, const SNavPoint *minimum, const SNavPoint *maximum) __asm__("FUN_08272044");
int findStreetsInCity(const SNavPoint *position, int distance, const char *street, const char *city, unsigned *link,
                      unsigned *names, int maximum, FindLinkFunction find) __asm__("FUN_0938c3ac");
int findStreetsNear(const SNavPoint *position, int distance, const char *street, unsigned *link, unsigned *names, int maximum,
                    FindLinkFunction find) __asm__("FUN_0938c7b8");
int findStreets(const SNavPoint *position, int distance, const char *street, unsigned *link, unsigned *names, int maximum) __asm__("FUN_08ed9a94");
int addSameNames(unsigned *names, short count, short maximum) __asm__("FUN_08eda1f0");
int findSelection(const unsigned *names, int count, int number) __asm__("FUN_08ed871c");
int positionOfHouse(unsigned name, int number, int letter, unsigned *way, SNavPoint *point, char *side) __asm__("FUN_08ed78ec");
void enterContext(CNdlContext *context) __asm__("FUN_08f0bba0");
void leaveContext(CNdlContext *context) __asm__("FUN_08f0bbb6");
bool locate(const CLimList *list, CLimArea *area) __asm__("FUN_08f0c180");

void CLimArea::extend(int x, int y)
{
    if (m_minimumX > x)
        m_minimumX = x;
    if (m_minimumY > y)
        m_minimumY = y;
    if (m_maximumX < x)
        m_maximumX = x;
    if (m_maximumY < y)
        m_maximumY = y;
}

void CCrossingArea::setArea(const SNavPoint &minimum, SNavPoint maximum)
{
    m_minimum = minimum;
    m_maximum = maximum;
}

CCrossingArea::CCrossingArea()
    : m_kind(0), m_size(0), m_center(noPoint), m_minimum(noPoint), m_maximum(noPoint), m_44(0), m_position(noPoint)
{
    memset(&m_link, 0, sizeof m_link);
    m_name = NoName;
    m_crossing = NoName;
    m_distance = Unlimited;
    m_crossingKind = 0;
    m_crossingSize = 0;
    memset(&m_filter, 0, sizeof m_filter);
    m_228 = 0;
    m_232 = 0;
}

CHouseSearch::CHouseSearch()
    : m_minimumX(0), m_minimumY(0), m_maximumX(0), m_maximumY(0), m_distance(0), m_index(NotFound), m_24(0), m_minimum(noPoint), m_maximum(noPoint), m_52(0)
{
}

int findHouse(const unsigned *names, int count, int number, SNavPoint *position, const CLimArea *area)
{
    int result = NotFound;
    int nearest = Unlimited;
    int next = 0;
    CHouseSearch search;
    unsigned way = 0;
    char side = 0;
    if (!hasHouseLoader) {
        houseLoader = getNdlLoader();
        hasHouseLoader = true;
    }
    if (!houseContext)
        houseContext = houseLoader->getContext();
    houseLoader->lock(&housePlace, houseContext);
    search.setArea(area->m_minimumX, area->m_minimumY, area->m_maximumX, area->m_maximumY);
    int i = findSelection(names, count, number);
    while (i < count) {
        int distance = search.getDistance(&names[i]);
        if (nearest > distance && !positionOfHouse(names[i], number, 0, &way, position, &side) && (side == 'L' || side == 'R') != 0) {
            nearest = distance;
            result = i;
        }
        i++;
        next = findSelection(names + i, count - i, number);
        if (next < 0)
            i = count;
        else
            i += next;
    }
    houseLoader->unlock(&housePlace, 337, houseContext);
    return result;
}

int collectStreets(const CLimLocation *location, unsigned *names, int maximum, unsigned *flags)
{
    int count = 0;
    if (!hasStreetLoader) {
        streetLoader = getNdlLoader();
        hasStreetLoader = true;
    }
    if (!streetContext)
        streetContext = streetLoader->getContext();
    if (streetContext)
        enterContext(streetContext);
    streetLoader->lock(&streetPlace, streetContext);
    count = findStreetsInCity(location->getPoint(0), SearchDistance, location->getStreet(), location->getCity(), 0, names, maximum, findFirstLink);
    if (count <= 0) {
        count = findStreetsNear(location->getPoint(0), SearchDistance, location->getStreet(), 0, names, maximum, findFirstLink);
        if (count <= 0)
            count = findStreets(location->getPoint(0), SearchDistance, location->getStreet(), 0, names, maximum);
    }
    streetLoader->unlock(&streetPlace, 279, streetContext);
    if (streetContext)
        leaveContext(streetContext);
    return addSameNames(names, count, maximum);
}

bool locate(const CLimList *list, CLimArea *area)
{
    enum { MaximumNames = 50 };

    CLimLocation location;
    for (CLimIterator i = list->begin(); i != list->end(); ++i)
        location.read(*i);
    SNavPoint position = noPoint;
    unsigned flags = 0;
    unsigned names[MaximumNames];
    int count = collectStreets(&location, names, MaximumNames, &flags);
    int index;
    if (location.getHouse()) {
        index = findHouse(names, count, location.getHouse(), &position, area);
    } else {
        SNavPoint minimum = noPoint;
        SNavPoint maximum = noPoint;
        SNavCorner corners[2];
        memcpy(corners, location.getArea(), sizeof corners);
        minimum.m_x = corners[0].m_x;
        minimum.m_y = corners[0].m_y;
        maximum.m_x = corners[1].m_x;
        maximum.m_y = corners[1].m_y;
        position.m_x = location.getPoint(0)->m_x;
        position.m_y = location.getPoint(0)->m_y;
        index = findCrossing(names, count, location.getName(), location.getStreet(), minimum, maximum, position, 0, flags);
    }
    if (index >= 0) {
        area->extend(position.m_x, position.m_y);
        area->m_x = position.m_x;
        area->m_y = position.m_y;
        return true;
    }
    return false;
}

int findCrossing(const unsigned *names, int count, const char *name, const char *street, const SNavPoint &minimum,
                 const SNavPoint &maximum, SNavPoint &position, unsigned *crossing, unsigned flags)
{
    int result = NotFound;
    static CNdlSharedLoader *crossingLoader = getNdlLoader();
    if (!crossingContext)
        crossingContext = crossingLoader->getContext();
    CCrossingSearch search;
    position = noPoint;
    search.setStreet(name, &search.m_kind, &search.m_size);
    search.setStreet(street, &search.m_crossingKind, &search.m_crossingSize);
    for (int i = 0; i < count; i++) {
        search.m_ways.m_street = names[i];
        crossingLoader->lock(&crossingPlace, crossingContext);
        int first;
        int second;
        int isFound = search.findNext(&first, &second);
        crossingLoader->unlock(&crossingPlace, 366, crossingContext);
        if (isFound) {
            position = search.getPosition();
            if (crossing)
                *crossing = search.getCrossing();
            result = i;
        }
    }
    if (!position.m_x && !position.m_y && flags & 0x7ffe) {
        CCrossingArea area;
        area.setStreet(name, &area.m_kind, &area.m_size);
        area.setStreet(street, &area.m_crossingKind, &area.m_crossingSize);
        area.setArea(minimum, maximum);
        crossingLoader->lock(&areaPlace, crossingContext);
        int isFound = area.search(&flags, 1) != Unlimited;
        crossingLoader->unlock(&areaPlace, 387, crossingContext);
        if (isFound) {
            position = area.getPosition();
            if (crossing)
                *crossing = area.getCrossing();
            result = 0;
        }
    }
    return result;
}
