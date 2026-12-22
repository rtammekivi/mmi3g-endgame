/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN17CInterfaceVersionC1Eiii=0x08084d2c _ZN11CHddReadJobC1Eii=0x0853662c */
#include "CHddMgrIntImpl.h"
#include "CHBTrace.h"

int registerExit(void (*function)()) __asm__("FUN_0804bfac");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
void destroyVersion() __asm__("FUN_0852e704");
void destroyJobId() __asm__("FUN_0852e93c");

extern const CHBTraceInfo sVersionTrace __asm__("d_09cdf8c8");
extern const CHBTraceInfo sReadDataTrace __asm__("d_09cdf910");
extern const CHBTraceInfo sConnectionTrace __asm__("d_09cdf8d4");

extern char sIsVersionCreated __asm__("d_09cdf960");
extern CInterfaceVersion sVersion __asm__("d_09cdf968");
extern char sIsJobIdCreated __asm__("d_09cdf958");
extern CHBJobId sJobId __asm__("d_09cdf970");
extern const CHBJobId sInvalidJobId __asm__("d_09d0ad54");
extern int sIsFirstRead __asm__("d_09a379f4");

extern const char sVersionText[] __asm__("s_0954fdb0");
extern const char sNotCompleted[] __asm__("s_0954fe6c");
extern const char sUpdateStatic[] __asm__("s_0954fe98");
extern const char sUpdateIdentity[] __asm__("s_0954feb8");
extern const char sSourceFile[] __asm__("s_0954fed4");
extern const char sNoJob[] __asm__("s_0954fee8");
extern const char sConnectionLost[] __asm__("s_0954ff1c");
extern const char sConnectionEstablished[] __asm__("s_0954ff3c");

inline void *operator new(unsigned, void *place) { return place; }

static inline bool isEqual(const CHBJobId &a, const CHBJobId &b)
{
    return a.m_thread == b.m_thread && a.m_id == b.m_id;
}

static inline int isSameJob(const CHBJobId &a, const CHBJobId &b)
{
    return isEqual(a, b);
}

void CHddMgrIntImpl::traceVersion()
{
    CHBTrace trace(&sVersionTrace);
    if (!sIsVersionCreated) {
        new (&sVersion) CInterfaceVersion(1, 4, 1);
        sIsVersionCreated = 1;
        registerExit(destroyVersion);
    }
    trace.warning(sVersionText, sVersion.m_major, sVersion.m_minor, sVersion.m_patch);
}

void CHddMgrIntImpl::readData(int isForced)
{
    CHBTrace trace(&sReadDataTrace);
    if (sIsFirstRead == 1)
        m_stub.setMounted(0);
    if (!sIsJobIdCreated) {
        sJobId.m_thread = 0;
        sJobId.m_id = 0;
        sIsJobIdCreated = 1;
        registerExit(destroyJobId);
    }
    if (!(sIsFirstRead | isForced) && !m_dataReader.isCompleted(sJobId)) {
        trace.warning(sNotCompleted);
        return;
    }
    sIsFirstRead = 0;
    int updateStatic;
    if (m_stub.settingsState() == 1 && m_stub.isStaticRead() == 1) {
        updateStatic = 0;
    } else {
        updateStatic = 1;
        trace.warning(sUpdateStatic);
    }
    int updateIdentity = 0;
    if (!m_stub.identityState()) {
        trace.warning(sUpdateIdentity);
        updateIdentity = 1;
    }
    CHddReadJob *job = new CHddReadJob(updateStatic, updateIdentity);
    sJobId = m_dataReader.add(job);
    if (isSameJob(sInvalidJobId, sJobId) > 0)
        hbCheckFailed(284, sSourceFile, sNoJob);
}

void CHddMgrIntImpl::processEvent(const SHddConnectionEvent &event)
{
    CHBTrace trace(&sConnectionTrace);
    int state = event.state();
    traceVersion();
    m_stub.setMounted(0);
    CHddMgrIntStub *stub = &m_stub;
    stub->m_isStaticRead = 0;
    if (state == 1) {
        trace.warning(sConnectionLost);
        m_stub.invalidate(0xc0000002);
        m_stub.invalidate(0xc0000000);
        m_stub.invalidate(0xc0000003);
        m_stub.invalidate(0xc0000001);
        m_stub.invalidate(0xc0000004);
        m_stub.invalidate(0xc0000007);
        m_stub.invalidate(0xc0000006);
        m_stub.connectionLost();
    } else {
        trace.warning(sConnectionEstablished);
        readData(1);
        m_stub.connectionEstablished();
    }
}
