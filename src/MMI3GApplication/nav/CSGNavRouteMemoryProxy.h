#ifndef CSGNAVROUTEMEMORYPROXY_H
#define CSGNAVROUTEMEMORYPROXY_H

#pragma interface
#include "CNavRoute.h"

class CSGNavRouteMemoryNotificationEvent;

class CSGNavRouteMemoryListener {
public:
    CSGNavRouteMemoryListener();
    virtual ~CSGNavRouteMemoryListener();
    virtual void processEvent(const CSGNavRouteMemoryNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CNavRouteListEntry {
public:
    int m_id;
    CNavRoute m_route;
};

class CNavRouteDataList;

class CNavRouteList {
public:
    const CNavRouteListEntry &operator[](int index) const __asm__("FUN_08152f70");

    int m_count;
};

class CSGNavRouteMemoryProxy {
public:
    static CSGNavRouteMemoryProxy *createProxy(const char *name) __asm__("FUN_08dcc588");
    void requestNotification(unsigned id, CSGNavRouteMemoryListener *listener) __asm__("FUN_08dcc5e4");
    int requestRmRouteAdd(CSGNavRouteMemoryListener *listener, const CNavRoute &route, int index, int flags,
                          const CHBString &name, int icon, int position) __asm__("FUN_08dcc64c");
    int requestRmRouteReplace(CSGNavRouteMemoryListener *listener, int id, const CNavRoute &route, int index, int flags,
                              const CHBString &name, int icon) __asm__("FUN_08dcc7d0");
    int requestRmPersistentRouteSet(CSGNavRouteMemoryListener *listener, const CNavRouteDataList &routes) __asm__("FUN_08dcd05c");
    const int &getRmSize(int &state) const { state = m_sizeState; return m_size; }

private:
    char m_pad0[172];
    int m_size;
    char m_pad176[4];
    int m_sizeState;
};

#endif
