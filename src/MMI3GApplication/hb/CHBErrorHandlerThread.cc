/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CHBRunnableC2Ev=0x08082edc _ZTV21CHBErrorHandlerThread=0x093d4474 _ZN21CHBErrorHandlerThreadC1EPK17CHBThreadRegistryRKP7CHBListIiEj=0x0806bee4 _ZN18CHBWatchdogOptionsC1EiPKPKc=0x0806bf50 _ZN7CHBListIiE7reserveEi=0x0806ba88 _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN10CHBAddressC1ERK16CHBThreadAddressS2_=0x0806fe78 _ZN10CHBAddressD1Ev=0x0806b194 _ZN10CHBAddressC2ERK16CHBThreadAddressS2_=0x0806fe78 _ZN10CHBAddressD2Ev=0x0806b194 _ZN10CHBMessageC1ERK10CHBAddressiii=0x0806fb50 _ZN21CHBClassLoaderRequestC1EtPKci=0x0806c144 _Znwj=0x0807e738 strcmp=0x0804bcd4 strlen=0x0804cc08 getenv=0x08049494 */
#pragma interface
#include "CHBList.h"

extern "C" int strcmp(const char *a, const char *b);
extern "C" unsigned strlen(const char *text);
extern "C" char *getenv(const char *name);
void *operator new(__SIZE_TYPE__ size) throw();

extern const char disableWatchdog[] __asm__("s_093d4554");
extern const char enableWatchdog[] __asm__("s_093d4568");
extern const char enableKernelTrace[] __asm__("s_093d457c");
extern const char disableKernelTrace[] __asm__("s_093d4594");
extern const char kernelTraceVariable[] __asm__("s_093d45ac");
extern const char trueText[] __asm__("s_093d45c8");
struct CHBCaseEntry {
    char m_character;
    char m_high;
};

extern const CHBCaseEntry *const upperCase __asm__("d_09a610f8");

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

template <> void CHBList<int>::append(const int &value) __asm__("FUN_0806bec8");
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

int hbThreadId() __asm__("FUN_08083014");

class CHBThreadAddress {
public:
    CHBThreadAddress(int thread, int process);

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

struct CHBLocalAddress {
    CHBLocalAddress(const CHBThreadAddress &to) : m_self(hbThreadId(), 0), m_address(m_self, to) {}
    operator const CHBAddress &() const { return m_address; }

    CHBThreadAddress m_self;
    CHBAddress m_address;
};

class CHBArguments {
public:
    void add(const char *text) __asm__("FUN_0806c7b4");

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

extern const CHBThreadAddress mainProcess __asm__("d_09a6b3b0");
const CHBThreadAddress *hbLoadClass(const CHBThreadAddress &loader, const char *name, int count,
                                    const char *const *arguments) __asm__("FUN_0806b3e4");

const CHBThreadAddress *hbLoadClass(const CHBThreadAddress &loader, const char *name, int count,
                                    const char *const *arguments)
{
    const CHBThreadAddress *result = 0;
    if (count < 0)
        count = 0;
    if (&loader != &mainProcess) {
        result = &loader;
        CHBLocalAddress address(loader);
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
