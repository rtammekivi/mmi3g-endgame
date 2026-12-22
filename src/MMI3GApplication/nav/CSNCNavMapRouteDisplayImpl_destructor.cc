/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN26CSNCNavMapRouteDisplayImplD1Ev=0x081e62c4 _ZN26CSNCNavMapRouteDisplayImplD0Ev=0x081e6208 _ZTV26CSNCNavMapRouteDisplayImpl=0x094114b4 _ZdlPv=0x0807e414 _ZN10CMrdObjectD2Ev=0x080753b4 _ZN26CSNCNavMapRouteDisplayStubD2Ev=0x08e560cc _ZN14CMrdRingReaderD2Ev=0x08e45ee4 _ZN17CMrdEventReceiverD2Ev=0x081e60d4 */
#pragma interface
#include "CSNCNavMapRouteDisplayImpl.h"

CSNCNavMapRouteDisplayImpl::~CSNCNavMapRouteDisplayImpl()
{
    mrdThreadId = NO_THREAD;
    setNotification(1);
    CSNCNavMapRouteDisplayImpl *receiver = this;
    unregisterMrdReceiver(receiver);
}
