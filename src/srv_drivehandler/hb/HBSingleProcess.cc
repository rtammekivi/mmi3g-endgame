/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN14CHBApplicationC1Ei=0x0805b420 _ZN18CHBWatchdogOptionsC1EiPPc=0x08047770 _ZN13CHBAbortTimerC1Ev=0x08055238 _ZN13CHBAbortTimerD1Ev=0x08055274 _ZN12CHBSharedKeyC1Ev=0x0805b5ac _ZN12CHBSharedKeyD1Ev=0x0805b610 _ZN14CHBTimerServerC1EP14CHBTimerStatusiP13CHBTimerTableiPKcP14CHBApplication=0x08048278 _ZN14CHBTimerServerD1Ev=0x08048320 _ZN8CHBMutexD2Ev=0x080583c4 _ZN16CHBErrorReceiverC1Eii=0x08047160 _ZN7CHBListIiEC1Ei=0x08044970 _ZN7CHBListIiED1Ev=0x08043bc4 _ZN14CHBTraceConfigC1Ev=0x08049038 _ZN14CHBTraceConfigD1Ev=0x08049138 _ZN19CHBTraceEnvironmentC1EiPPcPKcPKv=0x08048918 _ZN19CHBTraceEnvironmentD1Ev=0x0804893c _ZN16CHBQueueNotifierC1Eitttttt=0x08046c98 _ZN16CHBQueueNotifierD1Ev=0x08046ea0 _ZN16CHBThreadAddressC1Eti=0x0804c9a4 _ZN15CHBStateRequestC1EtPi=0x08048630 _ZN15CHBStateRequestD1Ev=0x08048668 */
#pragma interface
#include "CHBTrace.h"

extern "C" {
unsigned __stackavail();
void *memset(void *to, int value, unsigned size);
int ChannelCreate(unsigned flags);
int ChannelDestroy(int channel);
int ConnectAttach(unsigned node, int process, int channel, unsigned index, int flags);
int ConnectDetach(int connection);
}

enum { THREAD_CURRENT = 0xffff, THREAD_NONE = 0x7fff };

struct CHBThreadEntry {
    const char *m_name;
    void *m_create;
    int m_count;
};

struct CHBProcessConfig {
    const char *m_mainThread;
    int m_4;
    int m_8;
    int m_12;
    const char *m_watchdogThread;
    const char *m_20;
    const char *m_traceThread;
    int m_28;
    int m_32;
    int m_threads;
    int m_contexts;
    const CHBThreadEntry *m_entries;
    unsigned short m_process;
    unsigned short m_instance;
    unsigned m_checksum;
    int m_shutdownTime;
};

extern const char enabledText[] __asm__("s_080753bc");
extern const char disabledText[] __asm__("s_080753c4");

class CHBSystem {
public:
    virtual void vf0();
    virtual void vf4();
    virtual int processInformation();
};

class CHBApplication {
public:
    CHBApplication(int information);
    void shutdown() __asm__("FUN_0805b578");
    const char *processName() const
    {
        return m_process >= 0 && (unsigned)m_process < m_processCount && m_processNames ? m_processNames[m_process] : 0;
    }

    int m_0;
    int m_process;
    int m_timers;
    int m_12[2];
    unsigned m_processCount;
    const char **m_processNames;
    int m_threads;
    int m_32[5];
    unsigned m_checksum;
};

class CHBWatchdogOptions {
public:
    CHBWatchdogOptions(int count, char **arguments);
    CHBWatchdogOptions(const CHBWatchdogOptions &other);

    int watchdog() const { return m_watchdog; }
    const char *watchdogText() const { return m_watchdog ? enabledText : disabledText; }

    int m_watchdog;
    int m_kernelTrace;
};

class CHBAbortTimer {
public:
    CHBAbortTimer();
    ~CHBAbortTimer();
    void start(unsigned milliseconds) __asm__("FUN_080552b0");

private:
    int m_timer;
};

class CHBSharedKey {
public:
    CHBSharedKey();
    ~CHBSharedKey();

private:
    int m_0[3];
};

class CHBTimerTable;

