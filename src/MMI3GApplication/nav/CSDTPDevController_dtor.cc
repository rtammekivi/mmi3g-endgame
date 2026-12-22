/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV18CSDTPDevController=0x09409c4c _ZN18CSDTPDevControllerD1Ev=0x081b5afc _ZN18CSDTPDevControllerD0Ev=0x081b59e4 _ZN9CHBObjectD2Ev=0x080753b4 _ZN15CMoipDaemonStubD2Ev=0x08c55548 _ZN14CSNCSDTPClientD2Ev=0x08e4c3e8 _ZN17CSDTPRingListenerD2Ev=0x081b598c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerD1Ev=0x08094ab4 _ZN11CSDTPLoggerD1Ev=0x08df18ac _ZdlPv=0x0807e414 */
#include "CSDTPDevController.h"

CSDTPDevController::~CSDTPDevController()
{
    detach();
    m_timer.stop();
    CSDTPDevController *self = this;
    m_proxy->unregister(self);
    m_proxy->release();
}
