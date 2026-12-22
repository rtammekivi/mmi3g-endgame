/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CIOCPresCtrlD1Ev=0x088fd124 _ZN12CIOCPresCtrlD0Ev=0x088fd208 _ZN14CHBDebugClientD2Ev=0x080753b4 _ZTV12CIOCPresCtrl=0x096b9838 _ZdlPv=0x0807e414 */
#include "CPersistencePresCtrl.h"

CIOCPresCtrl::~CIOCPresCtrl()
{
    delete m_versionMostData;
    delete m_hardwareVersionMU;
    delete m_softwareVersionMU;
    delete m_bootloaderIOC;
    delete m_softwareApplication;
    delete m_persistence;
    delete m_onOff;
    delete m_gateway;
    delete m_front;
    delete m_lin;
    delete m_processor;
    delete m_hardwareVersionIOC;
    delete m_softwareVersionIOC;
}
