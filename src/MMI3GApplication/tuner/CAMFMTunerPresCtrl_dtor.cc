/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN8CHBTimerD1Ev=0x08094ab4 _ZTV18CAMFMTunerPresCtrl=0x0962c23c _ZN18CAMFMTunerPresCtrlD1Ev=0x087df3ac _ZN18CAMFMTunerPresCtrlD0Ev=0x087defc8 _ZN13CPresCtrlBaseD2Ev=0x080753b4 _ZN17CSPHAMFMTunerStubD2Ev=0x0912a854 _ZThn20_N18CAMFMTunerPresCtrlD1Ev=0x087df3a0 _ZThn20_N18CAMFMTunerPresCtrlD0Ev=0x087defbc _ZN28CSPHAMFMTunerEngineeringStubD2Ev=0x0912db84 _ZThn404_N18CAMFMTunerPresCtrlD1Ev=0x087df390 _ZThn404_N18CAMFMTunerPresCtrlD0Ev=0x087defac _ZN20CSGPersistencyClientD2Ev=0x08527160 _ZThn916_N18CAMFMTunerPresCtrlD1Ev=0x087df380 _ZThn916_N18CAMFMTunerPresCtrlD0Ev=0x087def9c _ZN16CAMFMTunerClientD2Ev=0x08fafbb0 _ZThn1024_N18CAMFMTunerPresCtrlD1Ev=0x087df370 _ZThn1024_N18CAMFMTunerPresCtrlD0Ev=0x087def8c _ZN18CEngineeringClientD2Ev=0x08faeccc _ZThn1040_N18CAMFMTunerPresCtrlD1Ev=0x087df360 _ZThn1040_N18CAMFMTunerPresCtrlD0Ev=0x087def7c _ZN12CTimerClientD2Ev=0x080857fc _ZThn1056_N18CAMFMTunerPresCtrlD1Ev=0x087df350 _ZThn1056_N18CAMFMTunerPresCtrlD0Ev=0x087def6c _ZN13CLogDevClientD2Ev=0x080b43a4 _ZThn1072_N18CAMFMTunerPresCtrlD1Ev=0x087df340 _ZThn1072_N18CAMFMTunerPresCtrlD0Ev=0x087def5c _ZN18CPersistencyClientD2Ev=0x08529e04 _ZThn1088_N18CAMFMTunerPresCtrlD1Ev=0x087df330 _ZThn1088_N18CAMFMTunerPresCtrlD0Ev=0x087def4c _ZN14CHDTunerClientD2Ev=0x08fadff8 _ZThn1104_N18CAMFMTunerPresCtrlD1Ev=0x087df320 _ZThn1104_N18CAMFMTunerPresCtrlD0Ev=0x087def3c _ZN25CHDTunerEngineeringClientD2Ev=0x08fad770 _ZThn1120_N18CAMFMTunerPresCtrlD1Ev=0x087df310 _ZThn1120_N18CAMFMTunerPresCtrlD0Ev=0x087def2c */
#include "CAMFMTunerPresCtrl.h"

void operator delete(void *p);

void releaseTunerProxy(const char *name) __asm__("FUN_08faef30");
void releaseEngineeringProxy(const char *name) __asm__("FUN_08fae25c");
void releaseHDTunerProxy(CSGHDTunerProxy *proxy) __asm__("FUN_08fad9b0");
void releaseHDEngineeringProxy(CSGHDTunerEngineeringProxy *proxy) __asm__("FUN_08fad128");
void releasePersistencyProxy(const char *name) __asm__("FUN_085295a8");

extern const char *tunerServiceName __asm__("d_09a39d34");
extern const char *persistencyServiceName __asm__("d_09a39d30");

CAMFMTunerPresCtrl::~CAMFMTunerPresCtrl()
{
    m_persistency->removeClient(CHBString(m_persistencyName));
    releaseTunerProxy(tunerServiceName);
    releaseEngineeringProxy(tunerServiceName);
    releaseHDTunerProxy(m_hdTuner);
    releaseHDEngineeringProxy(m_hdEngineering);
    releasePersistencyProxy(persistencyServiceName);
    m_followingMaster->detach(this);
    m_hdDevice->availability()->detach(this);
    m_hdDevice->blending()->detach(this);
    m_hdDevice->stationInfo()->detach(this);
    m_hdDevice->activeStation()->detach(this);
    m_hdDevice->softwareVersion()->detach(this);
    m_hdDevice->hardwareCheck()->detach(this);
    m_hdDevice->signalState()->detach(this);
    m_hdDevice->berSwitch()->detach(this);
    m_hdDevice->measurementsReset()->detach(this);
    m_hdDevice->signalQuality()->detach(this);
    m_hdDevice->calibration()->detach(this);
    m_hdDevice->errorRate()->detach(this);
    m_hdDevice->CLogDevice::detach(this);
    m_retryTimer->stop();
    m_selectHDTimer->stop();
    delete m_retryTimer;
    delete m_selectHDTimer;
    m_restartTimer->stop();
    if (m_restartTimer)
        delete m_restartTimer;
    m_diagTimer->stop();
    delete m_diagTimer;
    m_seekTimer->stop();
    delete m_seekTimer;
    m_autostoreTimer->stop();
    delete m_autostoreTimer;
}
