/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CSwdlTypes.h"

extern const CHBTraceInfo tiSet __asm__("d_09ce33cc");
extern const CHBTraceInfo tiRequest __asm__("d_09ce33c0");
extern const CHBTraceInfo tiResponse __asm__("d_09ce33b4");

extern const char sNotInitialized[] __asm__("s_095ab264");
extern const char sReboot[] __asm__("s_095ab278");
extern const char sSummary[] __asm__("s_095ab280");
extern const char sReadingMetainfo[] __asm__("s_095ab288");
extern const char sUnknown[] __asm__("s_095ab298");
extern const char sSetTriggerPanel[] __asm__("s_095ab2a8");
extern const char sRequestGetProgressDetailsEmptyStringDenotify[] __asm__("s_095ab310");
extern const char sRequestGetProgressDetailsNotifyOn[] __asm__("s_095ab354");
extern const char sNotInitialized2[] __asm__("s_095ab384");
extern const char sAbortDownload[] __asm__("s_095ab394");
extern const char sFileError[] __asm__("s_095ab3a4");
extern const char sClientError[] __asm__("s_095ab3b0");
extern const char sDeadDevice[] __asm__("s_095ab3bc");
extern const char sDevicesNotReconnected[] __asm__("s_095ab3c8");
extern const char sDownloadTerminated[] __asm__("s_095ab3e0");
extern const char sSwitchMedium[] __asm__("s_095ab3f4");
extern const char sStartApplications[] __asm__("s_095ab404");
extern const char sErrorImportData[] __asm__("s_095ab418");
extern const char sErrorReadMetainfo[] __asm__("s_095ab428");
extern const char sUnexpectedRestart[] __asm__("s_095ab43c");
extern const char sUnknownValue[] __asm__("s_095ab450");
extern const char sAbortDevice[] __asm__("s_095ab464");
extern const char sAbortCompletly[] __asm__("s_095ab470");
extern const char sRetry[] __asm__("s_095ab480");
extern const char sCancel[] __asm__("s_095ab488");
extern const char sContinue[] __asm__("s_095ab490");
extern const char sOk[] __asm__("s_095ab49c");
extern const char sRequestHandleUserSelectionTypeIdSelection[] __asm__("s_095ab4a0");
extern const char sNone[] __asm__("s_095ab518");
extern const char sReadBlock[] __asm__("s_095ab520");
extern const char sEraseFlash[] __asm__("s_095ab52c");
extern const char sProgramFlash[] __asm__("s_095ab538");
extern const char sCalculateChecksum[] __asm__("s_095ab548");
extern const char sOpenFile[] __asm__("s_095ab55c");
extern const char sCloseFile[] __asm__("s_095ab568");
extern const char sUserinfoText[] __asm__("s_095ab574");
extern const char sCopyFiles[] __asm__("s_095ab584");
extern const char sWaitForDevicesAfterUnlock[] __asm__("s_095ab590");
extern const char sWaitForDevicesAfterUnlockDuringFlashtimeout[] __asm__("s_095ab5b0");
extern const char sReportUnlock[] __asm__("s_095ab5e4");
extern const char sOpenFileAnimatedDots[] __asm__("s_095ab5f4");
extern const char sSwitchToDownloadMode[] __asm__("s_095ab60c");
extern const char sDeviceReboots[] __asm__("s_095ab624");
extern const char sContactingDevice[] __asm__("s_095ab634");
extern const char sDelayContactingDevice[] __asm__("s_095ab648");
extern const char sSetUpdateDevice[] __asm__("s_095ab660");
extern const char sWaitForLateReconnecting[] __asm__("s_095ab670");
extern const char sWaitForReconnecting[] __asm__("s_095ab688");
extern const char sFlashTimeout[] __asm__("s_095ab69c");
extern const char sResponseGetDynamicProgressDetails[] __asm__("s_095ab6ac");
extern const char sResponseIndicateDismissPopUpTypeId[] __asm__("s_095ab6e0");
extern const char sResponseIndicatePopUpTypeIdPrioErrorInfo[] __asm__("s_095ab714");
extern const char sComma[] __asm__("s_095ab764");
extern const char sSetActiveDevicesUnchanged[] __asm__("s_095ab768");
extern const char sSetActiveDevices[] __asm__("s_095ab794");
extern const char sSetLostDevicesUnchanged[] __asm__("s_095ab7b0");
extern const char sSetLostDevices[] __asm__("s_095ab7d8");
extern const char sSetDevicesOverviewProgress[] __asm__("s_095ab7f4");

struct CSwdlDeviceProgress {
    CHBString m_device;
    signed char m_percent;
};

struct CSwdlProgressList {
    int count() const { return m_count; }
    const CSwdlDeviceProgress &operator[](int i) const __asm__("FUN_0862f2f8");

    int m_count;
    int m_capacity;
    CSwdlDeviceProgress *m_data;
    CSwdlDeviceProgress m_default;
};

