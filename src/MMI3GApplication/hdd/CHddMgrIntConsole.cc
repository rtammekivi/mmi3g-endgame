/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHddRoleNameListC1Ev=0x080642b0 _ZN16CHddRoleNameListD1Ev=0x0804d4b0 _ZN14SHddTargetTempC1Ev=0x085393ac _ZN14SHddTargetTempD1Ev=0x085393f0 */
#include "CHBString.h"
#include "CHBTrace.h"

struct CConsoleCommand;
struct CConsoleArg;

void getArgInt(const CConsoleCommand *command, const CConsoleArg *arg, int *value) __asm__("FUN_0807c07c");

class CHddRoleNameList {
public:
    CHddRoleNameList();
    ~CHddRoleNameList();
    const CHBString &operator[](int index) const __asm__("FUN_080643b4");
    int size() const { return m_size; }

private:
    int m_size;
    int m_4[3];
};

struct SHddTargetTemp {
    SHddTargetTemp();
    ~SHddTargetTemp();

    int m_0;
    int m_4;
};

class CHddMgrIntDbgProxy {
public:
    static void roleNames(CHddRoleNameList *names) __asm__("FUN_08537fb8");
    static CHddMgrIntDbgProxy *attach(const char *roleName) __asm__("FUN_08537ff8");
    static void release(CHddMgrIntDbgProxy *proxy) __asm__("FUN_08538024");
    int requestSwitchToState(const void *owner, const int &state, int timeToSwitch) __asm__("FUN_085380bc");
    int requestDbgSetDrvStatus(const void *owner, const int &status) __asm__("FUN_0853811c");
    int requestDbgSetTemperatures(const void *owner, const SHddTargetTemp &temperatures) __asm__("FUN_08538174");
    int requestDbgSetValue(const void *owner, int value) __asm__("FUN_085381d8");
};

class CHddMgrIntProxyAccess {
public:
    static void roleNames(CHddRoleNameList *names) __asm__("FUN_0852bbcc");
    static CHddMgrIntProxyAccess *attach(const char *roleName) __asm__("FUN_0852bc30");
    static void release(CHddMgrIntProxyAccess *proxy) __asm__("FUN_0852bcd0");
    void requestSetDebugMode(const void *owner, int isDebug) __asm__("FUN_0852bff0");
};

extern const CHBTraceInfo sSetDrvStatusTrace __asm__("d_09cdf91c");
extern const CHBTraceInfo sSetValueTrace __asm__("d_09cdf928");
extern const CHBTraceInfo sSetTemperaturesTrace __asm__("d_09cdf934");
extern const CHBTraceInfo sSwitchToStateTrace __asm__("d_09cdf940");
extern const CHBTraceInfo sSetDebugModeTrace __asm__("d_09cdf94c");

extern const CConsoleCommand sSetDrvStatusCommand __asm__("d_09cdf7bc");
extern const CConsoleArg sSetDrvStatusArg __asm__("d_09cdf7ac");
extern const CConsoleCommand sSetValueCommand __asm__("d_09cdf7e8");
extern const CConsoleArg sSetValueArg __asm__("d_09cdf7d8");
extern const CConsoleCommand sSetTemperaturesCommand __asm__("d_09cdf824");
extern const CConsoleArg sSetTemperaturesFirstArg __asm__("d_09cdf804");
extern const CConsoleArg sSetTemperaturesSecondArg __asm__("d_09cdf814");
extern const CConsoleCommand sSwitchToStateCommand __asm__("d_09cdf860");
extern const CConsoleArg sSwitchToStateTimeArg __asm__("d_09cdf840");
extern const CConsoleArg sSwitchToStateStateArg __asm__("d_09cdf850");
extern const CConsoleCommand sSetDebugModeCommand __asm__("d_09cdf89c");
extern const CConsoleArg sSetDebugModeArg __asm__("d_09cdf88c");

extern const char sDbgOwner[] __asm__("d_09cdf87c");
extern const char sDebugModeOwner[] __asm__("d_09cdf8b8");

extern const char sWrongDriveStatus[] __asm__("s_0954ffd8");
extern const char sNoRoleName[] __asm__("s_09550030");
extern const char sWrongState[] __asm__("s_09550050");
extern const char sNegativeTime[] __asm__("s_095500a0");
extern const char sDebug[] __asm__("s_095500f0");
extern const char sNormal[] __asm__("s_095500f8");
extern const char sSwitchToMode[] __asm__("s_09550100");

