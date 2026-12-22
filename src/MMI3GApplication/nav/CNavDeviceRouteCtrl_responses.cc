/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 */
#include "CNavDeviceRouteCtrl.h"

extern const CHBTraceInfo newTripTrace __asm__("d_09a75f24");
extern const CHBTraceInfo sendErrorTrace __asm__("d_09a75f18");
extern const char newTripAddress[] __asm__("s_0940bdb8");
extern const char newTripAddressLog[] __asm__("s_0940bde0");
extern const char newTripAck[] __asm__("s_0940be08");
extern const char newTripAckLog[] __asm__("s_0940be40");
extern const char newTripRouteLog[] __asm__("s_0940be78");
extern const char newTripSendFailed[] __asm__("s_0940bea8");
extern const char newTripSendFailedLog[] __asm__("s_0940bee0");
extern const char newTripError[] __asm__("s_0940bf18");
extern const char newTripErrorLog[] __asm__("s_0940bf54");
extern const char sendErrorText[] __asm__("s_0940bf90");
extern const char sendErrorLog[] __asm__("s_0940bfc0");

void CNavDeviceRouteCtrl::handleRouteSegments(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    const CNavRouteSegments &segments = m_proxy->m_segments;
    m_device.responseRouteSegments(handle, m_proxy->m_routeHandle, segments.m_segments, segments.m_last);
}

void CNavDeviceRouteCtrl::handleRouteStop(const SNCUpdate &)
{
    CNavFblockProperty &property = m_fblock->routeStop();
    CMostHandle handle = m_proxy->m_handle;
    property.setTarget(handle.target());
    property.send();
}

void CNavDeviceRouteCtrl::handleResponseRoute_NewTrip(const SNCUpdate &)
{
    CHBTrace trace(&newTripTrace);
    CMostHandle handle = m_proxy->m_handle;
    trace.info(newTripAddress, handle.target());
    m_log.info(2, newTripAddressLog, handle.target());
    CNewTripProperty &property = m_fblock->newTrip();
    if (handle.session() != 0xffff) {
        trace.error(newTripAck);
        m_log.error(2, newTripAckLog);
        long long key = handle.key();
        if (property.setRouteHandle(key, m_proxy->m_routeHandle))
            property.endSession(key);
    } else if (property.setRouteHandle(m_proxy->m_routeHandle)) {
        m_log.info(2, newTripRouteLog, m_proxy->m_routeHandle, handle.target());
        property.setTarget(handle.target());
        if (!property.send()) {
            trace.error(newTripSendFailed, handle.target());
            m_log.error(2, newTripSendFailedLog, handle.target());
        }
    }
}

void CNavDeviceRouteCtrl::handleTripChange(const SNCUpdate &)
{
    CTripChangeProperty &property = m_fblock->tripChange();
    if (property.setRouteHandle(m_proxy->m_routeHandle)) {
        CMostHandle handle = m_proxy->m_handle;
        property.setTarget(handle.target());
        property.send();
    }
}

void CNavDeviceRouteCtrl::handleRouteDelete(const SNCUpdate &)
{
    CRouteDeleteProperty &property = m_fblock->routeDelete();
    CMostHandle handle = m_proxy->m_handle;
    int hasSession = 0;
    if (handle.session() != 0xffff)
        hasSession = 1;
    if (hasSession) {
        long long key = handle.key();
        if (property.setRouteHandle(key, m_proxy->m_routeHandle))
            property.endSession(key);
    } else if (property.setRouteHandle(m_proxy->m_routeHandle)) {
        property.setTarget(handle.target());
        property.send();
    }
}

void CNavDeviceRouteCtrl::updateRouteStatus()
{
    CRouteStatusProperty &property = m_fblock->routeStatus();
    const CNavRouteStatus &status = m_proxy->m_status;
    const unsigned short &progress = status.m_progress;
    const unsigned char &state = status.m_state;
    property.setRouteHandle(status.m_routeHandle);
    property.setState(state);
    property.setProgress(progress);
    property.setLength(status.m_length);
    property.setTime(status.m_time);
    property.setDelay(status.m_delay);
    property.setCriteria(status.m_criteria);
    property.setAvoided(status.m_avoided);
    if (property.setOptions(status.m_options))
        if (!property.send()) {
        }
}

static inline void responseRouteCancel(CNavExDeviceRoute &device, const CMostHandle &handle, unsigned short routeHandle, const int &route, int reason, const int &segments)
{
    device.responseRouteCancel(handle, routeHandle, route, reason, segments);
}

void CNavDeviceRouteCtrl::handleRouteCancel(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    responseRouteCancel(m_device, handle, m_proxy->m_routeHandle, m_proxy->m_canceledRoute[0], m_proxy->m_cancelReason, m_proxy->m_canceledSegments[0]);
}

void CNavDeviceRouteCtrl::handleRouteSwitch(const SNCUpdate &)
{
    CRouteSwitchProperty &property = m_fblock->routeSwitch();
    if (property.setRouteHandle(m_proxy->m_routeHandle)) {
        CMostHandle handle = m_proxy->m_handle;
        property.setTarget(handle.target());
        property.send();
    }
}

void CNavDeviceRouteCtrl::handleDeviationCalculate(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    long long key = handle.key();
    CDeviationProperty &property = m_fblock->deviation();
    property.setRouteHandle(key, m_proxy->m_routeHandle);
    property.setState(key, m_proxy->m_deviationState);
    if (property.setSegments(key, m_proxy->m_deviationSegments[0]))
        property.endSession(key);
}

