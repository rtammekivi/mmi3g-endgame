/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CDomainC2Ev=0x088de8a0 _ZN7CDomainD2Ev=0x088de804 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZTV10CDomainNav=0x096af7a4 _ZN10CDomainNavD1Ev=0x088e9730 _ZN10CDomainNavD0Ev=0x088e965c _ZN10CDomainNavC1Ev=0x088e97e8 _ZN12CEventClientC2Ev=0x0808581c _ZN12CEventClientD2Ev=0x080857fc _ZN8CHBTimerC1EP12CEventClient=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN13CNaviListenerC2Ev=0x08714648 _ZN13CNaviListenerD2Ev=0x0871466c */
#include "CDomains.h"

extern const CHBTraceInfo tiGetInstance __asm__("d_09d02550");
extern const CHBTraceInfo tiConstruct __asm__("d_09d02544");
extern const CHBTraceInfo tiSetNotification __asm__("d_09d02538");
extern const CHBTraceInfo tiProcessNaviEvent __asm__("d_09d0252c");
extern const CHBTraceInfo tiProcessTimerEvent __asm__("d_09d02520");
extern const CHBTraceInfo tiDeleteThis __asm__("d_09d02514");
extern const char sPresCtrl[] __asm__("s_096af9a0");
extern const char sRegister[] __asm__("s_096af810");
extern const char sStateOfOperation[] __asm__("s_096af844");
extern const char sClear[] __asm__("s_096af87c");
extern const char sOperable[] __asm__("s_096af8a8");
extern const char sInvalid[] __asm__("s_096af8ec");
extern const char sTimer[] __asm__("s_096af91c");
extern const char sSignal[] __asm__("s_096af940");
extern const char s_lock __asm__("d_09d0250c");
extern CDomainNav *s_instance __asm__("d_09a50300");

CDomainNav::CDomainNav() : m_registered(0), m_nav(0), m_timer(0)
{
}

CDomainNav::~CDomainNav()
{
    m_registered = 0;
    m_nav->unregisterAttribute(0xc0000032, this);
    CNavPresCtrl::release(sPresCtrl);
    m_nav = 0;
    m_timer->stop();
    delete m_timer;
    m_timer = 0;
}

CDomainNav *CDomainNav::getInstance()
{
    CHBTrace t(&tiGetInstance);
    CHBLockGuard guard(&s_lock);
    if (!s_instance) {
        s_instance = new CDomainNav;
        hbAtExit(DeleteThis);
    }
    return s_instance;
}

void CDomainNav::DeleteThis()
{
    CHBTrace t(&tiDeleteThis);
    delete s_instance;
}

int CDomainNav::construct(SDomainOwner *newOwner, int newId)
{
    CHBTrace t(&tiConstruct);
    owner = newOwner;
    id = newId;
    ids.clear();
    ids.insert(0, 20);
    ids.insert(1, 14);
    ids.insert(2, 5);
    packages.clear();
    packages.insert(20, 0);
    packages.insert(14, 0);
    packages.insert(5, 0);
    CStarterHandler *starter = CStarterHandler::getInstance();
    starter->addListener(this, 20);
    starter->addListener(this, 14);
    starter->addListener(this, 5);
    m_nav = CNavPresCtrl::getInstance(sPresCtrl);
    m_timer = new CHBTimer(this);
    return 0;
}

void CDomainNav::setNotification()
{
    CHBTrace t(&tiSetNotification);
    if (m_nav && !m_registered) {
        t.info(sRegister);
        m_nav->registerAttribute(0xc0000032, this);
        m_registered = 1;
        if (m_timer)
            m_timer->start(7000, 1);
    }
}

void CDomainNav::processNaviEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessNaviEvent);
    if (event.type == 514) {
        unsigned attribute = event.attribute;
        if (attribute == 0xc0000032) {
            int state = m_nav->m_state;
            int operation = m_nav->m_stateOfOperation;
            if (state == 2) {
                t.info(sStateOfOperation, operation);
                if (operation == 5) {
                    t.info(sClear);
                    m_nav->unregisterAttribute(attribute, this);
                    m_registered = 0;
                    if (m_timer)
                        m_timer->stop();
                    t.info(sOperable);
                    owner->domainRequester()->setNavState(4);
                }
            } else
                t.error(sInvalid);
        }
    }
}

void CDomainNav::processTimerEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessTimerEvent);
    if (!m_timer)
        return;
    if (*event.timer == *m_timer) {
        t.info(sClear);
        m_nav->unregisterAttribute(0xc0000032, this);
        m_registered = 0;
        m_timer->stop();
        t.info(sTimer);
        t.info(sSignal);
        owner->domainRequester()->setNavState(4);
    }
}
