/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CHBTrace.h"
#include "CSwdlTypes.h"

extern const CHBTraceInfo tiSet __asm__("d_09ce33a8");
extern const CHBTraceInfo tiRequest __asm__("d_09ce339c");
extern const CHBTraceInfo tiResponse __asm__("d_09ce3390");

extern const char sNotInitialized[] __asm__("s_095aa878");
extern const char sNormalOperation[] __asm__("s_095aa888");
extern const char sDownloadStateStarted[] __asm__("s_095aa898");
extern const char sDownloadStarted[] __asm__("s_095aa8b0");
extern const char sDownloadContinues[] __asm__("s_095aa8c0");
extern const char sDownloadEnded[] __asm__("s_095aa8d4");
extern const char sStartingApplicationsEnded[] __asm__("s_095aa8e4");
extern const char sDownloadStateEnded[] __asm__("s_095aa900");
extern const char sOneDeviceIsRunningInBootloader[] __asm__("s_095aa914");
extern const char sPossiblyNoDeviceIsRunningInBootloader[] __asm__("s_095aa934");
extern const char sSwMixDetected[] __asm__("s_095aa95c");
extern const char sUnknownDownloadState[] __asm__("s_095aa96c");
extern const char sSetDownloadState[] __asm__("s_095aa984");
extern const char sRequestSetDownloadStateMD[] __asm__("s_095aaa88");
extern const char sResponseGetFileNamesStart[] __asm__("s_095aaef4");
extern const char sResponseGetFileNames[] __asm__("s_095aaf1c");
extern const char sResponseGetFileNamesEnd[] __asm__("s_095aaf3c");
extern const char sResponseGetDevicesStart[] __asm__("s_095aaf5c");
extern const char sResponseGetDevices[] __asm__("s_095aaf7c");
extern const char sResponseGetDevicesEnd[] __asm__("s_095aaf9c");
extern const char sText4c[] __asm__("s_095aafbc");
extern const char sSetDevicesInvalidModule[] __asm__("s_095aafc0");
extern const char sSetDevicesWaitingForDownload[] __asm__("s_095aafe4");
extern const char sCSPSwdlDevCtrlDebugCpp[] __asm__("s_095ab00c");
extern const char sResponseGetVersionsForDevice[] __asm__("s_095ab024");
extern const char sResponseGetVersionsForDeviceStart[] __asm__("s_095ab050");
extern const char sResponseGetVersionsForDeviceEnd[] __asm__("s_095ab088");
extern const char sResponseGetVersionsStart[] __asm__("s_095ab0b0");
extern const char sResponseGetVersions[] __asm__("s_095ab0d8");
extern const char sResponseGetVersionsEnd[] __asm__("s_095ab0f4");
extern const char sResponseGetModulesStart[] __asm__("s_095ab114");
extern const char sResponseGetModules[] __asm__("s_095ab138");
extern const char sResponseGetModulesEnd[] __asm__("s_095ab15c");

void hbAssert(int line, const char *file) __asm__("FUN_08084cfc");

class CSPSwdlDevCtrlStub {
public:
    void setDevicesInvalidModule(const CSwdlStringList &devices) __asm__("FUN_086c2580");
    void setDevicesWaitingForDownload(const CSwdlStringList &devices) __asm__("FUN_086c25e0");
    void setDownloadState(const int &state) __asm__("FUN_086c26f0");
    void responseGetFileNames(const CSwdlStringList &names, const unsigned char &part, const unsigned char &parts)
        __asm__("FUN_086c1d54");
    void responseGetDevices(const CSwdlStringList &devices) __asm__("FUN_086c2050");
    void responseGetVersionsForDevice(const int &index, const int &state, const CSwdlStringList &modules,
                                      const CSwdlIntList &current, const CSwdlIntList &target)
        __asm__("FUN_086c18d0");
    void responseGetVersions(const CSwdlIntList &versions, const unsigned char &part, const unsigned char &parts)
        __asm__("FUN_086c1e14");
    void responseGetModules(const CSwdlStringList &modules, const CSwdlByteList &instances, const unsigned char &count)
        __asm__("FUN_086c1f8c");
};

