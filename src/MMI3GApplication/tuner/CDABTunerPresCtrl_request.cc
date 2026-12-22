/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHBByteStreamC1Ei=0x0807dc60 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceSwitchLinking __asm__("d_09d008e0");
extern const char msgLinkingOff[] __asm__("s_0969476c");
extern const char msgLinkingDabOnly[] __asm__("s_096947a0");
extern const char msgLinkingOn[] __asm__("s_096947d4");
extern const CHBTraceInfo traceSwitchLinkingDeviceUsage __asm__("d_09d008d4");
extern const char msgUsedByHmi[] __asm__("s_09694814");
extern const char msgSendOccupied[] __asm__("s_09694828");
extern const CHBTraceInfo traceSwitchFrequencyTable __asm__("d_09d008c8");
extern const char msgSwitchFrequencyTable[] __asm__("s_09694854");
extern const CHBTraceInfo traceSwitchAnnouncementFilter __asm__("d_09d008bc");
extern const char msgSwitchAnnouncementFilter[] __asm__("s_0969487c");
extern const CHBTraceInfo traceSwitchFrequencyList __asm__("d_09d00898");
extern const char msgSwitchFrequencyList[] __asm__("s_09694924");
extern const char textDisable[] __asm__("s_0969491c");
extern const char textEnable[] __asm__("s_09694920");
extern const CHBTraceInfo traceSetLinkingFeature __asm__("d_09d00880");
extern const char msgSetLinkingFeature[] __asm__("s_09694958");
extern const CHBTraceInfo traceAbortAnnouncement __asm__("d_09d00874");
extern const char msgAbortAnnouncement[] __asm__("s_0969497c");
extern const CHBTraceInfo tracePersistencyEvent __asm__("d_09d0091c");
extern const char msgStoreGeneralData[] __asm__("s_096946d8");
extern const char msgUnexpectedEvent[] __asm__("s_096946f8");
extern const CHBTraceInfo traceSelectDataService __asm__("d_09d008ec");
extern const char msgSelectDataService[] __asm__("s_09694ba0");
extern const char msgSendSelectDataService[] __asm__("s_09694be0");
extern const CHBTraceInfo traceSetTestMode __asm__("d_09d008a4");
extern const char msgSetTestMode[] __asm__("s_09694c14");
extern const char textOff[] __asm__("s_09694c0c");
extern const char textOn[] __asm__("s_09694c10");

extern const unsigned char followingMasterData[2] __asm__("d_09694806");
extern "C" void *copyBytes(void *dst, const void *src, unsigned size) __asm__("FUN_08049910");

int CDABTunerPresCtrl::isMethodRunning()
{
    return m_selectTimer.isRunning() || m_seekTimer.isRunning() || m_tuneTimer.isRunning() || m_delayResponseTimer.isRunning();
}

int CDABTunerPresCtrl::convertSeekMode(int mode)
{
    int deviceMode;
    switch (mode) {
    case SEEKSERVICEMODE_AUTO_UP:
        deviceMode = 9;
        break;
    case SEEKSERVICEMODE_AUTO_DOWN:
        deviceMode = 10;
        break;
    case SEEKSERVICEMODE_SCAN_UP:
        deviceMode = 13;
        break;
    default:
        deviceMode = 0;
        break;
    }
    return deviceMode;
}

void CDABTunerPresCtrl::requestSwitchDRC(const int &mode)
{
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
        m_device->getDRC().setActive(mode != 0);
        m_device->getDRC().sendAll(0);
    }
}

void CDABTunerPresCtrl::requestSwitchLinking(const int &mode)
{
    CHBTrace trace(&traceSwitchLinking);
    if (m_linkingFeature == 1) {
        int deviceMode;
        int active;
        switch (mode) {
        case LINKINGMODE_OFF:
            deviceMode = 1;
            active = 0;
            trace.info(msgLinkingOff);
            break;
        case LINKINGMODE_DAB_ONLY:
            deviceMode = 2;
            active = 0;
            trace.info(msgLinkingDabOnly);
            break;
        case LINKINGMODE_ON:
            deviceMode = 2;
            active = 1;
            trace.info(msgLinkingOn);
            break;
        default:
            return;
        }
        m_linkingMode = mode;
        if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
            m_device->getLinking().setMode(deviceMode);
            m_device->getLinking().sendAll(0);
        }
        if (m_followingMasterAvailable == 1) {
            m_followingMaster->getControl().setActive(active);
            int source = 0;
            switch (m_enforcedLinkingSource) {
            case 1:
                source = 1;
                break;
            case 2:
                source = 2;
                break;
            case 3:
                source = 3;
                break;
            }
            m_followingMaster->getControl().setSource(source);
            m_followingMaster->getControl().setInstance(m_device->getInstanceHigh() << 8 | m_device->getInstanceId());
            CHBByteStream data(2);
            unsigned char bytes[2];
            copyBytes(bytes, followingMasterData, 2);
            data.writeData(bytes, 2);
            m_followingMaster->getControl().setData(data);
            m_followingMaster->getControl().send(0, -1);
        }
    }
}

