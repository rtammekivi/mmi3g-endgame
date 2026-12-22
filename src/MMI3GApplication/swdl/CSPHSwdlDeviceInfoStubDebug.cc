/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZNK7CHBListIhEixEi=0x08085ec0 _ZNK7CHBListIiEixEi=0x080a0610 _ZNK7CHBListIjEixEi=0x080d3950 */
#include "CSPHSwdlDeviceInfoStubDebug.h"

extern const CHBTraceInfo traceDeviceInfo __asm__("d_09ce3408");
extern const char sSetSummaryChanged[] __asm__("s_095ad2f0");
extern const char sSetSummaryChangedUnchanged[] __asm__("s_095ad310");
extern const char sNotInitialized[] __asm__("s_095ad33c");
extern const char sSelection[] __asm__("s_095ad34c");
extern const char sSummary[] __asm__("s_095ad358");
extern const char sPreCondition[] __asm__("s_095ad360");
extern const char sPostCondition[] __asm__("s_095ad370");
extern const char sUnknownValue[] __asm__("s_095ad380");
extern const char sRequestSetAccessType[] __asm__("s_095ad3a0");
extern const char sRetry[] __asm__("s_095ad394");
extern const char sEmpty[] __asm__("s_095ad39c");
extern const char sRemovedModule[] __asm__("s_095ad68c");
extern const char sInternalErrorExpectedVersionIsSet[] __asm__("s_095ad69c");
extern const char sNewModuleVersion[] __asm__("s_095ad6c8");
extern const char sNoUpdate[] __asm__("s_095ad6dc");
extern const char sCDVersion0UnexpectedUpdate[] __asm__("s_095ad6e8");
extern const char sCDVersion0[] __asm__("s_095ad708");
extern const char sNoUpdateToTargetVersionVersionUnchanged[] __asm__("s_095ad718");
extern const char sNoUpdateToTargetVersionVersionChanged[] __asm__("s_095ad748");
extern const char sNewModuleUpdateOK[] __asm__("s_095ad778");
extern const char sUpdateOK[] __asm__("s_095ad790");
extern const char sNewModuleUpdateFrom0OK[] __asm__("s_095ad79c");
extern const char sUpdateFrom0OK[] __asm__("s_095ad7bc");
extern const char sMissing[] __asm__("s_095ad7d0");
extern const char sUnexpectedUpdate[] __asm__("s_095ad7d8");
extern const char sInternalError[] __asm__("s_095ad7ec");
extern const char sNone[] __asm__("s_095ad7fc");
extern const char sUnknownValue2[] __asm__("s_095ad678");
extern const char sResponseGetFileDetails[] __asm__("s_095ad82c");
extern const char sUpdated[] __asm__("s_095ad804");
extern const char sNotUpdated[] __asm__("s_095ad80c");
extern const char sLanguageError[] __asm__("s_095ad818");
extern const char sNotInitializedAccessType[] __asm__("s_095ad870");
extern const char sYes[] __asm__("s_095ad890");
extern const char sNo[] __asm__("s_095ad894");
extern const char sNotExisting[] __asm__("s_095ad898");
extern const char sNotAvailable[] __asm__("s_095ad8a8");
extern const char sPartial[] __asm__("s_095ad8b8");
extern const char sNotInitialised[] __asm__("s_095ad8c0");
extern const char sIncompatible[] __asm__("s_095ad8d4");
extern const char sError[] __asm__("s_095ad8e4");
extern const char sCorrupted[] __asm__("s_095ad8ec");
extern const char sNotActivated[] __asm__("s_095ad8f8");
extern const char sCheckTimeout[] __asm__("s_095ad908");
extern const char sComponentNotRegistered[] __asm__("s_095ad918");
extern const char sPacketError[] __asm__("s_095ad930");
extern const char sResultError[] __asm__("s_095ad93c");
extern const char sUnknownValueForSelection[] __asm__("s_095ad948");
extern const char sText[] __asm__("s_095ad96c");
extern const char sOK[] __asm__("s_095ad970");
extern const char sNOK[] __asm__("s_095ad974");
extern const char sNew[] __asm__("s_095ad978");
extern const char sOld[] __asm__("s_095ad97c");
extern const char sUnknownValueForSummary[] __asm__("s_095ad980");
extern const char sUnknownAccessType[] __asm__("s_095ad9a0");
extern const char sSeparator[] __asm__("s_095ad9b8");
extern const char sResponseGetTargetVersions[] __asm__("s_095ad9bc");
extern const char sResponseGetVersions[] __asm__("s_095ad9e0");
extern const char sResponseGetFileNames[] __asm__("s_095ada00");
extern const char sResponseGetLanguagesStart[] __asm__("s_095ada20");
extern const char sResponseGetLanguages[] __asm__("s_095ada58");
extern const char sResponseGetLanguagesEnd[] __asm__("s_095ada78");
extern const char sResponseGetAdditionalInfo[] __asm__("s_095ada98");
extern const char sResponseGetDevicesStart[] __asm__("s_095adabc");
extern const char sResponseGetDevices[] __asm__("s_095adadc");
extern const char sResponseGetDevicesEnd[] __asm__("s_095adb00");
extern const char sSourceFile[] __asm__("s_095adb20");
extern const char sResponseGetErrorsStartItemS[] __asm__("s_095adb40");
extern const char sResponseGetErrors[] __asm__("s_095adb6c");
extern const char sResponseGetErrorsEnd[] __asm__("s_095adb8c");
extern const char sResponseGetModulesStart[] __asm__("s_095adbac");
extern const char sResponseGetModulesH[] __asm__("s_095adbcc");
extern const char sResponseGetModulesEnd[] __asm__("s_095adbfc");

