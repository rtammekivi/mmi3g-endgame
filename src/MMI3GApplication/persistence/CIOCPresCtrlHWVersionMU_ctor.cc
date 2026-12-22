/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CIOCPresCtrlVersionC2Ev=0x08075388 _ZN13CLogDevClientC2Ev=0x080b44a4 _ZN23CIOCPresCtrlHWVersionMUC1EP19CSPHPersistenceStub=0x0891d4e8 _ZTV23CIOCPresCtrlHWVersionMU=0x096cc6fc */
#include "CIOCPresCtrlVersions.h"

CIOCPresCtrlHWVersionMU::CIOCPresCtrlHWVersionMU(CSPHPersistenceStub *stub)
    : m_stub(stub),
      m_device(CHardwareVersionDevice::create(1, this, 0)),
      m_connected(0),
      m_mode(MODE_OFF),
      m_sample(0xff),
      m_variant(0xffff)
{
}
