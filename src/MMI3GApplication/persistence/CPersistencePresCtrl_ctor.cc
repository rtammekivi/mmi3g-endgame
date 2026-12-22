/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CHBDebugClientC2Ev=0x08075388 _ZN14CHBDebugClientD2Ev=0x080753b4 _ZN19CSPHPersistenceStubC2Ev=0x0919b724 _ZN19CSPHPersistenceStubD2Ev=0x0919b758 _ZN17CIOCDiagBusClientC2Ev=0x0912239c _ZN17CIOCDiagBusClientD2Ev=0x091223c8 _ZN25CSPHPersistenceClientBaseC2Ev=0x0871a370 _ZN25CSPHPersistenceClientBaseD2Ev=0x0871a394 _ZN20CEngineeringSessionsC1Ei=0x088f3d14 _ZN20CEngineeringSessionsD1Ev=0x088f3a54 _ZN20CPersistencePresCtrlC1Ev=0x088f3d38 _ZN20CPersistencePresCtrlD1Ev=0x088f3bf0 _ZN20CPersistencePresCtrlD0Ev=0x088f3a98 _ZTV20CPersistencePresCtrl=0x096b1054 _ZdlPv=0x0807e414 */
#include "CPersistencePresCtrl.h"

extern CPersistencePresCtrl *controller __asm__("d_09a50324");

CPersistencePresCtrl::CPersistencePresCtrl()
    : m_persistence(0),
      m_sis(0),
      m_engineering(0),
      m_dtc(0),
      m_ioc(0),
      m_database(0),
      m_irc(0),
      m_rac(0),
      m_diagBus(0),
      m_iocWriteCount(0),
      m_sessions(0),
      m_languagesRequested(0),
      m_regionRequested(0)
{
    controller = this;
    diagBus();
}

CPersistencePresCtrl::~CPersistencePresCtrl()
{
    delete m_sis;
    delete m_dtc;
    delete m_engineering;
    delete m_ioc;
    delete m_database;
    delete m_irc;
    delete m_rac;
    delete m_diagBus;
    if (m_persistence) {
        m_persistence->removeClient(this);
        CSPHPersistenceClientBaseBroker::detach(controllerName);
    }
}
