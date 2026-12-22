/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CDomainC2Ev=0x088de8a0 _ZN7CDomainD2Ev=0x088de804 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZTV12CDomainTuner=0x096b0218 _ZN12CDomainTunerD1Ev=0x088eb470 _ZN12CDomainTunerD0Ev=0x088eb39c _ZN12CDomainTunerC1Ev=0x088eb528 _ZN12CEventClientC2Ev=0x0808581c _ZN12CEventClientD2Ev=0x080857fc _ZN8CHBTimerC1EP12CEventClient=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN14CAudioListenerC2Ev=0x091324d0 _ZN14CAudioListenerD2Ev=0x091324f4 */
#include "CDomains.h"

extern const CHBTraceInfo tiGetInstance __asm__("d_09d02690");
extern const CHBTraceInfo tiConstruct __asm__("d_09d02684");
extern const CHBTraceInfo tiActivate __asm__("d_09d02678");
extern const CHBTraceInfo tiProcessAudioEvent __asm__("d_09d0266c");
extern const CHBTraceInfo tiProcessTimerEvent __asm__("d_09d02660");
extern const CHBTraceInfo tiSetNotification __asm__("d_09d02654");
extern const CHBTraceInfo tiDeleteThis __asm__("d_09d02648");
extern const char sPresCtrl[] __asm__("s_096b0368");
extern const char sStarting[] __asm__("s_096b0274");
extern const char sRegister[] __asm__("s_096b02c0");
extern const char sSignal[] __asm__("s_096b0304");
extern const char sFadeIn[] __asm__("s_096b0380");
extern const char sNotEvaluated[] __asm__("s_096b03ac");
extern const char sTimeout[] __asm__("s_096b03f4");
extern const char s_lock __asm__("d_09d02640");
extern CDomainTuner *s_instance __asm__("d_09a50310");

CDomainTuner::CDomainTuner() : m_registered(0), m_audio(0), m_timer(0)
{
}

CDomainTuner::~CDomainTuner()
{
    m_registered = 0;
    m_audio->unregisterAttribute(0x80000000, this);
    CAudioManagementPresCtrl::release(sPresCtrl);
    m_audio = 0;
    m_timer->stop();
    delete m_timer;
    m_timer = 0;
}

CDomainTuner *CDomainTuner::getInstance()
{
    CHBTrace t(&tiGetInstance);
    CHBLockGuard guard(&s_lock);
    if (!s_instance) {
        s_instance = new CDomainTuner;
        hbAtExit(DeleteThis);
    }
    return s_instance;
}

void CDomainTuner::DeleteThis()
{
    CHBTrace t(&tiDeleteThis);
    delete s_instance;
}

int CDomainTuner::construct(SDomainOwner *newOwner, int newId)
{
    CHBTrace t(&tiConstruct);
    owner = newOwner;
    id = newId;
    m_audio = CAudioManagementPresCtrl::getInstance(sPresCtrl);
    m_timer = new CHBTimer(this);
    return 0;
}

int CDomainTuner::request(int state)
{
    CHBTrace t(&tiActivate);
    requested = state;
    if (state == 4) {
        t.info(sStarting, id, 4);
        CDomainSupportPackage::getInstance()->request(4);
    } else
        CDomain::request(state);
    return 0;
}

void CDomainTuner::setNotification()
{
    CHBTrace t(&tiSetNotification);
    if (m_audio && !m_registered) {
        if (requested == 2) {
            t.info(sRegister, 2);
            m_audio->registerAttribute(0x80000000, this);
            m_registered = 1;
        } else if (owner->domainRequester()->tunerState() == 4) {
            t.info(sSignal);
            owner->domainRequester()->setTunerState(4);
        }
    }
}

void CDomainTuner::processAudioEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessAudioEvent);
    if (event.type == 512) {
        unsigned attribute = event.attribute;
        if (attribute == 0x80000000) {
            t.info(sFadeIn);
            m_audio->unregisterAttribute(attribute, this);
            m_registered = 0;
            if (m_timer)
                m_timer->stop();
            t.info(sSignal);
            owner->domainRequester()->setTunerState(4);
        } else if (t.isEnabled(64))
            t.debug(sNotEvaluated, event.attribute);
    }
}

void CDomainTuner::processTimerEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessTimerEvent);
    if (!m_timer)
        return;
    if (*event.timer == *m_timer) {
        m_audio->unregisterAttribute(0x80000000, this);
        m_registered = 0;
        m_timer->stop();
        t.warning(sTimeout);
        t.info(sSignal);
        owner->domainRequester()->setTunerState(4);
    }
}
