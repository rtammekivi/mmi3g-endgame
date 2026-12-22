/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CSGNavAppRequest.h"
#include "CSGNavProxies.h"

#pragma interface

enum { REQUEST_FLAG = 0x80000000 };

int CSGNavAppProxy::requestCodeText(CSGNavAppEventListener *listener, const short subCode, const unsigned short code, const CHBString &text)
{
    track(REQUEST_FLAG | 33, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(64);
    CSGNavAppRequestData &data = request->m_data;
    data.setSubCode(subCode);
    data.setCode(code);
    data.m_codeText = text;
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}

void CSGNavAppProxy::requestMode(const int &mode, const int &value, unsigned char isPersistent)
{
    CSGNavAppRequest *request = createRequest(21);
    CSGNavAppRequestData &data = request->m_data;
    data.m_mode = mode;
    data.m_modeValue = value;
    data.setPersistent(isPersistent);
    post(request);
}

int CSGNavAppProxy::requestOrigin(CSGNavAppEventListener *listener, const CNavLocation &origin)
{
    track(REQUEST_FLAG | 13, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(27);
    CSGNavAppRequestData &data = request->m_data;
    data.m_origin = origin;
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}

int CSGNavAppProxy::requestLocationQuery(CSGNavAppEventListener *listener, const CNavLocation &location, int type, int first, int second, int third, const CHBString &text, int count)
{
    track(REQUEST_FLAG, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(3);
    CSGNavAppRequestData &data = request->m_data;
    data.m_location = location;
    data.m_queryType = type;
    data.m_query.m_0 = first;
    data.m_query.m_4 = second;
    data.m_query.m_8 = third;
    data.m_query.m_text = text;
    data.m_query.m_16 = count;
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}

int CSGNavAppProxy::requestDestination(CSGNavAppEventListener *listener, const CNavLocation &destination, unsigned char isResumed)
{
    track(REQUEST_FLAG | 26, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(54);
    CSGNavAppRequestData &data = request->m_data;
    data.m_destination = destination;
    data.setResumed(isResumed);
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}

int CSGNavAppProxy::requestValueFilter(CSGNavAppEventListener *listener, const CNavAppValueList &input, const CNavAppValueList &filter, int index)
{
    track(REQUEST_FLAG | 24, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(49);
    CSGNavAppRequestData &data = request->m_data;
    data.m_input = input;
    data.m_filter = filter;
    data.m_index = index;
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}

void CSGNavAppProxy::requestRoute(const CNavRoute &route, int index, short count)
{
    CSGNavAppRequest *request = createRequest(37);
    CSGNavAppRequestData &data = request->m_data;
    data.m_route = route;
    data.m_routeIndex = index;
    data.setCountRoutes(count);
    post(request);
}

int CSGNavAppProxy::requestTripArea(CSGNavAppEventListener *listener, int first, int second, int third, const int index, const CNavAppCoordinate &a, const CNavAppCoordinate &b, const CNavAppCoordinate &c, const CNavAppCoordinate &d)
{
    track(REQUEST_FLAG | 17, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(34);
    CSGNavAppRequestData &data = request->m_data;
    data.m_trip.m_8 = third;
    data.m_trip.m_0 = first;
    data.m_trip.m_4 = second;
    data.m_index = index;
    data.m_corners[0] = a;
    data.m_corners[1] = b;
    data.m_corners[2] = c;
    data.m_corners[3] = d;
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}

int CSGNavAppProxy::requestValues(CSGNavAppEventListener *listener, const CNavAppValueList &values, const int &order, const int first, int count, int flags)
{
    track(REQUEST_FLAG | 25, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(51);
    CSGNavAppRequestData &data = request->m_data;
    data.m_values = values;
    data.m_2108 = order;
    data.m_2100 = first;
    data.m_2104 = count;
    data.m_2112 = flags;
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}

int CSGNavAppProxy::requestLocationTexts(CSGNavAppEventListener *listener, const CNavLocation &location, const CHBString &first, const CHBString &second)
{
    track(REQUEST_FLAG | 14, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(28);
    CSGNavAppRequestData &data = request->m_data;
    data.m_location = location;
    data.m_firstText = first;
    data.m_secondText = second;
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}

int CSGNavAppProxy::requestLI_GetSpeakableContent(CSGNavAppEventListener *listener, const CNavLocation &location, const CHBString &text)
{
    track(REQUEST_FLAG | 6, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(19);
    CSGNavAppRequestData &data = request->m_data;
    data.m_location = location;
    data.m_speakableText = text;
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}

int CSGNavAppProxy::requestLocationType(CSGNavAppEventListener *listener, const CNavLocation &location, int type, const int &value)
{
    track(REQUEST_FLAG | 9, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(24);
    CSGNavAppRequestData &data = request->m_data;
    data.m_location = location;
    data.m_locationType = type;
    data.m_locationValue = value;
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}

int CSGNavAppProxy::requestSegment(CSGNavAppEventListener *listener, const CNavAppSegment &segment, const int first, const int last, const unsigned short count)
{
    track(REQUEST_FLAG | 21, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(42);
    CSGNavAppRequestData &data = request->m_data;
    data.m_segment = segment;
    data.setFirst(first);
    data.setLast(last);
    data.setSegmentCount(count);
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}

int CSGNavAppProxy::requestSegmentMode(CSGNavAppEventListener *listener, const CNavAppSegment &segment, const int &mode)
{
    track(REQUEST_FLAG | 21, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(46);
    CSGNavAppRequestData &data = request->m_data;
    data.m_segment = segment;
    data.m_segmentMode = mode;
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}

int CSGNavAppProxy::requestNames(CSGNavAppEventListener *listener, const CNavAppStringList &names, const CHBString &first, const CHBString &second, const CHBString &third)
{
    track(REQUEST_FLAG | 15, ++m_lastId, listener);
    CSGNavAppRequest *request = createRequest(29);
    CSGNavAppRequestData &data = request->m_data;
    data.m_names = names;
    data.m_namesText[0] = first;
    data.m_namesText[1] = second;
    data.m_namesText[2] = third;
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}
