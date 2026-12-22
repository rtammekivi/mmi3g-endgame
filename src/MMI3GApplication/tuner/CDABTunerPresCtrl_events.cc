/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CDABListIcEC1Ev=0x0835cd10 _ZN8CDABListIcED1Ev=0x0835cd58 */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceCurrentAudioService __asm__("d_09d007c0");
extern const char msgNoSelectedService[] __asm__("s_09695ca0");
extern const CHBTraceInfo traceResultSelectAudioService __asm__("d_09d007e4");
extern const char msgSelectionDone[] __asm__("s_09695cc0");
extern const char msgStartDelayTimer[] __asm__("s_09695d0c");
extern const char msgSendDone[] __asm__("s_09695d28");
extern const char msgDeviceError[] __asm__("s_09695d70");
extern const char msgAbortDone[] __asm__("s_09695db0");
extern const char msgSelectionFailed[] __asm__("s_09695e04");
extern const CHBTraceInfo traceResultTuneEnsemble __asm__("d_09d007f0");
extern const CHBTraceInfo traceResultSeekService __asm__("d_09d007fc");
extern const char msgResultSeekService[] __asm__("s_09695e48");
extern const char msgReselect[] __asm__("s_09695e64");
extern const CHBTraceInfo traceError __asm__("d_09d00838");
extern const CHBTraceInfo traceIPCheckEvent __asm__("d_09d00910");
extern const char msgIPAvailable[] __asm__("s_09695eb0");
extern const char msgUpdateUserApps[] __asm__("s_09695ecc");
extern const CHBTraceInfo traceTimerEvent __asm__("d_09d00934");
extern const char msgEnsembleListTimeout[] __asm__("s_09695ee4");
extern const char msgServiceListTimeout[] __asm__("s_09695f2c");
extern const char msgComponentListTimeout[] __asm__("s_09695f74");
extern const char msgUserAppListTimeout[] __asm__("s_09695fbc");
extern const char msgFrequencyListTimeout[] __asm__("s_09696004");
extern const char msgDelayResponseExpired[] __asm__("s_0969604c");
extern const char msgStartListNotifications[] __asm__("s_09696090");
extern const char msgDelayedListUpdate[] __asm__("s_096960bc");
extern const CHBTraceInfo traceLogDevInfoEvent __asm__("d_09d00940");
extern const char msgDynArrayIns[] __asm__("s_0969610c");
extern const char msgDynArrayDel[] __asm__("s_09696138");
extern const char msgErrorInternal[] __asm__("s_09696164");
extern const char msgStatusTimeout[] __asm__("s_09696194");
extern const char msgMethodTimeout[] __asm__("s_096961c4");
extern const char msgNotificationTimeout[] __asm__("s_096961f4");

int hbCancelThread(unsigned short id) __asm__("FUN_080836a4");

enum {
    REASON_STATUS = 1,
    REASON_RESULT = 2,
    REASON_ERROR = 4,
    REASON_PROCESSING = 5,
    REASON_PROCESSING_EXT = 6,
    REASON_RESULT_EXT = 7,
    REASON_METHOD_TIMEOUT = 8,
    REASON_NOTIFICATION_TIMEOUT = 9,
    REASON_STATUS_TIMEOUT = 10,
    REASON_CONNECTED = 11,
    REASON_DISCONNECTED = 12,
    REASON_ERROR_INTERNAL = 14,
    REASON_DYNARRAY_INS = 15,
    REASON_DYNARRAY_DEL = 16
};

extern const unsigned short undefinedScidi __asm__("s_096986c8");
extern const CHBString emptyString __asm__("d_09a6b4c0");

enum {
    FUNCTION_SEEK_SERVICE = 0x221,
    FUNCTION_TUNE_ENSEMBLE = 0x222,
    FUNCTION_SELECT_AUDIO_SERVICE = 0xf02,
    FUNCTION_SELECT_USER_APP = 0xf15
};

static inline int both(int a, int b)
{
    return a & b;
}

void CDABTunerPresCtrl::processStatusCurrentAudioService(int tag)
{
    CHBTrace trace(&traceCurrentAudioService);
    m_serviceTag = tag;
    if (!isMethodRunning()) {
        CDABCurrentAudioService &attribute = m_device->getCurrentAudioService();
        CDABList<char> programTypes;
        unsigned short ensembleId = attribute.getEnsembleId(1);
        unsigned sid = attribute.getSid(1);
        if (attribute.isValidTag(tag) == 1 && both(ensembleId != 0, sid != 0)) {
            readPTYCodes(attribute.getProgramTypes(1), programTypes);
            getSelectedService().set(ensembleId, attribute.getEcc(1), sid, 0, emptyString, programTypes);
            if (attribute.hasLabel(1) == 1)
                getSelectedService().setLabel(attribute.getLabel(1), attribute.getLabelMask(1));
        } else if (m_ensembleId && m_sid) {
            getSelectedService().set(m_ensembleId, m_ecc, m_sid, 0, emptyString, programTypes);
        } else {
            trace.warning(msgNoSelectedService);
            return;
        }
        printService(0, getSelectedService());
        CSPHDABTunerStub::notify(0xc0000001);
        updateServiceIndexInEnsemble();
        if (!m_userAppListTimer.isRunning() && !isMethodRunning())
            processStatusUserAppListRU(0, 0, 1);
    }
}

