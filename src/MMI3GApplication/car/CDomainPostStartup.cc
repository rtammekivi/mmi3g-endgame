/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CDomainC2Ev=0x088de8a0 _ZN7CDomainD2Ev=0x088de804 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZTV18CDomainPostStartup=0x096ae888 _ZN18CDomainPostStartupD1Ev=0x088e701c _ZN18CDomainPostStartupD0Ev=0x088e7068 _ZN18CDomainPostStartupC1Ev=0x088e6ea8 memset=0x0804b7cc */
#include "CDomains.h"

extern const CHBTraceInfo tiGetInstance __asm__("d_09d02388");
extern const CHBTraceInfo tiConstruct __asm__("d_09d0237c");
extern const CHBTraceInfo tiSetNotification __asm__("d_09d02370");
extern const CHBTraceInfo tiActivate __asm__("d_09d02364");
extern const CHBTraceInfo tiDeleteThis __asm__("d_09d02358");
extern const CHBTraceInfo tiConstructor __asm__("d_09d0234c");
extern const char sFile[] __asm__("s_096ae8b4");
extern const char sDtcCollector[] __asm__("s_096ae8cc");
extern const char sSelfDiagnosisTrigger[] __asm__("s_096ae8dc");
extern const char sDiagHdd[] __asm__("s_096ae8f4");
extern const char sNoDtcCollector[] __asm__("s_096ae8fc");
extern const char sNoSelfDiagnosisTrigger[] __asm__("s_096ae91c");
extern const char sNoDiagHdd[] __asm__("s_096ae948");
extern const char sEfsFormattedPath[] __asm__("s_096ae964");
extern const char sEfsFormatted[] __asm__("s_096ae980");
extern const char sEfs[] __asm__("s_096ae9a8");
extern const char s_lock __asm__("d_09d02344");
extern CDomainPostStartup *s_instance __asm__("d_09a502e8");

CDomainPostStartup::CDomainPostStartup()
    : m_dtcCollector(CPHDtcCollector::getInstance(sDtcCollector)),
      m_selfDiagnosisTrigger(CPHSelfDiagnosisTrigger::getInstance(sSelfDiagnosisTrigger)),
      m_diagHdd(CPHDiagHdd::getInstance(sDiagHdd)), m_started(0)
{
    CHBTrace t(&tiConstructor);
    if (!m_dtcCollector)
        t.error(sNoDtcCollector);
    if (!m_dtcCollector)
        hbAssertWarn(81, sFile);
    if (!m_selfDiagnosisTrigger)
        t.error(sNoSelfDiagnosisTrigger);
    if (!m_selfDiagnosisTrigger)
        hbAssertWarn(87, sFile);
    if (!m_diagHdd)
        t.error(sNoDiagHdd);
    if (!m_diagHdd)
        hbAssertWarn(93, sFile);
}

CDomainPostStartup::~CDomainPostStartup()
{
    m_started = 0;
    CPHSelfDiagnosisTrigger::release(sSelfDiagnosisTrigger);
    CPHDiagHdd::release(sDiagHdd);
}

CDomainPostStartup *CDomainPostStartup::getInstance()
{
    CHBTrace t(&tiGetInstance);
    CHBLockGuard guard(&s_lock);
    if (!s_instance) {
        s_instance = new CDomainPostStartup;
        hbAtExit(DeleteThis);
    }
    return s_instance;
}

void CDomainPostStartup::DeleteThis()
{
    CHBTrace t(&tiDeleteThis);
    delete s_instance;
    s_instance = 0;
}

int CDomainPostStartup::request(int state)
{
    CHBTrace t(&tiActivate);
    CDomain::request(state);
    setNotification();
    return 0;
}

int CDomainPostStartup::construct(SDomainOwner *newOwner, int newId)
{
    CHBTrace t(&tiConstruct);
    owner = newOwner;
    id = newId;
    ids.clear();
    ids.insert(0, 20);
    ids.insert(1, 8);
    packages.clear();
    packages.insert(20, 0);
    packages.insert(8, 0);
    CStarterHandler *starter = CStarterHandler::getInstance();
    starter->addListener(this, 20);
    starter->addListener(this, 8);
    return 0;
}

void CDomainPostStartup::setNotification()
{
    CHBTrace t(&tiSetNotification);
    if (!m_started) {
        m_started = 1;
        CPHDtcCollector::start(sDtcCollector);
        m_selfDiagnosisTrigger->setTrigger(0);
        CPHDiagHdd::start(sDiagHdd);
        CStarterHandler::getInstance()->startPackage(22);
        owner->domainRequester()->setPostStartupState(4);
    }
    int fd = hbOpen(sEfsFormattedPath, 0);
    if (fd != -1) {
        char restored[40];
        memset(restored, 0, sizeof restored);
        hbRead(fd, restored, sizeof restored - 1);
        hbClose(fd);
        char text[128];
        hbSnprintf(text, sizeof text, sEfsFormatted, restored);
        writeErrorMemory(sEfs, 69, text, 0, 0);
    }
}
