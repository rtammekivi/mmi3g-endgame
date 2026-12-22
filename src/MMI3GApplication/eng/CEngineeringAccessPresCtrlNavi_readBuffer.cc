/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 atexit=0x0804bfac __tcf_0=0x089465d4 _ZZN30CEngineeringAccessPresCtrlNavi17requestReadBufferERKxE6buffer=0x09d04c14 _ZGVZN30CEngineeringAccessPresCtrlNavi17requestReadBufferERKxE6buffer=0x09d04c0c */
#include "CEngineeringAccessPresCtrlNavi.h"

extern const CHBTraceInfo traceRequestReadBuffer __asm__("d_09d04be8");
extern const char sRequestReadBufferNoNaviValue0x[] __asm__("s_096e257c");
extern const char sRequestReadBufferKey[] __asm__("s_096e25cc");
extern const char sFormat[] __asm__("s_096e260c");
extern const char sDataForKeyRecentRouteListNot[] __asm__("s_096e2620");
extern const char sLongitudeLatitudeHeadingSpeedReliability[] __asm__("s_096e266c");
extern const char sDataForKeyPositionNotAvailableYet[] __asm__("s_096e26b4");
extern const char sFormat2[] __asm__("s_096e26f8");
extern const char sDataForKeyNextManeuverNotAvailable[] __asm__("s_096e270c");
extern const char sDataForKeyLastDestinationListNot[] __asm__("s_096e2754");

extern const EngKey recentRoutesId __asm__("d_096e27a4");
extern const EngKey positionId __asm__("d_096e27ac");
extern const EngKey maneuversId __asm__("d_096e27b4");
extern const EngKey lastDestinationsId __asm__("d_096e27bc");

int naviCoding() __asm__("FUN_085ffa4c");

void CEngineeringAccessPresCtrlNavi::requestReadBuffer(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadBuffer);
    m_status = ENG_OK;
    static CHBList<char> buffer;
    hbBufferResize(&buffer, 0, 0);
    int coding = naviCoding();
    bool noNavi = coding == 0xff || coding == 1;
    if (noNavi || coding == 2) {
        trace.warning(sRequestReadBufferNoNaviValue0x, coding);
        m_listener->responseReadBuffer(1, key, buffer, 6);
        return;
    }
    trace.info(sRequestReadBufferKey, key);
    switch (key) {
    case 0x30005: {
        const CHBList<CNaviDestination> &destinations = mSPHNavigationProxyPtr->getRecentRoutes(m_60);
        if (m_60 == 2) {
            unsigned char count = destinations.count();
            for (unsigned char i = 0; i < count; ++i) {
                const CNaviDestination &destination = destinations[i];
                int longitude = destination.m_longitude;
                int latitude = destination.m_latitude;
                const CHBString &name = destination.m_name;
                if (trace.isEnabled(64))
                    trace.debug(sFormat, longitude, latitude, name.c_str());
                hbBufferAppend(&buffer, longitude);
                hbBufferAppend(&buffer, latitude);
                hbBufferAppend(&buffer, name);
            }
            hbBufferTerminate(&buffer);
        } else {
            trace.info(sDataForKeyRecentRouteListNot);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + recentRoutesId;
            m_request.key = key;
            m_request.type = ENG_READ_BUFFER;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc0000004, this);
            return;
        }
        break;
    }
    case 0x30012: {
        const CNaviPosition &position = mSPHNavigationProxyPtr->getPosition(m_60);
        if (m_60 == 2) {
            int longitude = position.m_longitude;
            int latitude = position.m_latitude;
            int heading = position.m_heading;
            int speed = position.m_speed;
            int reliability = position.m_reliability;
            trace.info(sLongitudeLatitudeHeadingSpeedReliability, longitude, latitude, heading, speed, reliability);
            hbBufferAppend(&buffer, longitude);
            hbBufferAppend(&buffer, latitude);
            hbBufferAppend(&buffer, heading);
            hbBufferAppend(&buffer, speed);
            hbBufferAppend(&buffer, reliability);
            hbBufferTerminate(&buffer);
        } else {
            trace.info(sDataForKeyPositionNotAvailableYet);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + positionId;
            m_request.key = key;
            m_request.type = ENG_READ_BUFFER;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc0000017, this);
            return;
        }
        break;
    }
    case 0x30015: {
        const CHBList<CNaviManeuver> &maneuvers = mSPHNavigationProxyPtr->getManeuvers(m_60);
        if (m_60 == 2) {
            unsigned char count = maneuvers.count();
            for (unsigned char i = 0; i < count; ++i) {
                const CNaviManeuver &maneuver = maneuvers[i];
                int distance = maneuver.m_distance;
                int direction = maneuver.m_direction;
                int type = maneuver.m_type;
                trace.info(sFormat2, distance, direction, type);
                hbBufferAppend(&buffer, distance);
                hbBufferAppend(&buffer, direction);
                hbBufferAppend(&buffer, type);
            }
            hbBufferTerminate(&buffer);
        } else {
            trace.info(sDataForKeyNextManeuverNotAvailable);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + maneuversId;
            m_request.key = key;
            m_request.type = ENG_READ_BUFFER;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc0000018, this);
            return;
        }
        break;
    }
    case 0x30020: {
        const CHBList<CNaviDestination> &destinations = mSPHNavigationProxyPtr->getLastDestinations(m_60);
        if (m_60 == 2) {
            unsigned char count = destinations.count();
            for (unsigned char i = 0; i < count; ++i) {
                const CNaviDestination &destination = destinations[i];
                int longitude = destination.m_longitude;
                int latitude = destination.m_latitude;
                const CHBString &name = destination.m_name;
                if (trace.isEnabled(64))
                    trace.debug(sFormat, longitude, latitude, name.c_str());
                hbBufferAppend(&buffer, longitude);
                hbBufferAppend(&buffer, latitude);
                hbBufferAppend(&buffer, name);
            }
            hbBufferTerminate(&buffer);
        } else {
            trace.info(sDataForKeyLastDestinationListNot);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + lastDestinationsId;
            m_request.key = key;
            m_request.type = ENG_READ_BUFFER;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc0000016, this);
            return;
        }
        break;
    }
    default:
        m_status = ENG_INVALID_KEY;
        break;
    }
    sendBuffer(key, buffer, m_status);
}
