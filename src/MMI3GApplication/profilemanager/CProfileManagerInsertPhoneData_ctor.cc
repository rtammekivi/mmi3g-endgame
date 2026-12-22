/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN22CProfileManagerCommandC2EP29CProfileManagerCommandHandler=0x088a0580 _ZN22CProfileManagerCommandD2Ev=0x088a05d0 _ZN30CProfileManagerInsertPhoneDataC1EP29CProfileManagerCommandHandler=0x0889cb94 _ZN30CProfileManagerInsertPhoneDataD0Ev=0x0889ca64 _ZN30CProfileManagerInsertPhoneDataD1Ev=0x0889cb04 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZTV30CProfileManagerInsertPhoneData=0x0968eb44 _Znwj=0x0807e738 */
#include "CProfileManagerInsertPhoneData.h"

CProfileManagerInsertPhoneData::CProfileManagerInsertPhoneData(CProfileManagerCommandHandler *handler)
    : CProfileManagerCommand(handler), m_transaction(0), m_timer(0), m_retries(0), m_48(0), m_limit(0)
{
    m_timer = new CHBTimer(this);
}

