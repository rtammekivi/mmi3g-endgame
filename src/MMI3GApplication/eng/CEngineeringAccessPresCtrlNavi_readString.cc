/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CEngineeringAccessPresCtrlNavi.h"

extern const CHBTraceInfo traceRequestReadString __asm__("d_09d04bd0");
extern const char sRequestReadStringNoNaviValue0x[] __asm__("s_096e2220");
extern const char sNoNavi[] __asm__("s_096e2270");
extern const char sRequestReadStringKey[] __asm__("s_096e2278");
extern const char sDataForKeyLanguageNotAvailableYet[] __asm__("s_096e22b8");
extern const char sDataForKeyCurrentStreetNotAvailable[] __asm__("s_096e22fc");
extern const char sDataForKeyNameStreetNextTurn[] __asm__("s_096e2348");
extern const char sDataForKeyVersionInfoNotAvailable[] __asm__("s_096e239c");
extern const char sDataForKeyIsNavigationDbOn[] __asm__("s_096e23e4");
extern const char sDataForKeyIsNavigationDbOn2[] __asm__("s_096e2440");
extern const char sDataForKeyIsNavigationDbOn3[] __asm__("s_096e249c");
extern const char sDataForKeyIsNavigationDbOn4[] __asm__("s_096e24f8");

extern const EngKey languageId __asm__("d_096e2554");
extern const EngKey currentStreetId __asm__("d_096e255c");
extern const EngKey nextStreetId __asm__("d_096e2564");
extern const EngKey versionInfoId __asm__("d_096e256c");
extern const EngKey databaseInformationId __asm__("d_096e2574");

int naviCoding() __asm__("FUN_085ffa4c");

void CEngineeringAccessPresCtrlNavi::requestReadString(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadString);
    int coding = naviCoding();
    bool noNavi = coding == 0xff || coding == 1;
    if (noNavi || coding == 2) {
        trace.warning(sRequestReadStringNoNaviValue0x, coding);
        m_listener->responseReadString(1, key, CHBString(sNoNavi), 6);
        return;
    }
    trace.info(sRequestReadStringKey, key);
    m_status = ENG_OK;
    switch (key) {
    case 0x30002: {
        CHBString language = mSPHNavigationProxyPtr->getLanguage(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyLanguageNotAvailableYet);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + languageId;
            m_request.key = key;
            m_request.type = ENG_READ_STRING;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc0000035, this);
            return;
        }
        break;
    }
    case 0x3000b:
        m_string = mSPHNavigationProxyPtr->getCurrentStreet(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyCurrentStreetNotAvailable);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + currentStreetId;
            m_request.key = key;
            m_request.type = ENG_READ_STRING;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc0000003, this);
            return;
        }
        break;
    case 0x30010:
        m_string = mSPHNavigationProxyPtr->getNextStreet(m_60);
        if (m_60 != 2) {
            trace.info(sDataForKeyNameStreetNextTurn);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + nextStreetId;
            m_request.key = key;
            m_request.type = ENG_READ_STRING;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc0000002, this);
            return;
        }
        break;
    case 0x3001a: {
        const CHBString &version = mSPHNavigationProxyPtr->getVersionInfo(m_60);
        if (m_60 == 2) {
            m_string = version;
        } else {
            trace.info(sDataForKeyVersionInfoNotAvailable);
            m_event = ((EngKey)(int)mSPHNavigationProxyPtr << 32) + versionInfoId;
            m_request.key = key;
            m_request.type = ENG_READ_STRING;
            m_pending.insert(m_event, m_request);
            mSPHNavigationProxyPtr->requestNotification(0xc000001e, this);
            return;
        }
        break;
    }
    case 0x3004c:
        trace.info(sDataForKeyIsNavigationDbOn);
        m_event = ((EngKey)(int)mSPHNavDiagInfoProxyPtr << 32) + databaseInformationId;
        m_request.key = key;
        m_request.type = ENG_READ_STRING;
        m_pending.insert(m_event, m_request);
        mSPHNavDiagInfoProxyPtr->requestNotification(0x80000000, this);
        mSPHNavDiagInfoProxyPtr->requestDatabaseInformation(2);
        return;
    case 0x3004e:
        trace.info(sDataForKeyIsNavigationDbOn2);
        m_event = ((EngKey)(int)mSPHNavDiagInfoProxyPtr << 32) + databaseInformationId;
        m_request.key = key;
        m_request.type = ENG_READ_STRING;
        m_pending.insert(m_event, m_request);
        mSPHNavDiagInfoProxyPtr->requestNotification(0x80000000, this);
        mSPHNavDiagInfoProxyPtr->requestDatabaseInformation(1);
        return;
    case 0x30050:
        trace.info(sDataForKeyIsNavigationDbOn3);
        m_event = ((EngKey)(int)mSPHNavDiagInfoProxyPtr << 32) + databaseInformationId;
        m_request.key = key;
        m_request.type = ENG_READ_STRING;
        m_pending.insert(m_event, m_request);
        mSPHNavDiagInfoProxyPtr->requestNotification(0x80000000, this);
        mSPHNavDiagInfoProxyPtr->requestDatabaseInformation(3);
        return;
    case 0x3006c:
        trace.info(sDataForKeyIsNavigationDbOn4);
        m_event = ((EngKey)(int)mSPHNavDiagInfoProxyPtr << 32) + databaseInformationId;
        m_request.key = key;
        m_request.type = ENG_READ_STRING;
        m_pending.insert(m_event, m_request);
        mSPHNavDiagInfoProxyPtr->requestNotification(0x80000000, this);
        mSPHNavDiagInfoProxyPtr->requestDatabaseInformation(4);
        return;
    default:
        m_status = ENG_INVALID_KEY;
        break;
    }
    sendString(key);
}
