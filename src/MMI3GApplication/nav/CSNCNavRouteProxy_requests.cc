/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CNavSegmentListaSERKS_=0x081b03bc _ZN12CChannelListaSERKS_=0x08086194 _ZN18CSelectionCriteriaaSERKS_=0x08e3abb0 _ZN15CTripDefinitionaSERKS_=0x081d3a68 _ZN11CTripChangeaSERKS_=0x081d2e7c _ZN17CDeviationRequestaSERKS_=0x08e3e184 __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceRouteCtrl.h"
#include "requestValue.h"

struct CSNCNavRouteParameters {
    CMostHandle m_handle;
    CTripDefinition m_trip;
    int m_mode;
    CSelectionCriteria m_options;
    unsigned short m_routeHandle;
    unsigned char m_progress;
    CDeviationRequest m_deviation;
    unsigned short m_segmentCount;
    unsigned char m_segmentMode;
    CChannelList m_channels;
    CNavSegmentList m_from;
    unsigned char m_last;
    CNavSegmentList m_to;
    int m_listSize;
    unsigned char m_listCriteria;
    unsigned char m_listDirection;
    unsigned char m_listMode;
    unsigned char m_listFilter;
    int m_listOptions;
    unsigned short m_activationFlags;
    unsigned short m_2378;
    unsigned char m_changeType;
    CHBString m_name;
    CChannelList m_waypoints;
    CTripChange m_change;
    int m_2616[6];
    CNavSegmentList m_tripPosition;
    int m_tripCount;
};

struct CSNCNavRouteMessage : public CHBRequestMessage {
    CSNCNavRouteParameters m_parameters;
};

int CSNCNavRouteProxy::routeCriteria(const void *owner, const CMostHandle &handle, const unsigned short routeHandle)
{
    m_sequence++;
    attach(0x80000001, m_sequence, owner);
    CSNCNavRouteMessage *message = createMessage(1);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_routeHandle = requestValue(routeHandle);
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}

void CSNCNavRouteProxy::routeDelete(const CMostHandle &handle, const unsigned short routeHandle)
{
    CSNCNavRouteMessage *message = createMessage(2);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_routeHandle = requestValue(routeHandle);
    post(message);
}

void CSNCNavRouteProxy::progressNotification(const unsigned char enable)
{
    CSNCNavRouteMessage *message = createMessage(4);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_progress = requestValue(enable);
    post(message);
}

void CSNCNavRouteProxy::routeStop(const CMostHandle &handle, const unsigned short routeHandle)
{
    CSNCNavRouteMessage *message = createMessage(5);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_routeHandle = requestValue(routeHandle);
    post(message);
}

void CSNCNavRouteProxy::deviationCalculate(const CMostHandle &handle, const unsigned short routeHandle, const CDeviationRequest &request)
{
    CSNCNavRouteMessage *message = createMessage(6);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_routeHandle = requestValue(routeHandle);
    parameters.m_deviation = request;
    post(message);
}

void CSNCNavRouteProxy::deviationCancel(const CMostHandle &handle, const unsigned short routeHandle)
{
    CSNCNavRouteMessage *message = createMessage(8);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_routeHandle = requestValue(routeHandle);
    post(message);
}

void CSNCNavRouteProxy::deviationAccept(const CMostHandle &handle, const unsigned short routeHandle)
{
    CSNCNavRouteMessage *message = createMessage(9);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_routeHandle = requestValue(routeHandle);
    post(message);
}

void CSNCNavRouteProxy::routeList(const CMostHandle &handle, const unsigned short position, const int size, const unsigned char criteria, const unsigned char direction, const unsigned char mode, const unsigned char filter, const int options)
{
    CSNCNavRouteMessage *message = createMessage(10);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_routeHandle = requestValue(position);
    parameters.m_listSize = requestValue(size);
    parameters.m_listCriteria = requestValue(criteria);
    parameters.m_listDirection = requestValue(direction);
    parameters.m_listMode = requestValue(mode);
    parameters.m_listFilter = requestValue(filter);
    parameters.m_listOptions = requestValue(options);
    post(message);
}

void CSNCNavRouteProxy::routeActivation(const CMostHandle &handle, const unsigned short mode, const unsigned short flags)
{
    CSNCNavRouteMessage *message = createMessage(11);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_routeHandle = requestValue(mode);
    parameters.m_activationFlags = requestValue(flags);
    post(message);
}

void CSNCNavRouteProxy::tripList(const CMostHandle &handle, const CNavSegmentList &position, const int &count)
{
    CSNCNavRouteMessage *message = createMessage(17);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_tripPosition = position;
    parameters.m_tripCount = count;
    post(message);
}

void CSNCNavRouteProxy::newTrip(const CMostHandle &handle, const CTripDefinition &trip, const int mode, const CSelectionCriteria &options)
{
    CSNCNavRouteMessage *message = createMessage(0);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_trip = trip;
    parameters.m_mode = requestValue(mode);
    parameters.m_options = options;
    post(message);
}

void CSNCNavRouteProxy::tripChange(const CMostHandle &handle, const unsigned short routeHandle, const unsigned char type, const CHBString &name, const CChannelList &waypoints, const CTripChange &change)
{
    CSNCNavRouteMessage *message = createMessage(14);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_routeHandle = requestValue(routeHandle);
    parameters.m_changeType = requestValue(type);
    parameters.m_name = name;
    parameters.m_waypoints = waypoints;
    parameters.m_change = change;
    post(message);
}

void CSNCNavRouteProxy::routeSections(const CMostHandle &handle, const unsigned short routeId, const CChannelList &sections)
{
    CSNCNavRouteMessage *message = createMessage(13);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_routeHandle = requestValue(routeId);
    parameters.m_channels = sections;
    post(message);
}

void CSNCNavRouteProxy::routeSegments(const CMostHandle &handle, const unsigned short routeHandle, const unsigned short count, const unsigned char mode, const CChannelList &channels, const CNavSegmentList &from, const unsigned char last, const CNavSegmentList &to)
{
    CSNCNavRouteMessage *message = createMessage(7);
    CSNCNavRouteParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_routeHandle = requestValue(routeHandle);
    parameters.m_segmentCount = requestValue(count);
    parameters.m_segmentMode = requestValue(mode);
    parameters.m_channels = channels;
    parameters.m_from = from;
    parameters.m_last = requestValue(last);
    parameters.m_to = to;
    post(message);
}
