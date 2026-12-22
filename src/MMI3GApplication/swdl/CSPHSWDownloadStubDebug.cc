/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI20CSwdlHardwareVersionEixEi=0x086343fc _ZNK7CHBListI24CSwdlDeviceConfigurationEixEi=0x086347b0 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 */
#include "CSPHSWDownloadStubDebug.h"

extern const CHBTraceInfo traceSetDeviceInfoRequest __asm__("d_09ce3444");
extern const CHBTraceInfo traceSetDlServerRequest __asm__("d_09ce345c");
extern const CHBTraceInfo traceDlSummary __asm__("d_09ce3468");
extern const CHBTraceInfo traceDlProgress __asm__("d_09ce3474");
extern const CHBTraceInfo traceReleaseInfo __asm__("d_09ce3480");
extern const CHBTraceInfo traceDmState __asm__("d_09ce348c");
extern const CHBTraceInfo traceDlServerInfo __asm__("d_09ce34a4");
extern const CHBTraceInfo traceDeviceInfo __asm__("d_09ce34bc");
extern const CHBTraceInfo traceSwConfiguration __asm__("d_09ce34c8");
extern const char sHardwareVersion[] __asm__("s_095add28");
extern const char sUpdate[] __asm__("s_095add10");
extern const char sDonTUpdate[] __asm__("s_095add18");
extern const char sSELECTN[] __asm__("s_095add4c");
extern const char sSELECTY[] __asm__("s_095add58");
extern const char sSELECTS[] __asm__("s_095add64");
extern const char sSELECTNA[] __asm__("s_095add70");
extern const char sUnknown[] __asm__("s_095add7c");
extern const char sDeviceConfiguration[] __asm__("s_095add8c");
extern const char sSTATEWAITINGFORDEVICES[] __asm__("s_095addd4");
extern const char sSTATESWITCHTODOWNLOAD[] __asm__("s_095addf0");
extern const char sSTATEOPENFILE[] __asm__("s_095ade0c");
extern const char sSTATECLOSEFILE[] __asm__("s_095ade1c");
extern const char sSTATECONTACTINGDEVICE[] __asm__("s_095ade30");
extern const char sSTATEDELAYCONTACTINGDEVICE[] __asm__("s_095ade48");
extern const char sSTATERESTARTING[] __asm__("s_095ade68");
extern const char sSTATEBOOTING[] __asm__("s_095ade7c");
extern const char sSTATESTARTINGAPPLICATION[] __asm__("s_095ade8c");
extern const char sSTATEREADINGMETAINFO[] __asm__("s_095adea8");
extern const char sSTATEABORTEDBYDM[] __asm__("s_095adec0");
extern const char sSTATEDEVICESREGISTERED[] __asm__("s_095aded4");
extern const char sSetDmState[] __asm__("s_095adef0");
extern const char sSUMMARYOK[] __asm__("s_095adf04");
extern const char sSUMMARYNOK[] __asm__("s_095adf10");
extern const char sSetDlSummary[] __asm__("s_095adf1c");
extern const char sRequestSetDlServer[] __asm__("s_095adf34");
extern const char sProgress[] __asm__("s_095adff4");
extern const char sUSERINFOREADINGBLOCK[] __asm__("s_095ae02c");
extern const char sUSERINFODELETINGFLASH[] __asm__("s_095ae044");
extern const char sUSERINFOPROGRAMMINGFLASH[] __asm__("s_095ae060");
extern const char sUSERINFOCALCULATINGCHECKSUM[] __asm__("s_095ae07c");
extern const char sUSERINFOTEXT[] __asm__("s_095ae09c");
extern const char sResponseUpdateDlProgress[] __asm__("s_095ae0ac");
extern const char sRequestSetDeviceInfo[] __asm__("s_095ae114");
extern const char sSetDeviceInfo[] __asm__("s_095ae134");
extern const char sSeparator[] __asm__("s_095ae14c");
extern const char sSetReleaseInfo[] __asm__("s_095ae150");
extern const char sSetDlServerInfo[] __asm__("s_095ae168");
extern const char sSetSwConfigurationBegin[] __asm__("s_095ae184");
extern const char sSetSwConfiguration[] __asm__("s_095ae1a4");
extern const char sSetSwConfigurationEnd[] __asm__("s_095ae1c0");

CHBString CSPHSWDownloadStubDebug::toString(const CSwdlHardwareVersion &version) const
{
    CHBString text;
    text.format(sHardwareVersion, version.m_name.c_str(), version.m_hardware, version.m_boloVersion,
                version.m_updateBolo ? sUpdate : sDonTUpdate, version.m_applicationVersion,
                version.m_updateApplication ? sUpdate : sDonTUpdate);
    return text;
}

CHBString CSPHSWDownloadStubDebug::toString(const CSwdlDeviceConfiguration &device) const
{
    CHBString text;
    CHBString selection;
    switch (device.m_selection) {
    case 0:
        selection = sSELECTN;
        break;
    case 1:
        selection = sSELECTY;
        break;
    case 2:
        selection = sSELECTS;
        break;
    case 3:
        selection = sSELECTNA;
        break;
    default:
        selection.format(sUnknown, device.m_selection);
        break;
    }
    text.format(sDeviceConfiguration, device.m_name.c_str(), device.m_currentLanguage, device.m_targetLanguage, selection.c_str());
    return text;
}

