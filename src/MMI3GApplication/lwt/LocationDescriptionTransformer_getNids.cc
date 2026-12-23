/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/xac -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN10CVidSearchC1Ev=0x08f28e30 _ZN10CVidSearchD1Ev=0x0820e4e4 _ZN14SNearestSearchC1Ev=0x08ef2928 */
#pragma interface

#include "CVidSearch.h"
#include "CXacDb.h"
#include "LocationDescriptionTransformer.h"
#include "lwtTracing.h"

struct CNdlContext {
    void disable() __asm__("FUN_08f0bba0");
    void enable() __asm__("FUN_08f0bbb6");
};

struct SNdlPlace {
    const char *m_file;
    int m_line;
    const char *m_function;
};

class CNdlManager {
public:
    CNdlContext *getContext() __asm__("FUN_082343d4");
    void lock(const SNdlPlace *place, CNdlContext *context) __asm__("FUN_082344d4");
    void unlock(const SNdlPlace *place, int line, CNdlContext *context) __asm__("FUN_082343f0");
};

struct SNearestSearch {
    enum { TypesPlaces = 3072 };

    SNearestSearch();
    void setText(const char *text) __asm__("FUN_08f287d0");
    void setTarget() __asm__("FUN_0938bd9c");

    int m_values[4];
    int m_types;
    int m_country;
    int m_reserved[78];
};

struct SNidWayEnds {
    SLwtPosition m_start;
    int m_12;
    SLwtPosition m_end;
    int m_28[10];
};

enum { NoName = 0x3ffff, WayMask = 0x7ffe, NameTypeMask = 0xf0000000, NameTypeRoad = 0x80000000, Unlimited = 0x7fffffff };
enum { RadiusRoad = 50, RadiusPlace = 200, RadiusWide = 1000, ModePlace = 1, ModeName = 7 };
enum { TypesCode = 1024, TypesPlace = 2048, TypesName = 2049, LevelAmount = 10 };

CNdlManager *getNdlManager() __asm__("FUN_08234938");
int getNdlDatabase() __asm__("FUN_08210c08");
CXacDb *getXacDatabase(int database) __asm__("FUN_0823423e");
int tmcCountryOfArea(int area) __asm__("FUN_0827e02c");
int isNameId(unsigned name) __asm__("FUN_08282790");
int readWayEnds(unsigned way, int isReverse, SNidWayEnds *ends) __asm__("FUN_082731a4");
int readNameLevel(unsigned name, int *level) __asm__("FUN_0827a0f0");
int measureLine(SLwtPosition *from, SLwtPosition *to, const SLwtPosition *point) __asm__("FUN_0827cc10");
void getGroupRange(unsigned block, short *area, short *layer) __asm__("FUN_08ea4174");
unsigned findLevelName(const unsigned *way, const char *name, const char *text, int level, int country) __asm__("FUN_08ef3864");
unsigned findNearestName(SNearestSearch *search, const unsigned *way, const SLwtPosition *from, const SLwtPosition *to) __asm__("FUN_08ef39a0");
int findFirstLink(int *search, void *link, const void *minimum, const void *maximum) __asm__("FUN_08272044");

extern bool hasManager __asm__("d_09d669a0");
extern CNdlManager *manager __asm__("d_09d669a8");
extern CNdlContext *context __asm__("d_09a5c29c");
extern const SNdlPlace namePlace __asm__("d_09923240");
extern const SNdlPlace anyNamePlace __asm__("d_0992324c");
extern const SNdlPlace levelPlace __asm__("d_09923258");
extern const SNdlPlace nearestPlace __asm__("d_09923264");
extern const SNdlPlace roadPlace __asm__("d_09923270");
extern const SNdlPlace wideRoadPlace __asm__("d_0992327c");
extern const SNdlPlace nearestRoadPlace __asm__("d_09923288");
extern const char anyName[] __asm__("d_09922f78");
extern const char noXacDatabase[] __asm__("s_09922f7c");

static inline int isWay(unsigned way)
{
    return way & WayMask;
}

static inline int isEither(int value, int first, int second)
{
    return (value == first) | (value == second);
}

static inline int isEqual(int first, int second)
{
    return first == second;
}

static inline int isDifferent(int first, int second)
{
    return first != second;
}

static inline int isGreater(int value, int minimum)
{
    return value > minimum;
}

static inline int isSet(int value)
{
    return value != 0;
}

static inline int isGiven(const char *text)
{
    return text != 0;
}

static inline int hasFeature(const SXacGridFeature &feature)
{
    return feature.m_amount != 0;
}

