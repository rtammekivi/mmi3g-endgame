/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZTV18CMapPresCtrlHelper=0x0955cb10 _ZN18CMapPresCtrlHelperC1Ev=0x0855cea4 _ZN18CMapPresCtrlHelperD1Ev=0x0855cdc4 _ZN18CMapPresCtrlHelperD0Ev=0x0855cd00 _ZThn108_N18CMapPresCtrlHelperD1Ev=0x0855cdb8 _ZThn108_N18CMapPresCtrlHelperD0Ev=0x0855ccf4 _ZThn128_N18CMapPresCtrlHelperD1Ev=0x0855cdac _ZThn128_N18CMapPresCtrlHelperD0Ev=0x0855cce8 _ZN18CMapPresCtrlHelper16requestCenterMapERK12CMapPositionRKhRKi=0x0855de90 _ZN18CMapPresCtrlHelper36requestConfigurePersonalDestinationsERKiRK20CDestinationFlagListS1_=0x0855d890 _ZN18CMapPresCtrlHelper40responseMapConfigurePersonalDestinationsERK8CIntList=0x0855d9dc _ZN22CMapPresCtrlHelperStubC2Ev=0x0906fee0 _ZN22CMapPresCtrlHelperStubD2Ev=0x0906ff0c _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN15CSGMapAppClientC2EPKc=0x08dc9234 _ZN15CSGMapAppClientD2Ev=0x08dc92a0 _ZN18CCenterRequestListC1Ev=0x0855cc34 _ZN18CCenterRequestListD1Ev=0x0855cc54 _ZN23CDestinationRequestListC1Ev=0x0855ce84 _ZN23CDestinationRequestListD1Ev=0x0855cc7c _ZN20CDestinationFlagListC1Ev=0x08110bf0 _ZN20CDestinationFlagListD1Ev=0x08111c58 _ZN19CDestinationRequestC1EiiRK20CDestinationFlagListi=0x0855d14c _ZN12CMapPositionC1Ev=0x08d6633c _ZN8CIntListC1Ev=0x08073e7c _ZN8CIntListD1Ev=0x0804d504 */
#include "CMapPresCtrlHelper.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceStartConfigure __asm__("d_09ce030c");
extern const CHBTraceInfo traceResponseConfigure __asm__("d_09ce0318");
extern const CHBTraceInfo traceRequestConfigure __asm__("d_09ce0330");
extern const CHBTraceInfo traceRequestCenter __asm__("d_09ce033c");

extern const char s_startConfigure[] __asm__("s_0955cd68");
extern const char s_deletingFlags[] __asm__("s_0955cda8");
extern const char s_noFlags[] __asm__("s_0955cde4");
extern const char s_upToDate[] __asm__("s_0955ce18");
extern const char s_deletingBeforeAdding[] __asm__("s_0955ce78");
extern const char s_settingFlags[] __asm__("s_0955cecc");
extern const char s_notAllowed[] __asm__("s_0955cf00");
extern const char s_topDestinations[] __asm__("s_0955cf40");
extern const char s_reAddFlags[] __asm__("s_0955cf90");
extern const char s_requestConfigure[] __asm__("s_0955cfc8");
extern const char s_responseConfigure[] __asm__("s_0955d038");
extern const char s_sizeMismatch[] __asm__("s_0955d07c");
extern const char s_mapViewerApp[] __asm__("s_0955cd58");
extern const char s_file[] __asm__("s_0955cd40");

void assertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int operator==(const CDestinationFlagList &a, const CDestinationFlagList &b) __asm__("FUN_0855d210");

CMapPresCtrlHelper::CMapPresCtrlHelper() : CSGMapAppClient(s_mapViewerApp)
{
}

CMapPresCtrlHelper::~CMapPresCtrlHelper()
{
}

void CMapPresCtrlHelper::startRequestCenterMap()
{
    int zoom = 0;
    switch (m_centerRequests.first().m_zoomType) {
    case 1:
        zoom = 5631;
        break;
    case 2:
        zoom = 0x40000000;
        break;
    case 0:
        zoom = 32;
        break;
    }
    const CMapPosition &position = m_centerRequests.first().m_position;
    const unsigned char &animated = m_centerRequests.first().m_animated;
    centerMap(position, animated, zoom, 0);
}