void CNavDeviceRouteCtrl::handleRouteList(const SNCUpdate &)
{
    CRouteListProperty &property = m_fblock->routeList();
    property.setCount(m_proxy->m_routeCount);
    const CNavRouteList &routes = m_proxy->m_routes;
    CHBLogdevStream stream(routes.size() * 2 + 4);
    if (routes.serialize(stream) && property.setRoutes(stream)) {
        CMostHandle handle = m_proxy->m_handle;
        property.setTarget(handle.target());
        property.send();
    }
}

void CNavDeviceRouteCtrl::handleRouteActivation(const SNCUpdate &)
{
    const CMostHandle &handle = m_proxy->m_handle;
    int target = handle.target();
    if (handle.session() == 0) {
        CRouteActivationProperty &property = m_fblock->routeActivation();
        if (property.setRouteHandle(m_proxy->m_routeHandle)) {
            property.setTarget(target);
            if (!property.send()) {
            }
        }
    } else {
        CRouteActivationErrorProperty &property = m_fblock->routeActivationError();
        if (property.setRouteHandle(m_proxy->m_routeHandle)) {
            property.setTarget(target);
            if (!property.send()) {
            }
        }
    }
}

void CNavDeviceRouteCtrl::handleTripStore(const SNCUpdate &)
{
    CTripStoreProperty &property = m_fblock->tripStore();
    int stored = m_proxy->m_tripStored;
    unsigned char type = m_proxy->m_tripType;
    if (stored && property.setTripId(type, m_proxy->m_tripId) && property.setRouteHandle(type, m_proxy->m_routeHandle) && property.setState(type, m_proxy->m_tripState))
        if (!property.send()) {
        }
}

void CNavDeviceRouteCtrl::handleRouteSections(const SNCUpdate &)
{
    CRouteSectionsProperty &property = m_fblock->routeSections();
    if (property.setRouteHandle(m_proxy->m_routeHandle)) {
        CMostHandle handle = m_proxy->m_handle;
        property.setTarget(handle.target());
        if (property.setSections(m_proxy->m_sections[0]))
            property.send();
    }
}

void CNavDeviceRouteCtrl::handleTripImport()
{
    CMostHandle handle = m_proxy->m_handle;
    CTripImportProperty &property = m_fblock->tripImport();
    int hasSession = 0;
    if (handle.session() != 0xffff)
        hasSession = 1;
    if (hasSession) {
        long long key = handle.key();
        if (property.setResult(key, m_proxy->m_importResult))
            property.endSession(key);
    } else if (property.setResult(m_proxy->m_importResult)) {
        property.setTarget(handle.target());
        property.send();
    }
}

void CNavDeviceRouteCtrl::handleTripExport()
{
    CMostHandle handle = m_proxy->m_handle;
    CTripExportProperty &property = m_fblock->tripExport();
    if (property.setTripId(m_proxy->m_exportedTripId) && property.setTrip(m_proxy->m_exportedTrip)) {
        property.setTarget(handle.target());
        property.send();
    }
}

void CNavDeviceRouteCtrl::handleTripList()
{
    CMostHandle handle = m_proxy->m_handle;
    CTripListProperty &property = m_fblock->tripList();
    if (property.setTrips(m_proxy->m_trips)) {
        property.setTarget(handle.target());
        property.send();
    }
}

void CNavDeviceRouteCtrl::handleSendMOSTError(const SNCUpdate &)
{
    CHBTrace trace(&sendErrorTrace);
    CMostHandle handle = m_proxy->m_handle;
    unsigned id = m_proxy->errorId();
    int code = m_proxy->errorCode();
    int info = m_proxy->errorInfo();
    CHBLogdevStream data(4);
    if (info)
        data.appendByte(info);
    CNavFblockProperty *property = 0;
    switch (id) {
    case 0x80000002:
        property = &m_fblock->routeDelete();
        break;
    case 0x80000003:
        property = &m_fblock->routeStop();
        break;
    case 0x8000000d:
        property = &m_fblock->routeSections();
        break;
    case 0x80000006:
        property = &m_fblock->deviation();
        break;
    case 0x80000005:
        property = &m_fblock->routeSwitch();
        break;
    case 0x80000009:
        property = &m_fblock->routeList();
        break;
    case 0x8000000b:
        if (handle.session() == 0)
            property = &m_fblock->routeActivation();
        else
            property = &m_fblock->routeActivationError();
        break;
    case 0x80000004:
        property = &m_fblock->routeCancel();
        break;
    case 0x80000001:
        property = &m_fblock->tripChange();
        break;
    case 0x80000000:
        trace.error(newTripError);
        m_log.error(2, newTripErrorLog);
        property = &m_fblock->newTrip();
        break;
    case 0x8000000e:
        property = &m_fblock->tripImport();
        break;
    case 0x8000000f:
        property = &m_fblock->tripExport();
        break;
    case 0x80000011:
        property = &m_fblock->tripDelete();
        break;
    case 0x80000010:
        property = &m_fblock->tripList();
        break;
    }
    if (property)
        property->sendError(handle, code, data);
    trace.info(sendErrorText, handle.session(), id, code, info);
    m_log.info(2, sendErrorLog, handle.session(), id, code, info);
}
