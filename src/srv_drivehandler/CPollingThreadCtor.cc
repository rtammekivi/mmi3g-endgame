/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN12MldrSettingsC1Ev=0x08063dfc _ZN9CHBStringD1Ev=0x0804fd4c _ZN15CHBWorkerThreadC2Ev=0x08072f70 _ZTV14CPollingThread=0x0807a024 _ZN14CPollingThreadC1ERK13PollingConfig=0x08065554 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo tracePollingCtor __asm__("d_08080ae4");
extern char pollingEvents[] __asm__("d_0807fb08");

struct PollingConfig {
    CHBString path;
    unsigned char mode;
    unsigned frequency;
    int flags;
};

struct MldrSettings {
    MldrSettings();

    CHBString path;
    unsigned char mode;
    int flags;
    char *events;
};

class CPMldrWrapper {
public:
    static CPMldrWrapper *instance() __asm__("FUN_08060c70");
    void configure(const MldrSettings &settings) __asm__("FUN_08063e9c");
};

class CHBWorkerThread {
public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();

private:
    char m_4[40];
};

class CPollingThread : public CHBWorkerThread {
public:
    CPollingThread(const PollingConfig &config);
    virtual ~CPollingThread();
    void reopen() __asm__("FUN_080654a0");

private:
    int m_state;
    int m_frequency;
    CPMldrWrapper *m_wrapper;
    unsigned m_count;
    unsigned m_retries[2];
};

CPollingThread::CPollingThread(const PollingConfig &config)
    : m_state(0), m_frequency(config.frequency), m_wrapper(CPMldrWrapper::instance()), m_count(0)
{
    CHBTrace trace(&tracePollingCtor);
    if (config.frequency) {
        m_retries[0] = 1000 / config.frequency * 180;
        m_retries[1] = 1000 / config.frequency * 3;
    } else {
        m_retries[0] = 1000;
        m_retries[1] = 5;
    }
    MldrSettings settings;
    settings.mode = config.mode;
    settings.path = config.path;
    settings.flags = config.flags;
    settings.events = pollingEvents;
    m_wrapper->configure(settings);
    trace.info("Opening the DLL...");
    reopen();
}
