/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN5CPGuiC1EiPPc=0x08060330 _ZN5CPGuiD1Ev=0x080604f8 _ZN10CHBOptionsC1EiPPc=0x0806cecc */
#include "CHBTrace.h"

int guiSprintf(char *buf, const char *fmt, ...) __asm__("sprintf");
void *guiMemset(void *d, int c, unsigned n) __asm__("memset");
unsigned guiStrlen(const char *s) __asm__("strlen");
extern "C" int atoi(const char *s);

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

extern const CHBTraceInfo traceGuiCtor __asm__("d_08080868");
extern const CHBTraceInfo traceGuiDtor __asm__("d_0808085c");
extern const CHBTraceInfo traceGuiPrintVersion __asm__("d_08080850");
extern const CHBTraceInfo traceGuiPrintSettings __asm__("d_08080844");

class CHBOptions {
public:
    CHBOptions(int argc, char **argv);
    bool hasOption(const char *name) __asm__("FUN_0806d10c");
    bool getString(const char *name, char *buf, int size) __asm__("FUN_0806cffc");
    bool getInt(const char *name, int *value) __asm__("FUN_0806cf30");

private:
    int m_argc;
    char **m_argv;
};

class CPGui {
public:
    CPGui(int argc, char **argv);
    ~CPGui();
    void printVersion() __asm__("FUN_080605cc");
    void printCurrentSettings() __asm__("FUN_08060644");

    int m_argc;
    char **m_argv;
    int m_verbose;
    unsigned char m_device;
    char m_dllPath[256];
    char m_resourceManager[80];
    int m_frequency;
};

CPGui::CPGui(int argc, char **argv) : m_argc(argc), m_argv(argv), m_verbose(0), m_device(0), m_frequency(0)
{
    CHBTrace trace(&traceGuiCtor);
    guiMemset(m_resourceManager, 0, sizeof(m_resourceManager));
    guiMemset(m_dllPath, 0, sizeof(m_dllPath));
    if ((argv == 0 && argc != 0) == 0) {
        for (int i = 0; i < argc; i++) {
            if (argv[i] == 0) {
                hbAssertFailed(70, "CPGui.cpp");
                m_argc = i;
                break;
            }
        }
    } else {
        hbAssertFailed(62, "CPGui.cpp");
        m_argc = 0;
    }
    CHBOptions options(m_argc, m_argv);
    m_verbose = options.hasOption("-v");
    if (!options.getString("-l", m_dllPath, sizeof(m_dllPath)))
        guiSprintf(m_dllPath, "%s", "");
    char device[2];
    guiMemset(device, 0, sizeof(device));
    if (!options.getString("-d", device, sizeof(device))) {
        m_device = 0;
        guiSprintf(m_resourceManager, "%s", "/srv/hbdrv0");
    } else {
        m_device = atoi(device);
        if (!guiStrlen(device))
            guiSprintf(m_resourceManager, "%s", "/srv/hbdrv0");
        else
            guiSprintf(m_resourceManager, "%s%s", "/srv/hbdrv", device);
    }
    if (!options.getInt("-t", &m_frequency) || !m_frequency)
        m_frequency = 500;
}

CPGui::~CPGui()
{
    CHBTrace trace(&traceGuiDtor);
    m_argv = 0;
}

void CPGui::printVersion()
{
    CHBTrace trace(&traceGuiPrintVersion);
    char version[80];
    guiSprintf(version, "%s%s %s %s", "DRIVE HANDLER v", "1.33a", "26 May 2010", "16:16:117");
    trace.info("%s", version);
}

void CPGui::printCurrentSettings()
{
    CHBTrace trace(&traceGuiPrintSettings);
    trace.info("Configuration parameters:");
    trace.info("-  ResourceManagerName: %s", m_resourceManager);
    trace.info("-  Polling frequency: %d", m_frequency);
    trace.info("-  DllPathName: %s", m_dllPath);
    if (m_verbose)
        trace.info("-  Verbose mode: ON");
    else
        trace.info("-  Verbose mode: OFF");
}
