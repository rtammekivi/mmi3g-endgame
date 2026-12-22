/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CDTCPresCtrlC1EP19CSPHPersistenceStub=0x088fbc38 _ZN12CDTCPresCtrlD1Ev=0x088fbfa0 _ZN12CDTCPresCtrlD0Ev=0x088fbf0c _ZN24CErrorMemoryStatusClientC2Ev=0x0902eadc _ZN24CErrorMemoryStatusClientD2Ev=0x0902eb08 _ZN20CSGErrorMemoryClientC2EPKc=0x0902b4ac _ZN20CSGErrorMemoryClientD2Ev=0x0902b518 _ZN14CDtcRecordListC1Ev=0x088fbbc0 _ZN14CDtcRecordListD1Ev=0x088fbbe0 _ZTV12CDTCPresCtrl=0x096b5a04 _ZdlPv=0x0807e414 _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CPersistencePresCtrl.h"

extern const char serviceName[] __asm__("s_096b8fb4");

CDTCPresCtrl::CDTCPresCtrl(CSPHPersistenceStub *stub)
    : CSGErrorMemoryClient(serviceName),
      m_stub(stub),
      m_8c(0),
      m_status(2),
      m_pendingDtc(NO_DTC),
      m_selectedDtc(0)
{
    m_statusControl = 0;
}

CDTCPresCtrl::~CDTCPresCtrl()
{
    CDTCPresCtrl::closeSession();
}
