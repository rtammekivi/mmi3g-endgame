/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI15CSwdlLameClientEixEi=0x0860eaf8 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZNK7CHBListIcEixEi=0x0832be04 _ZNK7CHBListIhEixEi=0x08085ec0 _ZNK7CHBListIiEixEi=0x080a0610 */
#include "CSPHSwdlSelectionStubDebug.h"

extern const CHBTraceInfo traceRequest __asm__("d_09ce33d8");
extern const CHBTraceInfo traceResponse __asm__("d_09ce33e4");
extern const CHBTraceInfo traceAttribute __asm__("d_09ce33f0");
extern const char sResponseCheckSingleFscFSCResult[] __asm__("s_095ac01c");
extern const char sOK[] __asm__("s_095abbcc");
extern const char sINVSWID[] __asm__("s_095abfe8");
extern const char sINVCONTENT[] __asm__("s_095abff4");
extern const char sINVSIGNATURE[] __asm__("s_095ac000");
extern const char sNOTINIT[] __asm__("s_095ac010");
extern const char sResponseSetFinalizeTarget[] __asm__("s_095ac08c");
extern const char sRequestSetMedium[] __asm__("s_095ac154");
extern const char sRequestSetFinalizeTarget[] __asm__("s_095ac480");
extern const char sRequestDecryptFile[] __asm__("s_095ac4a4");
extern const char sRequestEncryptFile[] __asm__("s_095ac4d8");
extern const char sRequestCheckSignature[] __asm__("s_095ac504");
extern const char sResponseGetPublicKeyStart[] __asm__("s_095ac54c");
extern const char sValid[] __asm__("s_095ac53c");
extern const char sInvalid[] __asm__("s_095ac544");
extern const char sKeyLineFormat[] __asm__("s_095ac574");
extern const char sResponseGetPublicKey[] __asm__("s_095ac598");
extern const char sResponseGetPublicKeyEnd[] __asm__("s_095ac5bc");
extern const char sResponseGetFinalizeTargetsStart[] __asm__("s_095ac5e0");
extern const char sResponseGetFinalizeTargets[] __asm__("s_095ac608");
extern const char sResponseGetFinalizeTargetsEnd[] __asm__("s_095ac62c");
extern const char sResponseGetMediaEmpty[] __asm__("s_095ac654");
extern const char sSeparator[] __asm__("s_095ac674");
extern const char sResponseGetMedia[] __asm__("s_095ac678");
extern const char sSetSoftwareEnablingTheAttributeDidNotChangeAnd[] __asm__("s_095ac704");
extern const char sHexFormat[] __asm__("s_095ac6e4");
extern const char sSetSoftwareEnabling[] __asm__("s_095ac758");
extern const char sNoIncompatibleModules[] __asm__("s_095ac778");
extern const char sIncompatibleDevicesStart[] __asm__("s_095ac7b8");
extern const char sIncompatibleDevice[] __asm__("s_095ac7e4");
extern const char sIncompatibleDevicesEnd[] __asm__("s_095ac810");
extern const char sNotInitialized[] __asm__("s_095ac83c");
extern const char sErrorOpen[] __asm__("s_095ac84c");
extern const char sErrorRead[] __asm__("s_095ac858");
extern const char sErrorParse[] __asm__("s_095ac864");
extern const char sErrorSignature[] __asm__("s_095ac870");
extern const char sErrorCrc[] __asm__("s_095ac880");
extern const char sErrorNoReleases[] __asm__("s_095ac88c");
extern const char sErrorMediumUnavailable[] __asm__("s_095ac89c");
extern const char sErrorVariant[] __asm__("s_095ac8b4");
extern const char sErrorRegion[] __asm__("s_095ac8c4");
extern const char sUnknownResult[] __asm__("s_095ac8d0");
extern const char sEmpty[] __asm__("s_095ac8e4");
extern const char sResponseSetMediumResultInfoReleases[] __asm__("s_095ac8ec");
extern const char sSetLameClientsTheAttributeDidNotChangeAnd[] __asm__("s_095ac928");
extern const char sSetLameClientsEmpty[] __asm__("s_095ac978");
extern const char sLameClientFormat[] __asm__("s_095ac998");
extern const char sSetLameClients[] __asm__("s_095ac9a0");

