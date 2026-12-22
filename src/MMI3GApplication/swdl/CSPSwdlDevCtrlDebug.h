#ifndef CSPSWDLDEVCTRLDEBUG_H
#define CSPSWDLDEVCTRLDEBUG_H

#include "CSwdlTypes.h"

class CSPSwdlDevCtrlStub {
public:
    virtual ~CSPSwdlDevCtrlStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();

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

private:
    int m_4[54];
};

class CSPSwdlDevCtrlDebug : public CSPSwdlDevCtrlStub {
public:
    CSPSwdlDevCtrlDebug();
    virtual ~CSPSwdlDevCtrlDebug();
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
