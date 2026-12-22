/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV22CTMCTunerDevController=0x094097b8 _ZN22CTMCTunerDevControllerD1Ev=0x081b44ec _ZN22CTMCTunerDevControllerD0Ev=0x081b438c _ZN9CHBObjectD2Ev=0x080753b4 _ZN15CMoipDaemonStubD2Ev=0x08c55548 _ZN20CSNCTMCTunerListenerD2Ev=0x08e4ad5c _ZN16CTMCRingListenerD2Ev=0x081b4334 _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerD1Ev=0x08094ab4 _ZN11CSDTPLoggerD1Ev=0x08df18ac _ZdlPv=0x0807e414 */
#include "CTMCTunerDevController.h"

CTMCTunerDevController::~CTMCTunerDevController()
{
    detach();
    m_timer.stop();
    {
        CTMCTunerDevController *self = this;
        m_proxy->removeNotification(0xc0000000, self);
    }
    {
        CTMCTunerDevController *self = this;
        m_proxy->removeNotification(0xc0000001, self);
    }
    {
        CTMCTunerDevController *self = this;
        m_proxy->removeNotification(0xc0000002, self);
    }
    {
        CTMCTunerDevController *self = this;
        m_proxy->removeNotification(0xc0000003, self);
    }
    {
        CTMCTunerDevController *self = this;
        m_proxy->removeNotification(0xc0000004, self);
    }
    {
        CTMCTunerDevController *self = this;
        m_proxy->removeNotification(0xc0000005, self);
    }
    m_proxy->release();
}
