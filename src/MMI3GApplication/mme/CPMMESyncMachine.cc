/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CSyncRequestC1Ev=0x0918c644 _ZN12CSyncRequestD1Ev=0x0918c6a0 _ZN7CHBListI12CSyncRequestE6appendERKS0_=0x087a0070 _ZN7CHBListI12CSyncRequestE6removeEii=0x0879ef84 _ZN7CHBListI12CSyncRequestEixEi=0x0879ee2c */
#include "CHBTrace.h"
#include "CHBList.h"

enum { SYNC_STATE_RUNNING = 1, SYNC_STATE_3 = 3 };
enum { SYNC_PASS_FILES = 1, SYNC_PASS_METADATA = 2, SYNC_PASS_PLAYLISTS = 4, SYNC_PASS_8 = 8 };

struct CSyncRequest {
    CSyncRequest();
    ~CSyncRequest();
    CSyncRequest &operator=(const CSyncRequest &request) __asm__("FUN_0918c662");

    long long m_msid;
    int m_passes;
    long long m_time;
};

template <> void CHBList<CSyncRequest>::append(const CSyncRequest &request);
template CSyncRequest &CHBList<CSyncRequest>::operator[](int i);
template void CHBList<CSyncRequest>::remove(int first, int last);

class CSyncListener {
public:
    virtual void syncUpdated(int reason);
};

class CSyncProgress {
public:
    void clear() __asm__("FUN_0879fec8");

private:
    int m_0;
};

class CSyncEventSource {
public:
    void addListener(unsigned event, void *listener) __asm__("FUN_08465b40");
    void removeListener(void *listener) __asm__("FUN_08465b68");
};

class CPMMESyncMachine {
public:
    void requestSync(const long long &msid, int flags, const long long &time) __asm__("FUN_087a01d8");
    void update(int reason, const CSyncRequest *request) __asm__("FUN_087a008c");

    void setEnabled(int enabled) __asm__("FUN_087a07d4");

private:
    int m_0[4];
    int m_16;
    int m_enabled;
    int m_state;
    char m_28[4];
    long long m_msid;
    char m_40[4];
    int m_passes;
    char m_48[4];
    int m_52;
    char m_56[12];
    long long m_time;
    CSyncProgress m_progress;
    char m_80[136 - 80];
    CSyncEventSource *m_events;
    CHBList<CSyncRequest> m_pending;
    CSyncListener *m_notify;
};

CSyncRequest::CSyncRequest() : m_msid(0), m_passes(0), m_time(0)
{
}

void clearRequests(CHBList<CSyncRequest> &requests) __asm__("FUN_0876fbb8");

extern const CHBTraceInfo traceSetEnabled __asm__("d_09cf9494");
extern const CHBTraceInfo traceRequestSync __asm__("d_09cf9410");
extern const char msgUpdatingPasses[] __asm__("s_0960159c");

void CPMMESyncMachine::requestSync(const long long &msid, int flags, const long long &time)
{
    unsigned passes = flags & 7;
    if ((int)passes > 0) {
        int busy = m_state == SYNC_STATE_RUNNING || m_state == SYNC_STATE_3;
        if (busy && msid == m_msid)
            return;
        for (int i = 0; i < m_pending.count(); i++) {
            if (msid == m_pending[i].m_msid)
                return;
        }
        CSyncRequest request;
        request.m_msid = msid;
        request.m_passes = SYNC_PASS_8;
        request.m_time = time;
        if (passes & 1)
            request.m_passes = SYNC_PASS_8 | SYNC_PASS_FILES;
        if ((passes >> 1) & 1)
            request.m_passes |= SYNC_PASS_METADATA;
        if (passes >> 2)
            request.m_passes |= SYNC_PASS_PLAYLISTS;
        m_pending.append(request);
        if (m_notify) {
            CHBTrace trace(&traceRequestSync);
            trace.info(msgUpdatingPasses, request.m_msid, request.m_passes);
            update(1, &request);
        }
    }
}

void CPMMESyncMachine::update(int reason, const CSyncRequest *request)
{
    switch (reason) {
    case 2:
    case 3:
        if (m_msid == request->m_msid && m_52 == 0) {
            int found = 0;
            for (int i = 0; i < m_pending.count(); i++) {
                if (m_pending[i].m_msid == request->m_msid) {
                    found = 1;
                    m_pending[i].m_passes |= m_passes;
                    m_pending[i].m_time = m_time;
                    break;
                }
            }
            if (!found) {
                CSyncRequest r;
                r.m_msid = request->m_msid;
                r.m_passes = m_passes;
                r.m_time = m_time;
                m_pending.append(r);
            }
        }
        break;
    case 0:
        for (int i = 0; i < m_pending.count();) {
            if (m_pending[i].m_msid == request->m_msid)
                m_pending.remove(i, i);
            else
                i++;
        }
        break;
    }
    if (m_notify)
        m_notify->syncUpdated(reason);
}

void CPMMESyncMachine::setEnabled(int enabled)
{
    CHBTrace trace(&traceSetEnabled);
    if (m_enabled != enabled) {
        m_enabled = enabled;
        if (enabled) {
            m_events->addListener(0x80000001, this);
            m_events->addListener(0x80000000, this);
        } else {
            m_events->removeListener(this);
            m_16 = 0;
            m_state = 0;
            m_progress.clear();
            clearRequests(m_pending);
        }
    }
}
