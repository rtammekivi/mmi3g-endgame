/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CBrowserResolveResultC1ERKiRK9CHBStringRKj=0x083a5778 _ZN21CBrowserResolveResultD1Ev=0x083a57a8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __get_errno_ptr=0x0804acc0 */
#define errno (*__get_errno_ptr())
#include "CHBString.h"
#include "CHBTrace.h"

extern const char s_noTimeout[] __asm__("s_094ea8d0");
extern const char s_resolving[] __asm__("s_094ea914");
extern const char s_timeoutFailed[] __asm__("s_094ea93c");
extern const char s_port[] __asm__("s_094ea988");
extern const char s_systemError[] __asm__("s_094ea98c");
extern const char s_dnsError[] __asm__("s_094ea9b8");
extern const char s_succeeded[] __asm__("s_094ea9e0");

extern const CHBTraceInfo traceJob __asm__("d_09cd9808");

struct BrowserTime {
    unsigned m_seconds;
    long m_nanoseconds;
};

struct BrowserSignal {
    int m_notify;
    int m_0[3];
};

struct BrowserSocketAddress {
    char m_length;
    char m_family;
    char m_0[2];
    unsigned char m_address[4];
};

struct BrowserAddressInfo {
    int m_flags;
    int m_family;
    int m_socketType;
    int m_protocol;
    int m_length;
    char *m_name;
    BrowserSocketAddress *m_address;
    BrowserAddressInfo *m_next;
};

extern "C" int *__get_errno_ptr();
unsigned hbTickPeriod() __asm__("FUN_08084014");
void *clearMemory(void *target, int value, unsigned size) __asm__("FUN_0804b7cc");
const char *errorText(int error) __asm__("FUN_080491bc");
const char *dnsErrorText(int error) __asm__("FUN_0804b104");
int setKernelTimeout(int clock, int flags, const BrowserSignal *signal, const BrowserTime *time, BrowserTime *left)
    __asm__("FUN_0804b900");
int resolveAddress(const char *host, const char *service, const BrowserAddressInfo *hints, BrowserAddressInfo **result)
    __asm__("FUN_0804a48c");
void releaseAddress(BrowserAddressInfo *info) __asm__("FUN_0804c2a0");

class CBrowserResolveResult {
public:
    CBrowserResolveResult(const int &ticket, const CHBString &host, const unsigned &address);
    ~CBrowserResolveResult();
    void post() __asm__("FUN_083a340c");

private:
    int m_ticket;
    CHBString m_host;
    unsigned m_address;
};

class CBrowserResolveJob {
public:
    virtual ~CBrowserResolveJob();
    int execute() __asm__("FUN_083a342c");

private:
    int m_4[8];
    int m_ticket;
    CHBString m_host;
    unsigned m_address;
};

int CBrowserResolveJob::execute()
{
    CHBTrace trace(&traceJob);
    BrowserAddressInfo *info = 0;
    BrowserAddressInfo hints;
    clearMemory(&hints, 0, sizeof(hints));
    hints.m_family = 2;
    hints.m_socketType = 1;
    unsigned timeout = hbTickPeriod() - 1;
    if (!timeout) {
        trace.error(s_noTimeout, timeout);
        timeout = 1;
    }
    BrowserSignal signal;
    BrowserTime time;
    time.m_seconds = timeout / 1000;
    time.m_nanoseconds = (timeout - time.m_seconds * 1000) * 1000000;
    signal.m_notify = 5;
    trace.info(s_resolving, m_host.c_str());
    if (setKernelTimeout(2, 80, &signal, &time, 0) == -1)
        trace.warning(s_timeoutFailed, timeout, errorText(errno));
    int error = resolveAddress(m_host.c_str(), s_port, &hints, &info);
    if (error) {
        m_address = 0;
        if (error == 11)
            trace.warning(s_systemError, errorText(errno));
        else
            trace.warning(s_dnsError, dnsErrorText(error));
    } else {
        m_address = info->m_address->m_address[0] << 24 | info->m_address->m_address[1] << 16
            | info->m_address->m_address[2] << 8 | info->m_address->m_address[3];
        trace.info(s_succeeded, info->m_address->m_address[0], info->m_address->m_address[1],
            info->m_address->m_address[2], info->m_address->m_address[3], m_address);
    }
    if (info)
        releaseAddress(info);
    CBrowserResolveResult(m_ticket, m_host, m_address).post();
    return 1;
}
