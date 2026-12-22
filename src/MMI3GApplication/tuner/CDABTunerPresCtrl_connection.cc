/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN8CDABListI15CDABDataServiceEixEi=0x088b3010 */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceDisconnected __asm__("d_09d00844");
extern const char msgFollowingMasterDisconnected[] __asm__("s_096951cc");
extern const CHBTraceInfo traceTriggerDebugCommand __asm__("d_09d008b0");
extern const char label12B[] __asm__("s_09694650");
extern const char labelLA[] __asm__("s_09694578");
extern const char labelL10[] __asm__("s_09694540");
extern const char msgUnknownCommand[] __asm__("s_096951f8");
extern const CHBTraceInfo traceConnected __asm__("d_09d00850");
extern const char msgStartIPCheck[] __asm__("s_09695228");
extern const char msgRecallLinkingUsage[] __asm__("s_09695240");
extern const char msgListsReceived[] __asm__("s_09695270");
extern const char textNo[] __asm__("s_09695268");
extern const char textYes[] __asm__("s_0969526c");
extern const char msgPersistencyLoaded[] __asm__("s_09695284");
extern const char msgNotificationTime[] __asm__("s_0969529c");
extern const char msgTimerStarted[] __asm__("s_096952b4");
extern const char msgTimerRunning[] __asm__("s_096952d4");
extern const char msgStartImmediately[] __asm__("s_096952f4");
extern const char msgStartFallbackTimer[] __asm__("s_0969531c");
extern const char msgStartNotificationTimer[] __asm__("s_09695344");
extern const char msgFollowingMasterConnected[] __asm__("s_09695368");

extern const CHBString emptyString __asm__("d_09a6b4c0");
extern const char *const ipCheckThreadName __asm__("d_09a5025c");
extern int notificationTimerStarted __asm__("d_09a5027c");

enum {
    INVALID_THREAD = 0x7fff,
    INVALID_HANDLE = 0xffff
};

void CDABTunerPresCtrl::processDisconnected(const CHBNotificationEvent &event)
{
    CHBTrace trace(&traceDisconnected);
    if (event.getInstance() == m_device->getInstance()) {
        m_deviceAvailable = 0;
        m_audioAvailable = 0;
        m_1672 = 0;
        m_userAppListReceived = 0;
        m_delayResponse = 0;
        m_ipAvailable = 0;
        removeListeners();
        disableNotifications();
        m_deviceType = DAB_DEVICE_NONE;
        updateDetectedDevice(m_deviceType);
        removeURLs();
        if (m_selectHandle != INVALID_HANDLE) {
            m_device->getSelectAudioService().releaseHandle(m_selectHandle);
            m_selectHandle = INVALID_HANDLE;
        }
        if (m_seekHandle != INVALID_HANDLE) {
            m_device->getSeekService().releaseHandle(m_seekHandle);
            m_seekHandle = INVALID_HANDLE;
        }
        if (m_tuneHandle != INVALID_HANDLE) {
            m_device->getTuneEnsemble().releaseHandle(m_tuneHandle);
            m_tuneHandle = INVALID_HANDLE;
        }
        if (m_selectDataHandle != INVALID_HANDLE) {
            m_device->getSelectUserApp().releaseHandle(m_selectDataHandle);
            m_selectDataHandle = INVALID_HANDLE;
        }
        m_ensembleFlags.clearAll();
        m_serviceFlags.clearAll();
        m_componentFlags.clearAll();
        m_userAppFlags.clearAll();
        m_frequencyFlags.clearAll();
        m_device->getSeekService().reset();
        m_device->getTuneEnsemble().reset();
        m_device->getSelectAudioService().reset();
        m_device->getCurrentEnsemble().reset();
        m_device->getCurrentAudioService().reset();
        m_device->getCurrentAudioComponent().reset();
        m_device->getTunerStatus().reset();
        m_device->getAnnouncementFilter().reset();
        m_device->getAnnouncementStatus().reset();
        m_device->getAbortAnnouncement().reset();
        m_device->getDRC().reset();
        m_device->getRadioText().reset();
        m_device->getFrequencyTable().reset();
        m_device->getEnsembleList().reset();
        m_device->getAudioServiceList().reset();
        m_device->getAudioComponentList().reset();
        m_device->getLinking().reset();
        m_device->getUserAppList().reset();
        m_device->getSelectUserApp().reset();
        m_device->getTunerOccupiedState().reset();
        m_device->getTunerOccupied().reset();
        m_ensembleId = 0;
        m_ecc = 0;
        m_sid = 0;
        m_scidi = 0;
        m_sync = 0;
        m_ensembleTag = 0;
        m_serviceTag = 0;
        m_componentTag = 0;
    } else if (event.getInstance() == m_followingMaster->getInstance()) {
        trace.info(msgFollowingMasterDisconnected);
        m_followingMasterAvailable = 0;
        m_followingMaster->getControl().removeListener(this);
        m_followingMaster->getState().removeListener(this);
        m_followingMaster->getSettings().removeListener(this);
        m_followingMaster->getFMQuality().removeListener(this);
        m_followingMaster->getDABQuality().removeListener(this);
        m_followingMaster->getControl().disableNotification();
        m_followingMaster->getState().disableNotification();
        m_followingMaster->getSettings().disableNotification();
        m_followingMaster->getFMQuality().disableNotification();
        m_followingMaster->getDABQuality().disableNotification();
        m_followingMaster->m_control.reset();
        m_followingMaster->m_state.reset();
        m_followingMaster->m_settings.reset();
        m_followingMaster->m_fmQuality.reset();
        m_followingMaster->m_dabQuality.reset();
    }
}

