/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CBrowserReadyEventC1Ev=0x083a47b8 _ZN18CBrowserReadyEventD1Ev=0x083a47c6 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __get_errno_ptr=0x0804acc0 strerror=0x080491bc htons=0x0804c6ac __udivdi3_i4=0x0804c428 connect=0x0804baf8 inet_addr=0x0804a940 timer_timeout=0x0804b900 */
#include "CHBEZPlusNet.h"

extern const char s_file[] __asm__("s_094e9ebc");
extern const char s_cancelled[] __asm__("s_094e9edc");
extern const char s_watchdog[] __asm__("s_094e9f44");
extern const char s_noTimeout[] __asm__("s_094e9fac");
extern const char s_noMutex[] __asm__("s_094e9ff0");
extern const char s_noList[] __asm__("s_094ea04c");
extern const char s_timeout[] __asm__("s_094ea090");
extern const char s_empty[] __asm__("s_094ea0d0");
extern const char s_target[] __asm__("s_094ea118");
extern const char s_timeoutFailed[] __asm__("s_094ea150");
extern const char s_connected[] __asm__("s_094ea1a0");
extern const char s_notFound[] __asm__("s_094ea1ec");
extern const char s_connectFailed[] __asm__("s_094ea23c");

extern const CHBTraceInfo traceConnect __asm__("d_09cd97d8");

struct in_addr {
    unsigned s_addr;
};

struct sockaddr_in {
    unsigned char sin_len;
    unsigned char sin_family;
    unsigned short sin_port;
    struct in_addr sin_addr;
    char sin_zero[8];
};

struct timespec {
    unsigned tv_sec;
    long tv_nsec;
};

struct sigevent {
    int sigev_notify;
    int m_4[3];
};

#define errno (*__get_errno_ptr())

extern "C" {
int *__get_errno_ptr();
char *strerror(int error);
int connect(int socket, const void *address, unsigned length);
unsigned inet_addr(const char *text);
unsigned short htons(unsigned short value);
int timer_timeout(int clock, int flags, const struct sigevent *event, const struct timespec *time, struct timespec *left);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbTickPeriod() __asm__("FUN_08084014");
unsigned long long hbGetTime(int clock) __asm__("FUN_080807f0");
unsigned long long hbGetElapsed(unsigned long long since) __asm__("FUN_08096730");

class CBrowserTimer {
public:
    CBrowserTimer() { m_start = hbGetTime(0); }
    unsigned long long elapsed() const { return hbGetElapsed(m_start); }

private:
    unsigned long long m_start;
};

class CBrowserReadyEvent {
public:
    CBrowserReadyEvent();
    ~CBrowserReadyEvent();
    void post() __asm__("FUN_083a2500");
};

class CHBEZPlusNetConnectJob {
public:
    virtual ~CHBEZPlusNetConnectJob();
    int execute() __asm__("FUN_083a2520");
    int isCancelled() const { return m_cancelled != 0; }

private:
    int m_4[4];
    int m_cancelled;
    int m_24[3];
    CBrowserConnectionList *m_connecting;
    CBrowserMutex *m_mutex;
    int m_timeout;
};

int CHBEZPlusNetConnectJob::execute()
{
    CHBTrace trace(&traceConnect);
    if (isCancelled()) {
        trace.info(s_cancelled);
        return 1;
    }
    if (hbTickPeriod() <= m_timeout) {
        trace.error(s_watchdog, hbTickPeriod(), m_timeout);
        m_timeout = hbTickPeriod() - 1;
        if (!m_timeout) {
            trace.error(s_noTimeout, m_timeout);
            m_timeout = 1;
        }
    }
    if (!m_mutex) {
        hbAssertFailed(93, s_file);
        trace.error(s_noMutex);
        if (m_connecting)
            m_connecting->clear();
        return 1;
    }
    if (!m_connecting) {
        hbAssertFailed(106, s_file);
        trace.error(s_noList);
        return 1;
    }
    struct sockaddr_in address;
    address.sin_family = 2;
    struct timespec time;
    time.tv_sec = (unsigned)m_timeout / 1000;
    time.tv_nsec = ((unsigned)m_timeout % 1000) * 1000000;
    trace.info(s_timeout, time.tv_sec, time.tv_nsec);
    int socket;
    if ((!m_mutex && (hbAssertFailed(129, s_file), 1)) || (!m_connecting && (hbAssertFailed(129, s_file), 1)))
        return 1;
    {
        CBrowserGuard guard(m_mutex);
        if (m_connecting->count() <= 0) {
            trace.info(s_empty, m_connecting->count());
            return 1;
        }
        socket = (*m_connecting)[0].m_socket;
        address.sin_addr.s_addr = inet_addr((*m_connecting)[0].m_address.c_str());
        address.sin_port = htons((*m_connecting)[0].m_port);
        const char *host = (*m_connecting)[0].m_address.c_str();
        const int &port = (*m_connecting)[0].m_port;
        trace.info(s_target, socket, address.sin_addr.s_addr, host, port);
    }
    struct sigevent signal;
    signal.sigev_notify = 5;
    CBrowserTimer timer;
    if (timer_timeout(2, 80, &signal, &time, 0) == -1)
        trace.warning(s_timeoutFailed, m_timeout, strerror(errno));
    int result = connect(socket, &address, sizeof(address));
    int error = errno;
    unsigned long long elapsed = timer.elapsed();
    trace.info(s_connected, socket, result, strerror(error), (unsigned)(elapsed / 1000000));
    if (result == 0) {
        if ((!m_mutex && (hbAssertFailed(183, s_file), 1)) || (!m_connecting && (hbAssertFailed(183, s_file), 1)))
            return 1;
        CBrowserGuard guard(m_mutex);
        int found = 0;
        for (int i = 0; i < m_connecting->count(); i++) {
            if (socket == (*m_connecting)[i].m_socket) {
                m_connecting->remove(i, i);
                found = 1;
            }
        }
        if (!found)
            trace.info(s_notFound, socket);
    } else {
        trace.error(s_connectFailed, socket, result, strerror(error));
        if ((!m_mutex && (hbAssertFailed(210, s_file), 1)) || (!m_connecting && (hbAssertFailed(210, s_file), 1)))
            return 1;
        CBrowserGuard guard(m_mutex);
        for (int i = 0; i < m_connecting->count(); i++) {
            if (socket == (*m_connecting)[i].m_socket)
                (*m_connecting)[i].m_state = 2;
        }
    }
    CBrowserReadyEvent().post();
    return 1;
}
