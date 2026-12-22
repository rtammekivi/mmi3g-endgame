/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 __sdivsi3_i4=0x08048e3c _ZN22CNaviSatellitePositionC1ERKS_=0x0833c894 _ZN22CNaviSatellitePositionD1Ev=0x0834043a */
#include "CEngineeringAccessPresCtrlNavi.h"

extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d04bf4");
extern const char sRequestReadIntNoNaviValue0x[] __asm__("s_096e27c4");
extern const char sRequestReadIntKey[] __asm__("s_096e2810");
extern const char sDataForKeyIsDbAvailableNot[] __asm__("s_096e2850");
extern const char sDataForKeyIsDemoModeActive[] __asm__("s_096e289c");
extern const char sDataForKeyIsRouteGuidanceActive[] __asm__("s_096e28ec");
extern const char sDataForKeyMetricSystemNotAvailable[] __asm__("s_096e2940");
extern const char sDataForKeyReadyToWorkNot[] __asm__("s_096e2988");
extern const char sDataForKeyAirDistanceNextDestination[] __asm__("s_096e29d0");
extern const char sDataForKeyDirectionNextDestinationNot[] __asm__("s_096e2a28");
extern const char sDataForKeyDistanceNextDestinationNot[] __asm__("s_096e2a80");
extern const char sDataForKeyTimeNextDestinationNot[] __asm__("s_096e2ad4");
extern const char sDataForKeyRoadCalculationActiveNot[] __asm__("s_096e2b24");
extern const char sDataForKeyAltitudeNotAvailableYet[] __asm__("s_096e2b78");
extern const char sRequestReadIntNumOfLockedSatellitesIsNot[] __asm__("s_096e2bbc");
extern const char sRequestReadIntNumOfPhaseLockedSattelitesIs[] __asm__("s_096e2c2c");
extern const char sValueIsValid[] __asm__("s_096e2ca0");
extern const char sValueIsNotValid[] __asm__("s_096e2cb4");
extern const char sDataForKeyIsAngleValidIs[] __asm__("s_096e2ccc");
extern const char sDirection[] __asm__("s_096e2d40");
extern const char sDataForKeyAngleNotAvailableYet[] __asm__("s_096e2d50");
extern const char sValue[] __asm__("s_096e2d90");
extern const char sDataForKeyLongitudeDegreeOfBend[] __asm__("s_096e2da0");
extern const char sDataForKeyLatitudeDegreeOfBend[] __asm__("s_096e2e2c");
extern const char sGotDataOk[] __asm__("s_096e2eb4");
extern const char sActiveDatabseIsOnHdd[] __asm__("s_096e2ec4");
extern const char sActiveDatabseIsOnDvd[] __asm__("s_096e2ee4");
extern const char sActiveDatabseIsOnSd0[] __asm__("s_096e2f04");
extern const char sActiveDatabseIsOnSd1[] __asm__("s_096e2f24");
extern const char sUnknownValueNoDataBaseAvailable[] __asm__("s_096e2f44");
extern const char sDataForKeyActiveNavDatabaseNot[] __asm__("s_096e2f70");
extern const char sRequestReadIntDeleteConsumerDataIsNotAvailable[] __asm__("s_096e2fc0");
extern const char sDataForKeyIsNavigationDbOn[] __asm__("s_096e23e4");
extern const char sDataForKeyIsNavigationDbOn2[] __asm__("s_096e2440");
extern const char sDataForKeyIsNavigationDbOn3[] __asm__("s_096e249c");
extern const char sDataForKeyIsNavigationDbOn4[] __asm__("s_096e24f8");
extern const char sRequestReadIntQualityStateAgcValueIsNot[] __asm__("s_096e302c");
extern const char sRequestReadIntQualityStateGpsNoiseIsNot[] __asm__("s_096e30a0");
extern const char sMapScrollframerateNScrollFrameRate0x[] __asm__("s_096e3114");
extern const char sDataForKeyMapScrollframerateNotAvailable[] __asm__("s_096e3148");
extern const char sDataForKeyMapScrolltimeintervallNotAvailable[] __asm__("s_096e3198");
extern const char sDataForKeyMapScrollspeed1Not[] __asm__("s_096e31ec");
extern const char sDataForKeyMapScrollspeed2Not[] __asm__("s_096e3238");
extern const char sDataForKeyMapScrollspeed3Not[] __asm__("s_096e3284");
extern const char sDataForKeyMapCustomscrollNotAvailable[] __asm__("s_096e32d0");
extern const char sDataForKeyTmcActualGetNot[] __asm__("s_096e331c");
extern const char sRequestReadIntDatabaseCheckingReturns[] __asm__("s_096e3368");
extern const char sRequestReadIntDatabaseCrcCheckingReturns[] __asm__("s_096e33bc");
extern const char sNotInTheSwitchKey[] __asm__("s_096e3414");