void CSPHSWDownloadStubDebug::setDmState(const int &state)
{
    CHBTrace trace(&traceDmState);
    CHBString text;
    switch (state) {
    case 0:
        text = sSTATEWAITINGFORDEVICES;
        break;
    case 1:
        text = sSTATESWITCHTODOWNLOAD;
        break;
    case 2:
        text = sSTATEOPENFILE;
        break;
    case 3:
        text = sSTATECLOSEFILE;
        break;
    case 4:
        text = sSTATECONTACTINGDEVICE;
        break;
    case 5:
        text = sSTATEDELAYCONTACTINGDEVICE;
        break;
    case 6:
        text = sSTATERESTARTING;
        break;
    case 7:
        text = sSTATEBOOTING;
        break;
    case 8:
        text = sSTATESTARTINGAPPLICATION;
        break;
    case 9:
        text = sSTATEREADINGMETAINFO;
        break;
    case 10:
        text = sSTATEABORTEDBYDM;
        break;
    case 11:
        text = sSTATEDEVICESREGISTERED;
        break;
    default:
        text.format(sUnknown, state);
        break;
    }
    if (trace.isEnabled(64))
        trace.debug(sSetDmState, text.c_str());
    updateDmState(state);
}

void CSPHSWDownloadStubDebug::setDlSummary(const int &summary)
{
    CHBTrace trace(&traceDlSummary);
    CHBString text;
    switch (summary) {
    case 0:
        text = sSUMMARYOK;
        break;
    case 1:
        text = sSUMMARYNOK;
        break;
    default:
        text.format(sUnknown, summary);
        break;
    }
    if (trace.isEnabled(64))
        trace.debug(sSetDlSummary, text.c_str());
    updateDlSummary(summary);
}

void CSPHSWDownloadStubDebug::requestSetDlServer(const int &server)
{
    CHBTrace trace(&traceSetDlServerRequest);
    if (trace.isEnabled(64))
        trace.debug(sRequestSetDlServer, serverToString(server).c_str());
}

void CSPHSWDownloadStubDebug::responseUpdateDlProgress(const CHBString &device, const int &progress,
                                                       const int &userInfo, const CHBString &text, int print)
{
    CHBTrace trace(&traceDlProgress);
    if (print)
        hbPrintf(sProgress, progress);
    CHBString info;
    switch (userInfo) {
    case 0:
        info = sUSERINFOREADINGBLOCK;
        break;
    case 1:
        info = sUSERINFODELETINGFLASH;
        break;
    case 2:
        info = sUSERINFOPROGRAMMINGFLASH;
        break;
    case 3:
        info = sUSERINFOCALCULATINGCHECKSUM;
        break;
    case 255:
        info = sUSERINFOTEXT;
        break;
    default:
        info.format(sUnknown, userInfo);
        break;
    }
    if (trace.isEnabled(64))
        trace.debug(sResponseUpdateDlProgress, device.c_str(), progress, info.c_str(), text.c_str());
    updateDlProgress(device, progress, userInfo, text);
}

void CSPHSWDownloadStubDebug::requestSetDeviceInfo(const CSwdlDeviceConfiguration &device)
{
    CHBTrace trace(&traceSetDeviceInfoRequest);
    if (trace.isEnabled(64))
        trace.debug(sRequestSetDeviceInfo, toString(device).c_str());
    for (int i = 0; i < device.m_hardware.m_count; i++) {
        CHBString text = toString(device.m_hardware[i]);
        if (trace.isEnabled(64))
            trace.debug(sRequestSetDeviceInfo, text.c_str());
    }
}

void CSPHSWDownloadStubDebug::setDeviceInfo(const CSwdlDeviceConfiguration &device)
{
    CHBTrace trace(&traceDeviceInfo);
    if (trace.isEnabled(64))
        trace.debug(sSetDeviceInfo, toString(device).c_str());
    for (int i = 0; i < device.m_hardware.m_count; i++) {
        CHBString text = toString(device.m_hardware[i]);
        if (trace.isEnabled(64))
            trace.debug(sSetDeviceInfo, text.c_str());
    }
    updateDeviceInfo(device);
}

void CSPHSWDownloadStubDebug::setReleaseInfo(const CHBList<CHBString> &releases)
{
    CHBTrace trace(&traceReleaseInfo);
    CHBString text;
    for (int i = 0; i < releases.m_count; i++) {
        if (i > 0)
            text.append(sSeparator);
        text.append(releases[i]);
    }
    if (trace.isEnabled(64))
        trace.debug(sSetReleaseInfo, text.c_str());
    updateReleaseInfo(releases);
}

void CSPHSWDownloadStubDebug::setDlServerInfo(const CHBList<int> &servers)
{
    CHBTrace trace(&traceDlServerInfo);
    CHBString text;
    for (int i = 0; i < servers.m_count; i++) {
        if (i > 0)
            text.append(sSeparator);
        text.append(serverToString(servers[i]));
    }
    if (trace.isEnabled(64))
        trace.debug(sSetDlServerInfo, text.c_str());
    updateDlServerInfo(servers);
}

void CSPHSWDownloadStubDebug::setSwConfiguration(const CHBList<CSwdlDeviceConfiguration> &configuration)
{
    CHBTrace trace(&traceSwConfiguration);
    trace.info(sSetSwConfigurationBegin);
    for (int i = 0; i < configuration.m_count; i++) {
        CHBString text = toString(configuration[i]);
        if (trace.isEnabled(64))
            trace.debug(sSetSwConfiguration, text.c_str());
        for (int j = 0; j < configuration[i].m_hardware.m_count; j++) {
            CHBString version = toString(configuration[i].m_hardware[j]);
            if (trace.isEnabled(64))
                trace.debug(sSetSwConfiguration, version.c_str());
        }
    }
    trace.info(sSetSwConfigurationEnd);
    updateSwConfiguration(configuration);
}
