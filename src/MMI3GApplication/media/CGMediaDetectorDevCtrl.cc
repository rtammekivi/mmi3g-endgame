/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZdlPv=0x0807e414 _ZTV22CGMediaDetectorDevCtrl=0x094f7e20 _ZN22CGMediaDetectorDevCtrlC1ERK20CMediaDetectorConfig=0x083d0d34 _ZN22CGMediaDetectorDevCtrlD0Ev=0x083d0a1c _ZN22CGMediaDetectorDevCtrlD1Ev=0x083d0b28 _ZN10CHBDevCtrlC2Ev=0x08075388 _ZN10CHBDevCtrlD2Ev=0x080753b4 _ZN20CSGMediaDetectorStubC2Ev=0x08467e40 _ZN20CSGMediaDetectorStubD2Ev=0x08467e00 _ZN27CMediaDetectorEventReceiverC2Ev=0x083d08cc _ZN27CMediaDetectorEventReceiverD2Ev=0x083d08ac _ZN15CHBTimerHandlerC2Ev=0x0808581c _ZN15CHBTimerHandlerD2Ev=0x080857fc _ZN20CMediaDetectorConfigC1ERKS_=0x083d2d1c _ZN20CMediaDetectorConfigD1Ev=0x083d2c58 _ZN8CHBTimerC1EP15CHBTimerHandler=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN15CMountpointListC1Ev=0x083d07e8 _ZN15CMountpointListD1Ev=0x083d0994 _ZN15CMediaStateListC1Ev=0x083d0758 _ZN15CMediaStateListD1Ev=0x083d093c _ZN11CMediaStateC1Ev=0x083d0710 _ZN11CMediaStateD1Ev=0x083d072c _ZN20CMediaDetectorWorkerC1ERK20CMediaDetectorConfig=0x083d1cf4 _ZN20CMediaDetectorWorkerD1Ev=0x083d1bfc _ZN24CMediaDetectorMountpointC1Ev=0x08467838 _ZN24CMediaDetectorMountpointD1Ev=0x08467b40 */
#include "CGMediaDetectorDevCtrl.h"

unsigned short createMediaDetectorThread(const CMediaDetectorConfig *config, const char *name) __asm__("FUN_083d0c88");

extern const CHBTraceInfo traceUnmatched __asm__("d_09cda00c");
extern const CHBTraceInfo traceMatched __asm__("d_09cda018");
extern const CHBTraceInfo traceEvent __asm__("d_09cda030");
extern const CHBTraceInfo traceDestroy __asm__("d_09cda03c");
extern const CHBTraceInfo traceCreate __asm__("d_09cda048");
extern const char sWorkerName[] __asm__("s_094f7efc");
extern const char sMountpoint[] __asm__("s_094f7f2c");
extern const char sErased[] __asm__("s_094f7f60");
extern const char sDeviceError[] __asm__("s_094f7f68");
extern const char sRuleMatched[] __asm__("s_094f7f98");
extern const char sRuleUnmatched[] __asm__("s_094f7fb0");

void CGMediaDetectorDevCtrl::startWorker()
{
    if (m_thread == NO_THREAD)
        m_thread = createMediaDetectorThread(&m_config, sWorkerName);
}

CGMediaDetectorDevCtrl::CGMediaDetectorDevCtrl(const CMediaDetectorConfig &config)
    : m_thread(NO_THREAD), m_config(config), m_restartTimer(this)
{
    CHBTrace trace(&traceCreate);
    subscribeMediaDetectorEvents(this);
    setMountpoints(m_mountpoints);
    CMediaStateList states;
    setMediaStates(states);
    startWorker();
}

CGMediaDetectorDevCtrl::~CGMediaDetectorDevCtrl()
{
    CHBTrace trace(&traceDestroy);
    m_restartTimer.stop();
    stopWorker();
}

void CMediaDetectorThreadArgument::run(CHBThread *thread)
{
    CMediaDetectorWorker worker(*m_config);
    thread->run(&worker);
}

void CGMediaDetectorDevCtrl::updateMediaStates(CMountpointList &mountpoints)
{
    CMediaStateList states;
    CMediaState state;
    int count = mountpoints.count();
    for (int i = 0; i < count; i++) {
        state.m_rule = mountpoints[i].m_rule;
        state.m_mountPath = mountpoints[i].m_mountPath;
        state.m_device = mountpoints[i].m_device;
        states.append(state);
    }
    CSGMediaDetectorStub *stub = this;
    stub->setMediaStates(states);
}

void CGMediaDetectorDevCtrl::onUnmatched(const CMediaDetectorMountpoint &mountpoint)
{
    CHBTrace trace(&traceUnmatched);
    CMediaDetectorMountpoint removed;
    removed = mountpoint;
    for (int i = m_mountpoints.count() - 1; i >= 0; i--) {
        trace.info(sMountpoint, m_mountpoints[i].m_rule.c_str(), m_mountpoints[i].m_mountPath.c_str(),
                   m_mountpoints[i].m_device.c_str());
        if (m_mountpoints[i].matches(mountpoint.m_mountPath)) {
            CHBString mountPath = m_mountpoints[i].m_mountPath;
            removed.m_mountPath = mountPath;
            trace.info(sErased);
            m_mountpoints.remove(i, i);
        }
    }
    notifyMedia(removed);
    setMountpoints(m_mountpoints);
    updateMediaStates(m_mountpoints);
}

void CGMediaDetectorDevCtrl::onMatched(const CMediaDetectorMountpoint &mountpoint)
{
    CHBTrace trace(&traceMatched);
    if (m_mountpoints.indexOf(mountpoint) == -1)
        m_mountpoints.append(mountpoint);
    setMountpoints(m_mountpoints);
    notifyMedia(mountpoint);
    updateMediaStates(m_mountpoints);
}

void CGMediaDetectorDevCtrl::onEvent(const CMediaDetectorEvent &event)
{
    CHBTrace trace(&traceEvent);
    const CMediaDetectorMountpoint &mountpoint = event.m_mountpoint;
    switch (event.m_mountpoint.m_state) {
    case MEDIADETECTORSTATE_DEVICE_ERROR:
        trace.warning(sDeviceError);
        m_restartTimer.stop();
        stopWorker();
        m_restartTimer.start(m_config.m_restartDelay, 1);
        break;
    case MEDIADETECTORSTATE_MATCHED:
        trace.info(sRuleMatched, event.m_mountpoint.m_rule.c_str());
        onMatched(mountpoint);
        break;
    case MEDIADETECTORSTATE_UNMATCHED:
        trace.info(sRuleUnmatched, event.m_mountpoint.m_rule.c_str());
        onUnmatched(mountpoint);
        break;
    }
}