class CSPSwdlDevCtrlDebug : public CSPSwdlDevCtrlStub {
public:
    CHBString downloadStateToString(int state) __asm__("FUN_0862d288");
    CHBString versionStateToString(int state) __asm__("FUN_0862dec0");
    void setDevicesInvalidModule(const CSwdlStringList &devices) __asm__("FUN_0862e0dc");
    void setDevicesWaitingForDownload(const CSwdlStringList &devices) __asm__("FUN_0862e1a8");
    void setDownloadState(const int &state) __asm__("FUN_0862d390");
    void requestSetDownloadState(const int &state, const int &medium) __asm__("FUN_0862d628");
    void responseGetFileNames(const CSwdlStringList &names, const unsigned char &part, const unsigned char &parts)
        __asm__("FUN_0862df74");
    void responseGetDevices(const CSwdlStringList &devices) __asm__("FUN_0862e034");
    void traceVersionsForDevice(const CSwdlStringList &modules, const CSwdlIntList &current,
                                const CSwdlIntList &target) __asm__("FUN_0862e274");
    void responseGetVersionsForDevice(const CHBString &device, const int &index, const int &state,
                                      const CSwdlStringList &modules, const CSwdlIntList &current,
                                      const CSwdlIntList &target) __asm__("FUN_0862e348");
    void responseGetVersions(const CSwdlIntList &versions, const unsigned char &part, const unsigned char &parts)
        __asm__("FUN_0862e414");
    void responseGetModules(const CSwdlStringList &modules, const CSwdlByteList &instances, const unsigned char &count)
        __asm__("FUN_0862e4bc");
};

CHBString CSPSwdlDevCtrlDebug::downloadStateToString(int state)
{
    if (state == 0)
        return CHBString(sNotInitialized);
    if (state == 1)
        return CHBString(sNormalOperation);
    if (state == 2)
        return CHBString(sDownloadStateStarted);
    if (state == 3)
        return CHBString(sDownloadStarted);
    if (state == 4)
        return CHBString(sDownloadContinues);
    if (state == 5)
        return CHBString(sDownloadEnded);
    if (state == 6)
        return CHBString(sStartingApplicationsEnded);
    if (state == 7)
        return CHBString(sDownloadStateEnded);
    if (state == 8)
        return CHBString(sOneDeviceIsRunningInBootloader);
    if (state == 9)
        return CHBString(sPossiblyNoDeviceIsRunningInBootloader);
    if (state == 10)
        return CHBString(sSwMixDetected);
    return CHBString(sUnknownDownloadState);
}

void CSPSwdlDevCtrlDebug::setDownloadState(const int &state)
{
    CHBTrace trace(&tiSet);
    if (trace.isEnabled(64))
        trace.debug(sSetDownloadState, downloadStateToString(state).c_str());
    CSPSwdlDevCtrlStub::setDownloadState(state);
}

void CSPSwdlDevCtrlDebug::requestSetDownloadState(const int &state, const int &medium)
{
    CHBTrace trace(&tiRequest);
    if (trace.isEnabled(64))
        trace.debug(sRequestSetDownloadStateMD, downloadStateToString(state).c_str(), medium);
}

void CSPSwdlDevCtrlDebug::responseGetFileNames(const CSwdlStringList &names, const unsigned char &part,
                                               const unsigned char &parts)
{
    CHBTrace trace(&tiResponse);
    trace.info(sResponseGetFileNamesStart, part, parts);
    for (int i = 0; i < names.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sResponseGetFileNames, names[i].c_str());
    }
    trace.info(sResponseGetFileNamesEnd);
    CSPSwdlDevCtrlStub::responseGetFileNames(names, part, parts);
}