void CDABTunerPresCtrl::requestSwitchLinkingDeviceUsage(const int &usage)
{
    CHBTrace trace(&traceSwitchLinkingDeviceUsage);
    int used = usage != 1;
    trace.info(msgUsedByHmi, !used ? notText : emptyText);
    CSPHDABTunerEngineeringStub *stub = this;
    stub->updateLinkingDeviceUsage(used);
    m_linkingUsage = usage;
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
        trace.info(msgSendOccupied);
        m_device->getTunerOccupied().setOccupied(used);
        m_device->getTunerOccupied().sendAll(0);
    }
}

void CDABTunerPresCtrl::requestSwitchFrequencyTable(const int &table)
{
    CHBTrace trace(&traceSwitchFrequencyTable);
    int deviceTable = 0;
    switch (table) {
    case 2:
        deviceTable = 1;
        break;
    case 3:
        deviceTable = 2;
        break;
    case 4:
        deviceTable = 3;
        break;
    case 5:
        deviceTable = 4;
        break;
    case 6:
        deviceTable = 5;
        break;
    case 7:
        deviceTable = 6;
        break;
    }
    trace.info(msgSwitchFrequencyTable, deviceTable);
    m_device->getFrequencyTable().setTable(deviceTable);
    m_device->getFrequencyTable().sendAll(2);
}

void CDABTunerPresCtrl::requestSwitchAnnouncementFilter(const unsigned short &filter)
{
    CHBTrace trace(&traceSwitchAnnouncementFilter);
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT && tunerVariant == 1) {
        trace.info(msgSwitchAnnouncementFilter, filter);
        m_device->getAnnouncementFilter().setFilter(filter);
        m_device->getAnnouncementFilter().setMask(0xffff);
        m_device->getAnnouncementFilter().setActive(1);
        m_device->getAnnouncementFilter().start(0);
    } else if (tunerVariant == 0) {
        CSPHDABTunerEngineeringStub::updateAnnouncementFilter(filter);
    }
}

void CDABTunerPresCtrl::requestSwitchFrequencyList(const int &active)
{
    CHBTrace trace(&traceSwitchFrequencyList);
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
        if (active == 1) {
            m_device->getFrequencyList().addListener(this);
            m_device->getFrequencyList().enableNotification();
        } else {
            m_device->getFrequencyList().removeListener(this);
            m_device->getFrequencyList().disableNotification();
        }
        trace.info(msgSwitchFrequencyList, !active ? textDisable : textEnable);
    }
    m_frequencyListActive = active;
    CSPHDABTunerEngineeringStub *stub = this;
    stub->updateFrequencyListActive(m_frequencyListActive);
}

void CDABTunerPresCtrl::requestSetLinkingDelay(const unsigned char &field, const int &value)
{
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
        CDABLinkingDelay &attribute = m_device->getLinkingDelay();
        switch (field) {
        case 1:
            attribute.set0(value);
            break;
        case 2:
            attribute.set1(value);
            break;
        case 3:
            attribute.set2(value);
            break;
        case 4:
            attribute.set3(value);
            break;
        case 5:
            attribute.set4(value);
            break;
        case 6:
            attribute.set5(value);
            break;
        case 7:
            attribute.set6(value);
            break;
        case 8:
            attribute.set7(value);
            break;
        default:
            return;
        }
        attribute.send(0, field - 1);
    }
}

void CDABTunerPresCtrl::requestSetLinkingTuner(const unsigned char &field, const int &value)
{
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
        CDABLinkingTuner &attribute = m_device->getLinkingTuner();
        switch (field) {
        case 1:
            attribute.set0(value);
            break;
        case 2:
            attribute.set1(value);
            break;
        case 3:
            attribute.set2(value);
            break;
        case 4:
            attribute.set3(value);
            break;
        case 5:
            attribute.set4(value);
            break;
        case 6:
            attribute.set5(value);
            break;
        case 7:
            attribute.set6(value);
            break;
        default:
            return;
        }
        attribute.send(0, field - 1);
    }
}

