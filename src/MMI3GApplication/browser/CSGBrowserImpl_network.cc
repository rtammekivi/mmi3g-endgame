/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CBrowserTimerMsgC1Eiii=0x083a6428 _ZN17CBrowserJobThreadC1EPKci=0x08c77d14 _ZN19CHBEZPlusNetReadJobC1ER7CHBListIiER8CHBMutexiP17CBrowserJobThreadi=0x083a2b3c _ZN22CHBEZPlusNetConnectJobC1ER7CHBListI22CBrowserConnectRequestER8CHBMutexi=0x083a2320 _ZN7CHBListI22CBrowserConnectRequestE2atEi=0x0839e12c _ZN7CHBListI22CBrowserConnectRequestE5clearEv=0x0839e9d0 _ZN7CHBListI22CBrowserConnectRequestE6removeEii=0x0839e788 _ZN7CHBListIiE6resizeEiRKi=0x0806de7c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSGBrowserImpl.h"

extern const char s_dnsThread[] __asm__("s_094e8a54");
extern const char s_jobInvalid[] __asm__("s_094e8a68");
extern const char s_netRead[] __asm__("s_094e97f8");
extern const char s_netReadThread[] __asm__("s_094e982c");
extern const char s_newNetReadThread[] __asm__("s_094e9844");
extern const char s_netReadThreadFailed[] __asm__("s_094e9868");
extern const char s_netReadThreadFailedPending[] __asm__("s_094e98b0");
extern const char s_cancelJobs[] __asm__("s_094e98f8");
extern const char s_newNetReadJob[] __asm__("s_094e9920");
extern const char s_netReadJobInvalid[] __asm__("s_094e9964");
extern const char s_newTimerMsg[] __asm__("s_094e99ac");
extern const char s_timerMsgPending[] __asm__("s_094e99cc");
extern const char s_noDescriptors[] __asm__("s_094e99ec");
extern const char s_netConnect[] __asm__("s_094e9a38");
extern const char s_netConnectThread[] __asm__("s_094e9a64");
extern const char s_newNetConnectThread[] __asm__("s_094e9a7c");
extern const char s_netConnectThreadFailed[] __asm__("s_094e9aa4");
extern const char s_netConnectThreadFailedPending[] __asm__("s_094e9aec");
extern const char s_newNetConnectJob[] __asm__("s_094e9b38");
extern const char s_netConnectJobInvalid[] __asm__("s_094e9b7c");

static inline int isSame(const CHBJobId &a, const CHBJobId &b)
{
    int same = 0;
    if (a.m_queue == b.m_queue && a.m_number == b.m_number)
        same = 1;
    return same;
}

void CSGBrowserImpl::executeDnsJob(CHBJob *job)
{
    CHBTrace trace(&traceJob);
    CHBJobId id;
    if (m_dnsThread == 0)
        m_dnsThread = new CBrowserJobThread(s_dnsThread, 1);
    if (!m_dnsThread) {
        hbAssertFailed(1811, s_file);
    } else {
        id = m_dnsThread->execute(job);
        if (isSame(noJob, id))
            trace.warning(s_jobInvalid);
    }
}

void CSGBrowserImpl::processNetRead()
{
    CHBTrace trace(&traceNet);
    trace.info(s_netRead, m_netReadThread);
    if (m_netReadThread == 0) {
        m_netReadThread = new CBrowserJobThread(s_netReadThread, 1);
        trace.info(s_newNetReadThread, m_netReadThread);
    }
    if (m_netReadThread == 0) {
        if (!m_queue->hasTimerMsg()) {
            CHBMutexGuard guard(&m_readMutex);
            m_readDescriptors.resize(0, 0);
            trace.error(s_netReadThreadFailed);
            CBrowserTimerMsg *msg = new CBrowserTimerMsg(15, 0, 1);
            m_queue->post(0, msg);
        } else
            trace.error(s_netReadThreadFailedPending);
        return;
    }
    trace.info(s_cancelJobs);
    m_netReadThread->cancelAll();
    CHBMutexGuard guard(&m_readMutex);
    if (m_readDescriptors.count() > 0) {
        CHBEZPlusNetReadJob *job =
            new CHBEZPlusNetReadJob(m_readDescriptors, m_readMutex, m_impl, m_netReadThread, 50);
        trace.info(s_newNetReadJob, job);
        CHBJobId id = m_netReadThread->execute(job);
        if (isSame(noJob, id)) {
            trace.warning(s_netReadJobInvalid);
            m_readDescriptors.resize(0, 0);
            if (!m_queue->hasTimerMsg()) {
                trace.info(s_newTimerMsg);
                CBrowserTimerMsg *msg = new CBrowserTimerMsg(15, 0, 1);
                m_queue->post(0, msg);
            } else
                trace.info(s_timerMsgPending);
        }
    } else
        trace.info(s_noDescriptors);
}

void CSGBrowserImpl::processEvent(const CBrowserNetConnectEvent &event)
{
    CHBTrace trace(&traceNet);
    trace.info(s_netConnect, event.m_descriptor);
    if (m_netConnectThread == 0) {
        m_netConnectThread = new CBrowserJobThread(s_netConnectThread, 1);
        trace.info(s_newNetConnectThread, m_netConnectThread);
    }
    if (m_netConnectThread == 0) {
        if (!m_queue->hasTimerMsg()) {
            CHBMutexGuard guard(&m_connectMutex);
            m_connectRequests.clear();
            trace.error(s_netConnectThreadFailed);
            CBrowserTimerMsg *msg = new CBrowserTimerMsg(15, 0, 1);
            m_queue->post(0, msg);
        } else
            trace.error(s_netConnectThreadFailedPending);
        return;
    }
    int address = event.m_address;
    CHBEZPlusNetConnectJob *job = new CHBEZPlusNetConnectJob(m_connectRequests, m_connectMutex, address);
    trace.info(s_newNetConnectJob, job);
    CHBJobId id = m_netConnectThread->execute(job);
    if (isSame(noJob, id)) {
        trace.warning(s_netConnectJobInvalid);
        CHBMutexGuard guard(&m_connectMutex);
        for (int i = 0; i < m_connectRequests.count(); i++) {
            int descriptor = event.m_descriptor;
            if (descriptor == m_connectRequests.at(i).m_descriptor) {
                m_connectRequests.remove(i, i);
                break;
            }
        }
        if (!m_queue->hasTimerMsg()) {
            trace.info(s_newTimerMsg);
            CBrowserTimerMsg *msg = new CBrowserTimerMsg(15, 0, 1);
            m_queue->post(0, msg);
        } else
            trace.info(s_timerMsgPending);
    }
}
