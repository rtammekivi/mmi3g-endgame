/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CSNCNavPositioningImplD1Ev=0x081e7af0 _ZN22CSNCNavPositioningImplD0Ev=0x081e79bc _ZTV22CSNCNavPositioningImpl=0x0941192c _ZdlPv=0x0807e414 _ZN13CNavPosObjectD2Ev=0x080753b4 _ZN22CSNCNavPositioningStubD2Ev=0x08e53e30 _ZN20CNavPosEventReceiverD2Ev=0x081e7878 _ZN20CNavPosTimerListenerD2Ev=0x080857fc _ZN17CNavPosRingReaderD2Ev=0x08e45ee4 _ZN12CNavPosTimerD1Ev=0x08094ab4 _ZN15CNavOrderVectorD1Ev=0x08e46964 _ZN22CNavPositioningFromGRMD1Ev=0x081e8960 */
#pragma interface
#include "CSNCNavPositioningImpl.h"

CSNCNavPositioningImpl::~CSNCNavPositioningImpl()
{
    posThreadId = NO_THREAD;
    CSNCNavPositioningImpl *receiver = this;
    unregisterPosReceiver(receiver);
    m_timer.stop();
    setNotification(1);
}
