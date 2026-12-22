/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CSisValueC1EPKc=0x08f533f0 _ZN9CSisValueC1Eii=0x08f53710 _ZN9CSisValueD1Ev=0x08f51b00 _ZN11CSisRequestC1EiiRK9CSisValue=0x08f51510 _ZN11CSisRequestD1Ev=0x08f51538 */
#include "CPNavUpdateCtrl.h"

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int compareText(const char *a, const char *b) __asm__("FUN_0804a764");

extern const CHBTraceInfo traceChecker __asm__("d_09ce0ab0");
extern const char sD[] __asm__("d_0956985c");
extern const char s6[] __asm__("d_09569bc8");
extern const char s0[] __asm__("d_09569c50");
extern const char sDaisychain[] __asm__("s_09569d48");
extern const char s[] __asm__("d_09569dd0");
extern const char s2[] __asm__("d_09569dd4");
extern const char s3[] __asm__("d_09569dd8");
extern const char s4[] __asm__("d_09569ddc");
extern const char sCPNavPacketDescriptorParseDBDescriptorParseS[] __asm__("s_09569de0");
extern const char sVersion[] __asm__("s_09569e14");
extern const char sCustomer[] __asm__("s_09569e1c");
extern const char sType[] __asm__("s_09569e28");
extern const char sCondition[] __asm__("s_09569e30");
extern const char sDESCRIPTION[] __asm__("s_09569e3c");
extern const char sUserflags[] __asm__("s_09569e48");
extern const char s5[] __asm__("d_09569e54");
extern const char sFsc[] __asm__("d_09569e58");
extern const char sCPNavPacketDescriptorParseDBDescriptorFscS[] __asm__("s_09569e5c");
extern const char sRegion[] __asm__("s_09569e8c");
extern const char sCPNavPacketDescriptorParseDBDescriptorMRegionS[] __asm__("s_09569e94");
extern const char sModel[] __asm__("s_09569ec8");
extern const char sCPNavPacketDescriptorParseDBDescriptorModelBasic[] __asm__("s_09569ed0");
extern const char s1[] __asm__("d_09569f08");
extern const char sCPNavPacketDescriptorParseDBDescriptorModelHigh[] __asm__("s_09569f0c");
extern const char sSet[] __asm__("d_09569f44");
extern const char sCPNavPacketDescriptorParseDBDescriptorSETTypeS[] __asm__("s_09569f48");
extern const char sCPNavPacketDescriptorParseDBDescriptorSETMNumberOfElementD[] __asm__("s_09569f80");
extern const char sCPNavPacketDescriptorParseDBDescriptorSETMTotalNumberOfElementsD[] __asm__("s_09569fc4");
extern const char sCPNavPacketDescriptorParseDBDescriptorSETMNameOfNextPackageS[] __asm__("s_0956a010");
extern const char sCPNavPacketDescriptorParseDBDescriptorSetInfoUnknownTypeCannotBeAnalysed[] __asm__("s_0956a058");
extern const char sCPNavDBCheckerIsMountedPathSDeviceIsSetToS[] __asm__("s_0956a0ac");
extern const char sCPNavDBCheckerSetSisStringArrayDIdDS[] __asm__("s_0956a0f4");
extern const char sCPNavDBCheckerCompatibilityCheckNoRequiredVersionsFoundCheckOk[] __asm__("s_0956a128");
extern const char sCPNavDBCheckerCompatibilityCheckRequiredSFoundS[] __asm__("s_0956a170");
extern const char sDB[] __asm__("d_0956a1ac");
extern const char sCPNavDBCheckerCompatibilityCheckFoundInWhitelistSRequiredS[] __asm__("s_0956a1b0");
extern const char sDB2[] __asm__("d_0956a1f8");
extern const char sCPNavDBCheckerCompatibilityCheckFoundInBlacklistSRequiredS[] __asm__("s_0956a1fc");
extern const char sDB3[] __asm__("d_0956a244");
extern const char s7[] __asm__("d_0956a248");
extern const char sCPNavDBCheckerGetIndexByNameSearchSAtS[] __asm__("s_0956a24c");
extern const char sCPNavDBCheckerGetIndexByNameCheckSAtS[] __asm__("s_0956a27c");
extern const char sCPNavDBCheckerGetIndexByNameFound[] __asm__("s_0956a2ac");
extern const char sCPNavDBCheckerGetIndexByNameNotFound[] __asm__("s_0956a2d4");
extern const char sCPNavDBCheckerGetNextElementInChainNextPackageSFound[] __asm__("s_0956a300");
extern const char sCPNavDBCheckerGetNextElementInChainPackageSInconsistentNumberInSetD[] __asm__("s_0956a33c");
extern const char sCPNavDBCheckerMergeChainedPackagesErrorBitsMergePacket0xXAnd0xX[] __asm__("s_0956a38c");
extern const char sCPNavDBCheckerMergeChainedPackagesErrorBitsChainIsIncompleteElementD[] __asm__("s_0956a3d8");
extern const char sUnmountSAny[] __asm__("s_0956a5c8");

