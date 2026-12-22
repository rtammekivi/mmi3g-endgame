/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CSyncJobListD1Ev=0x0805f374 _ZN13CSyncJobTableC1Eiiii=0x09043cd8 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV16CSyncChannelBase=0x0998221c _ZN16CSyncChannelBaseD0Ev=0x09042c90 _ZN16CSyncChannelRootD2Ev=0x09042820 _ZN13CSyncJobQueueD1Ev=0x0805f374 */
#include "CGSyncSrcSRM.h"

extern const CHBTraceInfo managerInfo __asm__("d_09d7da2c");
extern const char noTableText[] __asm__("d_09982760");

CSyncChannelBase::~CSyncChannelBase()
{
    for (int i = 0; i < m_20.count();)
        removeJobs(m_20.at(i));
}

CSyncJobTable *CSyncChannelBase::allocateJobs(int mode, int source, int sink, int width)
{
    CHBTrace trace(&managerInfo);
    CSyncJobTable *table = new CSyncJobTable(mode, source, sink, width);
    if (table)
        m_20.push((CSyncJobTable *)table);
    else
        trace.error(noTableText);
    return table;
}
