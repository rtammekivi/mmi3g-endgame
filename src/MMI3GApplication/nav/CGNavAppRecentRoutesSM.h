#ifndef CGNAVAPPRECENTROUTESSM_H
#define CGNAVAPPRECENTROUTESSM_H

#pragma interface
#include "CGNavAppStateMachines.h"

class CGNavAppRecentRouteList {
public:
    CGNavAppRecentRouteList();
    ~CGNavAppRecentRouteList();
    CNavRoute &at(int index) __asm__("FUN_08da9f4c");
    void append(const CNavRoute &route) __asm__("FUN_08daaa08");
    void insert(int index, int count, const CNavRoute *routes) __asm__("FUN_08daa898");
    void remove(int first, int last) __asm__("FUN_08daa58c");
    void clear() __asm__("FUN_08dab208");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    CNavRoute *m_items;
    CNavRoute m_default;
};

class CGNavAppPersistentRoutes {
public:
    CGNavAppPersistentRoutes(CGNavAppRecentRouteList *routes, const CHBString &name, CGNavAppPersistence *store);
    ~CGNavAppPersistentRoutes();

private:
    int m_0[3];
};

class CGNavAppRouteTitle : public CGNavAppTitle {
public:
    CGNavAppRouteTitle();
    ~CGNavAppRouteTitle();

    int m_id;
    int m_4;
    CHBString m_name;
};

class CGNavAppRouteTitles : public CGNavAppTitleList {
public:
    CGNavAppRouteTitles();
    ~CGNavAppRouteTitles();
    void append(const CGNavAppRouteTitle &title) __asm__("FUN_0814ed20");

private:
    int m_4[5];
};

typedef CHBString (*GNavAppRouteNameFunction)(const CNavRoute &route);

CHBString createRouteName(const CNavRoute &route) __asm__("FUN_08daa26c");

class CGNavAppRecentRoutesSM : public CGNavAppStateMachine, public CGNavAppRRSM, public CGNavAppPersistenceClient {
public:
    CGNavAppRecentRoutesSM(const SNavLDElement *const *defaults, int maxCount, CGNavAppImpl *ctrl, GNavAppRouteNameFunction createName, int options);
    virtual ~CGNavAppRecentRoutesSM();
    virtual int isEnabled();
    virtual void processEvent(int event);
    virtual void getAll() __asm__("FUN_08daa734");
    virtual void getRoute(int id) __asm__("FUN_08daa168");
    virtual void deleteRoute(int id) __asm__("FUN_08daa60c");
    virtual void deleteAll() __asm__("FUN_08dab254");
    virtual void addRoute(const CNavRoute &route, const CHBString &title, int isStored) __asm__("FUN_08daaec0");
    virtual void replaceAll(const CNavNumberedRoutes &routes) __asm__("FUN_08daaa30");
    virtual void replaceRoute(const int &id, const CNavRoute &route, const CHBString &title) __asm__("FUN_08da9f94");
    virtual CHBString createName(const CNavRoute &route) __asm__("FUN_08da9bb4");
    virtual void updateList(int isStored) __asm__("FUN_08dab2dc");
    virtual void processPersistenceEvent(CGNavAppPersistence *store, int event) __asm__("FUN_08daac34");

private:
    CGNavAppRecentRouteList m_routes;
    CGNavAppPersistentRoutes m_persistentRoutes;
    int m_maxCount;
    int m_highestId;
    const SNavLDElement *const *m_defaults;
    GNavAppRouteNameFunction m_createName;
    int m_options;
};

#endif
