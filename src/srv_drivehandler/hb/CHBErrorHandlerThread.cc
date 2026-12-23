/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN11CHBRunnableC2Ev=0x080596e0 _ZTV21CHBErrorHandlerThread=0x08075dd4 _ZN21CHBErrorHandlerThreadC1EPK17CHBThreadRegistryRKP7CHBListIiEj=0x08047704 _ZN18CHBWatchdogOptionsC1EiPKPKc=0x08047770 _ZN7CHBListIiE7reserveEi=0x080472a8 _ZN16CHBThreadAddressC1Eii=0x0804c364 _ZN10CHBAddressC1ERK16CHBThreadAddressS2_=0x08049d20 _ZN10CHBAddressD1Ev=0x080467d0 _ZN10CHBMessageC1ERK10CHBAddressiii=0x080499f8 _ZN21CHBClassLoaderRequestC1EtPKci=0x080479a0 _Znwj=0x080550a0 */
#pragma interface
#include "CHBList.h"

extern "C" int strcmp(const char *a, const char *b);
extern "C" unsigned strlen(const char *text);
extern "C" char *getenv(const char *name);

extern const char disableWatchdog[] __asm__("s_08075eb4");
extern const char enableWatchdog[] __asm__("s_08075ec8");
extern const char enableKernelTrace[] __asm__("s_08075edc");
extern const char disableKernelTrace[] __asm__("s_08075ef4");
extern const char kernelTraceVariable[] __asm__("s_08075f0c");
extern const char trueText[] __asm__("s_08075f28");
struct CHBCaseEntry {
    char m_character;
    char m_high;
};

extern const CHBCaseEntry *const upperCase __asm__("d_0807ffa8");

class CHBRunnable {
public:
    CHBRunnable();
    virtual ~CHBRunnable();

private:
    int m_4;
};

class CHBThreadRegistry;

class CHBErrorHandlerThread : public CHBRunnable {
public:
    CHBErrorHandlerThread(const CHBThreadRegistry *registry, CHBList<int> *const &timeouts, unsigned count);
    virtual ~CHBErrorHandlerThread();

private:
    const CHBThreadRegistry *m_registry;
    int m_stopped;
    CHBList<int> *m_timeouts;
};

template <> void CHBList<int>::append(const int &value) __asm__("FUN_080476e8");
template <> void CHBList<int>::reserve(int n);

CHBErrorHandlerThread::CHBErrorHandlerThread(const CHBThreadRegistry *registry, CHBList<int> *const &timeouts,
                                             unsigned count)
    : m_registry(registry), m_stopped(0), m_timeouts(timeouts)
{
    m_timeouts->reserve(count);
    for (unsigned i = 0; i < count; i++)
        m_timeouts->append(0);
}

class CHBWatchdogOptions {
public:
    CHBWatchdogOptions(int count, const char *const *arguments);

private:
    int m_watchdog;
    int m_kernelTrace;
};

static inline bool isFull(unsigned i)
{
    return i > 3;
}

CHBWatchdogOptions::CHBWatchdogOptions(int count, const char *const *arguments) : m_watchdog(1), m_kernelTrace(0)
{
    for (int i = 0; i < count; i++) {
        if (strcmp(arguments[i], disableWatchdog) == 0)
            m_watchdog = 0;
        else if (strcmp(arguments[i], enableWatchdog) == 0)
            m_watchdog = 1;
        else if (strcmp(arguments[i], enableKernelTrace) == 0)
            m_kernelTrace = 1;
        else if (strcmp(arguments[i], disableKernelTrace) == 0)
            m_kernelTrace = 0;
    }
    const char *value = getenv(kernelTraceVariable);
    if (value) {
        char upper[5];
        upper[4] = 0;
        for (unsigned i = 0; i < strlen(value) && !isFull(i); i++)
            upper[i] = upperCase[(int)value[i]].m_character;
        m_kernelTrace = strcmp(upper, trueText) == 0;
    }
}

int hbThreadId() __asm__("FUN_08059818");

class CHBThreadAddress {
public:
    CHBThreadAddress(int thread, int process);
    CHBThreadAddress(const CHBThreadAddress &other);

    int m_process;
    unsigned short m_thread;
};

class CHBAddress {
public:
    CHBAddress(const CHBThreadAddress &from, const CHBThreadAddress &to);
    ~CHBAddress();

private:
    int m_0[4];
};

class CHBMessage {
public:
    CHBMessage(const CHBAddress &address, int id, int a, int b);
    virtual ~CHBMessage();
    virtual void vf8();
    virtual void send();

private:
    int m_4[13];
};

class CHBArguments {
public:
    void add(const char *text) __asm__("FUN_08048208");

private:
    int m_0[5];
};

class CHBClassLoaderRequest {
public:
    CHBClassLoaderRequest(unsigned short thread, const char *name, int count);
    virtual ~CHBClassLoaderRequest();
    virtual void vf8();
    virtual void send();

    int m_4[5];
    CHBArguments m_arguments;
};

extern const CHBThreadAddress mainProcess __asm__("d_08080504");
const CHBThreadAddress *hbLoadClass(const CHBThreadAddress &loader, const char *name, int count,
                                    const char *const *arguments) __asm__("FUN_08046a04");

const CHBThreadAddress *hbLoadClass(const CHBThreadAddress &loader, const char *name, int count,
                                    const char *const *arguments)
{
    const CHBThreadAddress *result = 0;
    if (count < 0)
        count = 0;
    if (&loader != &mainProcess) {
        result = &loader;
        CHBThreadAddress self(hbThreadId(), 0);
        CHBAddress address(self, loader);
        CHBMessage *message = new CHBMessage(address, 0x103, 0, 0);
        message->send();
        short thread = loader.m_thread;
        CHBClassLoaderRequest *request = new CHBClassLoaderRequest(thread, name, count);
        for (int i = 0; (count > i) & (arguments != 0); i++)
            request->m_arguments.add(arguments[i]);
        request->send();
    }
    return result;
}
