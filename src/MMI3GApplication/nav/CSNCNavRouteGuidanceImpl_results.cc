/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16SManeuverTriggerC1Ev=0x081cfbfe _ZN16SManeuverTriggerD1Ev=0x081cfc48 _ZN17SRouteSummaryTimeC1Ev=0x081cfd48 _ZN17SRouteSummaryTimeD1Ev=0x081cfda4 _ZN13SRouteSummaryC1Ev=0x081cfdb2 _ZN13SRouteSummaryD1Ev=0x081cfe18 */
#include "CSNCNavRouteGuidanceImpl.h"

enum { NOTIFY_MANEUVER_DESCRIPTOR = 0xc0000012 };

enum {
    MAX_DATA_LENGTH = 255,
    MAX_DESCRIPTOR_LENGTH = 256,
    MANEUVER_SIZE = 3,
    TRIGGER_NONE = 128
};

void CSNCNavRouteGuidanceImpl::readRG_GuidanceActive(const SNavCoreMessage *message)
{
    int isActive = 0;
    unsigned short route = m_guidedRoute;
    if (((const SGuidanceResult *)message)->m_value) {
        isActive = 1;
        if (!route)
            route = 1;
    } else {
        if (route)
            route = 0;
    }
    setGuidanceActive(isActive);
    setGuidedRoute(route);
}

void CSNCNavRouteGuidanceImpl::readRG_EstimatedTravelTime(const SNavCoreMessage *message)
{
    const SEstimatedTravelTimeResult *result = (const SEstimatedTravelTimeResult *)message;
    SEstimatedTravelTime &time = estimatedTravelTime();
    time.m_0 = result->m_time.m_0;
    time.m_4 = result->m_time.m_4;
    time.m_8 = result->m_time.m_8;
    time.m_12 = result->m_time.m_12;
    setEstimatedTravelTime(time);
}

void CSNCNavRouteGuidanceImpl::readRG_NextManeuverDescriptor(const SNavCoreMessage *message)
{
    const SManeuverDescriptorResult *result = (const SManeuverDescriptorResult *)message;
    m_data.clear();
    unsigned char type = result->m_type;
    m_data.writeByte(type);
    int count = result->m_count;
    int length = count * MANEUVER_SIZE;
    if (length > MAX_DATA_LENGTH) {
        count = 0;
        length = 0;
    }
    m_data.writeByte(count);
    m_data.writeCount(0);
    m_data.writeData(result->m_data, length);
    setNextManeuverHeader(m_data);
    m_data.clear();
    m_data.writeByte(type);
    count = result->m_count;
    if (result->m_available > 0 && result->m_available < count)
        count = result->m_available;
    length = count * MANEUVER_SIZE;
    if (length > MAX_DATA_LENGTH) {
        count = 0;
        length = 0;
    }
    m_data.writeByte(count);
    m_data.writeCount(count);
    m_data.writeData(result->m_data, length);
    setNextManeuverDescriptor(m_data);
    if (m_isTriggerPending) {
        SManeuverTrigger trigger;
        trigger.m_type = type;
        trigger.m_trigger = TRIGGER_NONE;
        setNextManeuverTrigger(trigger);
    }
}

void CSNCNavRouteGuidanceImpl::readRG_NextManeuverDescriptorAudiD3(const SNavCoreMessage *message)
{
    const SManeuverDescriptorAudiD3Result *result = (const SManeuverDescriptorAudiD3Result *)message;
    const void *data = result->m_data;
    int size = result->m_size;
    SManeuverDescriptor &target = descriptor();
    target.m_type = result->m_type;
    target.m_data.clear();
    if (size > 0) {
        if ((unsigned)size <= MAX_DESCRIPTOR_LENGTH)
            target.m_data.append(data, size);
    }
    notify(NOTIFY_MANEUVER_DESCRIPTOR);
}

void CSNCNavRouteGuidanceImpl::readRoute_RouteSummary(const SNavCoreMessage *message)
{
    const SRouteSummaryResult *result = (const SRouteSummaryResult *)message;
    unsigned short route = m_guidedRoute;
    if (!route)
        route = 1;
    unsigned short distance = result->m_summary;
    int isValid = distance != 0;
    SRouteSummary summary;
    summary.m_0 = 0;
    summary.m_isValid = isValid;
    summary.m_route = route;
    summary.m_distance = distance;
    setRouteSummary(summary);
    unsigned duration = result->m_summary;
    SRouteSummaryTime time;
    time.m_route = route;
    time.m_time = duration >> 16;
    time.m_4 = 0;
    setRouteSummaryTime(time);
}
