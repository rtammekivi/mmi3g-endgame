/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN20CMostRouteDataStreamC1Ei=0x08defe44 _ZN20CMostRouteDataStreamD1Ev=0x08defea8 */
#include "CGGdbMostRouteProvider.h"

extern const CGnTraceContext traceSegmentResult __asm__("d_09811b00");
extern const CGnTraceContext traceOperable __asm__("d_09811b0c");
extern const CGnTraceContext traceEvent __asm__("d_09811b3c");
extern const char textFalse[] __asm__("s_0981088c");
extern const char textConnect[] __asm__("s_09811824");
extern const char textDisconnect[] __asm__("s_09811848");
extern const char textUnknownStatus[] __asm__("s_09811870");
extern const char textDebug[] __asm__("s_098118b0");
extern const char textNewTrip[] __asm__("s_098118e8");
extern const char textRouteHandle[] __asm__("s_09811920");
extern const char textStartGuidance[] __asm__("s_09811930");
extern const char textUnknownResult[] __asm__("s_0981197c");
extern const char textUnknownError[] __asm__("s_098119bc");
extern const char textUnknownReason[] __asm__("s_09811a00");
extern const char textAdministrationNotNull[] __asm__("s_09810ea0");
extern const char textNoAdministration[] __asm__("s_09810ec0");
extern const char textSameSession[] __asm__("s_09811220");
extern const char textIsOperable[] __asm__("s_09811340");
extern const char textIgnoringNotOperable[] __asm__("s_0981134c");
extern const char textIsProcessing[] __asm__("s_09811388");
extern const char textIgnoringNoRequest[] __asm__("s_09811398");
extern const char textIgnoringWrongSession[] __asm__("s_098113dc");
extern const char textSegments[] __asm__("s_09811418");
extern const char textSimulationActive[] __asm__("s_098114a4");
extern const char textOperable[] __asm__("s_098114f4");
extern const char textNotOperable[] __asm__("s_09811518");

enum {
    MostReasonStatus = 1,
    MostReasonResult = 2,
    MostReasonResultAck = 7,
    MostReasonConnect = 11,
    MostReasonDisconnect = 12
};

enum {
    MostFunctionState = 572,
    MostFunctionNewTrip = 608,
    MostFunctionStartGuidance = 628,
    MostFunctionCarPosition = 3910,
    MostFunctionRouteData = 3962,
    MostFunctionRouteChange = 3964,
    MostFunctionDebug = 4045
};

void CGGdbMostRouteProvider::processSegmentResultEvent(unsigned handle)
{
    CGnTraceScope trace(&traceSegmentResult);
    if (!m_isOperable) {
        GN_ASSERT(&traceSegmentResult, GnWarning, 712, textIsOperable, (textIgnoringNotOperable, m_navId));
        return;
    }
    if (!m_mrd.m_isProcessing) {
        GN_ASSERT(&traceSegmentResult, GnWarning, 720, textIsProcessing, (textIgnoringNoRequest, m_navId));
        return;
    }
    if (handle != m_mrd.m_handle) {
        GN_ASSERT(&traceSegmentResult, GnWarning, 728, textSameSession, (textIgnoringWrongSession, m_navId));
        return;
    }
    CMostRouteDataStream stream(256);
    int option;
    m_routeDataRequest.getResult(handle, option, stream);
    GN_TRACE(&traceSegmentResult, GnInfo, (textSegments, m_navId, handle, option, stream.size()));
    processMrd(option, stream);
    getRouteData(m_proxy)->removeSession(handle);
    request();
}

void CGGdbMostRouteProvider::processOperable(int isOperable)
{
    CGnTraceScope trace(&traceOperable);
    if (isOperable == m_isOperable)
        return;
    CGGdbRouteAdministrationReference administration = getRouteAdministration(1);
    if (administration.isNull()) {
        GN_ASSERT(&traceOperable, GnError, 586, textAdministrationNotNull, (textNoAdministration, m_navId));
        return;
    }
    if (isOperable) {
        if (m_controller->isSimulationActive()) {
            GN_TRACE(&traceOperable, GnInfo, (textSimulationActive, m_navId));
        } else {
            GN_TRACE(&traceOperable, GnInfo, (textOperable, m_navId));
            reset();
            request();
            m_isOperable = 1;
        }
    } else {
        GN_TRACE(&traceOperable, GnInfo, (textNotOperable, m_navId));
        m_isOperable = 0;
    }
}