void CDABTunerPresCtrl::requestTriggerDebugCommand(const int &command, const int &param1, const int &param2)
{
    CHBTrace trace(&traceTriggerDebugCommand);
    switch (command) {
    case 1:
        printEnsembleList();
        break;
    case 2:
        printServiceList();
        break;
    case 3:
        printComponentList();
        break;
    case 4:
        printEnsemble(0, getSelectedEnsemble());
        break;
    case 5:
        printService(0, getSelectedService());
        break;
    case 6:
        printComponent(0, getSelectedComponent());
        break;
    case 7:
        requestSetTestMode(TESTMODE_ON);
        break;
    case 8:
        requestSetTestMode(TESTMODE_OFF);
        break;
    case 9:
        requestSelectService(5, 0, 0, 0, 0, 0);
        break;
    case 10:
        requestSeekService(4);
        break;
    case 11:
        requestSeekService(SEEKSERVICEMODE_AUTO_UP);
        break;
    case 12:
        requestSeekService(SEEKSERVICEMODE_AUTO_DOWN);
        break;
    case 13:
        requestTuneEnsemble(4, 0, 0, 0, emptyString);
        break;
    case 14:
        requestTuneEnsemble(3, 0, 0, 0, CHBString(label12B));
        break;
    case 15:
        requestTuneEnsemble(3, 0, 0, 0, CHBString(labelLA));
        break;
    case 16:
        requestTuneEnsemble(3, 0, 0, 0, CHBString(labelL10));
        break;
    case 17:
        requestTuneEnsemble(2, 0, 0, param1, emptyString);
        break;
    case 18:
        requestSwitchFrequencyTable(2);
        break;
    case 19:
        printDataServiceList();
        break;
    case 20:
        requestSetLinkingFeature(param1 != 0);
        break;
    case 21:
        if (param1 > 0 && param1 <= getDataServiceList().count()) {
            const CDABDataService &service = getDataServiceList()[param1 - 1];
            requestSelectDataService((unsigned short)service.getId(), (unsigned char)service.getEcc(), service.getSid(),
                                     (unsigned short)service.getScidi());
        }
        break;
    case 22:
        CSPHDABTunerStub::updateSyncStatus(1);
        break;
    case 23:
        CSPHDABTunerStub::updateSyncStatus(2);
        break;
    case 24:
        CSPHDABTunerStub::updateSyncStatus(3);
        break;
    case 25:
        CSPHDABTunerStub::updateSyncStatus(4);
        break;
    case 26:
        processStatusCurrentTunerStatusSync();
        break;
    default:
        trace.info(msgUnknownCommand);
        break;
    }
}