void CSPHSwdlDeviceInfoStubDebug::setSummaryChanged(const CHBString &summary)
{
    CHBTrace trace(&traceDeviceInfo);
    if (summary != m_summary) {
        if (trace.isEnabled(64))
            trace.debug(sSetSummaryChanged, summary.c_str());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sSetSummaryChangedUnchanged, summary.c_str());
    }
    CSPHSwdlDeviceInfoStub::setSummaryChanged(summary);
}

void CSPHSwdlDeviceInfoStubDebug::requestSetAccessType(const int &type)
{
    CHBTrace trace(&traceDeviceInfo);
    CHBString text;
    if (type == 0)
        text = sNotInitialized;
    else if (type == 1)
        text = sSelection;
    else if (type == 2)
        text = sSummary;
    else if (type == 3)
        text = sPreCondition;
    else if (type == 4)
        text = sPostCondition;
    else
        text = sUnknownValue;
    m_accessType = type;
    if (trace.isEnabled(64))
        trace.debug(sRequestSetAccessType, text.c_str(), CASWDownloadCtrlDataContainer::instance()->phase() == 4 ? sRetry : sEmpty);
}

CHBString CSPHSwdlDeviceInfoStubDebug::fileResultToString(int result) const
{
    if (result == 0)
        return sNotInitialized;
    if (result == 1)
        return sRemovedModule;
    if (result == 2)
        return sInternalErrorExpectedVersionIsSet;
    if (result == 3)
        return sNewModuleVersion;
    if (result == 4)
        return sNoUpdate;
    if (result == 5)
        return sCDVersion0UnexpectedUpdate;
    if (result == 6)
        return sCDVersion0;
    if (result == 7)
        return sNoUpdateToTargetVersionVersionUnchanged;
    if (result == 8)
        return sNoUpdateToTargetVersionVersionChanged;
    if (result == 9)
        return sNewModuleUpdateOK;
    if (result == 10)
        return sUpdateOK;
    if (result == 11)
        return sNewModuleUpdateFrom0OK;
    if (result == 12)
        return sUpdateFrom0OK;
    if (result == 13)
        return sMissing;
    if (result == 14)
        return sUnexpectedUpdate;
    if (result == 15)
        return sInternalError;
    if (result == 16)
        return sNone;
    CHBString text;
    text.format(sUnknownValue2, result);
    return text;
}

void CSPHSwdlDeviceInfoStubDebug::responseGetFileDetails(const int &result, const unsigned &installed,
                                                         const unsigned &available, const unsigned &target,
                                                         const int &updated, const int &languageError,
                                                         const CHBString &file, const CHBString &path)
{
    CHBTrace trace(&traceDeviceInfo);
    if (trace.isEnabled(64))
        trace.debug(sResponseGetFileDetails, fileResultToString(result).c_str(), installed, available, target,
                    updated ? sUpdated : sNotUpdated, languageError ? sLanguageError : sEmpty, file.c_str(), path.c_str());
    CSPHSwdlDeviceInfoStub::responseGetFileDetails(result, installed, available, target, updated, languageError, file,
                                                   path);
}

CHBString CSPHSwdlDeviceInfoStubDebug::stateToString(int state) const
{
    CHBString text;
    if (m_accessType == 0) {
        text = sNotInitializedAccessType;
    } else if (isSelection()) {
        if (state == 1)
            text = sYes;
        else if (state == 2)
            text = sNo;
        else if (state == 3)
            text = sNotExisting;
        else if (state == 4)
            text = sNotAvailable;
        else if (state == 5)
            text = sPartial;
        else if (state == 0)
            text = sNotInitialised;
        else if (state == 6)
            text = sIncompatible;
        else if (state == 7)
            text = sError;
        else if (state == 8)
            text = sCorrupted;
        else if (state == 9)
            text = sNotActivated;
        else if (state == 10)
            text = sCheckTimeout;
        else if (state == 11)
            text = sComponentNotRegistered;
        else if (state == 12)
            text = sPacketError;
        else if (state == 13)
            text = sResultError;
        else
            text.format(sUnknownValueForSelection, state);
    } else if (isSummary()) {
        if (state == 1)
            text = sText;
        else if (state == 2)
            text = sOK;
        else if (state == 3)
            text = sNOK;
        else if (state == 4)
            text = sNew;
        else if (state == 5)
            text = sOld;
        else if (state == 0)
            text = sNotInitialised;
        else
            text.format(sUnknownValueForSummary, state);
    } else {
        text = sUnknownAccessType;
    }
    return text;
}

