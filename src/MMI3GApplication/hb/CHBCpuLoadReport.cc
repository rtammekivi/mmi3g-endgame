/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: strstr=0x0804ae2c atexit=0x0804bfac __fpscr_values=0x09a61230 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CHBThreadLoadsC1Ev=0x0806a93c _ZN14CHBThreadLoadsD1Ev=0x0806a95c _ZGVZ15hbReportCpuLoadiE7monitor=0x09a6b0b4 _ZZ15hbReportCpuLoadiE7monitor=0x09a6b0bc _ZN13CHBCpuMonitorC1EPF13CHBThreadListvEii=0x08081314 _ZN13CHBCpuMonitorD1Ev=0x080842e4 __tcf_0=0x0806a920 */
#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" char *strstr(const char *text, const char *part);

struct CHBThreadLoad {
    unsigned short thread() const { return m_thread; }

    int m_thread;
    int m_component;
    float m_percent;
    CHBString m_name;
    CHBString m_threadName;
    CHBString m_priority;
};

class CHBThreadLoads {
public:
    CHBThreadLoads();
    ~CHBThreadLoads();

    int count() const { return m_count; }
    const CHBThreadLoad &at(int index) const __asm__("FUN_0806a9b4");

private:
    int m_count;
    int m_capacity;
    CHBThreadLoad *m_data;
    CHBThreadLoad m_default;
};

class CHBThreadList;

class CHBCpuMonitor {
public:
    CHBCpuMonitor(CHBThreadList (*threads)(), int capacity, int thread);
    ~CHBCpuMonitor();
    void start() __asm__("FUN_08081184");
    void sample() __asm__("FUN_080819bc");
    void total(float &percent, int finished) __asm__("FUN_080811c4");
    void threads(CHBThreadLoads &loads, int count) __asm__("FUN_08081644");

private:
    int m_0[16];
};

class CHBTraceArg;

class CHBTraceRecorder {
public:
    void begin(unsigned short index) __asm__("FUN_0807c068");
    void setResult(const CHBTraceArg &arg, const CHBString &value) __asm__("FUN_0807c2c4");
    void setResult(const CHBTraceArg &arg, int value) __asm__("FUN_0807c330");
};

CHBThreadList hbThreadList() __asm__("FUN_0806b250");
void hbSleep(int milliseconds) __asm__("FUN_08080784");

extern const CHBTraceInfo coreTrace __asm__("d_09a6b0a8");
extern CHBTraceRecorder loadRecorder __asm__("d_09a6afbc");
extern const CHBTraceArg loadId __asm__("d_09a6afb4");
extern const CHBTraceArg loadThread __asm__("d_09a6afac");
extern const CHBTraceArg loadComponent __asm__("d_09a6afa4");
extern const CHBTraceArg loadName __asm__("d_09a6af9c");
extern const CHBTraceArg loadScale __asm__("d_09a6af94");
extern const CHBTraceArg loadPercent __asm__("d_09a6af8c");
extern int loadStarted __asm__("d_09a31270");
extern const char threadMark[] __asm__("s_093d41b4");
extern const char threadFormat[] __asm__("s_093d41b8");
extern const char totalFormat[] __asm__("s_093d41d8");

int hbReportCpuLoad(int) __asm__("FUN_0806a9ec");
int hbReportCpuLoad(int)
{
    CHBTrace trace(&coreTrace);
    float idle = 0.0f;
    CHBThreadLoads loads;
    static CHBCpuMonitor monitor(hbThreadList, 256, 0);
    if (!loadStarted) {
        monitor.start();
        monitor.sample();
        hbSleep(1000);
        loadStarted = 1;
    }
    monitor.total(idle, 1);
    monitor.threads(loads, 20);
    monitor.sample();
    for (int i = 0; i < loads.count(); i++) {
        const CHBThreadLoad &load = loads.at(i);
        unsigned percent = static_cast<unsigned>(load.m_percent + 0.49);
        if (percent) {
            loadRecorder.begin(i);
            loadRecorder.setResult(loadId, load.thread() | load.m_component << 16);
            loadRecorder.setResult(loadThread, load.m_thread);
            loadRecorder.setResult(loadComponent, load.m_component);
            const char *mark = strstr(load.m_threadName.c_str(), threadMark);
            const CHBString &name = load.m_name;
            loadRecorder.setResult(loadName, mark ? name : name + load.m_threadName);
            loadRecorder.setResult(loadPercent, percent);
            loadRecorder.setResult(loadScale, 10);
        }
        if (trace.isEnabled(8) && load.m_percent > 0.0f)
            trace.info(threadFormat, load.m_percent, load.m_name.c_str(),
                       load.m_threadName.c_str(), load.m_priority.c_str());
    }
    trace.info(totalFormat, 100.0 - idle);
    return 0;
}