int consoleSetDrvStatus() __asm__("FUN_0852fb5c");
int consoleSetDrvStatus()
{
    CHBTrace trace(&sSetDrvStatusTrace);
    int driveStatus = 0;
    getArgInt(&sSetDrvStatusCommand, &sSetDrvStatusArg, &driveStatus);
    if (driveStatus < 1 || driveStatus > 3) {
        trace.warning(sWrongDriveStatus);
        return -1;
    }
    CHddRoleNameList names;
    CHddMgrIntDbgProxy::roleNames(&names);
    if (!names.size()) {
        trace.error(sNoRoleName);
        return -1;
    }
    CHddMgrIntDbgProxy *proxy = CHddMgrIntDbgProxy::attach(names[0].c_str());
    proxy->requestDbgSetDrvStatus(sDbgOwner, int(driveStatus));
    CHddMgrIntDbgProxy::release(proxy);
    return 1;
}

int consoleSetValue() __asm__("FUN_0852fc5c");
int consoleSetValue()
{
    CHBTrace trace(&sSetValueTrace);
    int value = 0;
    getArgInt(&sSetValueCommand, &sSetValueArg, &value);
    CHddRoleNameList names;
    CHddMgrIntDbgProxy::roleNames(&names);
    if (!names.size()) {
        trace.error(sNoRoleName);
        return -1;
    }
    CHddMgrIntDbgProxy *proxy = CHddMgrIntDbgProxy::attach(names[0].c_str());
    proxy->requestDbgSetValue(sDbgOwner, value);
    CHddMgrIntDbgProxy::release(proxy);
    return 1;
}

int consoleSetTemperatures() __asm__("FUN_0852fd30");
int consoleSetTemperatures()
{
    CHBTrace trace(&sSetTemperaturesTrace);
    int first = 0;
    getArgInt(&sSetTemperaturesCommand, &sSetTemperaturesFirstArg, &first);
    int second = 0;
    getArgInt(&sSetTemperaturesCommand, &sSetTemperaturesSecondArg, &second);
    SHddTargetTemp temperatures;
    temperatures.m_0 = second;
    temperatures.m_4 = first;
    CHddRoleNameList names;
    CHddMgrIntDbgProxy::roleNames(&names);
    if (!names.size()) {
        trace.error(sNoRoleName);
        return -1;
    }
    CHddMgrIntDbgProxy *proxy = CHddMgrIntDbgProxy::attach(names[0].c_str());
    proxy->requestDbgSetTemperatures(sDbgOwner, temperatures);
    CHddMgrIntDbgProxy::release(proxy);
    return 1;
}

int consoleSwitchToState() __asm__("FUN_0852fe40");
int consoleSwitchToState()
{
    CHBTrace trace(&sSwitchToStateTrace);
    int timeToSwitch = 0;
    getArgInt(&sSwitchToStateCommand, &sSwitchToStateTimeArg, &timeToSwitch);
    int state = 0;
    getArgInt(&sSwitchToStateCommand, &sSwitchToStateStateArg, &state);
    if (state < -1 || state > 7) {
        trace.warning(sWrongState);
        return -1;
    }
    if (timeToSwitch < 0) {
        trace.warning(sNegativeTime);
        return -1;
    }
    CHddRoleNameList names;
    CHddMgrIntDbgProxy::roleNames(&names);
    if (!names.size()) {
        trace.error(sNoRoleName);
        return -1;
    }
    CHddMgrIntDbgProxy *proxy = CHddMgrIntDbgProxy::attach(names[0].c_str());
    proxy->requestSwitchToState(sDbgOwner, int(state), timeToSwitch);
    CHddMgrIntDbgProxy::release(proxy);
    return 1;
}

int consoleSetDebugMode() __asm__("FUN_0852ff6c");
int consoleSetDebugMode()
{
    CHBTrace trace(&sSetDebugModeTrace);
    int isDebug = 0;
    getArgInt(&sSetDebugModeCommand, &sSetDebugModeArg, &isDebug);
    trace.info(sSwitchToMode, isDebug ? sDebug : sNormal);
    CHddRoleNameList names;
    CHddMgrIntProxyAccess::roleNames(&names);
    if (!names.size()) {
        trace.error(sNoRoleName);
        return -1;
    }
    CHddMgrIntProxyAccess *proxy = CHddMgrIntProxyAccess::attach(names[0].c_str());
    if (isDebug)
        proxy->requestSetDebugMode(sDebugModeOwner, 1);
    else
        proxy->requestSetDebugMode(sDebugModeOwner, 0);
    CHddMgrIntProxyAccess::release(proxy);
    return 1;
}
