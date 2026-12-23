/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CDomainC2Ev=0x088de8a0 _ZN7CDomainD2Ev=0x088de804 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZTV11CDomainSwdl=0x096aef78 _ZN11CDomainSwdlD1Ev=0x088e7d68 _ZN11CDomainSwdlD0Ev=0x088e7cec _ZN11CDomainSwdlC1Ev=0x088e7dd4 _ZN12CEventClientC2Ev=0x0808581c _ZN12CEventClientD2Ev=0x080857fc _ZN8CHBTimerC1EP12CEventClient=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 */
#include "CDomains.h"

extern const CHBTraceInfo tiGetInstance __asm__("d_09d02428");
extern const CHBTraceInfo tiConstruct __asm__("d_09d0241c");
extern const CHBTraceInfo tiUpdateDomainState __asm__("d_09d02410");
extern const CHBTraceInfo tiProcessTimerEvent __asm__("d_09d02404");
extern const CHBTraceInfo tiSetNotification __asm__("d_09d023f8");
extern const char sSignal[] __asm__("s_096aefcc");
extern const char s_lock __asm__("d_09d023e4");
extern CDomainSwdl *s_instance __asm__("d_09a502f0");

CDomainSwdl::CDomainSwdl() : m_timer(0)
{
}

CDomainSwdl::~CDomainSwdl()
{
    delete m_timer;
    m_timer = 0;
}

CDomainSwdl *CDomainSwdl::getInstance()
{
    CHBTrace t(&tiGetInstance);
    CHBLockGuard guard(&s_lock);
    if (!s_instance) {
        s_instance = new CDomainSwdl;
    }
    return s_instance;
}

int CDomainSwdl::construct(SDomainOwner *newOwner, int newId)
{
    CHBTrace t(&tiConstruct);
    owner = newOwner;
    id = newId;
    int i = 0;
    ids.clear();
    ids.insert(i++, 20);
    ids.insert(i++, 15);
    ids.insert(i++, 1);
    ids.insert(i++, 4);
    ids.insert(i++, 13);
    ids.insert(i++, 21);
    ids.insert(i++, 8);
    packages.clear();
    packages.insert(20, 0);
    packages.insert(15, 0);
    packages.insert(1, 0);
    packages.insert(4, 0);
    packages.insert(13, 0);
    packages.insert(21, 0);
    packages.insert(8, 0);
    CStarterHandler *starter = CStarterHandler::getInstance();
    starter->addListener(this, 20);
    starter->addListener(this, 15);
    starter->addListener(this, 1);
    starter->addListener(this, 4);
    starter->addListener(this, 13);
    starter->addListener(this, 21);
    starter->addListener(this, 8);
    m_timer = new CHBTimer(this);
    return 0;
}

void CDomainSwdl::setNotification()
{
    CHBTrace t(&tiSetNotification);
    preRegister();
    if (m_timer)
        m_timer->start(2000, 1);
}

int CDomainSwdl::update()
{
    CHBTrace t(&tiUpdateDomainState);
    CDomain::update();
    if (state.started == 1 && state.pending == 1)
        owner->domainRequester()->setSwdlState(4);
    return 0;
}

void CDomainSwdl::processTimerEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessTimerEvent);
    if (!m_timer)
        return;
    if (*event.timer == *m_timer) {
        m_timer->stop();
        t.info(sSignal);
        owner->domainRequester()->setSwdlState(4);
    }
}
