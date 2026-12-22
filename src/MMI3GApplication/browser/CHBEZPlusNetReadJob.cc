/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CBrowserReadyEventC1Ev=0x083a47b8 _ZN18CBrowserReadyEventD1Ev=0x083a47c6 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c select=0x08049f30 */
#include "CHBEZPlusNet.h"

extern const char s_file[] __asm__("s_094ea340");
extern const char s_cancelled[] __asm__("s_094ea410");
extern const char s_empty[] __asm__("s_094ea468");
extern const char s_attempts[] __asm__("s_094ea4a8");
extern const char s_start[] __asm__("s_094ea4e4");
extern const char s_descriptor[] __asm__("s_094ea518");
extern const char s_highest[] __asm__("s_094ea53c");
extern const char s_cancelledSelect[] __asm__("s_094ea560");
extern const char s_selectError[] __asm__("s_094ea5bc");
extern const char s_notReady[] __asm__("s_094ea5ec");
extern const char s_ready[] __asm__("s_094ea624");
extern const char s_readyLocked[] __asm__("s_094ea654");
extern const char s_count[] __asm__("s_094ea684");
extern const char s_socketReady[] __asm__("s_094ea6ac");
extern const char s_socketNotReady[] __asm__("s_094ea6e8");
extern const char s_continue[] __asm__("s_094ea728");
extern const char s_stop[] __asm__("s_094ea774");

extern const CHBTraceInfo traceRead __asm__("d_09cd97f0");

struct timeval {
    int tv_sec;
    int tv_usec;
};

struct fd_set {
    int fds_bits[8];
};

#define NFDBITS 32U
#define FD_SET(n, p) ((p)->fds_bits[(n) / NFDBITS] |= (1 << ((n) % NFDBITS)))
#define FD_ISSET(n, p) (((p)->fds_bits[(n) / NFDBITS] >> ((n) % NFDBITS)) & 1)
#define FD_ZERO(p) clearMemory(p, 0, sizeof(*(p)))

extern "C" int select(int count, fd_set *readable, fd_set *writable, fd_set *failed, struct timeval *timeout);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *clearMemory(void *target, int value, unsigned size) __asm__("FUN_0804b7cc");

class CBrowserReadyEvent {
public:
    CBrowserReadyEvent();
    ~CBrowserReadyEvent();
    void post() __asm__("FUN_083a2500");
};

class CHBEZPlusNetReadJob {
public:
    virtual ~CHBEZPlusNetReadJob();
    int execute() __asm__("FUN_083a2c84");
    int isCancelled() const { return m_cancelled != 0; }

private:
    int m_4[4];
    int m_cancelled;
    int m_24[3];
    CBrowserSocketList *m_reading;
    CBrowserMutex *m_mutex;
    unsigned m_timeout;
    int m_48;
    unsigned m_maximumAttempts;
    unsigned m_attempts;
};

int CHBEZPlusNetReadJob::execute()
{
    CHBTrace trace(&traceRead);
    if (isCancelled()) {
        trace.info(s_cancelled);
        return 1;
    }
    if ((!m_mutex && (hbAssertFailed(81, s_file), 1)) || (!m_reading && (hbAssertFailed(81, s_file), 1)))
        return 1;
    {
        CBrowserGuard guard(m_mutex);
        if (m_reading->count() <= 0) {
            trace.warning(s_empty, m_reading->count());
            return 1;
        }
    }
    m_attempts++;
    if (m_maximumAttempts && m_attempts > m_maximumAttempts - 1) {
        if ((!m_mutex && (hbAssertFailed(97, s_file), 1)) || (!m_reading && (hbAssertFailed(97, s_file), 1)))
            return 1;
        CBrowserGuard guard(m_mutex);
        m_reading->resize(0);
        trace.info(s_attempts, m_attempts, m_maximumAttempts);
        CBrowserReadyEvent().post();
        return 1;
    }
    int highest = 0;
    fd_set readable;
    FD_ZERO(&readable);
    if ((!m_mutex && (hbAssertFailed(117, s_file), 1)) || (!m_reading && (hbAssertFailed(117, s_file), 1)))
        return 1;
    {
        CBrowserGuard guard(m_mutex);
        trace.info(s_start, m_reading->count());
        for (int i = 0; i < m_reading->count(); i++) {
            trace.info(s_descriptor, i, (*m_reading)[i]);
            FD_SET((*m_reading)[i], &readable);
            if (highest < (*m_reading)[i])
                highest = (*m_reading)[i];
        }
    }
    trace.info(s_highest, highest);
    struct timeval timeout;
    timeout.tv_sec = m_timeout / 1000;
    timeout.tv_usec = (m_timeout % 1000) * 1000;
    int result = select(highest + 1, &readable, 0, 0, &timeout);
    if (isCancelled()) {
        trace.info(s_cancelledSelect, this);
        return 1;
    }
    switch (result) {
    case -1: {
        trace.warning(s_selectError);
        if ((!m_mutex && (hbAssertFailed(159, s_file), 1)) || (!m_reading && (hbAssertFailed(159, s_file), 1)))
            return 1;
        CBrowserGuard guard(m_mutex);
        m_reading->resize(0);
        CBrowserReadyEvent().post();
        return 1;
    }
    case 0:
        trace.info(s_notReady);
        return 0;
    default:
        trace.info(s_ready);
        if ((!m_mutex && (hbAssertFailed(184, s_file), 1)) || (!m_reading && (hbAssertFailed(184, s_file), 1)))
            return 1;
        CBrowserGuard guard(m_mutex);
        trace.info(s_readyLocked);
        trace.info(s_count, m_reading->count());
        for (int i = m_reading->count() - 1; i >= 0; i--) {
            if (FD_ISSET((*m_reading)[i], &readable)) {
                trace.info(s_socketReady, (*m_reading)[i], i);
                m_reading->remove(i, i);
            } else {
                trace.info(s_socketNotReady, (*m_reading)[i], i);
            }
        }
        CBrowserReadyEvent event;
        event.post();
        if (m_reading->count() > 0) {
            trace.info(s_continue, m_reading->count());
            return 0;
        }
        trace.info(s_stop);
        return 1;
    }
}