void CPNavPacketDescriptor::parseDBDescriptor(const CHBString &descriptor)
{
    CHBTrace trace(&traceChecker);
    CHBString text(descriptor);
    CPNavDBChecker::nextToken(text, m_name, s);
    CPNavDBChecker::nextToken(text, m_version, s2);
    CPNavDBChecker::nextToken(text, m_device, s3);
    CPNavDBChecker::nextToken(text, m_size, s4);
    for (;;) {
        CHBString key;
        CHBString value;
        CPNavDBChecker::nextToken(text, value, s4);
        if (trace.isEnabled(64))
            trace.debug(sCPNavPacketDescriptorParseDBDescriptorParseS, value.c_str());
        CPNavDBChecker::nextToken(value, key, s);
        if (compareText(key.c_str(), sVersion) == 0) {
            m_requiredVersion = value;
        } else if (compareText(key.c_str(), sCustomer) == 0) {
            m_customer = value;
        } else if (compareText(key.c_str(), sType) == 0) {
            m_type = value;
        } else if (compareText(key.c_str(), sCondition) == 0) {
            m_condition = value;
        } else if (compareText(key.c_str(), sDESCRIPTION) == 0) {
            m_description = value;
        } else if (compareText(key.c_str(), sUserflags) == 0) {
            CHBString flags(value);
            CHBString flag;
            while (!flags.isEmpty()) {
                CPNavDBChecker::nextToken(flags, flag, s5);
                CHBString flagName;
                CPNavDBChecker::nextToken(flag, flagName, s2);
                if (compareText(flagName.c_str(), sFsc) == 0) {
                    m_fsc = flag;
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavPacketDescriptorParseDBDescriptorFscS, m_fsc.c_str());
                } else if (compareText(flagName.c_str(), sRegion) == 0) {
                    m_region = flag;
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavPacketDescriptorParseDBDescriptorMRegionS, m_region.c_str());
                } else if (compareText(flagName.c_str(), sModel) == 0) {
                    if (CHBString(s0) == flag) {
                        m_state.m_model = 0;
                        if (trace.isEnabled(64))
                            trace.debug(sCPNavPacketDescriptorParseDBDescriptorModelBasic);
                    } else if (CHBString(s1) == flag) {
                        m_state.m_model = 1;
                        if (trace.isEnabled(64))
                            trace.debug(sCPNavPacketDescriptorParseDBDescriptorModelHigh);
                    } else {
                        m_state.m_model = 2;
                        if (trace.isEnabled(64))
                            trace.debug(sCPNavPacketDescriptorParseDBDescriptorModelHigh);
                    }
                }
            }
        } else if (compareText(key.c_str(), sSet) == 0) {
            CHBString number;
            CPNavDBChecker::nextToken(value, m_set.m_type, s6);
            if (trace.isEnabled(64))
                trace.debug(sCPNavPacketDescriptorParseDBDescriptorSETTypeS, m_set.m_type.c_str());
            if (m_set.m_type == sDaisychain) {
                CPNavDBChecker::nextToken(value, number, s6);
                scanText(number.c_str(), sD, &m_set.m_index);
                if (trace.isEnabled(64))
                    trace.debug(sCPNavPacketDescriptorParseDBDescriptorSETMNumberOfElementD, m_set.m_index);
                CPNavDBChecker::nextToken(value, number, s6);
                scanText(number.c_str(), sD, &m_set.m_count);
                if (trace.isEnabled(64))
                    trace.debug(sCPNavPacketDescriptorParseDBDescriptorSETMTotalNumberOfElementsD,
                                m_set.m_count);
                CPNavDBChecker::nextToken(value, m_set.m_nextPackage, s6);
                if (trace.isEnabled(64))
                    trace.debug(sCPNavPacketDescriptorParseDBDescriptorSETMNameOfNextPackageS,
                                m_set.m_nextPackage.c_str());
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavPacketDescriptorParseDBDescriptorSetInfoUnknownTypeCannotBeAnalysed);
            }
        }
        if (text.isEmpty())
            break;
    }
}

int CPNavDBChecker::isMounted(const CHBString &path, CHBString &device)
{
    CHBTrace trace(&traceChecker);
    for (int i = 0; i < m_mountedPaths.count(); i++) {
        if (m_mountedPaths.at(i) == path) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerIsMountedPathSDeviceIsSetToS, path.c_str(),
                            m_mountedDevices.at(i).c_str());
            device = m_mountedDevices.at(i);
            return 1;
        }
    }
    return 0;
}

