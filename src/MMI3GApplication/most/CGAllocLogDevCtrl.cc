/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CGAllocLogDevCtrlC2EiP18CLogDevDiagnostics=0x09039e90 _ZTV17CGAllocLogDevCtrl=0x0997fec8 _ZN15CGGenLogDevCtrlC2EiP18CLogDevDiagnostics=0x0903d15c */
#include "CGAllocLogDevCtrl.h"

CGAllocLogDevCtrl::CGAllocLogDevCtrl(int address, CLogDevDiagnostics *diagnostics)
    : CGGenLogDevCtrl(address, diagnostics), m_allocate(allocateMethod(m_device)), m_extAllocate(extAllocateMethod(m_device)),
      m_deallocate(deallocateMethod(m_device)), m_extDeallocate(extDeallocateMethod(m_device))
{
    m_allocate->addListener(this);
    m_deallocate->addListener(this);
    m_extAllocate->addListener(this);
    m_extDeallocate->addListener(this);
}