void CDABTunerPresCtrl::requestSetLinkingFeature(const int &active)
{
    CHBTrace trace(&traceSetLinkingFeature);
    trace.info(msgSetLinkingFeature, !active ? textDisable : textEnable);
    if (!active)
        requestSwitchLinking(LINKINGMODE_OFF);
    m_linkingFeature = active;
    CSPHDABTunerEngineeringStub *stub = this;
    stub->updateLinkingFeature(m_linkingFeature);
}

void CDABTunerPresCtrl::requestSetFollowingMaster(const int &field, const int &value)
{
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
        switch (field) {
        case 1:
            switch (value) {
            case 1:
                m_followingMaster->getSettings().setEnforcedSource(0);
                break;
            case 2:
                m_followingMaster->getSettings().setEnforcedSource(0x4301);
                break;
            case 3:
                m_followingMaster->getSettings().setEnforcedSource(0x4001);
                break;
            default:
                return;
            }
            m_followingMaster->getSettings().send(0, 0);
            break;
        case 2:
            m_followingMaster->getSettings().setQualityLinkingThreshold(value);
            m_followingMaster->getSettings().send(0, 1);
            break;
        case 3:
            m_followingMaster->getSettings().setLinkBackDelay(value);
            m_followingMaster->getSettings().send(0, 2);
            break;
        case 4:
            m_followingMaster->getSettings().setFMMinQualityThreshold(value);
            m_followingMaster->getSettings().send(0, 3);
            break;
        case 5:
            m_followingMaster->getSettings().set7(value);
            m_followingMaster->getSettings().send(0, 4);
            break;
        }
    }
}

void CDABTunerPresCtrl::requestSetForegroundModule(const unsigned char &module)
{
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT && (module == 1 || module == 2)) {
        m_device->getForegroundModule().setModule(module == 1 ? 1 : 2);
        m_device->getForegroundModule().sendAll(0);
    }
}

void CDABTunerPresCtrl::requestAbortAnnouncement(const unsigned short &type)
{
    CHBTrace trace(&traceAbortAnnouncement);
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT && tunerVariant == 1) {
        trace.info(msgAbortAnnouncement, type);
        m_device->getAbortAnnouncement().setType(type);
        m_device->getAbortAnnouncement().start(0);
    }
}

void CDABTunerPresCtrl::requestStoreGeneralData()
{
    CPersistence::responseStoreGeneralData(CHBString(m_persistencyName));
}

void CDABTunerPresCtrl::processPersistencyNotificationEvent(const CHBNotificationEvent &event)
{
    CHBTrace trace(&tracePersistencyEvent);
    switch (event.m_id) {
    case 0x80000000:
        trace.info(msgStoreGeneralData);
        CPersistence::responseStoreGeneralPersistency(CHBString(m_persistencyName));
        break;
    default:
        trace.warning(msgUnexpectedEvent);
        break;
    }
}

void CDABTunerPresCtrl::requestSelectDataService(const unsigned short &ensembleId, const unsigned char &ecc, const unsigned &sid,
                                                 const unsigned short &scidi)
{
    CHBTrace trace(&traceSelectDataService);
    trace.info(msgSelectDataService, sid, scidi, ensembleId, ecc);
    if ((m_settings & 0x80) > 0 && ensembleId == 0xffff && ecc == 0xff && sid == 0xffffffff) {
        responseSelectDataService(3);
        return;
    }
    m_selectDataRequest.set(1, 0, sid, scidi, ensembleId, ecc);
    if (m_selectDataState == METHOD_IDLE && !isMethodRunning()) {
        trace.info(msgSendSelectDataService);
        sendSelectUserApp(m_selectDataRequest);
        m_selectDataRequest.clear();
    }
}

void CDABTunerPresCtrl::requestSetTestMode(const int &mode)
{
    CHBTrace trace(&traceSetTestMode);
    if (mode && m_testMode != mode) {
        trace.info(msgSetTestMode, m_testMode == TESTMODE_OFF ? textOff : textOn);
        m_testMode = mode;
        switchTestListeners();
        switchTestNotifications();
        if (m_testMode == TESTMODE_ON) {
            m_followingMaster->getFMQuality().addListener(this);
            m_followingMaster->getDABQuality().addListener(this);
            m_followingMaster->getFMQuality().enableNotification();
            m_followingMaster->getDABQuality().enableNotification();
        } else if (m_testMode == TESTMODE_OFF) {
            m_followingMaster->getFMQuality().removeListener(this);
            m_followingMaster->getDABQuality().removeListener(this);
            m_followingMaster->getFMQuality().disableNotification();
            m_followingMaster->getDABQuality().disableNotification();
        }
        CSPHDABTunerEngineeringStub *stub = this;
        stub->updateTestMode(m_testMode);
    }
}
