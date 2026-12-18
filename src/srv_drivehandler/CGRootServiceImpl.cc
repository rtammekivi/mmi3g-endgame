/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN11DrvSettingsC1Ev=0x08068320 _ZN11DrvSettingsD1Ev=0x080683b8 _ZN17CGRootServiceImplC1Ev=0x0805fe8c _ZThn20_N17CGRootServiceImpl11requestBootEv=0x080600ac _ZTV17CGRootServiceImpl=0x080785e0 _ZN19CHBService_0804d9b4C2Ev=0x0804d9b4 _ZN26CGRootServiceStub_0806e460C2Ev=0x0806e460 _ZN17CGRootServiceImpl11requestBootEv=0x080600b8 _ZN25CSGDriveHandlerClientBaseC2EPv=0x080684d8 _ZN5CPGuiC1EiPPc=0x08060330 */
#include "CHBTrace.h"
#include "CHBString.h"

typedef struct _FILE FILE;

extern "C" {
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *f);
int fprintf(FILE *f, const char *fmt, ...);
}

extern FILE hbStderr __asm__("d_0807ffb0");
void hbShutdown() __asm__("FUN_08046874");

extern const CHBTraceInfo traceRequestBoot __asm__("d_0808082c");

struct DrvSettings {
    DrvSettings();
    ~DrvSettings();

    CHBString dllPath;
    unsigned char device;
    CHBString resourceManager;
    CHBString version;
    CHBString date;
    CHBString time;
    int frequency;
    int verbose;
};

class CPGui {
public:
    CPGui(int argc, char **argv);
    void printVersion() __asm__("FUN_080605cc");
    void printCurrentSettings() __asm__("FUN_08060644");
    const char *dllPath() __asm__("FUN_08060530");
    unsigned char device() __asm__("FUN_08060556");
    const char *resourceManager() __asm__("FUN_08060542");
    const char *version() __asm__("FUN_08060580");
    const char *date() __asm__("FUN_08060594");
    const char *time() __asm__("FUN_080605a8");
    int frequency() __asm__("FUN_0806056a");
    int verbose() __asm__("FUN_080605bc");

private:
    char m_d[356];
};

extern int hbArgc __asm__("d_08080000");
extern char **hbArgv __asm__("d_0807ff48");
extern const CHBTraceInfo traceRootServiceCtor __asm__("d_08080838");

class CHBService_0804d9b4 {
public:
    CHBService_0804d9b4();
    virtual ~CHBService_0804d9b4();

private:
    int m_4[4];
};

class CGRootServiceStub_0806e460 {
public:
    CGRootServiceStub_0806e460();
    virtual ~CGRootServiceStub_0806e460();
    virtual void requestBoot() = 0;
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();

private:
    int m_4[46];
};

class CHBMessage;

class CHBClient_08069088 {
public:
    virtual ~CHBClient_08069088();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4[3];
};

class CHBListener_080719f0 {
public:
    virtual ~CHBListener_080719f0();
    virtual void notify1() = 0;
    virtual void notify2() = 0;
};

class CSGDriveHandlerClientBase : public CHBClient_08069088, public CHBListener_080719f0 {
public:
    CSGDriveHandlerClientBase(void *context);
    virtual ~CSGDriveHandlerClientBase();
    virtual void onMessage(CHBMessage *msg);
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void notify1();
    virtual void notify2();
    void start(const DrvSettings &settings) __asm__("FUN_0805fe58");

private:
    void *m_broker;
    int m_24;
};

class CGRootServiceImpl : public CHBService_0804d9b4, public CGRootServiceStub_0806e460, public CSGDriveHandlerClientBase {
public:
    CGRootServiceImpl();
    virtual ~CGRootServiceImpl();
    virtual void requestBoot();
    bool fileExists(const char *path) __asm__("FUN_08060070");

private:
    CPGui m_gui;
};

extern const char driveHandlerName[] __asm__("s_08078688");

CGRootServiceImpl::CGRootServiceImpl() : CSGDriveHandlerClientBase((void *)driveHandlerName), m_gui(hbArgc, hbArgv)
{
    CHBTrace trace(&traceRootServiceCtor);
    m_gui.printVersion();
    m_gui.printCurrentSettings();
}

bool CGRootServiceImpl::fileExists(const char *path)
{
    bool ok = false;
    if (path) {
        FILE *f = fopen(path, "r");
        if (f) {
            fclose(f);
            ok = true;
        }
    }
    return ok;
}

void CGRootServiceImpl::requestBoot()
{
    CHBTrace trace(&traceRequestBoot);
    DrvSettings settings;
    settings.dllPath = m_gui.dllPath();
    settings.device = m_gui.device();
    settings.resourceManager = m_gui.resourceManager();
    settings.version = m_gui.version();
    settings.date = m_gui.date();
    settings.time = m_gui.time();
    settings.frequency = m_gui.frequency();
    settings.verbose = m_gui.verbose();
    if (settings.dllPath.length()) {
        if (fileExists(settings.dllPath.c_str())) {
            trace.info("Request to start the application...");
            start(settings);
        } else {
            trace.error("Error: %s cannot be found!", settings.dllPath.c_str());
            fprintf(&hbStderr, "Error: %s cannot be found!\n", settings.dllPath.c_str());
            trace.info("Application shutting down...");
            hbShutdown();
        }
    } else {
        trace.error("Error: you must specify a DLL path name!");
        fprintf(&hbStderr, "Error: you must specify a DLL path name!\n");
        trace.info("Application shutting down...");
        hbShutdown();
    }
}