void CDABTunerPresCtrl::processConnected(const CHBNotificationEvent &event)
{
    CHBTrace trace(&traceConnected);
    if (event.getInstance() == m_device->getInstance()) {
        m_deviceAvailable = 1;
        registerAudioSources();
        if (m_ipCheckThread == INVALID_THREAD) {
            trace.info(msgStartIPCheck);
            CDABTunerPresCtrl *owner = this;
            CDABTunerIPCheckListener *listener = owner;
            CDABTunerIPCheckThread::addListener(listener);
            m_ipCheckThread = CDABTunerIPCheckThread::create(ipCheckThreadName);
        }
        m_deviceType = DAB_DEVICE_RADIO_UNIT;
        updateDetectedDevice(m_deviceType);
        if (m_linkingUsage) {
            trace.info(msgRecallLinkingUsage);
            requestSwitchLinkingDeviceUsage(m_linkingUsage);
        }
        m_device->getFrequencyTable().sendAll(1);
        addListeners();
        enableNotifications();
        trace.info(msgListsReceived, !m_ensembleListReceived ? textNo : textYes);
        trace.info(msgPersistencyLoaded, !m_persistencyRead ? textNo : textYes);
        trace.info(msgNotificationTime, m_notificationTime);
        trace.info(msgTimerStarted, !notificationTimerStarted ? textNo : textYes);
        if (trace.isEnabled(64))
            trace.debug(msgTimerRunning, !m_listNotificationTimer.isRunning() ? textNo : textYes);
        if (m_ensembleListReceived == 1 || (m_persistencyRead == 1 && !m_notificationTime) ||
            (notificationTimerStarted == 1 && !m_listNotificationTimer.isRunning())) {
            trace.info(msgStartImmediately);
            enableListNotifications();
        } else if (!m_persistencyRead) {
            trace.info(msgStartFallbackTimer);
            notificationTimerStarted = 1;
            m_listNotificationTimer.start(1000, 1);
        } else {
            trace.info(msgStartNotificationTimer, m_notificationTime);
            notificationTimerStarted = 1;
            m_listNotificationTimer.start(m_notificationTime, 1);
        }
        if (m_selectHandle == INVALID_HANDLE)
            m_selectHandle = m_device->getSelectAudioService().allocateHandle();
        if (m_seekHandle == INVALID_HANDLE)
            m_seekHandle = m_device->getSeekService().allocateHandle();
        if (m_tuneHandle == INVALID_HANDLE)
            m_tuneHandle = m_device->getTuneEnsemble().allocateHandle();
        if (m_selectDataHandle == INVALID_HANDLE)
            m_selectDataHandle = m_device->getSelectUserApp().allocateHandle();
        triggerNextMethodAfterAbort();
    } else if (event.getInstance() == m_followingMaster->getInstance()) {
        trace.info(msgFollowingMasterConnected);
        m_followingMasterAvailable = 1;
        m_followingMaster->getControl().addListener(this);
        m_followingMaster->getState().addListener(this);
        m_followingMaster->getSettings().addListener(this);
        if (m_testMode == TESTMODE_ON) {
            m_followingMaster->getFMQuality().addListener(this);
            m_followingMaster->getDABQuality().addListener(this);
        }
        m_followingMaster->getControl().enableNotification();
        m_followingMaster->getState().enableNotification();
        m_followingMaster->getSettings().enableNotification();
        if (m_testMode == TESTMODE_ON) {
            m_followingMaster->getFMQuality().enableNotification();
            m_followingMaster->getDABQuality().enableNotification();
        }
    }
    requestSwitchLinking(m_linkingMode);
}
