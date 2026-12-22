/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CPacketSetInfoC1Ev=0x0857fac8 _ZN21CPNavPacketDescriptorC1Ev=0x0857fae0 */
#include "CPNavUpdateCtrl.h"

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

extern const CHBTraceInfo traceChecker __asm__("d_09ce0ab0");
extern const char noText[] __asm__("d_09569d54");
extern const char unknownText[] __asm__("d_09569d34");
extern const char tabulator[] __asm__("d_095697c0");
extern const char sisVersionFormat[] __asm__("d_09569cfc");
extern const char sCPNavDBCheckerResponseStatusFromCNdrServiceClientBaseIdDCommandDIndex[] __asm__("s_09569484");
extern const char sEIdle[] __asm__("s_095694e4");
extern const char sEStart[] __asm__("s_095694ec");
extern const char sEWaitingForIdle[] __asm__("s_095694f4");
extern const char sEWaitForActivation[] __asm__("s_09569504");
extern const char sECheckSignature[] __asm__("s_09569518");
extern const char sEAnalyseCheckedPackages[] __asm__("s_09569528");
extern const char sECheckCrc[] __asm__("s_09569540");
extern const char sEFinishFinalize[] __asm__("s_0956954c");
extern const char sUnknown[] __asm__("s_0956955c");
extern const char sCPNavDBCheckerDisplayErrorBitsFscFailed[] __asm__("s_09569568");
extern const char sCPNavDBCheckerDisplayErrorBitsSignatureFailed[] __asm__("s_09569594");
extern const char sCPNavDBCheckerDisplayErrorBitsVersioncheckFailed[] __asm__("s_095695c8");
extern const char sCPNavDBCheckerDisplayErrorBitsNoNavMedium[] __asm__("s_09569600");
extern const char sCPNavDBCheckerDisplayErrorBitsSisRequestFailed[] __asm__("s_09569630");
extern const char sCPNavDBCheckerDisplayErrorBitsRegioncheckFailed[] __asm__("s_09569664");
extern const char sCPNavDBCheckerDisplayErrorBitsISDOWNGRADE[] __asm__("s_09569698");
extern const char sCPNavDBCheckerDisplayErrorBitsISUPGRADE[] __asm__("s_095696c8");
extern const char sCPNavDBCheckerDisplayErrorBitsVariantcheckFailed[] __asm__("s_095696f4");
extern const char sCPNavDBCheckerDisplayErrorBitsCRCCHECKFAILED[] __asm__("s_0956972c");
extern const char sCPNavDBCheckerDisplayErrorBitsPacketChainIncomplete[] __asm__("s_0956975c");
extern const char sCPNavDBCheckerParseInfoOfInstalledDBVerSNameSDescSDevice[] __asm__("s_095697c4");
extern const char sCPNavDBCheckerIsVersionCompatibleVersionSRequiredS[] __asm__("s_0956981c");
extern const char s[] __asm__("d_09569858");
extern const char sD[] __asm__("d_0956985c");
extern const char sCPNavDBCheckerIsVersionCompatibleMajorVersionNotFoundNotCompatible[] __asm__("s_09569860");
extern const char sCPNavDBCheckerIsVersionCompatibleMajorRequiredVersionNotFoundNotCompatible[] __asm__("s_095698b0");
extern const char sCPNavDBCheckerIsVersionCompatibleVersionMajorDMinorDRequiredMajor[] __asm__("s_09569908");
extern const char sCPNavDBCheckerIsVersionCompatibleMajorVersionNotCompatibleDD[] __asm__("s_09569968");
extern const char sCPNavDBCheckerIsVersionCompatibleMinorVersionNotCompatibleDD[] __asm__("s_095699b4");
extern const char sCPNavDBCheckerIsVersionCompatibleIsCompatible[] __asm__("s_09569a00");
extern const char sCPNavDBCheckerIsDownOrUpgradeNewSOldS[] __asm__("s_09569a34");
extern const char sCPNavDBCheckerIsDownOrUpgradeNoMajorVersionAvailable[] __asm__("s_09569a64");
extern const char sCPNavDBCheckerIsDownOrUpgradeNoInstalledMajorVersionAvailable[] __asm__("s_09569aa0");
extern const char sCPNavDBCheckerIsDownOrUpgradeNewMajDMinDPatchD[] __asm__("s_09569ae8");
extern const char sCPNavDBCheckerIsDownOrUpgradeEDowngrade[] __asm__("s_09569b44");
extern const char sCPNavDBCheckerIsDownOrUpgradeEUpgrade[] __asm__("s_09569b70");
extern const char sCPNavDBCheckerIsDownOrUpgradeEUnchanged[] __asm__("s_09569b9c");
extern const char s2[] __asm__("d_09569bc8");
extern const char sERROR[] __asm__("s_09569bcc");
extern const char sCPNavDBCheckerDecodeProgressErrorReceivedIgnoredInProductionMode[] __asm__("s_09569bd4");
extern const char sCPNavDBCheckerDecodeProgressErrorReceived[] __asm__("s_09569c20");
extern const char s0[] __asm__("d_09569c50");
extern const char sOK[] __asm__("d_09569c54");
extern const char sCPNavDBCheckerDecodeProgressTimerStarted[] __asm__("s_09569c58");
extern const char sCPNavDBCheckerSetSisVersionS[] __asm__("s_09569d10");
extern const char sUninitialized[] __asm__("s_09569d38");
extern const char sDaisychain[] __asm__("s_09569d48");

