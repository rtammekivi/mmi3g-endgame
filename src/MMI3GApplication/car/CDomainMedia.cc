/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -DLOCK_GUARD_OUT_OF_LINE -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CDomainC2Ev=0x088de8a0 _ZN7CDomainD2Ev=0x088de804 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZTV12CDomainMedia=0x096afee4 _ZN12CDomainMediaD1Ev=0x088eaae8 _ZN12CDomainMediaD0Ev=0x088eaa18 _ZN12CDomainMediaC1Ev=0x088eab9c _ZN12CEventClientC2Ev=0x0808581c _ZN12CEventClientD2Ev=0x080857fc _ZN8CHBTimerC1EP12CEventClient=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN14CMediaListenerC2Ev=0x09186924 _ZN14CMediaListenerD2Ev=0x09186948 _ZN12CHBLockGuardD1Ev=0x088e74f8 */
#include "CDomains.h"

extern const CHBTraceInfo tiGetInstance __asm__("d_09d02634");
extern const CHBTraceInfo tiConstruct __asm__("d_09d02628");
extern const CHBTraceInfo tiProcessMediaEvent __asm__("d_09d02610");
extern const CHBTraceInfo tiProcessTimerEvent __asm__("d_09d02604");
extern const CHBTraceInfo tiSetNotification __asm__("d_09d025f8");
extern const CHBTraceInfo tiDeleteThis __asm__("d_09d025ec");
extern const char sPresCtrl[] __asm__("s_096b00a0");
extern const char sRegister[] __asm__("s_096aff54");
extern const char sSignal[] __asm__("s_096aff98");
extern const char sOperable[] __asm__("s_096affd8");
extern const char sTimeout[] __asm__("s_096b0038");
extern const char s_lock __asm__("d_09d025e4");
extern CDomainMedia *s_instance __asm__("d_09a5030c");

CDomainMedia::CDomainMedia() : m_registered(0), m_player(0), m_timer(0)
{
}

CDomainMedia::~CDomainMedia()
{
    m_registered = 0;
    m_player->unregisterAttribute(0xc0000003, this);
    CMMEPlayerPresCtrl::release(m_player);
    m_player = 0;
    m_timer->stop();
    delete m_timer;
    m_timer = 0;
}

CDomainMedia *CDomainMedia::getInstance()
{
    CHBTrace t(&tiGetInstance);
    CHBLockGuard guard(&s_lock);
    if (!s_instance) {
        s_instance = new CDomainMedia;
        hbAtExit(DeleteThis);
    }
    return s_instance;
}

void CDomainMedia::DeleteThis()
{
    CHBTrace t(&tiDeleteThis);
    delete s_instance;
}

int CDomainMedia::construct(SDomainOwner *newOwner, int newId)
{
    CHBTrace t(&tiConstruct);
    owner = newOwner;
    id = newId;
    ids.clear();
    ids.insert(0, 20);
    ids.insert(1, 1);
    ids.insert(2, 15);
    ids.insert(3, 7);
    ids.insert(4, 4);
    ids.insert(5, 21);
    packages.clear();
    packages.insert(20, 0);
    packages.insert(1, 0);
    packages.insert(15, 0);
    packages.insert(7, 0);
    packages.insert(4, 0);
    packages.insert(21, 0);
    CStarterHandler *starter = CStarterHandler::getInstance();
    starter->addListener(this, 20);
    starter->addListener(this, 1);
    starter->addListener(this, 15);
    starter->addListener(this, 7);
    starter->addListener(this, 4);
    starter->addListener(this, 21);
    m_player = CMMEPlayerPresCtrl::getInstance(sPresCtrl);
    m_timer = new CHBTimer(this);
    return 0;
}

void CDomainMedia::setNotification()
{
    CHBTrace t(&tiSetNotification);
    t.info(sRegister, requested);
    if (!m_registered && requested == 2) {
        m_player->registerAttribute(0xc0000003, this);
        m_registered = 1;
        if (m_timer)
            m_timer->start(20000, 1);
    } else if (owner->domainRequester()->mediaState() == 4) {
        t.info(sSignal, 4);
        owner->domainRequester()->setMediaState(4);
    }
}

void CDomainMedia::processMediaEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessMediaEvent);
    if (event.attribute == 0xc0000003) {
        m_player->unregisterAttribute(event.attribute, this);
        if (m_timer)
            m_timer->stop();
        t.info(sOperable);
        owner->domainRequester()->setMediaState(4);
    }
}

void CDomainMedia::processTimerEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessTimerEvent);
    if (m_timer && *event.timer == *m_timer) {
        m_timer->stop();
        m_player->unregisterAttribute(0xc0000003, this);
        t.warning(sTimeout);
        owner->domainRequester()->setMediaState(4);
    }
}