void LocationDescriptionTransformer::getNidsAtPosition(const SLocationDescription *description, int *const country, unsigned *const road, unsigned *const place, unsigned *const way)
{
    if (!hasManager) {
        manager = getNdlManager();
        hasManager = true;
    }
    if (!context)
        context = manager->getContext();
    const char *name = description->getName().getText();
    unsigned roadWay = 0;
    *way = 0;
    CVidSearch search;
    *country = 0;
    *road = *place = NoName;
    *way = 0;
    unsigned foundWay = 0;
    search.m_area.m_center = *(const SSearchPoint *)&description->m_position;
    search.setFindFirst(findFirstLink);
    int radius;
    if (isEither(description->m_kind, SLocationDescription::KindRoad, SLocationDescription::KindPosition)) {
        radius = RadiusPlace;
        search.getArea().m_types.set(TypesCode);
    } else {
        radius = RadiusRoad;
        if (description->m_kind == SLocationDescription::KindCoordinates)
            name = 0;
        else
            search.m_area.m_types.set(TypesName);
    }
    if (context)
        context->disable();
    search.getArea().m_levels.setMode(ModeName);
    manager->lock(&namePlace, context);
    *way = search.find(*(const SSearchPoint *)&description->m_position, radius, name);
    manager->unlock(&namePlace, 193, context);
    if (isEqual(*way & WayMask, 0) & isGiven(name) && *name) {
        manager->lock(&anyNamePlace, context);
        *way = search.find(*(const SSearchPoint *)&description->m_position, radius, anyName);
        manager->unlock(&anyNamePlace, 198, context);
    }
    if (isWay(*way)) {
        foundWay = *way;
        if (isEither(description->m_kind, SLocationDescription::KindRoad, SLocationDescription::KindPosition)) {
            manager->lock(&levelPlace, context);
            *place = findLevelName(way, name, name, LevelAmount, description->m_country);
            manager->unlock(&levelPlace, 210, context);
        } else {
            SNearestSearch nearest;
            nearest.setText(name);
            nearest.m_country = description->m_country;
            if (description->m_isTarget)
                nearest.setTarget();
            manager->lock(&nearestPlace, context);
            *place = findNearestName(&nearest, way, &description->m_from, &description->m_to);
            manager->unlock(&nearestPlace, 223, context);
        }
    }
    if (isNameId(*place) && (*place & NameTypeMask) == NameTypeRoad) {
        roadWay = *way;
        *road = *place;
    } else {
        search.getArea().m_types.set(TypesPlace);
        search.getArea().m_levels.setMode(ModePlace);
        manager->lock(&roadPlace, context);
        roadWay = search.find(*(const SSearchPoint *)&description->m_position, RadiusPlace, anyName);
        manager->unlock(&roadPlace, 241, context);
        if (!isWay(roadWay)) {
            manager->lock(&wideRoadPlace, context);
            roadWay = search.find(*(const SSearchPoint *)&description->m_position, RadiusWide, anyName);
            manager->unlock(&wideRoadPlace, 247, context);
        }
        if (isWay(roadWay)) {
            SNearestSearch nearest;
            nearest.m_types = SNearestSearch::TypesPlaces;
            nearest.m_country = description->m_country;
            if (description->m_isTarget)
                nearest.setTarget();
            manager->lock(&nearestRoadPlace, context);
            *road = findNearestName(&nearest, &roadWay, &description->m_from, &description->m_to);
            manager->unlock(&nearestRoadPlace, 262, context);
        }
    }
    int distance = Unlimited;
    SNidWayEnds ends;
    if (isWay(*way) && isNameId(*place)) {
        int level;
        if (!readWayEnds(*way, 1, &ends) && !readNameLevel(*place, &level)) {
            distance = measureLine(&ends.m_start, &ends.m_end, &description->m_position);
            if (isEither(description->m_kind, SLocationDescription::KindRoad, SLocationDescription::KindPosition)) {
                if (isDifferent(level, 10) | isGreater(distance, RadiusPlace))
                    *place = NoName;
            } else {
                if (((isDifferent(level, 11) & isSet(level)) && level != 3 && level != 12) || distance > RadiusRoad)
                    *place = NoName;
            }
        } else {
            *place = NoName;
        }
    }
    if (isWay(roadWay) && isNameId(*road)) {
        if (*way != roadWay) {
            if (!readWayEnds(roadWay, 1, &ends))
                distance = measureLine(&ends.m_start, &ends.m_end, &description->m_position);
        }
        if (distance > RadiusWide)
            *road = NoName;
        else if (!isWay(foundWay))
            foundWay = roadWay;
    }
    if (isWay(foundWay)) {
        short area;
        short layer;
        getGroupRange(foundWay >> 16, &area, &layer);
        *country = tmcCountryOfArea(area);
    }
    if (!*country) {
        CXacDb *database = getXacDatabase(getNdlDatabase());
        if (database) {
            SXacGridNeighbours neighbours = database->getFeAtGeoPos(description->m_position.m_x, description->m_position.m_y);
            if (hasFeature(neighbours.m_features[4]))
                *country = tmcCountryOfArea((short)neighbours.m_features[4].m_feature);
        } else {
            lwtTrace(lwtTraceInfo, noXacDatabase);
        }
    }
    if (context)
        context->enable();
}