void CPNavDBChecker::selectNextCheck()
{
    if (m_retryTimer.isRunning())
        m_retryTimer.stop();
    m_retryCount = 0;
    m_checkIndex++;
}

void CPNavDBChecker::stopTimers()
{
    CHBTrace trace(&traceChecker);
    if (m_progressTimer.isRunning())
        m_progressTimer.stop();
    if (m_packagesTimer.isRunning())
        m_packagesTimer.stop();
}

void CPNavDBChecker::responseStatus(CNdrResponse &response)
{
    CHBTrace trace(&traceChecker);
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerResponseStatusFromCNdrServiceClientBaseIdDCommandDIndex,
                    response.id(), response.command(), response.index());
}

const char *CPNavDBChecker::stateName(int state)
{
    switch (state) {
    case 0:
        return sEIdle;
    case 1:
        return sEStart;
    case 8:
        return sEWaitingForIdle;
    case 6:
        return sEWaitForActivation;
    case 3:
        return sECheckSignature;
    case 5:
        return sEAnalyseCheckedPackages;
    case 4:
        return sECheckCrc;
    case 7:
        return sEFinishFinalize;
    default:
        return sUnknown;
    }
}

void CPNavDBChecker::displayErrorBits(CDBErrorBits errors)
{
    CHBTrace trace(&traceChecker);
    if (errors.isSet(CDBErrorBits::eFscFailed) && trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerDisplayErrorBitsFscFailed);
    if (errors.isSet(CDBErrorBits::eSignatureFailed) && trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerDisplayErrorBitsSignatureFailed);
    if (errors.isSet(CDBErrorBits::eVersionCheckFailed) && trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerDisplayErrorBitsVersioncheckFailed);
    if (errors.isSet(CDBErrorBits::eMediumMissing) && trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerDisplayErrorBitsNoNavMedium);
    if (errors.isSet(CDBErrorBits::eSisRequestFailed) && trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerDisplayErrorBitsSisRequestFailed);
    if (errors.isSet(CDBErrorBits::eRegionCheckFailed) && trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerDisplayErrorBitsRegioncheckFailed);
    if (errors.isSet(CDBErrorBits::eDowngrade) && trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerDisplayErrorBitsISDOWNGRADE);
    if (errors.isSet(CDBErrorBits::eUpgrade) && trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerDisplayErrorBitsISUPGRADE);
    if (errors.isSet(CDBErrorBits::eVariantCheckFailed) && trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerDisplayErrorBitsVariantcheckFailed);
    if (errors.isSet(CDBErrorBits::eCrcCheckFailed) && trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerDisplayErrorBitsCRCCHECKFAILED);
    if (errors.isSet(CDBErrorBits::ePacketChainIncomplete) && trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerDisplayErrorBitsPacketChainIncomplete);
}

