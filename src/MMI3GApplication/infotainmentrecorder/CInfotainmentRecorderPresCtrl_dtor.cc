/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1ERKS_=0x084442e8 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN12CTriggerListC1Ev=0x0810f770 _ZN12CTriggerListD1Ev=0x08111b6c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN13CFunctionListC1Ev=0x0806244c _ZN13CFunctionListD1Ev=0x080624a4 _ZN14CHBDebugClientC2Ev=0x08075388 _ZN14CHBDebugClientD2Ev=0x080753b4 _ZN28CSPHInfotainmentRecorderStubC2Ev=0x0917dda4 _ZN28CSPHInfotainmentRecorderStubD2Ev=0x0917dd68 _ZN28CDSIInfotainmentRecorderStubC2Ev=0x0917f950 _ZN28CDSIInfotainmentRecorderStubD2Ev=0x0917f97c _ZN18CPersistenceClientC2Ev=0x0871a370 _ZN18CPersistenceClientD2Ev=0x0871a394 _ZN15CCarKombiClientC2Ev=0x0915884c _ZN15CCarKombiClientD2Ev=0x09158870 _ZN15CNetBlockClientC2Ev=0x08dea980 _ZN15CNetBlockClientD2Ev=0x08dea9a4 _ZN18CDiagnosticsClientC2Ev=0x08decff4 _ZN18CDiagnosticsClientD2Ev=0x08ded018 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZTV29CInfotainmentRecorderPresCtrl=0x096a4c10 _ZN29CInfotainmentRecorderPresCtrlC1Ev=0x088d19a4 _ZN29CInfotainmentRecorderPresCtrlD1Ev=0x088d1800 _ZN29CInfotainmentRecorderPresCtrlD0Ev=0x088d15e8 */
#include "CInfotainmentRecorderPresCtrl.h"

extern const CHBTraceInfo tiConstructor __asm__("d_09d01824");
extern const char persistenceName[] __asm__("s_096a4f40");
extern const char carKombiName[] __asm__("s_096a4f54");
extern const char mostName[] __asm__("s_096a4f68");
extern const char sPersistenceNull[] __asm__("s_096a4f78");
extern const char sFile[] __asm__("s_096a4d74");
extern int timerRepeat __asm__("d_093d7ab4");

static inline const char *brokerName(const char *name)
{
    if (name)
        return name;
    return 0;
}

CInfotainmentRecorderPresCtrl::CInfotainmentRecorderPresCtrl()
    : m_persistence(CPersistenceBroker::attach(brokerName(persistenceName))),
      m_carKombi(CCarKombiBroker::attach(carKombiName)),
      m_netBlock(CNetBlockBroker::attach(mostName)),
      m_diagnostics(CDiagnosticsBroker::attach(mostName)),
      m_nodeCount(0),
      m_timeValid(0),
      m_dateValid(0),
      m_recorderReady(0),
      m_identRead(0),
      m_serialRead(0),
      m_triggersRead(0),
      m_operatingTimeRead(0),
      m_mileageRead(0),
      m_environmentTimer(this),
      m_recorderTimer(this)
{
    CHBTrace trace(&tiConstructor);
    if (!m_persistence)
        trace.error(sPersistenceNull);
    if (!m_persistence)
        hbAssertFailed(75, sFile);
    m_persistence->request(0x80000003, this);
    m_persistence->request(0x80000005, this);
    m_persistence->readData(4, 0x3003);
    m_persistence->readData(3, 18);
    m_persistence->readString(1, 0x100d);
    for (int i = 0; i < TRIGGER_COUNT; i++)
        m_triggers[i] = 1;
    m_carKombi->request(0xc0000003, this);
    m_carKombi->request(0xc0000002, this);
    m_netBlock->request(0xc0000000, this);
    m_diagnostics->request(0xc0000006, this);
    unsigned short all = 0xfff;
    CFunctionList functions;
    functions.append(all);
    CSPHInfotainmentRecorderStub::updateAvailableFunctions(functions);
    m_environmentTimer.start(900000, timerRepeat);
    m_recorderTimer.start(1000, timerRepeat);
}

CInfotainmentRecorderPresCtrl::~CInfotainmentRecorderPresCtrl()
{
    m_persistence->removeClient(this);
    CPersistenceBroker::detach(persistenceName);
    m_carKombi->removeClient(this);
    m_carKombi->detach();
    m_netBlock->removeClient(this);
    m_netBlock->detach();
    m_diagnostics->removeClient(this);
    m_diagnostics->detach();
    m_environmentTimer.stop();
    m_recorderTimer.stop();
}