extern const EngKey databaseAvailableId __asm__("d_096e342c");
extern const EngKey demoModeId __asm__("d_096e3434");
extern const EngKey firstAttributeId __asm__("d_096e343c");
extern const EngKey metricSystemId __asm__("d_096e3444");
extern const EngKey readyToWorkId __asm__("d_096e344c");
extern const EngKey airDistanceId __asm__("d_096e3454");
extern const EngKey directionId __asm__("d_096e345c");
extern const EngKey distanceId __asm__("d_096e3464");
extern const EngKey travelTimeId __asm__("d_096e346c");
extern const EngKey roadCalculationId __asm__("d_096e3474");
extern const EngKey altitudeId __asm__("d_096e347c");
extern const EngKey databaseInformationId __asm__("d_096e3484");
extern const EngKey secondResponseId __asm__("d_096e348c");
extern const EngKey frameTimeId __asm__("d_096e3494");
extern const EngKey firstSpeedId __asm__("d_096e349c");
extern const EngKey secondSpeedId __asm__("d_096e34a4");
extern const EngKey thirdSpeedId __asm__("d_096e34ac");
extern const EngKey customScrollId __asm__("d_096e34b4");
extern const char *checkFilePath __asm__("d_09a503f8");
extern CHBString persistencyCheckFile __asm__("d_09d04b84");
extern CHBString databaseCheckFile __asm__("d_09d04b80");

int naviCoding() __asm__("FUN_085ffa4c");
bool fileExists(const CHBString &name, const CHBString &path) __asm__("FUN_09078a5c");

static inline bool isSet(int flags, int mask)
{
    return (flags & mask) > 0;
}

