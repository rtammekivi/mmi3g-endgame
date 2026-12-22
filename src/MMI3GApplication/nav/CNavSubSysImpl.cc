/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN14CNavSubSysImplC1Ev=0x08305a70 _ZN14CNavSubSysImplD0Ev=0x083056d4 _ZN14CNavSubSysImplD1Ev=0x083058cc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN17CHBMOSTDeviceStubC2Ev=0x08c55ea4 _ZN17CHBMOSTDeviceStubD2Ev=0x08c55ed0 _ZN20CSNCPowerOnOffClientC2Ev=0x08e4dbf8 _ZN20CSNCPowerOnOffClientD2Ev=0x08e4dc1c _ZN26CSNCNavStatusControlClientC2Ev=0x081cd2dc _ZN26CSNCNavStatusControlClientD2Ev=0x081cd300 _ZN29CSNavOnOffShutDownServiceStub17setShutdownStatusERKi=0x08e44de8 _ZN29CSNavOnOffShutDownServiceStubC2Ev=0x08e44be4 _ZN29CSNavOnOffShutDownServiceStubD2Ev=0x08e44c18 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 _ZN9CHBLoggerD1Ev=0x08df18ac _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV14CNavSubSysImpl=0x09485f90 _ZdlPv=0x0807e414 */
#include "CNavSubSysImpl.h"

extern const char powerOnOffName[] __asm__("s_09486658");
extern const char statusControlName[] __asm__("s_09486668");
extern const char loggerName[] __asm__("s_0948667c");

CNavSubSysImpl::CNavSubSysImpl()
    : m_powerOnOff(getCSNCPowerOnOffProxy(powerOnOffName)), m_statusControl(getCSNCNavStatusControlProxy(statusControlName)),
      m_isEnabled(1), m_isStarted(0), m_startTimer(this), m_shutdownTimer(this), m_cancelTimer(this), m_delayTimer(this),
      m_isDelaying(0), m_delayedRequest(0), m_logger(CHBString(loggerName), 121), m_powerDownStatus(0),
      m_stateOfOperation(0), m_wasOperable(0), m_diskStatus(0), m_diskInsertStatus(0)
{
    m_startTimer.start(5000, -1);
    setShutdownStatus(NAV_SHUTDOWN_INIT);
}

CNavSubSysImpl::~CNavSubSysImpl()
{
    m_startTimer.stop();
    m_shutdownTimer.stop();
    m_cancelTimer.stop();
    m_delayTimer.stop();
    if (m_isEnabled && m_isStarted) {
        m_powerOnOff->unregisterUpdate(0xc0000000, this);
        m_powerOnOff->unregisterUpdate(0xc0000001, this);
    }
    m_powerOnOff->release();
    if (m_isEnabled && m_isStarted) {
        m_statusControl->unregisterUpdate(0xc0000000, this);
        m_statusControl->unregisterUpdate(0xc0000007, this);
        m_statusControl->unregisterUpdate(0xc0000008, this);
    }
    m_statusControl->release();
}
