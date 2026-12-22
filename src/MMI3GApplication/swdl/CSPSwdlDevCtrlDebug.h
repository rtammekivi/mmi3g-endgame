#ifndef CSPSWDLDEVCTRLDEBUG_H
#define CSPSWDLDEVCTRLDEBUG_H

#include "CSwdlTypes.h"

class CSPSwdlDevCtrlStub {
public:
    void setDevicesInvalidModule(const CSwdlStringList &devices) __asm__("FUN_086c2580");
    void setDevicesWaitingForDownload(const CSwdlStringList &devices) __asm__("FUN_086c25e0");
    void setDownloadState(const int &state) __asm__("FUN_086c26f0");
    void setVersionState(const int &state) __asm__("FUN_086c24e4");
    void responseGetFileNames(const CSwdlStringList &names, const unsigned char &part, const unsigned char &parts)
        __asm__("FUN_086c1d54");
    void responseGetDevices(const CSwdlStringList &devices) __asm__("FUN_086c2050");
    void responseGetVersionsForDevice(const int &index, const int &state, const CSwdlStringList &modules,
                                      const CSwdlIntList &current, const CSwdlIntList &target)
        __asm__("FUN_086c18d0");
    void responseGetVersions(const CSwdlIntList &versions, const unsigned char &device, const unsigned char &module)
        __asm__("FUN_086c1e14");
    void responseGetModules(const CSwdlStringList &modules, const CSwdlByteList &instances,
                            const unsigned char &device) __asm__("FUN_086c1f8c");
};

class CSPSwdlDevCtrlDebug : public CSPSwdlDevCtrlStub {
public:
    CHBString downloadStateToString(int state) __asm__("FUN_0862d288");
    CHBString versionStateToString(int state) __asm__("FUN_0862dec0");
    void setDevicesInvalidModule(const CSwdlStringList &devices) __asm__("FUN_0862e0dc");
    void setDevicesWaitingForDownload(const CSwdlStringList &devices) __asm__("FUN_0862e1a8");
    void setDownloadState(const int &state) __asm__("FUN_0862d390");
    void setDownloadMode(int mode) __asm__("FUN_0862d418");
    void setDownloadRunning(int running) __asm__("FUN_0862d470");
    void traceProductionModeResult(int enable) __asm__("FUN_0862d578");
    void setProductionModeValid(int valid) __asm__("FUN_0862d5d0");
    void requestEraseFpga() __asm__("FUN_0862da68");
    void requestSetProductionMode(const int &enable) __asm__("FUN_0862dba4");
    void traceSetDownloadMode(const int &mode) __asm__("FUN_0862d6ac");
    void traceReboot(const int &reason) __asm__("FUN_0862dbe8");
    void requestSetDownloadState(const int &state, const int &medium) __asm__("FUN_0862d628");
    void requestGetDevices() __asm__("FUN_0862d734");
    void requestGetModules(const unsigned char &device) __asm__("FUN_0862d770");
    void requestGetVersions(const unsigned char &device, const unsigned char &module) __asm__("FUN_0862d808");
    void requestSaveCurrentConfiguration(const int &medium) __asm__("FUN_0862d8a8");
    void requestGetDeviceName(const int &device) __asm__("FUN_0862db1c");
    void responseSaveCurrentConfiguration(const int &result) __asm__("FUN_0862dca0");
    void responseGetDeviceName(const CHBString &name) __asm__("FUN_0862de68");
    void responseGetFileNames(const CSwdlStringList &names, const unsigned char &part, const unsigned char &parts)
        __asm__("FUN_0862df74");
    void responseGetDevices(const CSwdlStringList &devices) __asm__("FUN_0862e034");
    void traceVersionsForDevice(const CSwdlStringList &modules, const CSwdlIntList &current,
                                const CSwdlIntList &target) __asm__("FUN_0862e274");
    void responseGetVersionsForDevice(const CHBString &device, const int &index, const int &state,
                                      const CSwdlStringList &modules, const CSwdlIntList &current,
                                      const CSwdlIntList &target) __asm__("FUN_0862e348");
    void responseGetVersions(const CSwdlIntList &versions, const unsigned char &device, const unsigned char &module)
        __asm__("FUN_0862e414");
    void responseGetModules(const CSwdlStringList &modules, const CSwdlByteList &instances,
                            const unsigned char &device) __asm__("FUN_0862e4bc");
};

#endif