struct CSwdlStringListAttribute : CSwdlStringList {
    bool operator==(const CSwdlStringList &other) const __asm__("FUN_081d7d04");
};

class CSPHSwdlProgressStub {
public:
    void setActiveDevices(const CSwdlStringList &devices) __asm__("FUN_087263c8");
    void setLostDevices(const CSwdlStringList &devices) __asm__("FUN_08726468");
    void setTriggerPanel(const int &panel) __asm__("FUN_087264c8");
    void setDevicesOverviewProgress(const CSwdlProgressList &progress) __asm__("FUN_08726518");
    void responseIndicateDismissPopUp(const int &type, const CHBString &id) __asm__("FUN_08725e9c");
    void responseIndicatePopUp(const int &type, const CHBString &id, const signed char &priority, const int &error,
                               const int &detail, const CHBString &info) __asm__("FUN_08725f4c");
    void responseGetDynamicProgressDetails(const int &action, const signed char &percent, const CHBString &info)
        __asm__("FUN_0872602c");

    int m_0[35];
    CSwdlStringListAttribute m_lostDevices;
    int m_9c;
    CSwdlStringListAttribute m_activeDevices;
    int m_b0[3];
    int m_lostDevicesState;
    int m_c0;
    int m_activeDevicesState;
    CHBString m_progressDevice;
};

class CSPHSwdlProgressStubDebug : public CSPHSwdlProgressStub {
public:
    CHBString popUpTypeToString(const int &type) __asm__("FUN_0862e950");
    CHBString selectionToString(const int &selection) __asm__("FUN_0862ea78");
    void setTriggerPanel(const int &panel) __asm__("FUN_0862e748");
    void setActiveDevices(const CSwdlStringList &devices) __asm__("FUN_0862f098");
    void setLostDevices(const CSwdlStringList &devices) __asm__("FUN_0862f1c8");
    void setDevicesOverviewProgress(const CSwdlProgressList &progress) __asm__("FUN_0862f330");
    void requestGetProgressDetails(const CHBString &device) __asm__("FUN_0862e8c8");
    void requestHandleUserSelection(const int &type, const CHBString &id, const int &selection)
        __asm__("FUN_0862eb3c");
    void responseGetDynamicProgressDetails(const int &action, const signed char &percent, const CHBString &info)
        __asm__("FUN_0862ec84");
    void responseIndicateDismissPopUp(const int &type, const CHBString &id) __asm__("FUN_0862ef34");
    void responseIndicatePopUp(const int &type, const CHBString &id, signed char priority, int error, int detail,
                               const CHBString &info) __asm__("FUN_0862efc8");
};

void CSPHSwdlProgressStubDebug::setTriggerPanel(const int &panel)
{
    CHBTrace trace(&tiSet);
    CHBString text;
    int value = panel;
    if (value == 0)
        text = sNotInitialized;
    else if (value == 1)
        text = sReboot;
    else if (value == 2)
        text = sSummary;
    else if (value == 3)
        text = sReadingMetainfo;
    else
        text.format(sUnknown, value);
    if (trace.isEnabled(64))
        trace.debug(sSetTriggerPanel, text.c_str());
    CSPHSwdlProgressStub::setTriggerPanel(panel);
}

void CSPHSwdlProgressStubDebug::requestGetProgressDetails(const CHBString &device)
{
    CHBTrace trace(&tiRequest);
    if (device.isEmpty()) {
        if (trace.isEnabled(64))
            trace.debug(sRequestGetProgressDetailsEmptyStringDenotify, m_progressDevice.c_str());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sRequestGetProgressDetailsNotifyOn, device.c_str());
    }
}

CHBString CSPHSwdlProgressStubDebug::popUpTypeToString(const int &type)
{
    CHBString text;
    int value = type;
    if (value == 0)
        text = sNotInitialized2;
    else if (value == 1)
        text = sAbortDownload;
    else if (value == 2)
        text = sFileError;
    else if (value == 3)
        text = sClientError;
    else if (value == 4)
        text = sDeadDevice;
    else if (value == 5)
        text = sDevicesNotReconnected;
    else if (value == 6)
        text = sDownloadTerminated;
    else if (value == 7)
        text = sSwitchMedium;
    else if (value == 8)
        text = sStartApplications;
    else if (value == 9)
        text = sErrorImportData;
    else if (value == 10)
        text = sErrorReadMetainfo;
    else if (value == 11)
        text = sUnexpectedRestart;
    else
        text.format(sUnknownValue, value);
    return text;
}

CHBString CSPHSwdlProgressStubDebug::selectionToString(const int &selection)
{
    CHBString text;
    int value = selection;
    if (value == 0)
        text = sNotInitialized2;
    else if (value == 1)
        text = sAbortDevice;
    else if (value == 2)
        text = sAbortCompletly;
    else if (value == 3)
        text = sRetry;
    else if (value == 4)
        text = sCancel;
    else if (value == 5)
        text = sContinue;
    else if (value == 6)
        text = sOk;
    else
        text.format(sUnknownValue, value);
    return text;
}