CSwdlString CSPHSwdlDeviceInfoStubDebug::versionsToString(const CHBList<unsigned> &versions) const
{
    CSwdlString text;
    for (int i = 0; i < versions.m_count; i++) {
        text += versions[i];
        if (i < versions.m_count - 1)
            text += CSwdlString(sSeparator);
    }
    return text;
}

void CSPHSwdlDeviceInfoStubDebug::responseGetTargetVersions(const CHBList<unsigned> &versions)
{
    CHBTrace trace(&traceDeviceInfo);
    if (trace.isEnabled(64))
        trace.debug(sResponseGetTargetVersions, versionsToString(versions).c_str());
    CSPHSwdlDeviceInfoStub::responseGetTargetVersions(versions);
}

void CSPHSwdlDeviceInfoStubDebug::responseGetVersions(const CHBList<unsigned> &versions)
{
    CHBTrace trace(&traceDeviceInfo);
    if (trace.isEnabled(64))
        trace.debug(sResponseGetVersions, versionsToString(versions).c_str());
    CSPHSwdlDeviceInfoStub::responseGetVersions(versions);
}

void CSPHSwdlDeviceInfoStubDebug::responseGetFileNames(const CHBList<CHBString> &names)
{
    CHBTrace trace(&traceDeviceInfo);
    CSwdlString text;
    for (int i = 0; i < names.m_count; i++) {
        text += CSwdlString(names[i]);
        if (i < names.m_count - 1)
            text += CSwdlString(sSeparator);
    }
    if (trace.isEnabled(64))
        trace.debug(sResponseGetFileNames, text.c_str());
    CSPHSwdlDeviceInfoStub::responseGetFileNames(names);
}

void CSPHSwdlDeviceInfoStubDebug::responseGetLanguages(const CHBList<CHBString> &languages,
                                                       const unsigned char &current, const unsigned char &target)
{
    CHBTrace trace(&traceDeviceInfo);
    if (trace.isEnabled(64))
        trace.debug(sResponseGetLanguagesStart, current, languages[current].c_str(), target, languages[target].c_str());
    for (int i = 0; i < languages.m_count; i++) {
        if (trace.isEnabled(64))
            trace.debug(sResponseGetLanguages, languages[i].c_str());
    }
    trace.info(sResponseGetLanguagesEnd);
    CSPHSwdlDeviceInfoStub::responseGetLanguages(languages, current, target);
}

void CSPHSwdlDeviceInfoStubDebug::responseGetAdditionalInfo(const CHBList<int> &info)
{
    CHBTrace trace(&traceDeviceInfo);
    CSwdlString text;
    for (int i = 0; i < info.m_count; i++) {
        text += CSwdlString(stateToString(info[i]));
        if (i < info.m_count - 1)
            text += CSwdlString(sSeparator);
    }
    if (trace.isEnabled(64))
        trace.debug(sResponseGetAdditionalInfo, text.c_str());
    CSPHSwdlDeviceInfoStub::responseGetAdditionalInfo(info);
}

void CSPHSwdlDeviceInfoStubDebug::responseGetDevices(const CHBList<CHBString> &devices, const CHBList<int> &states)
{
    CHBTrace trace(&traceDeviceInfo);
    trace.info(sResponseGetDevicesStart);
    for (int i = 0; i < devices.m_count; i++) {
        if (trace.isEnabled(64))
            trace.debug(sResponseGetDevices, devices[i].c_str(), stateToString(states[i]).c_str());
    }
    trace.info(sResponseGetDevicesEnd);
    CSPHSwdlDeviceInfoStub::responseGetDevices(devices, states);
}

void CSPHSwdlDeviceInfoStubDebug::responseGetErrors(const CHBList<int> &errors, const CHBList<unsigned char> &counts)
{
    CHBTrace trace(&traceDeviceInfo);
    if (errors.m_count != counts.m_count)
        hbAssertFailed(282, sSourceFile);
    if (trace.isEnabled(64))
        trace.debug(sResponseGetErrorsStartItemS, errors.m_count);
    for (int i = 0; i < errors.m_count; i++) {
        if (trace.isEnabled(64))
            trace.debug(sResponseGetErrors, errorToString(errors[i]).c_str(), counts[i]);
    }
    trace.info(sResponseGetErrorsEnd);
    CSPHSwdlDeviceInfoStub::responseGetErrors(errors, counts);
}

void CSPHSwdlDeviceInfoStubDebug::responseGetModules(const CHBList<CHBString> &modules, const CHBList<int> &states,
                                                     const CHBList<unsigned char> &hardware)
{
    CHBTrace trace(&traceDeviceInfo);
    trace.info(sResponseGetModulesStart);
    for (int i = 0; i < modules.m_count; i++) {
        if (trace.isEnabled(64))
            trace.debug(sResponseGetModulesH, modules[i].c_str(), item(hardware, i), stateToString(states[i]).c_str(), item(states, i));
    }
    trace.info(sResponseGetModulesEnd);
    CSPHSwdlDeviceInfoStub::responseGetModules(modules, states, hardware);
}
