/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN22CProfileManagerCommandC2Ev=0x088a0580 _ZN22CProfileManagerCommandD2Ev=0x088a05d0 _ZN30CProfileManagerInsertPhoneDataD0Ev=0x0889ca64 _ZN30CProfileManagerInsertPhoneDataD1Ev=0x0889cb04 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN9CHBStringD1Ev=0x08077774 _ZTV30CProfileManagerInsertPhoneData=0x0968eb44 _ZdlPv=0x0807e414 */
#include "CProfileManagerInsertPhoneData.h"

CProfileManagerInsertPhoneData::~CProfileManagerInsertPhoneData()
{
    if (m_transaction != 0) {
        m_transaction->release();
        m_transaction = 0;
    }
    m_timer->stop();
    delete m_timer;
    m_timer = 0;
}