void CGGdbMostRouteProvider::processEvent(CGMostEvent *event)
{
    CGnTraceScope trace(&traceEvent);
    CGMostMessage &message = event->m_message;
    switch (message.m_reason) {
    case MostReasonConnect:
        GN_TRACE(&traceEvent, GnInfo, (textConnect, m_navId));
        m_isConnected = 1;
        m_proxy->state()->setNotification();
        m_proxy->state()->addHandler(this);
        getRouteChange(m_proxy)->setNotification();
        getRouteChange(m_proxy)->addHandler(this);
        getRouteData(m_proxy)->addHandler(this);
        getNewTrip(m_proxy)->addHandler(this);
        getStartGuidance(m_proxy)->addHandler(this);
        getDebug(m_proxy)->addHandler(this);
        if (m_isLocal) {
            getCarPosition(m_proxy)->setNotification();
            getCarPosition(m_proxy)->addHandler(this);
            requestSetPositionUpdateFrequency(m_positionUpdateInterval);
        }
        break;
    case MostReasonDisconnect:
        GN_TRACE(&traceEvent, GnInfo, (textDisconnect, m_navId));
        processOperable(0);
        m_isConnected = 0;
        m_proxy->state()->clearNotification();
        m_proxy->state()->removeHandler(this);
        getRouteChange(m_proxy)->clearNotification();
        getRouteChange(m_proxy)->removeHandler(this);
        getRouteData(m_proxy)->removeHandler(this);
        getNewTrip(m_proxy)->removeHandler(this);
        getStartGuidance(m_proxy)->removeHandler(this);
        getDebug(m_proxy)->removeHandler(this);
        if (m_isLocal) {
            getCarPosition(m_proxy)->clearNotification();
            getCarPosition(m_proxy)->removeHandler(this);
        }
        break;
    case MostReasonStatus:
        switch (message.m_function) {
        case MostFunctionState:
            switch (m_proxy->state()->m_state.value()) {
            case 2:
                processOperable(1);
                break;
            case 1:
            case 3:
            case 4:
            case 5:
            case 132:
                processOperable(0);
                break;
            }
            break;
        case MostFunctionRouteChange:
            processSegmentChangedEvent();
            break;
        case MostFunctionCarPosition: {
            CMostCarPosition *position = getCarPosition(m_proxy);
            SGPoint point;
            point.set(position->m_x.value(), position->m_y.value());
            short angle = position->m_angle.value();
            SGRawCarPosition raw;
            raw.m_time = position->m_flags.value() & ~1;
            raw.m_isAbsolute = position->m_flags.value() & 1;
            raw.m_offset = position->m_routeOffset.value();
            raw.m_latitude = position->m_routeLatitude.value();
            raw.m_longitude = position->m_routeLongitude.value();
            raw.m_speed = position->m_speed.value();
            m_controller->handleCarPosition(point, angle, raw, -1);
            break;
        }
        default:
            GN_ASSERT(&traceEvent, GnWarning, 473, textFalse, (textUnknownStatus, m_navId, message.m_function));
            break;
        }
        break;
    case MostReasonResult:
    case MostReasonResultAck:
        switch (message.m_function) {
        case MostFunctionRouteData:
            processSegmentResultEvent((unsigned short)message.m_session);
            break;
        case MostFunctionDebug:
            GN_TRACE(&traceEvent, GnInfo, (textDebug, m_navId));
            break;
        case MostFunctionNewTrip:
            GN_TRACE(&traceEvent, GnInfo, (textNewTrip, m_navId));
            if (m_256) {
                unsigned short handle = getNewTrip(m_proxy)->m_routeHandle.value();
                GN_TRACE(&traceEvent, GnInfo, (textRouteHandle, handle));
                getStartGuidance(m_proxy)->setRouteHandle(handle);
                getStartGuidance(m_proxy)->prepare();
                getStartGuidance(m_proxy)->send();
                m_256 = 0;
            }
            break;
        case MostFunctionStartGuidance:
            GN_TRACE(&traceEvent, GnInfo, (textStartGuidance));
            break;
        default:
            GN_ASSERT(&traceEvent, GnWarning, 530, textFalse, (textUnknownResult, m_navId, message.m_function));
            break;
        }
        break;
    case 0:
    case 4:
    case 8:
    case 9:
    case 10:
    case 14:
    case 24:
        if (message.m_function == MostFunctionRouteData)
            processSegmentErrorEvent((unsigned short)message.m_session);
        else
            GN_ASSERT(&traceEvent, GnWarning, 554, textFalse,
                      (textUnknownError, m_navId, message.m_function, message.getReason()));
        break;
    default:
        GN_ASSERT(&traceEvent, GnWarning, 562, textFalse,
                  (textUnknownReason, m_navId, message.getReason(), message.getFunction()));
        break;
    }
}