void CSPHSwdlSelectionStubDebug::responseCheckSingleFsc(const unsigned &fsc, const int &result)
{
    CHBTrace trace(&traceResponse);
    trace.info(sResponseCheckSingleFscFSCResult, fsc,
               result == 0 ? sOK : result == 3 ? sINVSWID : result == 4 ? sINVCONTENT :
               result == 5 ? sINVSIGNATURE : sNOTINIT);
    CSPHSwdlSelectionStub::responseCheckSingleFsc(fsc, result);
}

void CSPHSwdlSelectionStubDebug::responseSetFinalizeTarget(const int &target, const long long &required,
                                                           const long long &available, const long long &total)
{
    CHBTrace trace(&traceResponse);
    trace.info(sResponseSetFinalizeTarget, target, required, available, total);
    CSPHSwdlSelectionStub::responseSetFinalizeTarget(target, required, available, total);
}

void CSPHSwdlSelectionStubDebug::requestSetMedium(const int &medium)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(64))
        trace.debug(sRequestSetMedium, mediumToString(medium).c_str());
}

void CSPHSwdlSelectionStubDebug::requestSetFinalizeTarget(const int &target)
{
    CHBTrace trace(&traceRequest);
    trace.info(sRequestSetFinalizeTarget, mediumToString(target).c_str());
}

void CSPHSwdlSelectionStubDebug::requestDecryptFile(const CHBString &source, const CHBString &target,
                                                    const CHBList<char> &key)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(64))
        trace.debug(sRequestDecryptFile, source.c_str(), target.c_str(), item(key, 0), item(key, 1), item(key, 2), item(key, 3));
}

void CSPHSwdlSelectionStubDebug::requestEncryptFile(const CHBString &source, const CHBString &target,
                                                    const CHBList<char> &key)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(64))
        trace.debug(sRequestEncryptFile, source.c_str(), target.c_str(), item(key, 0), item(key, 1), item(key, 2), item(key, 3));
}

void CSPHSwdlSelectionStubDebug::requestCheckSignature(const CHBString &file, const CHBList<unsigned char> &signature,
                                                       const int &offset, const int &length)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(64))
        trace.debug(sRequestCheckSignature, file.c_str(), item(signature, 0), item(signature, 1), item(signature, 2), item(signature, 3), offset, length);
}

void CSPHSwdlSelectionStubDebug::responseGetPublicKey(const CHBList<unsigned char> &key, const int &valid)
{
    CHBTrace trace(&traceResponse);
    trace.info(sResponseGetPublicKeyStart, valid ? sValid : sInvalid);
    if (key.m_count == 128) {
        for (int i = 0; i < key.m_count / 8; i++) {
            CHBString line;
            line.format(sKeyLineFormat, item(key, i * 8), item(key, i * 8 + 1), item(key, i * 8 + 2), item(key, i * 8 + 3), item(key, i * 8 + 4),
                        item(key, i * 8 + 5), item(key, i * 8 + 6), item(key, i * 8 + 7));
            if (trace.isEnabled(64))
                trace.debug(sResponseGetPublicKey, i + 1, line.c_str());
        }
    }
    trace.info(sResponseGetPublicKeyEnd, valid ? sValid : sInvalid);
    CSPHSwdlSelectionStub::responseGetPublicKey(key, valid);
}

void CSPHSwdlSelectionStubDebug::responseGetFinalizeTargets(const CHBList<int> &targets)
{
    CHBTrace trace(&traceResponse);
    trace.info(sResponseGetFinalizeTargetsStart);
    for (int i = 0; i < targets.m_count; i++)
        trace.info(sResponseGetFinalizeTargets, mediumToString(targets[i]).c_str());
    trace.info(sResponseGetFinalizeTargetsEnd);
    CSPHSwdlSelectionStub::responseGetFinalizeTargets(targets);
}

