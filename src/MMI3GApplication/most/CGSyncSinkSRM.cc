/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CSyncChannelBaseC2Eiiiii=0x090428d0 _ZN16CSyncChannelBaseD2Ev=0x09042d60 _ZN20CSyncConnectorClientC2Ev=0x09037140 _ZN12CSyncSinkMapC1Ev=0x09037610 _ZN12CSyncSinkMapD1Ev=0x090375b8 _ZdlPv=0x0807e414 _ZTV13CGSyncSinkSRM=0x0997f1e8 _ZN13CGSyncSinkSRMC2EiP16CSyncDeviceTableiii=0x09037628 _ZN13CGSyncSinkSRMD0Ev=0x090379b8 _ZN13CGSyncSinkSRMD1Ev=0x09037a5c */
#include "CGSyncSinkSRM.h"

CGSyncSinkSRM::CGSyncSinkSRM(int device, CSyncDeviceTable *devices, int source, int sink, int width)
    : CSyncChannelBase(device, 16, source, sink, width), m_92(devices)
{
    setState(1);
}

CGSyncSinkSRM::~CGSyncSinkSRM()
{
    while (m_64.count() > 0) {
        removeJobs(m_64.at(m_64.count() - 1).m_sink->m_8);
        delete m_64.at(m_64.count() - 1).m_sink;
        m_64.remove(m_64.count() - 1);
    }
    if (m_64.count())
        hbAssertFailed(54, syncSinkFile);
}
