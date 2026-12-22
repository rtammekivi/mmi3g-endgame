/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
#include "CSGNavLiPoiRequest.h"

inline int CSGNavLiPoiProxy::finish(CSGNavLiPoiRequest *request)
{
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}

int CSGNavLiPoiProxy::requestLD_Add(CSGNavListener *listener, const CNavLocationDetails &details, const CHBString &title)
{
    begin(0x80000004, listener);
    CSGNavLiPoiRequest *request = createRequest(29);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_details = details;
    parameters.m_title = title;
    return finish(request);
}

int CSGNavLiPoiProxy::requestLD_Replace(CSGNavListener *listener, int id, const CNavLocationDetails &details, const CHBString &title)
{
    begin(0x80000004, listener);
    CSGNavLiPoiRequest *request = createRequest(33);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_entryId = id;
    parameters.m_details = details;
    parameters.m_title = title;
    return finish(request);
}

int CSGNavLiPoiProxy::requestLR_Add(CSGNavListener *listener, const CNavRoute &route, const CHBString &title)
{
    begin(0x80000004, listener);
    CSGNavLiPoiRequest *request = createRequest(28);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_route = route;
    parameters.m_title = title;
    return finish(request);
}

int CSGNavLiPoiProxy::requestLR_Replace(CSGNavListener *listener, int id, const CNavRoute &route, const CHBString &title)
{
    begin(0x80000004, listener);
    CSGNavLiPoiRequest *request = createRequest(27);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_entryId = id;
    parameters.m_route = route;
    parameters.m_title = title;
    return finish(request);
}

void CSGNavLiPoiProxy::setMapSettings(const int &mode, const int &type, bool isActive)
{
    const bool &active = isActive;
    CSGNavLiPoiRequest *request = createRequest(26);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_mapMode = mode;
    parameters.m_mapType = type;
    parameters.m_mapActive = active;
    send(request);
}

void CSGNavLiPoiProxy::setMapView(const int &mode, const int x, const int y, const int width, const int height, const int scale, const int flags)
{
    CSGNavLiPoiRequest *request = createRequest(83);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_viewMode = mode;
    parameters.m_viewX = x;
    parameters.m_viewY = y;
    parameters.m_viewWidth = width;
    parameters.m_viewHeight = height;
    parameters.m_viewScale = scale;
    parameters.m_viewFlags = flags;
    send(request);
}

int CSGNavLiPoiProxy::requestLI_RequestValueList(CSGNavListener *listener, const CHBString &start, int count, const int flags)
{
    begin(0x80000001, listener);
    CSGNavLiPoiRequest *request = createRequest(17);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_start = start;
    parameters.m_first = count;
    parameters.m_count = flags;
    return finish(request);
}

int CSGNavLiPoiProxy::requestLI_SetCurrentLD(CSGNavListener *listener, const CNavLocation &location, int mode, const int flags)
{
    begin(0x80000001, listener);
    CSGNavLiPoiRequest *request = createRequest(7);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_location = location;
    parameters.m_locationMode = mode;
    parameters.m_locationFlags = flags;
    return finish(request);
}

int CSGNavLiPoiProxy::requestLI_SetInputMode(CSGNavListener *listener, const int &mode, const int &type, const CHBString &input, int criterion, int count, int offset, const int flags)
{
    begin(0x80000001, listener);
    CSGNavLiPoiRequest *request = createRequest(22);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_inputMode = mode;
    parameters.m_inputType = type;
    parameters.m_inputText = input;
    parameters.m_inputCriterion = criterion;
    parameters.m_inputCount = count;
    parameters.m_inputOffset = offset;
    parameters.m_inputFlags = flags;
    return finish(request);
}

int CSGNavLiPoiProxy::requestLI_SetInputRange(CSGNavListener *listener, const int &range, const CHBString &input, int criterion, int count, int offset, const int flags)
{
    begin(0x80000001, listener);
    CSGNavLiPoiRequest *request = createRequest(8);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_inputRange = range;
    parameters.m_inputText = input;
    parameters.m_inputCriterion = criterion;
    parameters.m_inputCount = count;
    parameters.m_inputOffset = offset;
    parameters.m_rangeFlags = flags;
    return finish(request);
}

