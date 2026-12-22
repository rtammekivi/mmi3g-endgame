/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CAMFMTunerPresCtrl.h"

enum ELogDevInfo {
    LOGDEV_STATUS = 1,
    LOGDEV_RESULT = 4,
    LOGDEV_ERROR = 6,
    LOGDEV_METHOD_RESULT = 7,
    LOGDEV_CONNECTED = 11,
    LOGDEV_DISCONNECTED = 12
};

enum ELogDevId { DEVICE_HD_TUNER = 0x4001, DEVICE_FOLLOWING_MASTER = 0x4901 };

extern const CHBTraceInfo traceLogDevInfoEvent __asm__("d_09cfac88");
extern const char sFollowingMasterIsConnectedToFMCtrl[] __asm__("s_0962e03c");
extern const char sFollowingMasterIsDiconnectedToFMCtrl[] __asm__("s_0962e064");
extern const char sStatusFromFollowingMasterReceivedByFMCtrl[] __asm__("s_0962e090");
extern const char sFollowingMasterIsUsingFMDevice[] __asm__("s_0962e0c0");
extern const char sFollowingMasterSwitchFromFalseToTrue[] __asm__("s_0962e0e4");
extern const char sFollowingMasterIsNOTUsingFMDevice[] __asm__("s_0962e110");
extern const char sAMFMUnhandledLogDevInfoEventFunctionID[] __asm__("s_0962e138");

void CAMFMTunerPresCtrl::processLogDevInfoEvent(const SLogDevInfoEvent &event)
{
    CHBTrace trace(&traceLogDevInfoEvent);
    switch (event.type) {
    case LOGDEV_CONNECTED:
        if (event.deviceId == DEVICE_FOLLOWING_MASTER) {
            trace.info(sFollowingMasterIsConnectedToFMCtrl);
            m_followingMasterConnected = 1;
            m_followingMaster->fmUsage.attach(this);
            m_followingMaster->fmUsage.enable();
        } else if (event.deviceId == DEVICE_HD_TUNER) {
            m_hdDevice->blending()->enable();
            m_hdDevice->stationInfo()->enable();
            m_hdDevice->activeStation()->enable();
            m_hdDevice->signalState()->enable();
            m_hdDevice->signalQuality()->enable();
            m_hdDevice->errorRate()->enable();
        }
        break;
    case LOGDEV_DISCONNECTED:
        if (event.deviceId == DEVICE_FOLLOWING_MASTER) {
            trace.info(sFollowingMasterIsDiconnectedToFMCtrl);
            m_followingMasterConnected = 0;
            m_followingMaster->fmUsage.detach(this);
            m_followingMaster->fmUsage.disable();
            m_followingMaster->fmUsage.reset();
        } else if (event.deviceId == DEVICE_HD_TUNER) {
            m_hdDevice->blending()->invalidate();
            m_hdDevice->stationInfo()->invalidate();
            m_hdDevice->availability()->invalidate();
            m_hdDevice->activeStation()->invalidate();
            m_hdDevice->signalState()->invalidate();
            m_hdDevice->signalQuality()->invalidate();
            m_hdDevice->errorRate()->invalidate();
            m_hdDevice->blending()->disable();
            m_hdDevice->stationInfo()->disable();
            m_hdDevice->activeStation()->disable();
            m_hdDevice->signalState()->disable();
            m_hdDevice->signalQuality()->disable();
            m_hdDevice->errorRate()->disable();
        }
        break;
    case LOGDEV_STATUS:
        if (event.deviceId == DEVICE_FOLLOWING_MASTER) {
            trace.info(sStatusFromFollowingMasterReceivedByFMCtrl);
            if (event.functionId == 0x202 && m_followingMasterConnected == 1) {
                if (m_followingMaster->fmUsage.getUsage().size > 1
                    && *m_followingMaster->fmUsage.getUsage().data() == 64) {
                    trace.info(sFollowingMasterIsUsingFMDevice);
                    if (m_followingMasterActive == 0) {
                        trace.info(sFollowingMasterSwitchFromFalseToTrue);
                        m_followingMasterActive = 1;
                        processOccupationState();
                    }
                } else {
                    trace.info(sFollowingMasterIsNOTUsingFMDevice);
                    if (m_followingMasterActive == 1) {
                        m_followingMasterActive = 0;
                        processOccupationState();
                    }
                }
            }
        } else {
            processStatus(event);
        }
        break;
    case LOGDEV_RESULT:
        processResult(event);
        break;
    case LOGDEV_ERROR:
        processError(event);
        break;
    case LOGDEV_METHOD_RESULT:
        processMethodResult(event);
        break;
    default:
        trace.warning(sAMFMUnhandledLogDevInfoEventFunctionID, event.functionId);
        break;
    }
}
