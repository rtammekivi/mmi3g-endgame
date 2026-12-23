/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08050474 _ZN9CHBStringD1Ev=0x0804fd4c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN14CHBThreadLoadsC1Ev=0x08045f78 _ZN14CHBThreadLoadsD1Ev=0x08045f98 _ZGVZ15hbReportCpuLoadiE7monitor=0x08080240 _ZZ15hbReportCpuLoadiE7monitor=0x08080248 _ZN13CHBCpuMonitorC1EPF13CHBThreadListvEii=0x08057b4c _ZN13CHBCpuMonitorD1Ev=0x0805a910 __tcf_0=0x08045f5c */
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
    const CHBThreadLoad &at(int index) const __asm__("FUN_08045ff0");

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
    void start() __asm__("FUN_080579bc");
    void sample() __asm__("FUN_080581f4");
    void total(float &percent, int finished) __asm__("FUN_080579fc");
    void threads(CHBThreadLoads &loads, int count) __asm__("FUN_08057e7c");

private:
    int m_0[16];
};

class CHBTraceArg;

class CHBTraceRecorder {
public:
    void begin(unsigned short index) __asm__("FUN_08052e64");
    void setResult(const CHBTraceArg &arg, const CHBString &value) __asm__("FUN_0805309c");
    void setResult(const CHBTraceArg &arg, int value) __asm__("FUN_08053108");
};

CHBThreadList hbThreadList() __asm__("FUN_0804688c");
void hbSleep(int milliseconds) __asm__("FUN_0805710c");

extern const CHBTraceInfo coreTrace __asm__("d_08080234");
extern CHBTraceRecorder loadRecorder __asm__("d_08080148");
extern const CHBTraceArg loadId __asm__("d_08080140");
extern const CHBTraceArg loadThread __asm__("d_08080138");
extern const CHBTraceArg loadComponent __asm__("d_08080130");
extern const CHBTraceArg loadName __asm__("d_08080128");
extern const CHBTraceArg loadScale __asm__("d_08080120");
extern const CHBTraceArg loadPercent __asm__("d_08080118");
extern int loadStarted __asm__("d_0807f4e8");
extern const char threadMark[] __asm__("s_08075afc");
extern const char threadFormat[] __asm__("s_08075b00");
extern const char totalFormat[] __asm__("s_08075b20");

int hbReportCpuLoad(int) __asm__("FUN_08046028");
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