void CPNavDBChecker::setSisStringArray(int id, const CNavStringList &strings)
{
    CHBTrace trace(&traceChecker);
    int i;
    for (i = 0; i < strings.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerSetSisStringArrayDIdDS, i, id, strings.at(i).c_str());
    }
    unsigned int length = 0;
    for (i = 0; i < strings.count(); i++) {
        if (length < strings.at(i).length())
            length = strings.at(i).length();
    }
    CSisValue array(strings.count(), length);
    if (length) {
        for (i = 0; i < strings.count(); i++)
            array.setAt(CSisValue(strings.at(i).c_str()), i);
    }
    write(CSisRequest(id, 1, array));
}

int CPNavDBChecker::compatibilityCheck(const CPNavPacketDescriptor &packet, const CNavStringList &requiredVersions)
{
    int isCompatible = 0;
    CHBTrace trace(&traceChecker);
    CHBString name;
    CHBString device;
    CHBString version;
    if (requiredVersions.count() == 0) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerCompatibilityCheckNoRequiredVersionsFoundCheckOk);
        isCompatible = 1;
    } else {
        for (int i = 0; i < requiredVersions.count(); i++) {
            CHBString required(requiredVersions.at(i));
            CHBString kind;
            nextToken(required, kind, s);
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerCompatibilityCheckRequiredSFoundS, required.c_str(),
                            packet.m_version.c_str());
            if (CHBString(sDB) == kind) {
                if (isVersionCompatible(packet.m_version, required)) {
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavDBCheckerCompatibilityCheckFoundInWhitelistSRequiredS,
                                    packet.m_version.c_str(), required.c_str());
                    isCompatible = 1;
                }
            } else if (CHBString(sDB2) == kind) {
                if (isVersionCompatible(packet.m_version, required)) {
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavDBCheckerCompatibilityCheckFoundInBlacklistSRequiredS,
                                    packet.m_version.c_str(), required.c_str());
                    return 0;
                }
            } else if (CHBString(sDB3) == kind) {
                CHBString lowest;
                nextToken(required, lowest, s7);
                isCompatible = (isCompatible | isVersionCompatible(packet.m_version, lowest)) ? 1 : 0;
            }
        }
    }
    return isCompatible;
}

int CPNavDBChecker::getIndexByName(const CPacketList &packets, const CPacketSelection &selection)
{
    CHBTrace trace(&traceChecker);
    for (int i = 0; i < selection.m_names.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerGetIndexByNameSearchSAtS, selection.m_names.at(i).c_str(),
                        selection.m_paths.at(i).c_str());
        for (int k = 0; k < packets.count(); k++) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerGetIndexByNameCheckSAtS, packets.at(k).m_name.c_str(),
                            packets.at(k).m_path.c_str());
            if (selection.m_names.at(i) == packets.at(k).m_name && selection.m_paths.at(i) == packets.at(k).m_path) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavDBCheckerGetIndexByNameFound);
                return k;
            }
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerGetIndexByNameNotFound);
    return -1;
}

int CPNavDBChecker::getNextElementInChain(const CPacketList &packets, int &index, int &isChainComplete)
{
    isChainComplete = 1;
    CHBTrace trace(&traceChecker);
    int position = packets.at(index).m_set.m_index;
    if (position == packets.at(index).m_set.m_count)
        return 0;
    for (int i = 0; i < packets.count(); i++) {
        if (packets.at(i).m_name == packets.at(index).m_set.m_nextPackage) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerGetNextElementInChainNextPackageSFound,
                            packets.at(i).m_name.c_str());
            if (packets.at(i).m_set.m_index == position + 1) {
                index = i;
                return 1;
            }
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerGetNextElementInChainPackageSInconsistentNumberInSetD, packets.at(i).m_name.c_str(), packets.at(i).m_set.index());
        }
    }
    isChainComplete = 0;
    return 0;
}

void CPNavDBChecker::mergeChainedPackagesErrorBits()
{
    CHBTrace trace(&traceChecker);
    for (int i = 0; i < m_packets.count(); i++) {
        if (m_packets.at(i).m_set.m_index == 1) {
            int isChainComplete = 1;
            int next = i;
            while (getNextElementInChain(m_packets, next, isChainComplete)) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavDBCheckerMergeChainedPackagesErrorBitsMergePacket0xXAnd0xX, i, next);
                m_packets.at(i).m_state.m_errors.m_bits |= m_packets.at(next).m_state.m_errors.m_bits;
            }
            if (!isChainComplete) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavDBCheckerMergeChainedPackagesErrorBitsChainIsIncompleteElementD, i);
                m_packets.at(i).m_state.m_errors.m_bits |= 1 << CDBErrorBits::ePacketChainIncomplete;
            }
        }
    }
}

void CPNavDBChecker::unmount(int index)
{
    CHBTrace trace(&traceChecker);
    if (index >= m_mountedDevices.count())
        return;
    CHBString command;
    command.format(sUnmountSAny, m_mountedDevices.at(index).c_str());
    writePersistence(0x203b7, command, 0);
    m_mountedDevices.remove(index, index);
    m_mountedPaths.remove(index, index);
}