void CDABTunerPresCtrl::processResultSelectAudioService(int error)
{
    CHBTrace trace(&traceResultSelectAudioService);
    m_selectTimer.stop();
    processMethodStates();
    if (!error) {
        if (m_device->getSelectAudioService().getError(m_selectHandle) == 2 ||
            m_device->getSelectAudioService().getError(m_selectHandle) == 5) {
            trace.info(msgSelectionDone);
            if (m_selectState != METHOD_ABORTING || !m_selectRequest.m_mode) {
                if (m_delayResponse == 1) {
                    trace.info(msgStartDelayTimer);
                    m_delayResponseTimer.start(500, 1);
                    m_delayResponse = 0;
                } else {
                    trace.info(msgSendDone);
                    responseSelectService(3);
                }
            }
        } else {
            trace.warning(msgDeviceError);
            responseSelectService(4);
        }
    } else if (m_selectState == METHOD_ABORTING) {
        trace.warning(msgAbortDone);
        if (!m_selectRequest.m_mode)
            responseSelectService(2);
    } else {
        trace.warning(msgSelectionFailed);
        responseSelectService(4);
    }
    m_selectState = METHOD_IDLE;
    triggerNextMethodAfterAbort();
}

void CDABTunerPresCtrl::processResultTuneEnsemble(int error)
{
    CHBTrace trace(&traceResultTuneEnsemble);
    m_tuneTimer.stop();
    processMethodStates();
    if (!error) {
        if (m_tuneState != METHOD_ABORTING || !m_tuneRequest.m_mode)
            responseTuneEnsemble(3);
    } else if (m_tuneState == METHOD_ABORTING) {
        if (!m_tuneRequest.m_mode)
            responseTuneEnsemble(2);
    } else {
        responseTuneEnsemble(6);
    }
    m_tuneState = METHOD_IDLE;
    triggerNextMethodAfterAbort();
}

void CDABTunerPresCtrl::processResultSeekService(int error)
{
    CHBTrace trace(&traceResultSeekService);
    printSeekServiceModeDsi(msgResultSeekService, m_seekRequest);
    m_seekTimer.stop();
    processMethodStates();
    m_seekMode = SEEKSERVICEMODE_UNDEFINED;
    if (!error) {
        if (m_seekState != METHOD_ABORTING || !m_seekRequest)
            responseSeekService(3);
    } else if (m_seekState == METHOD_ABORTING) {
        if (!m_seekRequest)
            responseSeekService(2);
    } else {
        responseSeekService(4);
    }
    m_seekState = METHOD_IDLE;
    triggerNextMethodAfterAbort();
    if (!isMethodRunning() && !m_ensembleId && m_lastService.m_ensembleId) {
        trace.info(msgReselect);
        requestSelectService(2, m_lastService.m_sid, m_lastService.m_ensembleId, m_lastService.m_ecc, undefinedScidi, 0);
    }
}

void CDABTunerPresCtrl::processError(const CHBNotificationEvent &event)
{
    CHBTrace trace(&traceError);
    switch (event.m_functionId) {
    case FUNCTION_SEEK_SERVICE:
        processResultSeekService(1);
        break;
    case FUNCTION_SELECT_AUDIO_SERVICE:
        processResultSelectAudioService(1);
        break;
    case FUNCTION_SELECT_USER_APP:
        processResultSelectUserAppRU(1);
        break;
    }
}

void CDABTunerPresCtrl::processResult(const CHBNotificationEvent &event)
{
    switch (event.m_functionId) {
    case FUNCTION_SEEK_SERVICE:
        processResultSeekService(0);
        break;
    case FUNCTION_TUNE_ENSEMBLE:
        processResultTuneEnsemble(0);
        break;
    case FUNCTION_SELECT_AUDIO_SERVICE:
        processResultSelectAudioService(0);
        break;
    case FUNCTION_SELECT_USER_APP:
        processResultSelectUserAppRU(0);
        break;
    }
}

