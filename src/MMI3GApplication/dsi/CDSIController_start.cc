/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CDSIPresCtrlC1EsPKcPv=0x08704a7c */
#include "CDSIController.h"
#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);
void *operator new[](size_t size);
int sprintf(char *to, const char *format, ...) __asm__("FUN_0804bf58");
void reportFatalError(int line, const char *file, const char *text) __asm__("FUN_0807eebc");
void startThread(void *exception, const char *name) __asm__("FUN_086fb8f0");
int startChannel(void *channel, const char *name) __asm__("FUN_086fcc40");

extern const CHBTraceInfo s_startTrace __asm__("d_09cf5da8");
extern const CHBTraceInfo s_addTrace __asm__("d_09cf5de4");
extern const CHBTraceInfo s_enabledTrace __asm__("d_09cf5d3c");
extern char s_exception[] __asm__("d_09cf5e04");
extern int s_maxPacketLength __asm__("d_09a3959c");
extern int s_isManifestRead __asm__("d_09a395a0");
extern const char s_starting[] __asm__("s_095d3960");
extern const char s_serviceThread[] __asm__("s_095d3980");
extern const char s_readSettings[] __asm__("s_095d3998");
extern const char s_autoResponses[] __asm__("s_095d39d0");
extern const char s_autoAttributes[] __asm__("s_095d39e4");
extern const char s_stopOnUnexpected[] __asm__("s_095d39f8");
extern const char s_responseFilter[] __asm__("s_095d3a08");
extern const char s_statistics[] __asm__("s_095d3a1c");
extern const char s_packetLength[] __asm__("s_095d3a2c");
extern const char s_createChannels[] __asm__("s_095d3a40");
extern const char s_createShell[] __asm__("s_095d3a58");
extern const char s_shellInstance[] __asm__("s_095d3a80");
extern const char s_presCtrl[] __asm__("s_095d3aec");
extern const char s_createAdapters[] __asm__("s_095d3af8");
extern const char s_startChannel[] __asm__("s_095d3b18");
extern const char s_workerThread[] __asm__("s_095d3274");
extern const char s_connect[] __asm__("s_095d3b34");
extern const char s_started[] __asm__("s_095d3b64");
extern const char s_alreadyExists[] __asm__("s_095d38c0");
extern const char s_controllerFile[] __asm__("s_095d3150");
extern const char s_notEnabled[] __asm__("s_095d3908");
extern const char s_added[] __asm__("s_095d3928");
extern const char s_separator[] __asm__("d_095d386c");
extern const char s_serviceName[] __asm__("s_095d3870");
extern const char s_notLoaded[] __asm__("s_095d3894");

class CDSIPresCtrl : public CDSIStub {
public:
    CDSIPresCtrl(short instance, const char *name, void *channel);
    int m_0[46];
};

struct CDSINames {
    int find(const CHBString &name) __asm__("FUN_086fa690");
    int m_count;
};

extern CDSINames s_excluded __asm__("d_09cf5cc8");
extern CDSINames s_included __asm__("d_09cf5cb0");

void CDSIController::start(void **manifest)
{
    CHBTrace trace(&s_startTrace);
    trace.info(s_starting);
    startThread(s_exception, s_serviceThread);
    trace.info(s_readSettings);
    m_autoResponses = flagSetting(s_autoResponses, 1);
    m_autoAttributes = flagSetting(s_autoAttributes, 0);
    m_isStoppedOnUnexpected = flagSetting(s_stopOnUnexpected, 1);
    m_responseFilter = flagSetting(s_responseFilter, 0);
    m_hasStatistics = flagSetting(s_statistics, 0);
    s_maxPacketLength = numberSetting(s_packetLength, 8192);
    trace.info(s_createChannels);
    createChannels();
    trace.info(s_createShell);
    int instance = shellInstance();
    if (instance)
        trace.info(s_shellInstance, instance, 0);
    addStub(new CDSIPresCtrl(instance, s_presCtrl, m_defaultChannel));
    startShell();
    trace.info(s_createAdapters);
    createAdapters(*manifest);
    trace.info(s_startChannel);
    startChannel(m_defaultChannel, s_workerThread);
    trace.info(s_connect);
    connectChannels();
    trace.info(s_started);
}

void CDSIController::addStub(CDSIStub *stub)
{
    CHBTrace trace(&s_addTrace);
    CDSIStub *existing = findStub(stub->instance(), stub->type());
    if (existing) {
        char *text = new char[1024];
        sprintf(text, s_alreadyExists, existing->name());
        reportFatalError(546, s_controllerFile, text);
        return;
    }
    int isDisabled = isServiceEnabled(CHBString(stub->version())) ^ 1;
    if (isDisabled) {
        if (trace.isEnabled(64))
            trace.debug(s_notEnabled, stub->version());
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(s_added, stub->name(), stub->channel()->id());
    m_stubs.add(stub);
    stub->setController(this);
}

int CDSIController::isServiceEnabled(const CHBString &service)
{
    CHBTrace trace(&s_enabledTrace);
    m_mutex.lock();
    if (!s_isManifestRead) {
        s_isManifestRead = 1;
        readManifest();
    }
    m_mutex.unlock();
    CHBString name(service);
    name = name.left(name.find(CHBString(s_separator)));
    if (trace.isEnabled(64))
        trace.debug(s_serviceName, name.c_str());
    if ((s_excluded.m_count > 0 && s_excluded.find(name) != -1)
        || (s_included.m_count > 0 && s_included.find(name) == -1)) {
        if (trace.isEnabled(64))
            trace.debug(s_notLoaded, name.c_str());
        return 0;
    }
    return 1;
}