void CSPHSwdlProgressStubDebug::requestHandleUserSelection(const int &type, const CHBString &id, const int &selection)
{
    CHBTrace trace(&tiRequest);
    if (trace.isEnabled(64))
        trace.debug(sRequestHandleUserSelectionTypeIdSelection, popUpTypeToString(type).c_str(),
                    id.c_str(), selectionToString(selection).c_str());
}

void CSPHSwdlProgressStubDebug::responseGetDynamicProgressDetails(const int &action, const signed char &percent,
                                                                  const CHBString &info)
{
    CHBTrace trace(&tiResponse);
    CHBString text;
    int value = action;
    if (value == 0)
        text = sNotInitialized2;
    else if (value == 1)
        text = sNone;
    else if (value == 2)
        text = sReadBlock;
    else if (value == 3)
        text = sEraseFlash;
    else if (value == 4)
        text = sProgramFlash;
    else if (value == 5)
        text = sCalculateChecksum;
    else if (value == 6)
        text = sOpenFile;
    else if (value == 7)
        text = sCloseFile;
    else if (value == 8)
        text = CHBString(sUserinfoText) + info;
    else if (value == 9)
        text = sCopyFiles;
    else if (value == 10)
        text = sWaitForDevicesAfterUnlock;
    else if (value == 11)
        text = sWaitForDevicesAfterUnlockDuringFlashtimeout;
    else if (value == 12)
        text = sReportUnlock;
    else if (value == 13)
        text = sOpenFileAnimatedDots;
    else if (value == 14)
        text = sSwitchToDownloadMode;
    else if (value == 15)
        text = sDeviceReboots;
    else if (value == 16)
        text = sContactingDevice;
    else if (value == 17)
        text = sDelayContactingDevice;
    else if (value == 18)
        text = sStartApplications;
    else if (value == 19)
        text = sSetUpdateDevice;
    else if (value == 20)
        text = sWaitForLateReconnecting;
    else if (value == 21)
        text = sWaitForReconnecting;
    else if (value == 22)
        text = sFlashTimeout;
    else
        text.format(sUnknownValue, value);
    if (trace.isEnabled(64))
        trace.debug(sResponseGetDynamicProgressDetails, text.c_str(), percent);
    CSPHSwdlProgressStub::responseGetDynamicProgressDetails(action, percent, info);
}

void CSPHSwdlProgressStubDebug::responseIndicateDismissPopUp(const int &type, const CHBString &id)
{
    CHBTrace trace(&tiResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseIndicateDismissPopUpTypeId, popUpTypeToString(type).c_str(), id.c_str());
    CSPHSwdlProgressStub::responseIndicateDismissPopUp(type, id);
}

void CSPHSwdlProgressStubDebug::responseIndicatePopUp(const int &type, const CHBString &id, signed char priority,
                                                      int error, int detail, const CHBString &info)
{
    CHBTrace trace(&tiResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseIndicatePopUpTypeIdPrioErrorInfo,
                    popUpTypeToString(type).c_str(), id.c_str(), priority, error, detail, info.c_str());
    CSPHSwdlProgressStub::responseIndicatePopUp(type, id, priority, error, detail, info);
}

void CSPHSwdlProgressStubDebug::setActiveDevices(const CSwdlStringList &devices)
{
    CHBTrace trace(&tiSet);
    CHBString text;
    for (int i = 0; i < devices.count(); i++) {
        text.append(devices[i]);
        if (i < devices.count() - 1)
            text + CHBString(sComma);
    }
    if (m_activeDevices == devices && m_activeDevicesState == 2) {
        if (trace.isEnabled(64))
            trace.debug(sSetActiveDevicesUnchanged, text.c_str());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sSetActiveDevices, text.c_str());
    }
    CSPHSwdlProgressStub::setActiveDevices(devices);
}

void CSPHSwdlProgressStubDebug::setLostDevices(const CSwdlStringList &devices)
{
    CHBTrace trace(&tiSet);
    CHBString text;
    for (int i = 0; i < devices.count(); i++) {
        text.append(devices[i]);
        if (i < devices.count() - 1)
            text + CHBString(sComma);
    }
    if (m_lostDevices == devices && m_lostDevicesState == 2) {
        if (trace.isEnabled(64))
            trace.debug(sSetLostDevicesUnchanged, text.c_str());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sSetLostDevices, text.c_str());
    }
    CSPHSwdlProgressStub::setLostDevices(devices);
}

void CSPHSwdlProgressStubDebug::setDevicesOverviewProgress(const CSwdlProgressList &progress)
{
    CHBTrace trace(&tiSet);
    for (int i = 0; i < progress.count(); i++) {
        if (trace.isEnabled(64)) {
            int count = progress.count();
            const char *device = progress[i].m_device.c_str();
            int percent = progress[i].m_percent;
            trace.debug(sSetDevicesOverviewProgress, i, count, device, percent);
        }
    }
    CSPHSwdlProgressStub::setDevicesOverviewProgress(progress);
}
