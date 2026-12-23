#ifndef CLWTPOIROUTESEARCHER_H
#define CLWTPOIROUTESEARCHER_H

#pragma interface

#include "CLwtPoiSearch.h"

class CRouteWay;

class CLwtPoiSearchArea {
public:
    CLwtPoiSearchArea();
    void reset() __asm__("FUN_08301d58");
    void extend(const CLwtPoiSearchArea &other) __asm__("FUN_08f26e50");
    int contains(int x, int y) const __asm__("FUN_08cd1464");

    int m_layer;
    int m_type;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
};

class CLwtPoiRouteSearcherBase : public CLwtPoiSearcherBase {
public:
    enum { AreaAmount = 30 };

    CLwtPoiRouteSearcherBase(CISLitSearchPool *pool, CLwtPoiDatabase *database, CRouteWay *way, const SLwtPoiRequest &request);
    virtual ~CLwtPoiRouteSearcherBase();
    virtual void cancel() __asm__("FUN_08f27070");
    virtual int isSorted() __asm__("FUN_08f26b8c");
    virtual int isRefined() __asm__("FUN_08f2680a");
    virtual int isRestarting() __asm__("FUN_08f2681a");
    virtual int getDistance() __asm__("FUN_08f2682a");
    virtual void searchAreas() = 0;

    int containsPosition(int x, int y) const __asm__("FUN_08f27088");
    int readLink(unsigned link) __asm__("FUN_08f270e8");
    int searchRoute() __asm__("FUN_08f27164");
    void finishAreas() __asm__("FUN_08f26fec");

    CISLitSearchPool *m_pool;
    CLwtPoiDatabase *m_database;
    CLwtPoiSearchTarget *m_target;
    CRouteWay *m_way;
    SLwtPosition m_position;
    int m_width;
    unsigned m_length;
    int m_distance;
    int m_maximum;
    int m_isFailed;
    SLwtPosition m_linkEnd;
    SLwtPosition m_areaStart;
    int m_linkLength;
    unsigned m_areaAmount;
    CLwtPoiSearchArea m_areas[AreaAmount];
    CLwtPoiSearchArea m_area;
    CLwtPoiSearchArea m_lastArea;
    CLwtPoiSearchArea m_searchedArea;
    int m_range;
    int m_finishedAmount;
    int m_isCancelled;
};

class CLwtPoiRouteGeoSearcher : public CLwtPoiRouteSearcherBase, public CLwtPoiLocationTarget {
public:
    CLwtPoiRouteGeoSearcher(CISLitSearchPool *pool, CLwtPoiDatabase *database, CRouteWay *way, const SLwtPoiRequest &request);
    ~CLwtPoiRouteGeoSearcher();
    virtual int search(CLwtPoiSearchTarget *target) __asm__("FUN_08f26ac0");
    virtual int isSorted() __asm__("FUN_08f2683a");
    virtual void searchAreas() __asm__("FUN_08f26ad8");
    virtual int addLocation(const CISLitLocation &location, int x, int y, short type, short number, int range, CISLitDatabaseIterator *iterator)
        __asm__("FUN_08f269a8");

    CISLitColumns *getColumns() __asm__("FUN_08f1c70c");

private:
    CISLitColumns m_columns;
};

class CLwtPoiRouteSearcher : public CLwtPoiRouteSearcherBase, public CLwtPoiTileTarget {
public:
    CLwtPoiRouteSearcher(CISLitSearchPool *pool, CLwtPoiDatabase *database, CRouteWay *way, const SLwtPoiRequest &request);
    ~CLwtPoiRouteSearcher();
    virtual int search(CLwtPoiSearchTarget *target) __asm__("FUN_08f26d84");
    virtual void searchAreas() __asm__("FUN_08f26dc4");
    virtual int addPoi(const char *name, const char *details, int x, int y, int type, int number, CISLitDatabaseIterator *iterator) __asm__("FUN_08f26c44");
    virtual int isActive() __asm__("FUN_08f26d6c");

    void setNumber(int number) __asm__("FUN_08f1c6f8");

private:
    int m_number;
    int m_reserved[1105];
};

#endif