struct CHBThreadEnvironment {
    const char *m_mainThread;
    const char *m_name;
    int m_threads;
    int m_connection;
    int m_application;
    CHBTimerTable *m_timers;
    int m_watchdog;
    int m_process;
    CHBSharedKey *m_key;
};

struct CHBTimerStatus {
    int m_requester;
    int m_restart;
};

class CHBStateRequest;

class CHBTimerServer {
public:
    CHBTimerServer(CHBTimerStatus *status, int threads, CHBTimerTable *timers, int process, const char *name,
                   CHBApplication *application);
    ~CHBTimerServer();
    void run(CHBStateRequest &request) __asm__("FUN_080483e8");

private:
    int m_0[21];
};

class CHBMutex {
public:
    ~CHBMutex();

private:
    int m_0[2];
};

class CHBErrorReceiver : public CHBMutex {
public:
    CHBErrorReceiver(int channel, int connection);
    void setThread(unsigned short thread) __asm__("FUN_08047198");

private:
    int m_8[3];
};

template <class T> class CHBList {
public:
    CHBList(int count);
    ~CHBList();

private:
    int m_0[4];
};

template <class T> class CHBHandover {
public:
    CHBHandover(T *object) : m_object(object) {}
    ~CHBHandover() { m_object = 0; }

private:
    T *m_object;
};

class CHBTraceConfig {
public:
    CHBTraceConfig();
    ~CHBTraceConfig();

private:
    int m_0[2];
};

class CHBTraceEnvironment {
public:
    CHBTraceEnvironment(int count, char **arguments, const char *process, const void *table);
    ~CHBTraceEnvironment();

private:
    int m_0[11];
};

class CHBThreadContext {
    int m_0[39];
};

class CHBQueueNotifier {
public:
    CHBQueueNotifier(int id, unsigned short a, unsigned short b, unsigned short c, unsigned short d, unsigned short e,
                     unsigned short f);
    ~CHBQueueNotifier();
    bool close(unsigned short &id) __asm__("FUN_08046bf8");
    bool closeAll() __asm__("FUN_08046e38");
    bool add(unsigned short id) __asm__("FUN_0804701c");

    int m_0[3];
    unsigned short m_queueId;
    unsigned short m_14;
    unsigned short m_watchdog;
    unsigned short m_18;
    unsigned short m_20;
    unsigned short m_trace;
    unsigned short m_24;
    unsigned short m_26;
};

class CHBThreadAddress {
public:
    CHBThreadAddress(unsigned short process, int instance);
    CHBThreadAddress(const CHBThreadAddress &other);

    int m_process;
    unsigned short m_thread;
};

class CHBStateRequest {
public:
    CHBStateRequest(const unsigned short thread, int *state);
    ~CHBStateRequest();

private:
    int m_0[3];
};

struct CHBAbortHandler {
    void (*m_abort)();
    int m_argument;
};

