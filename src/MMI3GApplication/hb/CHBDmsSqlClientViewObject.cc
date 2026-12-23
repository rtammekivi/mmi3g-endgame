/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantC1ERK13CHBVariantMap=0x08328f70 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListC1Ev=0x08328944 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN13CHBVariantMapC1Ev=0x083274e4 _ZN13CHBVariantMapD1Ev=0x08327464 _ZN7CHBListIiEC1Ei=0x08069378 _ZN7CHBListIiEC1ERKS0_=0x080bbb08 _ZN7CHBListIiED1Ev=0x0804d504 _ZN19CHBDmsStatementInfoC1Ev=0x083162fc _ZN19CHBDmsStatementInfoD1Ev=0x08316220 _ZN16CHBDmsFacadeBaseC2Ev=0x08f6017c _ZN16CHBDmsFacadeBaseD2Ev=0x08f601a0 _ZN10CHBDmsViewC2Ev=0x08f5d604 _ZN10CHBDmsViewD2Ev=0x08f5d628 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN19CHBDmsViewListenersC1Ei=0x08f5dd80 _ZN19CHBDmsViewListenersD1Ev=0x0805f374 _ZN13CHBDmsRowDataC1Ev=0x0832c774 _ZN13CHBDmsRowDataD1Ev=0x0832ca78 _ZTV16CHBDmsViewClient=0x09930318 _ZN16CHBDmsViewClientC2Ev=0x08f5dda0 _ZN16CHBDmsViewClientD0Ev=0x08f5d900 _ZN16CHBDmsViewClientD1Ev=0x08f5da50 _ZN16CHBDmsViewClientD2Ev=0x08f5db80 _ZThn16_N16CHBDmsViewClientD0Ev=0x08f5d8f4 _ZThn16_N16CHBDmsViewClientD1Ev=0x08f5da44 _ZThn20_N16CHBDmsViewClientD0Ev=0x08f5d8e8 _ZThn20_N16CHBDmsViewClientD1Ev=0x08f5da38 */
#include "CHBDmsSqlClientView.h"

extern const char sourceFileDmsSqlClientViewObject[] __asm__("s_09930570");

CHBDmsViewClient::CHBDmsViewClient()
    : m_refs(0), m_eventType(0), m_eventId(-1), m_proxy(0), m_offsets(1), m_requests(0), m_listener(0), m_state(1),
      m_listeners(5), m_table(0), m_pending(0), m_value(-1), m_deferred(0), m_notify(0), m_notified(0), m_rowCount(0),
      m_timer(self()), m_currentRow(-1), m_columns(0)
{
}

CHBDmsViewClient::~CHBDmsViewClient()
{
    if (!m_proxy) {
        hbAssertFailed(207, sourceFileDmsSqlClientViewObject);
    } else {
        if (m_table)
            m_table->remove(this);
        m_table = 0;
        m_proxy->removeListener(this);
        hbDmsReleaseViewProxy(m_proxy);
        m_proxy = 0;
        delete m_columns;
        m_columns = 0;
    }
}