void CDABTunerPresCtrl::requestSetSettings(const unsigned short &settings)
{
    m_settings = settings;
    CSPHDABTunerEngineeringStub *stub = this;
    stub->updateSettings(m_settings);
    processStatusUserAppListRU(0, 0, 1);
}

void CDABTunerPresCtrl::processDABTunerIPCheckEvent(const CHBNotificationEvent &event)
{
    CHBTrace trace(&traceIPCheckEvent);
    hbCancelThread(m_ipCheckThread);
    m_ipCheckThread = 0x7fff;
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
        m_ipAvailable = event.m_reason;
        trace.info(msgIPAvailable, !m_ipAvailable ? notText : emptyText);
        if (m_ipAvailable == 1 && !m_userAppListTimer.isRunning() && !isMethodRunning()) {
            trace.info(msgUpdateUserApps);
            processStatusUserAppListRU(0, 0, 1);
        }
    }
}

void CDABTunerPresCtrl::processTimerEvent(const CHBNotificationEvent &event)
{
    CHBTrace trace(&traceTimerEvent);
    if (event.m_reason == m_ensembleListTimer) {
        trace.warning(msgEnsembleListTimeout);
        m_ensembleListTimer.stop();
        processStatusEnsembleList(0, 1);
    } else if (event.m_reason == m_serviceListTimer) {
        trace.warning(msgServiceListTimeout);
        m_serviceListTimer.stop();
        processStatusAudioServiceList(0, 1);
    } else if (event.m_reason == m_componentListTimer) {
        trace.warning(msgComponentListTimeout);
        m_componentListTimer.stop();
        processStatusAudioComponentList(0, 1);
    } else if (event.m_reason == m_userAppListTimer) {
        trace.warning(msgUserAppListTimeout);
        m_userAppListTimer.stop();
        processStatusUserAppListRU(0, 0, 1);
    } else if (event.m_reason == m_frequencyListTimer) {
        trace.warning(msgFrequencyListTimeout);
        m_frequencyListTimer.stop();
        processStatusEngineeringFrequencyListRU(0, 1);
    } else if (event.m_reason == m_motTimer) {
        m_motTimer.stop();
        processStatusMOTDecoder(0, 1);
    } else if (event.m_reason == m_selectTimer) {
        m_selectTimer.stop();
        processResultSelectAudioService(1);
    } else if (event.m_reason == m_seekTimer) {
        m_seekTimer.stop();
        processResultSeekService(1);
    } else if (event.m_reason == m_tuneTimer) {
        m_tuneTimer.stop();
        processResultTuneEnsemble(1);
    } else if (event.m_reason == m_selectDataTimer) {
        m_selectDataTimer.stop();
        processResultSelectUserAppRU(1);
    } else if (event.m_reason == m_delayResponseTimer) {
        trace.info(msgDelayResponseExpired);
        m_delayResponseTimer.stop();
        responseSelectService(3);
        triggerNextMethodAfterAbort();
    } else if (event.m_reason == m_listNotificationTimer) {
        trace.info(msgStartListNotifications);
        m_listNotificationTimer.stop();
        enableListNotifications();
    } else if (event.m_reason == m_listUpdateTimer) {
        trace.info(msgDelayedListUpdate);
        m_listUpdateTimer.stop();
        updateLists();
    }
}

void CDABTunerPresCtrl::processLogDevInfoEvent(const CHBNotificationEvent &event)
{
    CHBTrace trace(&traceLogDevInfoEvent);
    switch (event.m_reason) {
    case REASON_CONNECTED:
        processConnected(event);
        break;
    case REASON_DISCONNECTED:
        processDisconnected(event);
        break;
    case REASON_RESULT_EXT:
        processResult(event);
        break;
    case REASON_RESULT:
        processResult(event);
        break;
    case REASON_STATUS:
        processStatus(event);
        break;
    case REASON_PROCESSING_EXT:
        processProcessing(event);
        break;
    case REASON_PROCESSING:
        processProcessing(event);
        break;
    case REASON_ERROR:
        processError(event);
        break;
    case REASON_DYNARRAY_INS:
        trace.warning(msgDynArrayIns, event.m_functionId);
        break;
    case REASON_DYNARRAY_DEL:
        trace.warning(msgDynArrayDel, event.m_functionId);
        break;
    case REASON_ERROR_INTERNAL:
        trace.warning(msgErrorInternal, event.m_functionId);
        break;
    case REASON_STATUS_TIMEOUT:
        trace.warning(msgStatusTimeout, event.m_functionId);
        break;
    case REASON_METHOD_TIMEOUT:
        trace.warning(msgMethodTimeout, event.m_functionId);
        break;
    case REASON_NOTIFICATION_TIMEOUT:
        trace.warning(msgNotificationTimeout, event.m_functionId);
        break;
    }
}
