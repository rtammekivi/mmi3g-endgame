/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSGNavRouteMemoryProxy.h"

struct SSGNavRouteMemoryParameters {
    CNavRoute m_route;
    int m_index;
    int m_flags;
    CHBString m_name;
    int m_icon;
    int m_position;
    int m_routeId;
};

class CSGNavRouteMemoryRequest {
public:
    SSGNavRouteMemoryParameters &parameters() { return m_parameters; }

private:
    char m_pad0[52];

public:
    int m_id;

private:
    SSGNavRouteMemoryParameters m_parameters;
};

int CSGNavRouteMemoryProxy::requestRmRouteAdd(CSGNavRouteMemoryListener *listener, const CNavRoute &route, int index, int flags,
                                              const CHBString &name, int icon, int position)
{
    track(0x80000000, ++m_requestId, listener);
    CSGNavRouteMemoryRequest *request = createRequest(0);
    SSGNavRouteMemoryParameters &parameters = request->parameters();
    parameters.m_route = route;
    parameters.m_flags = flags;
    parameters.m_index = index;
    parameters.m_name = name;
    parameters.m_icon = icon;
    parameters.m_position = position;
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}

int CSGNavRouteMemoryProxy::requestRmRouteReplace(CSGNavRouteMemoryListener *listener, int id, const CNavRoute &route, int index,
                                                  int flags, const CHBString &name, int icon)
{
    track(0x80000000, ++m_requestId, listener);
    CSGNavRouteMemoryRequest *request = createRequest(1);
    SSGNavRouteMemoryParameters &parameters = request->parameters();
    parameters.m_routeId = id;
    parameters.m_route = route;
    parameters.m_index = index;
    parameters.m_flags = flags;
    parameters.m_name = name;
    parameters.m_icon = icon;
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}

int CSGNavRouteMemoryProxy::requestRmRouteTitleSet(CSGNavRouteMemoryListener *listener, int id, const CHBString &title)
{
    track(0x80000000, ++m_requestId, listener);
    CSGNavRouteMemoryRequest *request = createRequest(8);
    SSGNavRouteMemoryParameters &parameters = request->parameters();
    parameters.m_routeId = id;
    parameters.m_name = title;
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}

int CSGNavRouteMemoryProxy::requestRmTrailStart(CSGNavRouteMemoryListener *listener, int index, int flags, const CHBString &name,
                                                int position)
{
    track(0x80000000, ++m_requestId, listener);
    CSGNavRouteMemoryRequest *request = createRequest(12);
    SSGNavRouteMemoryParameters &parameters = request->parameters();
    parameters.m_index = index;
    parameters.m_flags = flags;
    parameters.m_name = name;
    parameters.m_position = position;
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}