void CSPSwdlDevCtrlDebug::responseGetDevices(const CSwdlStringList &devices)
{
    CHBTrace trace(&tiResponse);
    trace.info(sResponseGetDevicesStart);
    for (int i = 0; i < devices.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sResponseGetDevices, devices[i].c_str());
    }
    trace.info(sResponseGetDevicesEnd);
    CSPSwdlDevCtrlStub::responseGetDevices(devices);
}

void CSPSwdlDevCtrlDebug::setDevicesInvalidModule(const CSwdlStringList &devices)
{
    CHBTrace trace(&tiSet);
    CHBString text;
    for (int i = 0; i < devices.count(); i++) {
        if (!text.isEmpty())
            text.append(sText4c);
        text.append(devices[i]);
    }
    if (trace.isEnabled(64))
        trace.debug(sSetDevicesInvalidModule, text.c_str());
    CSPSwdlDevCtrlStub::setDevicesInvalidModule(devices);
}

void CSPSwdlDevCtrlDebug::setDevicesWaitingForDownload(const CSwdlStringList &devices)
{
    CHBTrace trace(&tiSet);
    CHBString text;
    for (int i = 0; i < devices.count(); i++) {
        if (!text.isEmpty())
            text.append(sText4c);
        text.append(devices[i]);
    }
    if (trace.isEnabled(64))
        trace.debug(sSetDevicesWaitingForDownload, text.c_str());
    CSPSwdlDevCtrlStub::setDevicesWaitingForDownload(devices);
}

void CSPSwdlDevCtrlDebug::traceVersionsForDevice(const CSwdlStringList &modules, const CSwdlIntList &current,
                                                 const CSwdlIntList &target)
{
    CHBTrace trace(&tiResponse);
    if (modules.count() != current.count() || modules.count() != target.count())
        hbAssert(506, sCSPSwdlDevCtrlDebugCpp);
    CHBString text;
    for (int i = 0; i < modules.count(); i++) {
        const char *module = modules[i].c_str();
        const int &currentVersion = current[i];
        const int &targetVersion = target[i];
        trace.info(sResponseGetVersionsForDevice, module, currentVersion, targetVersion);
    }
}

void CSPSwdlDevCtrlDebug::responseGetVersionsForDevice(const CHBString &device, const int &index, const int &state,
                                                       const CSwdlStringList &modules, const CSwdlIntList &current,
                                                       const CSwdlIntList &target)
{
    CHBTrace trace(&tiResponse);
    trace.info(sResponseGetVersionsForDeviceStart, device.c_str(), index,
               versionStateToString(state).c_str());
    traceVersionsForDevice(modules, current, target);
    trace.info(sResponseGetVersionsForDeviceEnd);
    CSPSwdlDevCtrlStub::responseGetVersionsForDevice(index, state, modules, current, target);
}

void CSPSwdlDevCtrlDebug::responseGetVersions(const CSwdlIntList &versions, const unsigned char &part,
                                              const unsigned char &parts)
{
    CHBTrace trace(&tiResponse);
    trace.info(sResponseGetVersionsStart, part, parts);
    for (int i = 0; i < versions.count(); i++)
        trace.info(sResponseGetVersions, versions[i]);
    trace.info(sResponseGetVersionsEnd);
    CSPSwdlDevCtrlStub::responseGetVersions(versions, part, parts);
}

void CSPSwdlDevCtrlDebug::responseGetModules(const CSwdlStringList &modules, const CSwdlByteList &instances,
                                             const unsigned char &count)
{
    CHBTrace trace(&tiResponse);
    trace.info(sResponseGetModulesStart, count);
    for (int i = 0; i < modules.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sResponseGetModules, modules[i].c_str(), instances[i]);
    }
    trace.info(sResponseGetModulesEnd);
    CSPSwdlDevCtrlStub::responseGetModules(modules, instances, count);
}