extern int kernelTraceEnabled __asm__("d_0807fa98");
extern const CHBTraceInfo processTrace __asm__("d_0808010c");
extern const int startupPriority __asm__("d_08077610");
extern const int runPriority __asm__("d_08077614");
extern const CHBAbortHandler terminateHandler __asm__("d_08077998");
extern const CHBAbortHandler exitHandler __asm__("d_08077990");
extern const char unknownName[] __asm__("s_080753b0");
extern const char startedFormat[] __asm__("s_080753d0");
extern const char versionFormat[] __asm__("s_080753f8");
extern const char version[] __asm__("s_08075410");
extern const char processFailed[] __asm__("s_08075420");
extern const char contextsFailed[] __asm__("s_08075444");
extern const char timersFailed[] __asm__("s_08075470");
extern const char channelFailed[] __asm__("s_0807548c");
extern const char connectionFailed[] __asm__("s_080754a8");
extern const char threadingFailed[] __asm__("s_080754c8");
extern const char componentsFailed[] __asm__("s_080754ec");
extern const char controllerFailed[] __asm__("s_08075510");
extern const char startingStartup[] __asm__("s_08075538");
extern const char startingWatchdog[] __asm__("s_08075554");
extern const char watchdogFailed[] __asm__("s_08075570");
extern const char fileName[] __asm__("s_08075590");
extern const char startingTrace[] __asm__("s_080755a4");
extern const char traceFailed[] __asm__("s_080755c4");
extern const char startingServices[] __asm__("s_080755e0");
extern const char serviceFailed[] __asm__("s_080755fc");
extern const char startingApplication[] __asm__("s_08075618");
extern const char increaseFailed[] __asm__("s_08075630");
extern const char applicationFailed[] __asm__("s_08075658");
extern const char startupFinished[] __asm__("s_08075674");
extern const char reduceFailed[] __asm__("s_080756b4");
extern const char startingShutdown[] __asm__("s_080756e4");
extern const char stoppingServices[] __asm__("s_08075700");
extern const char servicesNotJoined[] __asm__("s_0807571c");
extern const char stoppingTrace[] __asm__("s_0807573c");
extern const char traceNotJoined[] __asm__("s_08075758");
extern const char stoppingWatchdog[] __asm__("s_08075774");
extern const char watchdogNotJoined[] __asm__("s_08075790");
extern const char shutdownFinished[] __asm__("s_080757ac");
extern const char teardownFailed[] __asm__("s_080757c8");
extern const char restarting[] __asm__("s_080757f0");
extern const char restartRefused[] __asm__("s_08075808");
extern const char restartRefusedLog[] __asm__("s_08075828");
extern const char controllerNotRemoved[] __asm__("s_08075858");
extern const char timersNotDestroyed[] __asm__("s_08075880");
extern const char terminating[] __asm__("s_0807589c");

CHBSystem *hbSystem() __asm__("FUN_08060b10");
const void *hbTraceTable() __asm__("FUN_08060b5c");
int hbDescribeThread() __asm__("FUN_08045a60");
void hbSetThreadDescriber(int (*describe)()) __asm__("FUN_080553dc");
void hbErrorLog(int code, int level, const char *format, ...) __asm__("FUN_08059664");
int hbProcessId() __asm__("FUN_080571a0");
void hbTraceDataFormat(unsigned checksum, int process, int number) __asm__("FUN_08056248");
bool hbSetupProcess() __asm__("FUN_0805835c");
int hbReportSystemError(const char *text, int quiet) __asm__("FUN_080469d4");
int hbReportError(const char *text, int quiet) __asm__("FUN_080469bc");
CHBTimerTable *hbCreateTimers(unsigned count) __asm__("FUN_08055be4");
bool hbDestroyTimers(CHBTimerTable *timers) __asm__("FUN_08055e08");
void hbStartHeapServer() __asm__("FUN_08054e10");
void hbStopHeapServer() __asm__("FUN_08054f68");
bool hbSetupThreading(const CHBThreadEnvironment &environment) __asm__("FUN_0805a078");
bool hbTeardownThreading() __asm__("FUN_0805a21c");
bool hbSetupComponents() __asm__("FUN_0804dbe0");
bool hbInstallController(CHBTimerServer *server) __asm__("FUN_0804566c");
void hbReserveDispatchers(unsigned size) __asm__("FUN_0804e350");
void hbReleaseDispatchers() __asm__("FUN_0804e310");
void constructContexts(CHBThreadContext *first, int count, CHBTimerTable *timers) __asm__("FUN_08044924");
void destroyContexts(CHBThreadContext *first, int count) __asm__("FUN_08044a98");
void hbAbortProcess() __asm__("FUN_08044908");
void hbSetAbortHandler(void (*handler)(), int argument) __asm__("FUN_08058c34");
void hbSetAbortHandler(const CHBAbortHandler &handler) __asm__("FUN_08058c58");
unsigned short hbStartWatchdog(CHBErrorReceiver &receiver, CHBHandover<CHBList<int> > &timeouts, const int &threads,
                               const char *name) __asm__("FUN_080449a0");
unsigned short hbStartTrace(CHBHandover<CHBThreadContext> &context, CHBTraceEnvironment &environment,
                            CHBTraceConfig &config, const char *name) __asm__("FUN_080449f0");
unsigned short hbStartService(CHBHandover<CHBThreadContext> &context, void *const &create, const int &count,
                              const CHBThreadAddress &address, CHBTraceConfig &config,
                              const char *name) __asm__("FUN_08044a40");
