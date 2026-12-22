/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -DLOCK_GUARD_OUT_OF_LINE -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CDomainC2Ev=0x088de8a0 _ZN7CDomainD2Ev=0x088de804 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZTV21CDomainSupportPackage=0x096aeaf8 _ZN21CDomainSupportPackageC1Ev=0x088e7510 _ZN21CDomainSupportPackageD1Ev=0x088e75d0 _ZN12CHBLockGuardD1Ev=0x088e74f8 */
#include "CDomains.h"

extern const CHBTraceInfo tiGetInstance __asm__("d_09d023d8");
extern const CHBTraceInfo tiActivate __asm__("d_09d023cc");
extern const CHBTraceInfo tiConstruct __asm__("d_09d023c0");
extern const CHBTraceInfo tiUpdateDomainState __asm__("d_09d023b4");
extern const CHBTraceInfo tiSetNotification __asm__("d_09d023a8");
extern const CHBTraceInfo tiDeleteThis __asm__("d_09d0239c");
extern const char sSignalTuner[] __asm__("s_096aeb40");
extern const char sNotConstructed[] __asm__("s_096aebac");
extern const char sStateReached[] __asm__("s_096aebf0");
extern const char sSignalResponse[] __asm__("s_096aec60");
extern const char sAlreadyLoaded[] __asm__("s_096aecac");
extern const char sIteratePackages[] __asm__("s_096aecf4");
extern const char sPackagesDetected[] __asm__("s_096aed2c");
extern const char sPackageIdTooBig[] __asm__("s_096aed5c");
extern const char sLoaded[] __asm__("s_096aedb4");
extern const char sUnloaded[] __asm__("s_096aede4");
extern const char s_lock __asm__("d_09d02394");
extern CDomainSupportPackage *s_instance __asm__("d_09a502ec");

CDomainSupportPackage::CDomainSupportPackage() : m_registered(0), m_constructed(0), m_80(0)
{
}

CDomainSupportPackage::~CDomainSupportPackage()
{
    m_registered = 0;
    m_constructed = 0;
    m_80 = 0;
}

CDomainSupportPackage *CDomainSupportPackage::getInstance()
{
    CHBTrace t(&tiGetInstance);
    CHBLockGuard guard(&s_lock);
    if (!s_instance) {
        s_instance = new CDomainSupportPackage;
        hbAtExit(DeleteThis);
    }
    return s_instance;
}

void CDomainSupportPackage::DeleteThis()
{
    CHBTrace t(&tiDeleteThis);
    delete s_instance;
}

int CDomainSupportPackage::construct(SDomainOwner *newOwner, int newId)
{
    CHBTrace t(&tiConstruct);
    int constructed = 0;
    owner = newOwner;
    id = newId;
    ids.resize(0, (int)constructed);
    ids.insert(0, 20);
    packages.clear();
    constructed = 1;
    packages.insert(20, 0);
    CStarterHandler *starter = CStarterHandler::getInstance();
    starter->addListener(this, 20);
    m_constructed = constructed;
    return 0;
}

int CDomainSupportPackage::request(int newState)
{
    CHBTrace t(&tiActivate);
    if (!m_constructed) {
        t.info(sNotConstructed);
        return -1;
    }
    requested = newState;
    if (newState <= response) {
        t.info(sStateReached, response, newState);
        state.pending = 0;
        t.info(sSignalResponse, response, id);
        owner->domainRequester()->responseDomain(id, response);
        setNotification();
        return 0;
    }
    if (state.started == 1) {
        t.info(sAlreadyLoaded);
        response = requested;
        owner->domainRequester()->responseDomain(id, response);
        setNotification();
        return 0;
    }
    CStarterHandler *starter = CStarterHandler::getInstance();
    state.pending = 1;
    t.info(sIteratePackages);
    if (t.isEnabled(64))
        t.debug(sPackagesDetected, ids.count);
    CPackageIdList &list = ids;
    for (int i = 0; i < ids.count; i++) {
        int package = *list.at(i);
        if (package <= 26)
            starter->startPackage(package);
        else {
            state.pending = 0;
            t.info(sPackageIdTooBig, package, 27);
        }
    }
    return 0;
}

int CDomainSupportPackage::update()
{
    CHBTrace t(&tiUpdateDomainState);
    int all = 1;
    for (int i = 0; i < packages.count; i++)
        if (*packages.at(i) == 0)
            all = 0;
    if (all == 1) {
        t.info(sLoaded);
        state.started = all;
    } else {
        t.info(sUnloaded);
        state.started = 0;
    }
    if (state.started == 1 && state.pending == 1) {
        state.pending = 0;
        response = requested;
        t.info(sSignalResponse, response, id);
        owner->domainRequester()->responseDomain(id, response);
        setNotification();
    }
    return 0;
}

void CDomainSupportPackage::setNotification()
{
    CHBTrace t(&tiSetNotification);
    preRegister();
    if (id == 2) {
        t.info(sSignalTuner);
        owner->domainRequester()->setTunerState(4);
    }
}
