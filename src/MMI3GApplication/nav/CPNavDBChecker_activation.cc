/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CPacketSetInfoC1Ev=0x0857fac8 _ZN21CPNavPacketDescriptorC1Ev=0x0857fae0 */
#include "CPNavUpdateCtrl.h"

extern const CHBTraceInfo traceChecker __asm__("d_09ce0ab0");
extern const char sInstalled[] __asm__("s_0956ab70");
extern const char sActiveErrorsIgnored[] __asm__("s_0956aba8");
extern const char sDbFound[] __asm__("s_0956abf8");
extern const char sFoundFitting[] __asm__("s_0956ac38");
extern const char sAlreadyInstalled[] __asm__("s_0956ac68");
extern const char sAlreadyInstalledAtSamePath[] __asm__("s_0956aca8");
extern const char sCrcOfIni[] __asm__("s_0956acf8");
extern const char sCrcCheckDisabled[] __asm__("s_0956ad44");
extern const char sSameLocation[] __asm__("s_0956adac");
extern const char sSameLocationCorrupt[] __asm__("s_0956ae08");
extern const char sNewLocation[] __asm__("s_0956ae74");
extern const char sSameDbCorrupt[] __asm__("s_0956aed0");
extern const char sNotInBasicSystem[] __asm__("s_0956af2c");
extern const char sNewDbToInstall[] __asm__("s_0956af7c");
extern const char sNoDbToInstall[] __asm__("s_0956afb8");
extern const char sDbIsInstalled[] __asm__("s_0956afec");

int CPNavDBChecker::automaticActivate()
{
    CHBTrace trace(&traceChecker);
    if (trace.isEnabled(64))
        trace.debug(sInstalled, m_installedDB.m_name.c_str(), m_installedDB.m_path.c_str());
    setupRegionListForDtc();
    if (!m_parent->isCrcCheckEnabled()) {
        for (int i = 0; i < m_packets.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sActiveErrorsIgnored, i, m_packets.at(i).m_state.m_errors.m_bits);
            m_packets.at(i).m_state.m_errors.m_bits &= 0xe0;
        }
    }
    int samePathIndex = -1;
    int sameIndex = -1;
    int fittingIndex = -1;
    for (int i = 0; i < m_packets.count(); i++) {
        if (m_packets.at(i).m_set.m_index == 1) {
            if (trace.isEnabled(64))
                trace.debug(sDbFound, i, m_packets.at(i).m_state.m_errors.m_bits);
            if ((m_packets.at(i).m_state.m_errors.m_bits & ~0xc0) == 0) {
                if (fittingIndex == -1) {
                    if (trace.isEnabled(64))
                        trace.debug(sFoundFitting);
                    fittingIndex = i;
                }
                if (m_packets.at(i).m_name == m_installedDB.m_name) {
                    if (sameIndex == -1) {
                        if (trace.isEnabled(64))
                            trace.debug(sAlreadyInstalled);
                        sameIndex = i;
                    }
                    if (samePathIndex == -1 && m_packets.at(i).m_path == m_installedDB.m_path) {
                        if (trace.isEnabled(64))
                            trace.debug(sAlreadyInstalledAtSamePath);
                        samePathIndex = i;
                    }
                }
            }
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sCrcOfIni, m_parent->aciosCrc().c_str(), m_installedDB.m_crc.c_str());
    if (!m_parent->isCrcCheckEnabled() && m_parent->aciosCrc().length() != 0) {
        if (trace.isEnabled(64))
            trace.debug(sCrcCheckDisabled);
        m_installedDB.m_crc = m_parent->aciosCrc();
    }
    if (samePathIndex != -1) {
        m_packetIndex = samePathIndex;
        if (m_installedDB.m_crc.length() != 0 && m_parent->aciosCrc() == m_installedDB.m_crc) {
            m_installationState = 1;
            if (trace.isEnabled(64))
                trace.debug(sSameLocation);
            return 8;
        }
        if (trace.isEnabled(64))
            trace.debug(sSameLocationCorrupt);
    } else if (sameIndex != -1) {
        if (m_installedDB.m_crc.length() != 0 && m_parent->aciosCrc() == m_installedDB.m_crc) {
            m_installationState = 1;
            const CHBString &path = m_packets.at(sameIndex).m_path;
            m_installedDB.m_path = path;
            if (trace.isEnabled(64))
                trace.debug(sNewLocation);
            return 8;
        }
        if (trace.isEnabled(64))
            trace.debug(sSameDbCorrupt);
        m_packetIndex = sameIndex;
    } else if (fittingIndex != -1) {
        if (m_parent->model() == 0 && m_parent->hasAciosDbIni()) {
            if (trace.isEnabled(64))
                trace.debug(sNotInBasicSystem);
            return 8;
        }
        if (trace.isEnabled(64))
            trace.debug(sNewDbToInstall);
        m_packetIndex = fittingIndex;
    } else {
        if (trace.isEnabled(64))
            trace.debug(sNoDbToInstall);
        return 8;
    }
    if (trace.isEnabled(64))
        trace.debug(sDbIsInstalled, m_packetIndex, m_packets.at(m_packetIndex).m_name.c_str(),
                    m_packets.at(m_packetIndex).m_name.c_str());
    activatePacket(m_packets.at(m_packetIndex), m_packets.at(m_packetIndex).m_version,
                   m_packets.at(m_packetIndex).m_device);
    return 6;
}
