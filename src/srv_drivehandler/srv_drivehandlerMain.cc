/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _Znwj=0x080550a0 _ZdlPv=0x08054dcc _ZN17CHBThreadSettingsC1Esihitt=0x0804375c _ZN12CHBComponentC1EPKc=0x0804cf58 _ZN12CHBComponentD1Ev=0x08043fdc _ZN15CHBComponentMapC1Ev=0x08043ce8 _ZN15CHBComponentMapD1Ev=0x08043c90 _ZZ19threadConfigurationPKcE8settings=0x0808006c _ZGVZ19threadConfigurationPKcE8settings=0x08080004 main=0x0804467c */
#include "CHBTrace.h"
#include "HBSingleProcess.h"

void *operator new(unsigned size) throw();

extern void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

extern const CHBTraceInfo traceMain __asm__("d_0808000c");

class CHBThreadSettings {
public:
    CHBThreadSettings(short number, int watchdogTime, unsigned char priority, int stackSize, unsigned short address, unsigned short instance);

private:
    short m_number;
    int m_watchdogTime;
    int m_priority;
    int m_stackSize;
    unsigned short m_address;
    unsigned short m_instance;
};

class CHBComponent {
public:
    CHBComponent(const char *name);
    ~CHBComponent();
    void addThread(int number, const char *name) __asm__("FUN_0804d598");
    void addService(int id) __asm__("FUN_0804cfc8");
    void addAlias(const char *thread, const char *name) __asm__("FUN_0804d8bc");
    int threadNumber(const char *name) const __asm__("FUN_0804d2ac");
    const char *name() const { return m_name; }

private:
    const char *m_name;
    int m_4[50];
};

struct CHBComponentEntry {
    int m_id;
    CHBComponent *m_component;
};

class CHBComponentMap {
public:
    CHBComponentMap();
    ~CHBComponentMap();
    int count() const { return m_count; }
    CHBComponentEntry &operator[](int i) __asm__("FUN_08043d38");
    int add(const int &id, const CHBComponent *const &component) __asm__("FUN_080443c0");
    int remove(const int &id) __asm__("FUN_08044640");

private:
    int m_count;
    int m_4[6];
};

extern CHBComponentMap *hbComponents __asm__("d_0807f4f0");

const CHBComponent *hbComponent() __asm__("FUN_08043804");
unsigned char defaultPriority() __asm__("FUN_080438a8");
int defaultStackSize() __asm__("FUN_080438b8");
void *createRootService() __asm__("FUN_080438cc");
void *createDriveHandler() __asm__("FUN_080438fc");
void *createLoaderControl() __asm__("FUN_0804392c");
CHBThreadSettings *threadConfiguration(const char *name) __asm__("FUN_0804395c");
CHBComponentMap *createComponents() __asm__("FUN_080443fc");

unsigned char defaultPriority()
{
    return 10;
}

int defaultStackSize()
{
    return 0x8000;
}

CHBThreadSettings *threadConfiguration(const char *name)
{
    static CHBThreadSettings settings[] = {
        CHBThreadSettings(0, 100000, defaultPriority(), defaultStackSize(), 3, 1),
        CHBThreadSettings(1, 86400000, defaultPriority(), defaultStackSize(), 4, 1),
        CHBThreadSettings(2, 10000, defaultPriority(), defaultStackSize(), 6, 0xffff),
        CHBThreadSettings(3, 120000, defaultPriority(), defaultStackSize(), 6, 0xffff),
        CHBThreadSettings(4, 86400000, defaultPriority(), defaultStackSize(), 6, 0xffff),
        CHBThreadSettings(5, 0, defaultPriority(), defaultStackSize(), 6, 0xffff),
        CHBThreadSettings(6, 1, defaultPriority(), defaultStackSize(), 6, 0xffff),
        CHBThreadSettings(7, 1, defaultPriority(), defaultStackSize(), 6, 0xffff)
    };
    CHBThreadSettings *result = 0;
    const CHBComponent *component = hbComponent();
    int number = component->threadNumber(name);
    if (number < 0)
        hbAssertFailed(182, "srv_drivehandlerMain.cpp");
    else if ((unsigned)number >= sizeof(settings) / sizeof(settings[0]))
        hbAssertFailed(184, "srv_drivehandlerMain.cpp");
    else
        result = &settings[number];
    if (result == 0) {
        if (name == 0) {
            hbAssertFailed(189, "srv_drivehandlerMain.cpp");
        } else {
            CHBTrace trace(&traceMain);
            trace.error("Component %s could not create thread %s", component->name(), name);
        }
    }
    return result;
}

CHBComponentMap *createComponents()
{
    CHBComponentMap *components = new CHBComponentMap;
    CHBComponent *bootstrap = new CHBComponent("Bootstrap");
    bootstrap->addThread(6, "MainThread");
    components->add(0xffff7fff, bootstrap);
    CHBComponent *onOff = new CHBComponent("OnOff");
    onOff->addService(1);
    components->add(0x10002, onOff);
    CHBComponent *driveHandler = new CHBComponent("DriveHandler");
    driveHandler->addService(2);
    driveHandler->addThread(0, "PosixDeviceThread");
    driveHandler->addAlias("PosixDeviceThread", "PosixDeviceThread_DriveHandler");
    components->add(0x10003, driveHandler);
    CHBComponent *loaderControl = new CHBComponent("LoaderControl");
    loaderControl->addThread(1, "PollingThread");
    loaderControl->addAlias("PollingThread", "PollingThread_LoaderControl");
    components->add(0x10004, loaderControl);
    CHBComponent *framework = new CHBComponent("MoCCAv2");
    framework->addThread(2, "RootThread");
    framework->addThread(3, "DCS1");
    framework->addThread(4, "DCS2");
    framework->addThread(5, "Trace");
    framework->addThread(7, "Watchdog");
    components->add(0xffff0006, framework);
    return components;
}

#ifndef PROCESS_CHECKSUM
#define PROCESS_CHECKSUM 0xd42ab065
#endif

struct CServiceEntry {
    int m_0;
    void *(*m_create)();
};

int main(int count, char **arguments)
{
    CHBComponentMap *components = hbComponents = createComponents();
    CServiceEntry root[] = {{0, createRootService}};
    CHBThreadEntry threads[3];
    CHBProcessConfig config;
    threads[0].m_name = "RootThread";
    threads[0].m_count = 2;
    threads[0].m_create = root;
    CServiceEntry driveHandler[] = {{0, createDriveHandler}};
    threads[1].m_name = "DCS1";
    threads[1].m_count = 2;
    threads[1].m_create = driveHandler;
    CServiceEntry loaderControl[] = {{0, createLoaderControl}};
    threads[2].m_name = "DCS2";
    threads[2].m_count = 2;
    threads[2].m_create = loaderControl;
    config.m_mainThread = "MainThread";
    config.m_threads = 3;
    config.m_20 = "OnOff";
    config.m_traceThread = "Trace";
    config.m_28 = 0;
    config.m_32 = 0;
    config.m_contexts = 4;
    config.m_entries = threads;
    config.m_8 = 0;
    config.m_12 = 0;
    config.m_4 = 0;
    config.m_watchdogThread = "Watchdog";
    config.m_process = 2;
    config.m_instance = 1;
    config.m_shutdownTime = -1;
    config.m_checksum = PROCESS_CHECKSUM;
    int result = hbRunProcess(config, count, arguments);
    for (int i = components->count() - 1; i >= 0; i--) {
        CHBComponent *component = (*components)[i].m_component;
        components->remove((*components)[i].m_id);
        delete component;
    }
    delete components;
    return result;
}