void CSPHSwdlSelectionStubDebug::responseGetMedia(const CHBList<int> &media)
{
    CHBTrace trace(&traceResponse);
    if (media.m_count == 0) {
        trace.info(sResponseGetMediaEmpty);
    } else {
        CHBString text;
        for (signed char i = 0; i < media.m_count; i++) {
            text.append(mediumToString(media[i]));
            if (i < media.m_count - 1)
                text.append(sSeparator);
        }
        if (trace.isEnabled(64))
            trace.debug(sResponseGetMedia, text.c_str());
    }
    CSPHSwdlSelectionStub::responseGetMedia(media);
}

void CSPHSwdlSelectionStubDebug::setSoftwareEnabling(const CHBList<int> &enabled)
{
    CHBTrace trace(&traceAttribute);
    if (m_softwareEnablingState == 2 && m_softwareEnabling == enabled) {
        trace.info(sSetSoftwareEnablingTheAttributeDidNotChangeAnd);
    } else {
        CHBString text;
        for (signed char i = 0; i < enabled.m_count; i++) {
            CHBString entry;
            entry.format(sHexFormat, enabled[i]);
            text.append(entry);
            if (i > 0)
                text.append(sSeparator);
        }
        if (trace.isEnabled(64))
            trace.debug(sSetSoftwareEnabling, text.c_str());
    }
    CSPHSwdlSelectionStub::setSoftwareEnabling(enabled);
}

void CSPHSwdlSelectionStubDebug::responseGetIncompatibleDevices(const CHBList<CHBString> &devices,
                                                                const CHBList<CHBString> &reasons)
{
    CHBTrace trace(&traceResponse);
    if (devices.m_count == 0) {
        trace.info(sNoIncompatibleModules);
    } else {
        trace.info(sIncompatibleDevicesStart);
        for (int i = 0; i < devices.m_count; i++) {
            if (trace.isEnabled(64))
                trace.debug(sIncompatibleDevice, devices[i].c_str(), reasons[i].c_str());
        }
        trace.info(sIncompatibleDevicesEnd);
    }
    CSPHSwdlSelectionStub::responseGetIncompatibleDevices(devices, reasons);
}

void CSPHSwdlSelectionStubDebug::responseSetMedium(const int &result, const CHBString &info,
                                                   const CHBList<CHBString> &releases)
{
    CHBTrace trace(&traceResponse);
    CHBString text;
    if (result == 0)
        text = sNotInitialized;
    else if (result == 1)
        text = sOK;
    else if (result == 2)
        text = sErrorOpen;
    else if (result == 3)
        text = sErrorRead;
    else if (result == 4)
        text = sErrorParse;
    else if (result == 5)
        text = sErrorSignature;
    else if (result == 6)
        text = sErrorCrc;
    else if (result == 7)
        text = sErrorNoReleases;
    else if (result == 8)
        text = sErrorMediumUnavailable;
    else if (result == 9)
        text = sErrorVariant;
    else if (result == 10)
        text = sErrorRegion;
    else
        text = sUnknownResult;
    CHBString names;
    if (releases.m_count == 0) {
        names = sEmpty;
    } else {
        for (signed char i = 0; i < releases.m_count; i++) {
            names.append(releases[i]);
            if (i < releases.m_count - 1)
                names.append(sSeparator);
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sResponseSetMediumResultInfoReleases, text.c_str(), info.c_str(), names.c_str());
    CSPHSwdlSelectionStub::responseSetMedium(result, info, releases);
}

void CSPHSwdlSelectionStubDebug::setLameClients(const CHBList<CSwdlLameClient> &clients)
{
    CHBTrace trace(&traceAttribute);
    if (m_lameClientsState == 2 && equalLameClients(m_lameClients, clients)) {
        trace.info(sSetLameClientsTheAttributeDidNotChangeAnd);
        return;
    }
    if (clients.m_count == 0) {
        trace.info(sSetLameClientsEmpty);
    } else {
        CHBString text;
        for (signed char i = clients.m_count - 1; i >= 0; i--) {
            CHBString entry;
            entry.format(sLameClientFormat, clients[i].id(), clients[i].m_name.c_str());
            text.append(entry);
            if (i > 0)
                text.append(sSeparator);
        }
        if (trace.isEnabled(64))
            trace.debug(sSetLameClients, text.c_str());
    }
    CSPHSwdlSelectionStub::setLameClients(clients);
}
