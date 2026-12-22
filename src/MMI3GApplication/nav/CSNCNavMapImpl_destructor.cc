/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CSNCNavMapImplD1Ev=0x081e4d30 _ZN14CSNCNavMapImplD0Ev=0x081e4c08 _ZTV14CSNCNavMapImpl=0x09410e44 _ZN13CNavMapObjectD2Ev=0x080753b4 _ZN14CSNCNavMapStubD2Ev=0x08e567d4 _ZN19CNavMapRingReceiverD2Ev=0x081e4b8c _ZN20CNavMapEventReceiverD2Ev=0x081e4bac _ZN20CNavMapTimerListenerD2Ev=0x080857fc _ZN12CNavMapTimerD1Ev=0x08094ab4 _ZN15CNavOrderVectorD1Ev=0x08e46964 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZdlPv=0x0807e414 */
#pragma interface
#include "CSNCNavMapImpl.h"

CSNCNavMapImpl::~CSNCNavMapImpl()
{
    mapThreadId = NO_THREAD;
    CSNCNavMapImpl *receiver = this;
    unregisterRingReceiver(receiver);
    unregisterEventReceiver(this);
    m_timer.stop();
}
