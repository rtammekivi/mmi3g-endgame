/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CDABListI18CDABFrequencyLabelEixEi=0x088b3cbc */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceAbortTuneEnsemble __asm__("d_09d006d0");
extern const char msgAbortTune[] __asm__("s_09696228");
extern const CHBTraceInfo traceAbortSeekService __asm__("d_09d006dc");
extern const char msgSeekTimerRunning[] __asm__("s_0969627c");
extern const char msgAbortSeek[] __asm__("s_096962a0");
extern const CHBTraceInfo traceAbortSelectService __asm__("d_09d006e8");
extern const char msgSelectTimerRunning[] __asm__("s_096962e8");
extern const char msgAbortSelect[] __asm__("s_09696310");
extern const CHBTraceInfo traceAbortAllMethods __asm__("d_09d006f4");
extern const char msgAbortAllMethods[] __asm__("s_096963b0");
extern const char textSelectAborted[] __asm__("s_09696358");
extern const char textSeekAborted[] __asm__("s_09696380");
extern const char textTuneAborted[] __asm__("s_09696398");
extern const CHBTraceInfo traceTuneEnsemble __asm__("d_09d008f8");
extern const char msgTuneEnsemble[] __asm__("s_096963cc");
extern const char msgLabelNotFound[] __asm__("s_09696414");
extern const char msgTuneSend[] __asm__("s_09696454");
extern const CHBTraceInfo traceSeekService __asm__("d_09d0088c");
extern const char msgSeekCurrentMode[] __asm__("s_0969647c");
extern const char msgSeekNewMode[] __asm__("s_096964a0");
extern const char msgSeekSend[] __asm__("s_096964c8");
extern const char msgSeekRunning[] __asm__("s_096964f8");
extern const char msgSeekAbort[] __asm__("s_09696528");
extern const CHBTraceInfo traceSelectService __asm__("d_09d00904");
extern const char msgSelectService[] __asm__("s_09696570");
extern const char msgSelectByIndexFailed[] __asm__("s_096965c4");
extern const char msgInvalidSid[] __asm__("s_09696604");
extern const char msgSelectSend[] __asm__("s_09696638");

int CDABTunerPresCtrl::getFrequencyOfLabel(const CHBString &label)
{
    CDABList<CDABFrequencyLabel> &list = getFrequencyList();
    for (int i = 0; i < list.count(); i++) {
        if (list[i].m_label == label)
            return list[i].m_frequency;
    }
    return 0;
}

bool CDABTunerPresCtrl::abortTuneEnsemble()
{
    CHBTrace trace(&traceAbortTuneEnsemble);
    if (m_tuneTimer.isRunning() == 1) {
        trace.info(msgAbortTune, m_tuneHandle);
        m_tuneState = METHOD_ABORTING;
        sendAbort(m_device->getTuneEnsemble().getFunctionId(), m_tuneHandle, 1);
        return 1;
    }
    return 0;
}

bool CDABTunerPresCtrl::abortSeekService()
{
    CHBTrace trace(&traceAbortSeekService);
    if (m_seekTimer.isRunning() == 1) {
        trace.info(msgSeekTimerRunning);
        m_seekState = METHOD_ABORTING;
        trace.info(msgAbortSeek, m_seekHandle);
        sendAbort(m_device->getSeekService().getFunctionId(), m_seekHandle, 1);
        return 1;
    }
    return 0;
}

bool CDABTunerPresCtrl::abortSelectService()
{
    CHBTrace trace(&traceAbortSelectService);
    if (m_selectTimer.isRunning() == 1) {
        trace.info(msgSelectTimerRunning);
        m_selectState = METHOD_ABORTING;
        trace.info(msgAbortSelect, m_selectHandle);
        sendAbort(m_device->getSelectAudioService().getFunctionId(), m_selectHandle, 1);
        return 1;
    }
    return 0;
}

