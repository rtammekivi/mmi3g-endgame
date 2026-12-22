/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceSendSelectAudioService __asm__("d_09d006b8");
extern const char msgStartSelectTimer[] __asm__("s_09694b34");
extern const char msgSendSelectService[] __asm__("s_09694b5c");
extern const CHBTraceInfo traceTriggerNextMethod __asm__("d_09d006c4");
extern const char msgNextSeek[] __asm__("s_09694cfc");
extern const char msgNextSelect[] __asm__("s_09694d24");
extern const char msgNextTune[] __asm__("s_09694d54");
extern const char msgNextSelectData[] __asm__("s_09694d80");

int CDABTunerPresCtrl::convertSelectionMode(int mode)
{
    int deviceMode;
    switch (mode) {
    case 1:
        deviceMode = 5;
        break;
    case 2:
        deviceMode = 6;
        break;
    case 3:
        deviceMode = 9;
        break;
    default:
        deviceMode = 0;
        break;
    }
    return deviceMode;
}

void CDABTunerPresCtrl::sendSelectAudioService(const CDABServiceRequest &request)
{
    CHBTrace trace(&traceSendSelectAudioService);
    int mode = convertSelectionMode(request.m_mode);
    if (mode) {
        trace.info(msgStartSelectTimer);
        if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
            trace.info(msgSendSelectService, m_selectHandle);
            m_device->getSelectAudioService().setSender(m_selectHandle, 0x100);
            m_device->getSelectAudioService().setMode(m_selectHandle, mode);
            m_device->getSelectAudioService().setSid(m_selectHandle, request.m_sid);
            m_device->getSelectAudioService().setEnsembleId(m_selectHandle, request.m_ensembleId);
            m_device->getSelectAudioService().setEcc(m_selectHandle, request.m_ecc);
            m_device->getSelectAudioService().setScidi(m_selectHandle, request.m_scidi);
            m_device->getSelectAudioService().start(m_selectHandle, 6);
        }
        responseSelectService(1);
        m_selectState = METHOD_RUNNING;
        m_selectTimer.start(4000, 1);
    } else {
        responseSelectService(4);
        m_selectTimer.stop();
        m_selectState = METHOD_IDLE;
    }
}

void CDABTunerPresCtrl::sendSeekService(int mode)
{
    int deviceMode = convertSeekMode(mode);
    if (deviceMode) {
        m_seekMode = mode;
        if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
            m_device->getSeekService().setSender(m_seekHandle, 0x100);
            m_device->getSeekService().setMode(m_seekHandle, deviceMode);
            m_device->getSeekService().setType(m_seekHandle, 3);
            m_device->getSeekService().setTimeout(m_seekHandle, 10);
            m_device->getSeekService().start(m_seekHandle, 6);
        }
        responseSeekService(1);
        m_seekState = METHOD_RUNNING;
        m_seekTimer.start(4000, 1);
    } else {
        responseSeekService(4);
        m_seekTimer.stop();
        m_seekState = METHOD_IDLE;
    }
}

void CDABTunerPresCtrl::sendTuneEnsemble(const CDABTuneRequest &request)
{
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT && (request.m_mode == 1 || request.m_mode == 2)) {
        if (request.m_mode == 2)
            m_device->getTuneEnsemble().setMode(m_tuneHandle, 3);
        else
            m_device->getTuneEnsemble().setMode(m_tuneHandle, 6);
        m_device->getTuneEnsemble().setSender(m_tuneHandle, 0x100);
        m_device->getTuneEnsemble().setFrequency(m_tuneHandle, request.m_frequency);
        m_device->getTuneEnsemble().setEnsembleId(m_tuneHandle, request.m_ensembleId);
        m_device->getTuneEnsemble().setEcc(m_tuneHandle, request.m_ecc);
        m_device->getTuneEnsemble().start(m_tuneHandle, 6);
        responseTuneEnsemble(1);
        m_tuneState = METHOD_RUNNING;
        m_tuneTimer.start(4000, 1);
    } else {
        responseTuneEnsemble(6);
        m_tuneTimer.stop();
        m_tuneState = METHOD_IDLE;
    }
}

void CDABTunerPresCtrl::sendSelectUserApp(const CDABServiceRequest &request)
{
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT && request.m_pending == 1) {
        m_device->getSelectUserApp().setSender(m_selectDataHandle, 0x100);
        m_device->getSelectUserApp().setEnsembleId(m_selectDataHandle, request.m_ensembleId);
        m_device->getSelectUserApp().setEcc(m_selectDataHandle, request.m_ecc);
        m_device->getSelectUserApp().setSid(m_selectDataHandle, request.m_sid);
        m_device->getSelectUserApp().setScidi(m_selectDataHandle, request.m_scidi);
        m_device->getSelectUserApp().start(m_selectDataHandle, 6);
        responseSelectDataService(1);
        m_selectDataState = METHOD_RUNNING;
        m_selectDataTimer.start(4000, 1);
    } else {
        responseSelectDataService(5);
        m_selectDataTimer.stop();
        m_selectDataState = METHOD_IDLE;
    }
}

void CDABTunerPresCtrl::triggerNextMethodAfterAbort()
{
    CHBTrace trace(&traceTriggerNextMethod);
    if (isRadioUnit() == 1 && !isMethodRunning()) {
        if (m_seekRequest) {
            trace.info(msgNextSeek);
            sendSeekService(m_seekRequest);
            m_seekRequest = SEEKSERVICEMODE_UNDEFINED;
        } else if (m_selectRequest.m_mode) {
            trace.info(msgNextSelect);
            sendSelectAudioService(m_selectRequest);
            m_selectRequest.clear();
        } else if (m_tuneRequest.m_mode) {
            trace.info(msgNextTune);
            sendTuneEnsemble(m_tuneRequest);
            m_tuneRequest.clear();
        } else {
            processStatusFollowingMasterState();
        }
        if (m_selectDataRequest.m_pending == 1 && !isMethodRunning()) {
            trace.info(msgNextSelectData);
            sendSelectUserApp(m_selectDataRequest);
            m_selectDataRequest.clear();
        }
    }
}