int CSGNavLiPoiProxy::requestPOI_EnterByReference(CSGNavListener *listener, const int &type, const CNavPoiReference &reference, const CNavLocation &location, const CNavLocation &filter)
{
    begin(0x80000006, listener);
    CSGNavLiPoiRequest *request = createRequest(63);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_referenceType = type;
    parameters.m_reference = reference;
    parameters.m_location = location;
    parameters.m_filter = filter;
    return finish(request);
}

int CSGNavLiPoiProxy::requestPOI_EnterBySurrounding(CSGNavListener *listener, const CNavLocation &location, const CNavLocation &filter)
{
    begin(0x80000006, listener);
    CSGNavLiPoiRequest *request = createRequest(49);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_location = location;
    parameters.m_filter = filter;
    return finish(request);
}

int CSGNavLiPoiProxy::requestPOI_EnterByFilter(CSGNavListener *listener, const CNavLocation &location, const CNavLocation &filter)
{
    begin(0x80000006, listener);
    CSGNavLiPoiRequest *request = createRequest(36);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_location = location;
    parameters.m_filter = filter;
    return finish(request);
}

int CSGNavLiPoiProxy::requestPOI_EnterByRadius(CSGNavListener *listener, int minimum, int maximum, const CNavLocation &location, const int flags)
{
    begin(0x80000006, listener);
    CSGNavLiPoiRequest *request = createRequest(51);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_minimum = minimum;
    parameters.m_maximum = maximum;
    parameters.m_filter = location;
    parameters.m_radiusFlags = flags;
    return finish(request);
}

int CSGNavLiPoiProxy::requestPOI_EnterByRoute(CSGNavListener *listener, const int &type, const CNavPoiReference &reference, int distance, const CNavLocation &filter)
{
    begin(0x80000006, listener);
    CSGNavLiPoiRequest *request = createRequest(50);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_referenceType = type;
    parameters.m_reference = reference;
    parameters.m_distance = distance;
    parameters.m_routeFilter = filter;
    return finish(request);
}

int CSGNavLiPoiProxy::requestPOI_RequestValueList(CSGNavListener *listener, const CHBString &start, int count, const int flags)
{
    begin(0x80000006, listener);
    CSGNavLiPoiRequest *request = createRequest(45);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_start = start;
    parameters.m_first = count;
    parameters.m_count = flags;
    return finish(request);
}

int CSGNavLiPoiProxy::requestPOI_RequestListRange(CSGNavListener *listener, int index, int count, const int flags)
{
    begin(0x80000006, listener);
    CSGNavLiPoiRequest *request = createRequest(61);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_index = index;
    parameters.m_first = count;
    parameters.m_count = flags;
    return finish(request);
}

int CSGNavLiPoiProxy::requestPOI_SelectListItem(CSGNavListener *listener, int index, const int flags)
{
    begin(0x80000006, listener);
    CSGNavLiPoiRequest *request = createRequest(41);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_index = index;
    parameters.m_flags = flags;
    return finish(request);
}

int CSGNavLiPoiProxy::requestPOI_SetInput(CSGNavListener *listener, const CHBString &input, int criterion, const int flags)
{
    begin(0x80000006, listener);
    CSGNavLiPoiRequest *request = createRequest(39);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_input = input;
    parameters.m_criterion = criterion;
    parameters.m_flags = flags;
    return finish(request);
}

void CSGNavLiPoiProxy::requestSO_UpdateVicinityDescription(int active, int cycle, int distance, const int &flags)
{
    CSGNavLiPoiRequest *request = createRequest(24);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_vicinityActive = active;
    parameters.m_vicinityCycle = cycle;
    parameters.m_vicinityDistance = distance;
    parameters.m_vicinityFlags = flags;
    send(request);
}

int CSGNavLiPoiProxy::requestSO_Speak(CSGNavListener *listener, const CNavSpeakableList &texts)
{
    begin(0x80000004, listener);
    CSGNavLiPoiRequest *request = createRequest(80);
    SSGNavLiPoiParameters &parameters = request->parameters();
    parameters.m_texts = texts;
    return finish(request);
}
