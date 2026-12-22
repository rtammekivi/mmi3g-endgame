/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN28CInfotainmentRecorderDevImplC1Ev=0x084e0020 _ZN28CInfotainmentRecorderDevImplD1Ev=0x084dfcf0 _ZN28CInfotainmentRecorderDevImplD0Ev=0x084dfbd4 _ZTV28CInfotainmentRecorderDevImpl=0x0953d4d0 _ZN13CMostDevImplAC2Ev=0x08075388 _ZN13CMostDevImplAD2Ev=0x080753b4 _ZN13CMostDevImplBC2Ev=0x08c55ea4 _ZN13CMostDevImplBD2Ev=0x08c55ed0 _ZN13CMostDevImplCC2Ev=0x08182f60 _ZN13CMostDevImplCD2Ev=0x08182f1c _ZN13CMostDevImplDC2Ev=0x080b44a4 _ZN13CMostDevImplDD2Ev=0x080b43a4 _ZN13CMostDevImplEC2Ev=0x084dfdcc _ZN13CMostDevImplED2Ev=0x084dfb7c _ZN13CRecorderJobsC1EPKci=0x08c77d14 _ZN13CRecorderJobsD1Ev=0x08c779a4 _ZdlPv=0x0807e414 */
#include "CInfotainmentRecorderDevImpl.h"

extern const char jobName[] __asm__("s_09541044");

CInfotainmentRecorderFblock *getInfotainmentRecorderFblock(unsigned instance, CMostDevImplC *device, int reserved) __asm__("FUN_084dfa7c");
CRecorderSession *createSession(int instance, CMostDevImplD *client, int options) __asm__("FUN_084dff14");
void registerMostListener(CMostDevImplC *listener) __asm__("FUN_08182b80");

CInfotainmentRecorderDevImpl::CInfotainmentRecorderDevImpl()
    : m_fblock(getInfotainmentRecorderFblock(1, this, 0)), m_session(createSession(1, this, 0)), m_jobs(jobName, 1), m_transaction(0)
{
    recorderFd = -1;
    registerMostListener(this);
    registerListener();
    m_session->service()->addListener(this);
    initVersions();
}

CInfotainmentRecorderDevImpl::~CInfotainmentRecorderDevImpl()
{
    CInfotainmentRecorderDevImpl *listener = this;
    m_fblock->removeDevice(listener);
    m_session->controller()->disconnect();
    m_session->service()->removeListener(this);
    m_session->removeListener(this);
}