void hbReportStatus() __asm__("FUN_080462c8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
bool hbSetPriority(int priority, unsigned thread) __asm__("FUN_08059f8c");
const CHBThreadAddress *hbLoadClass(const CHBThreadAddress &loader, int restarts, int count,
                                    char **arguments) __asm__("FUN_08046a04");

static inline int createChannel(int &channel)
{
    channel = ChannelCreate(2);
    return channel != -1;
}

static inline int attach(int &connection, int channel)
{
    int process = hbProcessId();
    connection = ConnectAttach(0, process, channel, 0x40000000, 1);
    return connection != -1;
}

#define ALLOCATE(size) ((size) < __stackavail() ? __builtin_alloca(size) : 0)
#define CONTEXTS_SIZE(config) ((config).m_contexts * sizeof(CHBThreadContext))

int hbRunProcess(const CHBProcessConfig &config, int count, char **arguments) __asm__("FUN_08044ad8");

int hbRunProcess(const CHBProcessConfig &config, int count, char **arguments)
{
    CHBApplication application(hbSystem()->processInformation());
    application.m_checksum = config.m_checksum;
    const char *name = unknownName;
    if (const char *processName = application.processName())
        name = processName;
    hbSetThreadDescriber(hbDescribeThread);
    CHBWatchdogOptions options(count - 1, arguments + 1);
    kernelTraceEnabled = options.m_kernelTrace;
    hbErrorLog(0, 5, startedFormat, name, options.watchdogText());
    int error = 0;
    hbTraceDataFormat(application.m_checksum, hbProcessId(), application.m_process);
    CHBTrace trace(&processTrace);
    trace.info(versionFormat, version);
    int restarts = 0;
    if (!hbSetupProcess())
        error = hbReportSystemError(processFailed, error);
    CHBThreadContext *contexts =
        CONTEXTS_SIZE(config) ? (CHBThreadContext *)ALLOCATE(CONTEXTS_SIZE(config)) : 0;
    if (!contexts)
        error = hbReportError(contextsFailed, error);
    if (!error) {
        int restart;
        do {
            {
                int channel = -1;
                int connection = -1;
                CHBAbortTimer abortTimer;
                CHBTimerTable *timers = hbCreateTimers(config.m_contexts + application.m_timers);
                hbStartHeapServer();
                if (!timers)
                    error = hbReportSystemError(timersFailed, 0);
                if (!createChannel(channel))
                    error = hbReportSystemError(channelFailed, error);
                if (!attach(connection, channel))
                    error = hbReportSystemError(connectionFailed, error);
                CHBSharedKey key;
                CHBThreadEnvironment environment;
                memset(&environment, 0, sizeof(environment));
                environment.m_mainThread = config.m_mainThread;
                environment.m_name = name;
                environment.m_threads = application.m_threads;
                environment.m_connection = connection;
                environment.m_application = application.m_0;
                environment.m_timers = timers;
                environment.m_watchdog = options.watchdog();
                environment.m_process = application.m_process;
                environment.m_key = &key;
                if (!hbSetupThreading(environment))
                    error = hbReportError(threadingFailed, error);
                if (!hbSetupComponents())
                    error = hbReportError(componentsFailed, error);
                CHBTimerStatus status = {0, 0};
                if (((error == 0) & (contexts != 0)) && timers) {
                    CHBTimerServer server(&status, application.m_threads, timers, application.m_process, name,
                                          &application);
                    if (!hbInstallController(&server))
                        error = hbReportError(controllerFailed, error);
                    trace.info(startingStartup);
                    hbReserveDispatchers(application.m_threads);
                    constructContexts(contexts, config.m_contexts, timers);
                    hbSetAbortHandler(hbAbortProcess, 0);
                    trace.info(startingWatchdog);
                    CHBErrorReceiver receiver(channel, connection);
                    receiver.setThread(config.m_process);
                    CHBList<int> timeouts(application.m_threads);
                    CHBHandover<CHBList<int> > handover(&timeouts);
                    unsigned short watchdog =
                        hbStartWatchdog(receiver, handover, application.m_threads, config.m_watchdogThread);
                    if (watchdog == THREAD_NONE)
                        error = hbReportError(watchdogFailed, error);
                    CHBTraceConfig traceConfig;
                    CHBTraceEnvironment traceEnvironment(
                        count, arguments, application.m_processNames[application.m_process], hbTraceTable());
                    CHBThreadContext *context = contexts;
                    if (context >= contexts + config.m_contexts)
                        hbAssertFailed(248, fileName);
                    trace.info(startingTrace);
                    unsigned short traceThread;
                    {
                        CHBHandover<CHBThreadContext> next(context++);
                        traceThread = hbStartTrace(next, traceEnvironment, traceConfig, config.m_traceThread);
                        if (traceThread == THREAD_NONE)
                            error = hbReportError(traceFailed, error);
                        hbReportStatus();
                    }
                    CHBQueueNotifier notifier(config.m_threads, watchdog, THREAD_NONE, THREAD_NONE, traceThread,
                                              THREAD_NONE, THREAD_NONE);
                    trace.info(startingServices);
                    const CHBThreadEntry *entry = config.m_entries;
                    const CHBThreadEntry *end = entry + config.m_threads;
                    CHBThreadAddress address(config.m_process, config.m_instance);
                    for (; entry != end; entry++) {
                        if (context >= contexts + config.m_contexts)
                            hbAssertFailed(274, fileName);
                        CHBHandover<CHBThreadContext> next(context++);
                        unsigned short service = hbStartService(next, entry->m_create, entry->m_count, address,
                                                                traceConfig, entry->m_name);
                        if (!notifier.add(service))
                            error = hbReportError(serviceFailed, error);
                    }
                    trace.info(startingApplication);
                    if (!hbSetPriority(startupPriority, THREAD_CURRENT))
                        error = hbReportError(increaseFailed, error);
                    const CHBThreadAddress *loader;
                    bool started = !error && (loader = hbLoadClass(address, restarts, count, arguments)) != 0;
                    if (!started) {
                        error = hbReportError(applicationFailed, error);
                    } else {
                        trace.info(startupFinished);
                        int state = 0;
                        unsigned short thread = loader->m_thread;
                        CHBStateRequest request(thread, &state);
                        server.run(request);
                        receiver.setThread(THREAD_NONE);
                        if (state)
                            error = -1;
                    }
                    if (!hbSetPriority(runPriority, THREAD_CURRENT))
                        error = hbReportError(reduceFailed, error);
                    trace.info(startingShutdown);
                    if (config.m_shutdownTime != -1 && options.m_watchdog)
                        abortTimer.start(config.m_shutdownTime);
                    trace.info(stoppingServices);
                    if (!notifier.closeAll())
                        error = hbReportError(servicesNotJoined, error);
                    trace.info(stoppingTrace);
                    if (!notifier.close(notifier.m_trace))
                        error = hbReportError(traceNotJoined, error);
                    trace.info(stoppingWatchdog);
                    if (!notifier.close(notifier.m_watchdog))
                        error = hbReportError(watchdogNotJoined, error);
                    hbSetAbortHandler(terminateHandler);
                    destroyContexts(contexts, config.m_contexts);
                    hbReleaseDispatchers();
                    trace.info(shutdownFinished);
                }
                if (!hbTeardownThreading())
                    error = hbReportError(teardownFailed, error);
                if (!error)
                    error = status.m_requester;
                restart = status.m_restart;
                if (restart) {
                    if (!error) {
                        trace.info(restarting);
                        hbErrorLog(0, 5, restarting);
                    } else {
                        trace.error(restartRefused);
                        restart = 0;
                        hbErrorLog(0, 2, restartRefusedLog);
                    }
                }
                restarts++;
                if (!hbInstallController(0))
                    error = hbReportError(controllerNotRemoved, error);
                hbStopHeapServer();
                if (!hbDestroyTimers(timers))
                    error = hbReportSystemError(timersNotDestroyed, error);
                ConnectDetach(connection);
                ChannelDestroy(channel);
            }
            if (error)
                break;
        } while (restart);
    }
    hbSetAbortHandler(exitHandler);
    trace.info(terminating, error);
    hbErrorLog(0, 5, terminating, error);
    application.shutdown();
    return error;
}