void CMapPresCtrlHelper::requestCenterMap(const CMapPosition &position, const unsigned char &animated, const int &zoomType)
{
    CHBTrace trace(&traceRequestCenter);
    CCenterRequest request;
    request.m_zoomType = zoomType;
    request.m_token = createToken();
    request.m_position = position;
    request.m_animated = animated;
    m_centerRequests.append(request);
    if (m_centerRequests.count() == 1)
        startRequestCenterMap();
}

void CMapPresCtrlHelper::requestConfigurePersonalDestinations(const int &command, const CDestinationFlagList &flags, const int &destinationType)
{
    CHBTrace trace(&traceRequestConfigure);
    if (trace.isEnabled(64))
        trace.debug(s_requestConfigure, command, flags.count(), destinationType);
    int token = createToken();
    m_destinationRequests.append(CDestinationRequest(token, command, flags, destinationType));
    if (m_destinationRequests.count() == 1)
        startRequestConfigurePersonalDestinations();
}

void CMapPresCtrlHelper::startRequestConfigurePersonalDestinations()
{
    CHBTrace trace(&traceStartConfigure);
    if (m_destinationRequests.count() == 0)
        assertFailed(114, s_file);
    trace.info(s_startConfigure);
    if (m_destinationRequests.first().m_destinationType == 1) {
        switch (m_destinationRequests.first().m_command) {
        case 3:
            if (m_flags.count() > 0) {
                if (trace.isEnabled(64))
                    trace.debug(s_deletingFlags, toString(m_flags).c_str());
                configureFlags(2, m_flags);
                m_flags.clear();
            } else {
                trace.info(s_noFlags);
                responseMapConfigurePersonalDestinations(CIntList());
            }
            break;
        case 1:
            if (m_flags == m_destinationRequests.first().m_flags) {
                if (trace.isEnabled(64))
                    trace.debug(s_upToDate, toString(m_flags).c_str());
                responseMapConfigurePersonalDestinations(CIntList());
            } else {
                m_destinationRequests.first().m_command = 0;
                if (m_flags.count() > 0) {
                    if (trace.isEnabled(64))
                        trace.debug(s_deletingBeforeAdding, toString(m_flags).c_str());
                    m_destinationRequests.insert(0, 1, CDestinationRequest(0, 2, m_flags, 1));
                    configureFlags(2, m_flags);
                    m_flags.clear();
                } else {
                    startRequestConfigurePersonalDestinations();
                }
            }
            break;
        case 0:
            for (int i = 0; i < m_destinationRequests.first().m_flags.count(); i++)
                m_destinationRequests.first().m_flags.item(i).m_handle = -1;
            if (trace.isEnabled(64))
                trace.debug(s_settingFlags, toString(m_destinationRequests.first().m_flags).c_str());
            m_flags = m_destinationRequests.first().m_flags;
            configureFlags(0, m_flags);
            break;
        default:
            trace.warning(s_notAllowed);
            responseMapConfigurePersonalDestinations(CIntList());
            break;
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_topDestinations, toString(m_destinationRequests.first().m_flags).c_str());
        if (m_flags.count() > 0 && (m_destinationRequests.first().m_command == 3 || m_destinationRequests.first().m_command == 1)) {
            if (trace.isEnabled(64))
                trace.debug(s_reAddFlags, toString(m_flags).c_str());
            m_destinationRequests.insert(1, 1, CDestinationRequest(0, 0, m_flags, 1));
        }
        configureFlags(m_destinationRequests.first().m_command, m_destinationRequests.first().m_flags);
    }
}

void CMapPresCtrlHelper::responseMapConfigurePersonalDestinations(const CIntList &handles)
{
    CHBTrace trace(&traceResponseConfigure);
    if (m_destinationRequests.count() == 0)
        assertFailed(222, s_file);
    if (trace.isEnabled(64))
        trace.debug(s_responseConfigure, toString(handles).c_str());
    if (m_destinationRequests.first().m_destinationType == 1 && m_destinationRequests.first().m_command == 0) {
        if (m_flags.count() == handles.count()) {
            for (int i = 0; i < handles.count(); i++)
                m_flags.item(i).m_handle = handles.at(i);
        } else {
            trace.warning(s_sizeMismatch, m_flags.count(), handles.count());
        }
    }
    if (m_destinationRequests.first().m_token) {
        selectToken(m_destinationRequests.first().m_token);
        const int &destinationType = m_destinationRequests.first().m_destinationType;
        responseConfigurePersonalDestinations(handles, destinationType);
    }
    m_destinationRequests.erase(0, 0);
    if (m_destinationRequests.count() > 0)
        startRequestConfigurePersonalDestinations();
}
