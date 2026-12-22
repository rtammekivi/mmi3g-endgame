/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN17CDBBackupObserverC2Ev=0x083d69a8 _ZN17CDBBackupObserverD2Ev=0x083d6758 _ZN18CDBReindexObserverC2Ev=0x083d69cc _ZN18CDBReindexObserverD2Ev=0x083d6778 _ZN18CDBVersionObserverC2Ev=0x083d69f0 _ZN18CDBVersionObserverD2Ev=0x083d6798 _ZN26CHBDmsAdministrationClientC2Ev=0x08f5acb8 _ZN26CHBDmsAdministrationClientD2Ev=0x08f5acdc _ZN9CGMmeDBIfC1EP11CGMmeDBImpl=0x083d7538 _ZN9CGMmeDBIfD1Ev=0x083d7568 _ZdlPv=0x0807e414 _ZTV11CGMmeDBImpl=0x094f9424 _ZN11CGMmeDBImplC1EP12CGMmeDevCtrl=0x083d6a14 _ZN11CGMmeDBImplD1Ev=0x083d68d8 _ZN11CGMmeDBImplD0Ev=0x083d67dc */
#include "CGMmeDBImpl.h"

extern const CHBTraceInfo traceRequest __asm__("d_09cda148");
extern const CHBString dmsServiceName __asm__("d_09d76acc");
extern const char sNoProxy[] __asm__("s_094f9688");

CGMmeDBImpl::CGMmeDBImpl(CGMmeDevCtrl *devCtrl)
    : m_if(this), m_devCtrl(devCtrl), m_proxy(lookupDmsAdministration(dmsServiceName.c_str())), m_checked(0),
      m_localePending(0), m_collationLevel(0), m_useICU(0), m_job(invalidJobId)
{
    CHBTrace trace(&traceRequest);
    CDBBackupObserver::subscribe();
    CDBReindexObserver::subscribe();
    CDBVersionObserver::subscribe();
    if (!m_proxy)
        trace.error(sNoProxy);
}

CGMmeDBImpl::~CGMmeDBImpl()
{
    CDBBackupObserver::unsubscribe();
    CDBReindexObserver::unsubscribe();
    CDBVersionObserver::unsubscribe();
    if (m_proxy)
        m_proxy->release();
}