void CEngineeringAccessPresCtrlNavi::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    int coding = naviCoding();
    bool noNavi = coding == 0xff || coding == 1;
    if (noNavi || coding == 2) {
        trace.warning(sRequestReadIntNoNaviValue0x, coding);
        m_listener->responseReadInt(1, key, -1, 6);
        return;
    }
    trace.info(sRequestReadIntKey, key);
    int value = -1;
    m_status = ENG_OK;
    switch (key) {
    case 0x30000: {
        int available;
        if (mSPHNavigationProxyPtr->getDatabaseAvailable(m_60))
            available = 1;
        else
            available = 0;
        value = available;
        if (m_60 != 2) {
            trace.info(sDataForKeyIsDbAvailableNot);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + databaseAvailableId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc000000f, this);
            return;
        }
        break;
    }
    case 0x30001:
        value = mSPHNavigationProxyPtr->getDemoMode(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyIsDemoModeActive);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + demoModeId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc000000e, this);
            return;
        }
        break;
    case 0x30007:
        value = mSPHNavigationProxyPtr->getGuidanceActive(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyIsRouteGuidanceActive);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + firstAttributeId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc0000000, this);
            return;
        }
        break;
    case 0x30003:
        value = mSPHNavigationProxyPtr->getMetricSystem(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyMetricSystemNotAvailable);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + metricSystemId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc0000012, this);
            return;
        }
        break;
    case 0x30004:
        value = mSPHNavigationProxyPtr->getReadyToWork(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyReadyToWorkNot);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + readyToWorkId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc0000032, this);
            return;
        }
        break;
    case 0x30008:
        value = mSPHNavigationProxyPtr->getAirDistance(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyAirDistanceNextDestination);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + airDistanceId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc0000007, this);
            return;
        }
        break;
    case 0x3000c:
        value = mSPHNavigationProxyPtr->getDirection(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyDirectionNextDestinationNot);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + directionId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc0000006, this);
            return;
        }
        break;
    case 0x3000d:
        value = mSPHNavigationProxyPtr->getDistance(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyDistanceNextDestinationNot);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + distanceId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc000000b, this);
            return;
        }
        break;
    case 0x3000f:
        value = mSPHNavigationProxyPtr->getTravelTime(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyTimeNextDestinationNot);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + travelTimeId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc000000a, this);
            return;
        }
        break;
    case 0x30016:
        value = mSPHNavigationProxyPtr->getRoadCalculation(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyRoadCalculationActiveNot);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + roadCalculationId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc000001a, this);
            return;
        }
        break;
    case 0x30019:
        value = mSPHNavigationProxyPtr->getAltitude(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyAltitudeNotAvailableYet);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + altitudeId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc000001c, this);
            return;
        }
        break;
    case 0x30021:
        trace.info(sRequestReadIntNumOfLockedSatellitesIsNot);
        value = 0;
        m_status = ENG_NOT_AVAILABLE_YET;
        break;
    case 0x30022:
        trace.info(sRequestReadIntNumOfPhaseLockedSattelitesIs);
        value = 0;
        m_status = ENG_NOT_AVAILABLE_YET;
        break;
    case 0x30043:
    case 0x30052:
    case 0x30056: {
        CNaviSatellitePosition position = mSGNavProxyPtr->getSatellitePosition(m_60);
        if (m_60 == 2) {
            int flags = position.getFlags();
            if (isSet(flags, 0x2000) == 1 && isSet(flags, 0x200) == 1) {
                value = 1;
                trace.info(sValueIsValid);
            } else {
                value = 0;
                trace.info(sValueIsNotValid);
            }
        } else {
            trace.info(sDataForKeyIsAngleValidIs);
            m_event = ((EngKey)(int)mSGNavProxyPtr << 32) + travelTimeId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSGNavProxyPtr->requestNotification(0xc000000a, this);
            return;
        }
        break;
    }
    case 0x30023: {
        CNaviSatellitePosition position = mSGNavProxyPtr->getSatellitePosition(m_60);
        if (m_60 == 2) {
            value = 360 - position.getAngle() * 360 / 256;
            trace.info(sDirection, value);
        } else {
            trace.info(sDataForKeyAngleNotAvailableYet);
            m_event = ((EngKey)(int)mSGNavProxyPtr << 32) + travelTimeId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSGNavProxyPtr->requestNotification(0xc000000a, this);
            return;
        }
        break;
    }
    case 0x30053:
    case 0x30054:
    case 0x30055: {
        CNaviSatellitePosition position = mSGNavProxyPtr->getSatellitePosition(m_60);
        if (m_60 == 2) {
            const CNaviCoordinates &coordinates = position.getCoordinates();
            int degree;
            int minute;
            int second;
            int fraction;
            int direction;
            int longitude = coordinates.getLongitude();
            coordinates.convertLongitude(longitude, degree, minute, second, fraction, direction);
            switch (key) {
            case 0x30053:
                value = degree;
                break;
            case 0x30054:
                value = minute;
                break;
            default:
                value = second;
                break;
            }
            trace.info(sValue, value);
        } else {
            trace.info(sDataForKeyLongitudeDegreeOfBend);
            m_event = ((EngKey)(int)mSGNavProxyPtr << 32) + travelTimeId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSGNavProxyPtr->requestNotification(0xc000000a, this);
            return;
        }
        break;
    }
    case 0x30057:
    case 0x30058:
    case 0x30059: {
        CNaviSatellitePosition position = mSGNavProxyPtr->getSatellitePosition(m_60);
        if (m_60 == 2) {
            const CNaviCoordinates &coordinates = position.getCoordinates();
            int degree;
            int minute;
            int second;
            int fraction;
            int direction;
            int latitude = coordinates.getLatitude();
            coordinates.convertLatitude(latitude, degree, minute, second, fraction, direction);
            switch (key) {
            case 0x30057:
                value = degree;
                break;
            case 0x30058:
                value = minute;
                break;
            default:
                value = second;
                break;
            }
            trace.info(sValue, value);
        } else {
            trace.info(sDataForKeyLatitudeDegreeOfBend);
            m_event = ((EngKey)(int)mSGNavProxyPtr << 32) + travelTimeId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSGNavProxyPtr->requestNotification(0xc000000a, this);
            return;
        }
        break;
    }
    case 0x3005f: {
        int database = mSPHNavDiagInfoProxyPtr->getActiveDatabase(m_60);
        if (m_60 == 2) {
            if (trace.isEnabled(64))
                trace.debug(sGotDataOk, database);
            if (database == 1) {
                trace.info(sActiveDatabseIsOnHdd);
                value = 1;
            } else if (database == 2) {
                trace.info(sActiveDatabseIsOnDvd);
                value = 2;
            } else if (database == 3) {
                trace.info(sActiveDatabseIsOnSd0);
                value = 4;
            } else if (database == 4) {
                trace.info(sActiveDatabseIsOnSd1);
                value = 8;
            } else {
                trace.info(sUnknownValueNoDataBaseAvailable);
                value = 0;
            }
        } else {
            trace.info(sDataForKeyActiveNavDatabaseNot);
            m_event = ((EngKey)(int)mSPHNavDiagInfoProxyPtr << 32) + firstAttributeId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHNavDiagInfoProxyPtr->requestNotification(0xc0000000, this);
            return;
        }
        break;
    }
    case 0x30026:
        trace.info(sRequestReadIntDeleteConsumerDataIsNotAvailable);
        value = 0;
        m_status = ENG_NOT_AVAILABLE_YET;
        break;
    case 0x3004b:
        trace.info(sDataForKeyIsNavigationDbOn);
        m_event = ((EngKey)(int)mSPHNavDiagInfoProxyPtr << 32) + databaseInformationId;
        m_request.key = key;
        m_request.type = ENG_READ_INT;
        m_pending.insert(m_event, m_request);
        mSPHNavDiagInfoProxyPtr->requestNotification(0x80000000, this);
        mSPHNavDiagInfoProxyPtr->requestDatabaseInformation(2);
        return;
    case 0x3004d:
        trace.info(sDataForKeyIsNavigationDbOn2);
        m_event = ((EngKey)(int)mSPHNavDiagInfoProxyPtr << 32) + databaseInformationId;
        m_request.key = key;
        m_request.type = ENG_READ_INT;
        m_pending.insert(m_event, m_request);
        mSPHNavDiagInfoProxyPtr->requestNotification(0x80000000, this);
        mSPHNavDiagInfoProxyPtr->requestDatabaseInformation(1);
        return;
    case 0x3004f:
        trace.info(sDataForKeyIsNavigationDbOn3);
        m_event = ((EngKey)(int)mSPHNavDiagInfoProxyPtr << 32) + databaseInformationId;
        m_request.key = key;
        m_request.type = ENG_READ_INT;
        m_pending.insert(m_event, m_request);
        mSPHNavDiagInfoProxyPtr->requestNotification(0x80000000, this);
        mSPHNavDiagInfoProxyPtr->requestDatabaseInformation(3);
        return;
    case 0x3006b:
        trace.info(sDataForKeyIsNavigationDbOn4);
        m_event = ((EngKey)(int)mSPHNavDiagInfoProxyPtr << 32) + databaseInformationId;
        m_request.key = key;
        m_request.type = ENG_READ_INT;
        m_pending.insert(m_event, m_request);
        mSPHNavDiagInfoProxyPtr->requestNotification(0x80000000, this);
        mSPHNavDiagInfoProxyPtr->requestDatabaseInformation(4);
        return;
    case 0x3005c:
        m_event = ((EngKey)(int)mSPHNavDiagInfoProxyPtr << 32) + secondResponseId;
        m_request.key = key;
        m_request.type = ENG_READ_INT;
        m_pending.insert(m_event, m_request);
        mSPHNavDiagInfoProxyPtr->requestNotification(0x80000001, this);
        mSPHNavDiagInfoProxyPtr->requestConsumerData();
        return;
    case 0x3005d:
        trace.info(sRequestReadIntQualityStateAgcValueIsNot);
        value = 0;
        m_status = ENG_NOT_AVAILABLE_YET;
        break;
    case 0x3005e:
        trace.info(sRequestReadIntQualityStateGpsNoiseIsNot);
        value = 0;
        m_status = ENG_NOT_AVAILABLE_YET;
        break;
    case 0x30060: {
        int frameRate = mSPHMapEngineeringProxyPtr->getFrameRate(m_60);
        if (m_60 == 2) {
            trace.info(sMapScrollframerateNScrollFrameRate0x, frameRate);
            if (frameRate)
                value = 1000 / frameRate;
        } else {
            trace.info(sDataForKeyMapScrollframerateNotAvailable);
            m_event = ((EngKey)(int)mSPHMapEngineeringProxyPtr << 32) + firstAttributeId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHMapEngineeringProxyPtr->requestNotification(0xc0000000, this);
            return;
        }
        break;
    }
    case 0x30061:
        value = mSPHMapEngineeringProxyPtr->getFrameTime(m_60) / 10;
        if (m_60 != 2) {
            trace.info(sDataForKeyMapScrolltimeintervallNotAvailable);
            m_event = ((EngKey)(int)mSPHMapEngineeringProxyPtr << 32) + frameTimeId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHMapEngineeringProxyPtr->requestNotification(0xc0000001, this);
            return;
        }
        break;
    case 0x30062:
        value = mSPHMapEngineeringProxyPtr->getFirstSpeed(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyMapScrollspeed1Not);
            m_event = ((EngKey)(int)mSPHMapEngineeringProxyPtr << 32) + firstSpeedId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHMapEngineeringProxyPtr->requestNotification(0xc0000002, this);
            return;
        }
        break;
    case 0x30063:
        value = mSPHMapEngineeringProxyPtr->getSecondSpeed(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyMapScrollspeed2Not);
            m_event = ((EngKey)(int)mSPHMapEngineeringProxyPtr << 32) + secondSpeedId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHMapEngineeringProxyPtr->requestNotification(0xc0000003, this);
            return;
        }
        break;
    case 0x30064:
        value = mSPHMapEngineeringProxyPtr->getThirdSpeed(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyMapScrollspeed3Not);
            m_event = ((EngKey)(int)mSPHMapEngineeringProxyPtr << 32) + thirdSpeedId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHMapEngineeringProxyPtr->requestNotification(0xc0000004, this);
            return;
        }
        break;
    case 0x30069:
        value = mSPHMapEngineeringProxyPtr->getCustomScroll(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyMapCustomscrollNotAvailable);
            m_event = ((EngKey)(int)mSPHMapEngineeringProxyPtr << 32) + customScrollId;
            m_request.key = key;
            m_request.type = ENG_READ_INT;
            m_pending.insert(m_event, m_request);
            mSPHMapEngineeringProxyPtr->requestNotification(0xc0000005, this);
            return;
        }
        break;
    case 0x3006d:
        trace.info(sDataForKeyTmcActualGetNot);
        m_event = ((EngKey)(int)mSPHTmcEngineeringProxyPtr << 32) + secondResponseId;
        m_request.key = key;
        m_request.type = ENG_READ_INT;
        m_pending.insert(m_event, m_request);
        mSPHTmcEngineeringProxyPtr->requestNotification(0x80000001, this);
        mSPHTmcEngineeringProxyPtr->requestTmcDisabled();
        return;
    case 0x30067:
        value = fileExists(persistencyCheckFile, CHBString(checkFilePath)) ? 1 : 0;
        trace.info(sRequestReadIntDatabaseCheckingReturns, value);
        break;
    case 0x30068:
        value = fileExists(databaseCheckFile, CHBString(checkFilePath)) ? 1 : 0;
        trace.info(sRequestReadIntDatabaseCrcCheckingReturns, value);
        break;
    default:
        trace.info(sNotInTheSwitchKey);
        m_status = ENG_INVALID_KEY;
        break;
    }
    sendInt(key, value, m_status);
}
