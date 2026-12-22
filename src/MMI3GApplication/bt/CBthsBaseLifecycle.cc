/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN9CBthsBaseC1Ei=0x08fbcf4c _ZN9CBthsBaseC1Ev=0x08fbd1c8 _ZN9CBthsBaseD0Ev=0x08fbccb4 _ZN9CBthsBaseD1Ev=0x08fbcd9c _ZN9CBthsBaseD2Ev=0x08fbce74 _ZTV9CBthsBase=0x0995288c _ZN18CBthsNotificationsC2Ev=0x08fbb4d0 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN12CHBSemaphoreC1Eii=0x08084800 _ZN12CHBSemaphoreD1Ev=0x08084844 _ZN14CBthsListenersC1Ev=0x08fbb4e8 _ZN14CBthsListenersD1Ev=0x08fbcc80 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */

#include "CBthsBase.h"

CBthsBase::CBthsBase(int enabled) : m_instance(0), m_enabled(enabled), m_ctrlApi(0), m_api(0), m_timer(0), m_lock(1, 0)
{
    bthsInstance = this;
}

CBthsBase::CBthsBase() : m_instance(0), m_enabled(1), m_ctrlApi(0), m_api(0), m_timer(0), m_lock(1, 0)
{
    bthsInstance = this;
    m_listeners.append(this);
}

CBthsBase::~CBthsBase()
{
    if (m_timer) {
        if (m_timer->isActive())
            m_timer->stop();
        delete m_timer;
        m_timer = 0;
    }
    if (m_api) {
        m_api->close();
        delete m_api;
        m_api = 0;
    }
    if (m_ctrlApi) {
        delete m_ctrlApi;
        m_ctrlApi = 0;
    }
}