bool CDABTunerPresCtrl::abortAllMethods()
{
    CHBTrace trace(&traceAbortAllMethods);
    bool select = abortSelectService();
    bool seek = abortSeekService();
    bool tune = abortTuneEnsemble();
    m_selectRequest.clear();
    m_seekRequest = SEEKSERVICEMODE_UNDEFINED;
    m_tuneRequest.clear();
    trace.info(msgAbortAllMethods, !select ? emptyText : textSelectAborted,
               !seek ? emptyText : textSeekAborted, !tune ? emptyText : textTuneAborted);
    return select || seek || tune;
}

void CDABTunerPresCtrl::requestTuneEnsemble(const int &mode, const unsigned short &ensembleId, const unsigned char &ecc,
                                            const unsigned &frequency, const CHBString &label)
{
    CHBTrace trace(&traceTuneEnsemble);
    if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
        if (trace.isEnabled(64))
            trace.debug(msgTuneEnsemble, mode, ensembleId, ecc, frequency, label.c_str());
        int deviceFrequency = frequency;
        int deviceMode = mode;
        int pending = 0;
        if (abortAllMethods() || m_delayResponseTimer.isRunning())
            pending = 1;
        if (mode == 1 || mode == 2 || mode == 3) {
            if (mode == 3) {
                deviceMode = 2;
                deviceFrequency = getFrequencyOfLabel(label);
                if (!deviceFrequency) {
                    trace.warning(msgLabelNotFound, label.c_str());
                    responseTuneEnsemble(5);
                    return;
                }
            }
            m_tuneRequest.set(deviceMode, ensembleId, ecc, deviceFrequency);
            if (!pending && !m_selectDataState) {
                trace.info(msgTuneSend);
                sendTuneEnsemble(m_tuneRequest);
                m_tuneRequest.clear();
            }
        }
    }
    processStatusFollowingMasterState();
}

void CDABTunerPresCtrl::requestSeekService(const int &mode)
{
    CHBTrace trace(&traceSeekService);
    int deviceMode = convertSeekMode(mode);
    printSeekServiceModeDsi(msgSeekCurrentMode, m_seekMode);
    printSeekServiceModeDsi(msgSeekNewMode, mode);
    if (mode == 4) {
        m_seekRequest = SEEKSERVICEMODE_UNDEFINED;
        abortSeekService();
    } else if (deviceMode) {
        if (!m_seekTimer.isRunning()) {
            if (!abortAllMethods() && !m_delayResponseTimer.isRunning() && !m_selectDataState) {
                trace.info(msgSeekSend);
                sendSeekService(mode);
            } else {
                m_seekRequest = mode;
            }
        } else {
            trace.info(msgSeekRunning);
            if (m_seekMode != mode) {
                trace.info(msgSeekAbort);
                m_seekRequest = mode;
                abortSeekService();
            }
        }
    }
    processStatusFollowingMasterState();
}

void CDABTunerPresCtrl::requestSelectService(const int &mode, const unsigned &sid, const unsigned short &ensembleId, const unsigned char &ecc,
                                             const unsigned short &scidi, const unsigned char &index)
{
    CHBTrace trace(&traceSelectService);
    trace.info(msgSelectService, mode, sid, scidi, ensembleId, ecc, index);
    int pending = 0;
    if (abortAllMethods() || m_delayResponseTimer.isRunning())
        pending = 1;
    switch (mode) {
    case 1:
    case 2:
    case 3:
    case 4:
        if (mode == 4) {
            if (!selectServiceByIndex(index)) {
                trace.warning(msgSelectByIndexFailed);
                break;
            }
        } else {
            if ((mode == 1 || mode == 2) && !sid) {
                trace.warning(msgInvalidSid);
                responseSelectService(4);
                break;
            }
            m_selectRequest.set(0, mode, sid, scidi, ensembleId, ecc);
        }
        if (!pending && !m_selectDataState) {
            trace.info(msgSelectSend);
            sendSelectAudioService(m_selectRequest);
            m_selectRequest.clear();
        }
        break;
    }
    processStatusFollowingMasterState();
}
