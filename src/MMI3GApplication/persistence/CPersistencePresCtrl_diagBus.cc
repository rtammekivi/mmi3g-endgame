/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN15CIOCDiagBusCtrlC1EP17CIOCDiagBusClient=0x088fb0e4 */
#include "CPersistencePresCtrl.h"

void *operator new(unsigned size) throw();

CIOCDiagBusCtrl *CPersistencePresCtrl::diagBus()
{
    if (m_diagBus == 0)
        m_diagBus = new CIOCDiagBusCtrl(this);
    if (m_diagBus == 0)
        hbAssertFatal(726, sourceFile);
    return m_diagBus;
}
