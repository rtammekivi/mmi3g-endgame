/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CBthsHmiCtrlClass.h"

class CSWDLWorker {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30();
    virtual void readFile(int file);
    virtual void clearModules();
    virtual void addModule(const CHBString &name, int hardware, int update, unsigned version);
    virtual void v34();
    virtual void finishModules(int valid);
};

class CASWDLBthsUpdate {
public:
    void fileReady(int file) __asm__("FUN_0882fe88");
    int onSWDLReadFile(int file, int userData) __asm__("FUN_0882ff08");
    void responseBytes(const void *data, int count) __asm__("FUN_0882ffe4");
    void addModule(const char *name, unsigned char hardware, const unsigned &version)
    {
        m_worker->addModule(CHBString(name), hardware, 0, version);
    }
    void workEvVersion(const SVersionInfo &version) __asm__("FUN_0883046c");

    CBthsApi *api() const { return m_api; }

    int m_0[8];
    CBthsApi *m_api;
    int m_24[16];
    CSWDLWorker *m_worker;
    int m_userData;
    CBthsTimer *m_timer;
};

extern const CHBTraceInfo traceFileReady __asm__("d_09cfd010");
extern const char msgFileReady[] __asm__("s_0965f6dc");

void CASWDLBthsUpdate::fileReady(int file)
{
    CHBTrace trace(&traceFileReady);
    trace.info(msgFileReady, file);
    if (api())
        api()->eventSWDLFileReady(file, 1, m_userData);
    m_userData = 0;
    if (file)
        m_timer->start(10000, 1);
}

extern const CHBTraceInfo traceOnSWDLReadFile __asm__("d_09cfcfec");
extern const char msgSystemBusy[] __asm__("s_0965f6fc");
extern const char msgSystemError[] __asm__("s_0965f734");
extern const char msgParameterError[] __asm__("s_0965f794");

int CASWDLBthsUpdate::onSWDLReadFile(int file, int userData)
{
    CHBTrace trace(&traceOnSWDLReadFile);
    if (m_userData) {
        trace.error(msgSystemBusy);
        trace.info(msgSystemError);
        if (api())
            api()->respSWDLReadFile(0, 0, 5, userData);
        return 0;
    }
    m_userData = userData;
    m_timer->stop();
    if (file) {
        m_worker->readFile(file);
    } else {
        trace.info(msgParameterError);
        if (api())
            api()->respSWDLReadFile(0, 0, 4, userData);
    }
    return 1;
}

extern const CHBTraceInfo traceResponseBytes __asm__("d_09cfd004");
extern const char msgResponseBytes[] __asm__("s_0965f7f8");
extern const char msgResponseOk[] __asm__("s_0965f81c");
extern const char msgResponseParameterError[] __asm__("s_0965f874");

void CASWDLBthsUpdate::responseBytes(const void *data, int count)
{
    CHBTrace trace(&traceResponseBytes);
    trace.info(msgResponseBytes, count);
    if (count) {
        trace.info(msgResponseOk);
        if (api())
            api()->respSWDLReadFile(data, count, 1, m_userData);
        m_timer->start(10000, 1);
    } else {
        trace.info(msgResponseParameterError);
        if (api())
            api()->respSWDLReadFile(data, 0, 4, m_userData);
    }
    m_userData = 0;
}

extern const CHBTraceInfo traceWorkEvVersion __asm__("d_09cfcfa4");
extern const char msgWorkEvVersion[] __asm__("s_0965fac4");
extern const char msgHardwareVersion[] __asm__("s_0965fae4");
extern const char moduleCore[] __asm__("s_0965fb04");
extern const char moduleT9[] __asm__("s_0965fb10");
extern const char moduleHMI[] __asm__("s_0965fb18");
extern const char moduleSU[] __asm__("s_0965fb24");

static inline unsigned char twoDigits(unsigned char tens, int ones)
{
    return (tens - '0') * 10 + (ones - '0');
}

void CASWDLBthsUpdate::workEvVersion(const SVersionInfo &version)
{
    CHBTrace trace(&traceWorkEvVersion);
    trace.info(msgWorkEvVersion);
    unsigned char hardware;
    const CHBString &text = version.m_textC;
    if ((unsigned)text.size() + 1 > 2) {
        hardware = twoDigits(text.c_str()[1], text.c_str()[2]);
        trace.info(msgHardwareVersion, hardware);
    } else {
        hardware = 1;
    }
    m_worker->clearModules();
    if (version.m_devices.count() > 3) {
        const SDeviceList &services = version.m_services;
        addModule(moduleCore, hardware, services[0]);
        addModule(moduleT9, hardware, services[1]);
        addModule(moduleHMI, hardware, services[2]);
        if (version.m_devices.count() == 4) {
            addModule(moduleSU, hardware, services[3]);
        } else {
            unsigned newest = services[3] > services[4] ? services[3] : services[4];
            addModule(moduleSU, hardware, newest);
        }
    } else {
        m_worker->addModule(CHBString(moduleCore), 1, 0, 9);
        m_worker->addModule(CHBString(moduleT9), 1, 0, 9);
        m_worker->addModule(CHBString(moduleHMI), 1, 0, 9);
        m_worker->addModule(CHBString(moduleSU), 1, 0, 9);
    }
    m_worker->finishModules(1);
}