void CPNavDBChecker::nextToken(CHBString &text, CHBString &token, const char *separator)
{
    CHBString end(separator);
    CHBStringIterator position = text.find(end);
    token = text.left(position);
    position.advance(position, end.length());
    text = text.mid(position);
}

void CPNavDBChecker::parseInfoOfInstalledDB(const CHBString &info)
{
    CHBTrace trace(&traceChecker);
    CHBString text(info);
    nextToken(text, m_installedDB.m_version, tabulator);
    nextToken(text, m_installedDB.m_name, tabulator);
    nextToken(text, m_installedDB.m_description, tabulator);
    nextToken(text, m_installedDB.m_device, tabulator);
    nextToken(text, m_installedDB.m_path, tabulator);
    nextToken(text, m_installedDB.m_crc, tabulator);
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerParseInfoOfInstalledDBVerSNameSDescSDevice,
                    m_installedDB.m_version.c_str(), m_installedDB.m_name.c_str(), m_installedDB.m_description.c_str(), m_installedDB.m_device.c_str(), m_installedDB.m_path.c_str(),
                    m_installedDB.m_crc.c_str());
    m_isInstalledDBKnown = 1;
}

int CPNavDBChecker::isVersionCompatible(const CHBString &version, const CHBString &required)
{
    CHBTrace trace(&traceChecker);
    CHBString token;
    CHBString text(version);
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerIsVersionCompatibleVersionSRequiredS, version.c_str(),
                    required.c_str());
    int major;
    int minor;
    int requiredMajor;
    int requiredMinor;
    nextToken(text, token, s);
    if (scanText(token.c_str(), sD, &major) < 1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerIsVersionCompatibleMajorVersionNotFoundNotCompatible);
        return 0;
    }
    nextToken(text, token, s);
    if (scanText(token.c_str(), sD, &minor) < 1)
        minor = 0;
    text = required;
    nextToken(text, token, s);
    if (scanText(token.c_str(), sD, &requiredMajor) < 1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerIsVersionCompatibleMajorRequiredVersionNotFoundNotCompatible);
        return 0;
    }
    nextToken(text, token, s);
    if (scanText(token.c_str(), sD, &requiredMinor) < 1)
        requiredMinor = 0;
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerIsVersionCompatibleVersionMajorDMinorDRequiredMajor,
                    major, minor, requiredMajor, requiredMinor);
    if (major != requiredMajor) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerIsVersionCompatibleMajorVersionNotCompatibleDD, major,
                        requiredMajor);
        return 0;
    }
    if (minor < requiredMinor) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerIsVersionCompatibleMinorVersionNotCompatibleDD, minor,
                        requiredMinor);
        return 0;
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerIsVersionCompatibleIsCompatible);
    return 1;
}

