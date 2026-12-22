/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CSyncChannelBaseC2Eiiiii=0x090428d0 _ZN16CSyncChannelBaseD2Ev=0x09042d60 _ZN20CSyncAllocatorClientC2Ev=0x09033bc0 _ZN13CHBSyncClientC2Ev=0x08de84b8 _ZN13CHBSyncClientD2Ev=0x08de84dc _ZN14CSyncSourceMapC1Ev=0x0903487c _ZN14CSyncSourceMapD1Ev=0x09034824 _ZN12CSyncJobListC1Ev=0x09033e24 _ZN12CSyncJobListD1Ev=0x0805f374 _ZN11CSyncSourceD1Ev=0x09033df8 _ZdlPv=0x0807e414 _ZTV12CGSyncSrcSRM=0x0997d76c _ZN12CGSyncSrcSRMC2EiP16CSyncDeviceTableiiiP14CHBSyncRoutingP17CDiagnosticsSlavejtPv=0x09034894 _ZN12CGSyncSrcSRMD0Ev=0x09034a54 _ZN12CGSyncSrcSRMD1Ev=0x09034b48 _ZN12CGSyncSrcSRMD2Ev=0x09034c2c */
#include "CGSyncSrcSRM.h"

extern const char routingErrorText[] __asm__("d_0997db60");

CGSyncSrcSRM::CGSyncSrcSRM(int device, CSyncDeviceTable *devices, int source, int sink, int width, CHBSyncRouting *routing, CDiagnosticsSlave *diagnostics, unsigned internalChannels, unsigned short address, void *context)
    : CSyncChannelBase(device, 16, source, sink, width), m_112(devices), m_116(routing), m_120(address), m_124(diagnostics), m_128(internalChannels), m_132(0), m_152(context)
{
    CHBTrace trace(&syncSourceInfo);
    if (!m_116) {
        hbAssertFailed(67, syncSourceFile);
        trace.error(routingErrorText);
    }
    setState(0x8000);
}

CGSyncSrcSRM::~CGSyncSrcSRM()
{
    while (m_80.count() > 0) {
        removeJobs(m_80.at(m_80.count() - 1).m_source->m_20);
        delete m_80.at(m_80.count() - 1).m_source;
        m_80.remove(m_80.count() - 1);
    }
    if (m_80.count())
        hbAssertFailed(92, syncSourceFile);
}