int CPNavDBChecker::isDownOrUpgrade(const CHBString &version)
{
    CHBTrace trace(&traceChecker);
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerIsDownOrUpgradeNewSOldS, version.c_str(), m_installedDB.m_version.c_str());
    CHBString token(version);
    CHBString text(version);
    int major;
    int minor;
    int patch;
    int installedMajor;
    int installedMinor;
    int installedPatch;
    nextToken(text, token, s);
    if (scanText(token.c_str(), sD, &major) < 1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerIsDownOrUpgradeNoMajorVersionAvailable);
        return eUnknown;
    }
    nextToken(text, token, s);
    if (scanText(token.c_str(), sD, &minor) < 1)
        minor = 0;
    nextToken(text, token, s);
    if (scanText(token.c_str(), sD, &patch) < 1)
        patch = 0;
    text = m_installedDB.m_version;
    nextToken(text, token, s);
    if (scanText(token.c_str(), sD, &installedMajor) < 1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerIsDownOrUpgradeNoInstalledMajorVersionAvailable);
        return eUnknown;
    }
    nextToken(text, token, s);
    if (scanText(token.c_str(), sD, &installedMinor) < 1)
        installedMinor = 0;
    nextToken(text, token, s);
    if (scanText(token.c_str(), sD, &installedPatch) < 1)
        installedPatch = 0;
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerIsDownOrUpgradeNewMajDMinDPatchD,
                    major, minor, patch, installedMajor, installedMinor, installedPatch);
    if (installedMajor > major) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerIsDownOrUpgradeEDowngrade);
        return eDowngrade;
    }
    if (installedMajor < major) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerIsDownOrUpgradeEUpgrade);
        return eUpgrade;
    }
    if (installedMinor > minor) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerIsDownOrUpgradeEDowngrade);
        return eDowngrade;
    }
    if (installedMinor < minor) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerIsDownOrUpgradeEUpgrade);
        return eUpgrade;
    }
    if (installedPatch > patch) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerIsDownOrUpgradeEDowngrade);
        return eDowngrade;
    }
    if (installedPatch < patch) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerIsDownOrUpgradeEUpgrade);
        return eUpgrade;
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerIsDownOrUpgradeEUnchanged);
    return eUnchanged;
}

void CPNavDBChecker::decodeProgress(const char *progress)
{
    CHBTrace trace(&traceChecker);
    stopTimers();
    if (!m_progress.m_state)
        return;
    CHBString command;
    CHBString status;
    CHBString package;
    CHBString percent;
    CHBString message;
    CHBString text(progress);
    nextToken(text, command, s2);
    nextToken(text, status, s2);
    nextToken(text, package, s2);
    nextToken(text, percent, s2);
    nextToken(text, message, s2);
    if (status == sERROR) {
        if (m_progress.m_state == 6 && m_parent->isProductionMode()) {
            m_hasError = 0;
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerDecodeProgressErrorReceivedIgnoredInProductionMode);
        } else {
            m_hasError = 1;
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerDecodeProgressErrorReceived);
        }
        startSisTimer(5000);
    } else {
        int isStarted = command == s0 && status == sOK;
        if (isStarted) {
            m_hasError = 0;
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerDecodeProgressTimerStarted);
            startSisTimer(5000);
        }
    }
}

void CPNavDBChecker::setSisVersion(const CHBString &crc)
{
    CHBTrace trace(&traceChecker);
    m_installedDB.m_crc = crc;
    CHBString version;
    version.format(sisVersionFormat, m_installedDB.m_version.c_str(), m_installedDB.m_name.c_str(), m_installedDB.m_description.c_str(), m_installedDB.m_device.c_str(),
                   m_installedDB.m_path.c_str(), m_installedDB.m_crc.c_str());
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerSetSisVersionS, version.c_str());
    writePersistence(0x20224, version, 0);
}

CPNavPacketDescriptor::CPNavPacketDescriptor()
{
    m_name = sUninitialized;
    m_version = unknownText;
    m_device = unknownText;
    m_size = unknownText;
    m_region = unknownText;
    m_requiredVersion = unknownText;
    m_customer = unknownText;
    m_type = unknownText;
    m_condition = unknownText;
    m_description = unknownText;
    m_fsc = unknownText;
    m_set.m_type = sDaisychain;
    m_set.m_index = 1;
    m_set.m_count = 1;
    m_set.m_nextPackage = noText;
    m_path = unknownText;
    m_state.m_model = 3;
    m_state.m_errors.m_bits = 0;
}

void CPNavDBChecker::removeLastPathElement(CHBString &path)
{
    int end = 0;
    int i;
    for (i = path.length() - 1; i >= 0; i--) {
        if (path.at(i) == '/' || path.at(i) == '\\') {
            end = i;
            break;
        }
    }
    for (i = end - 1; i >= 0; i--) {
        if (path.at(i) != '/' && path.at(i) != '\\') {
            end = i + 1;
            break;
        }
    }
    path = path.left(end);
}
