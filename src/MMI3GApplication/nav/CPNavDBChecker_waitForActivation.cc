/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPNavDBChecker.h"

extern const CHBTraceInfo traceChecker __asm__("d_09ce0ab0");
extern const char noText[] __asm__("d_09569d54");
extern const char sInstallationFailed[] __asm__("s_0956a428");
extern const char sSaveFirstPacket[] __asm__("s_0956a460");
extern const char sActivateNextPacket[] __asm__("s_0956a4ac");
extern const char sNoMorePackets[] __asm__("s_0956a500");
extern const char sErrorInChain[] __asm__("s_0956a540");
extern const char sInstallationComplete[] __asm__("s_0956a57c");

int CPNavDBChecker::waitForActivation(int isInstalled)
{
    CHBTrace trace(&traceChecker);
    if (!isInstalled) {
        if (trace.isEnabled(64))
            trace.debug(sInstallationFailed);
        if (m_packetIndex >= 0 && m_packetIndex < m_packets.count())
            m_packets.at(m_packetIndex).m_state.m_errors.m_bits |= 1 << CDBErrorBits::eSisRequestFailed;
    } else {
        if (m_packets.at(m_packetIndex).m_set.m_index == 1) {
            const CPNavPacketDescriptor &packet = m_packets.at(m_packetIndex);
            m_firstPacket = packet;
            if (trace.isEnabled(64))
                trace.debug(sSaveFirstPacket, m_firstPacket.m_name.c_str());
        }
        int isChainComplete;
        int hasNext = getNextElementInChain(m_packets, m_packetIndex, isChainComplete);
        if (isChainComplete) {
            if (hasNext) {
                if (trace.isEnabled(64)) {
                    const CPNavPacketDescriptor &current = m_packets.at(m_packetIndex);
                    const CPNavPacketDescriptor &last = m_packets.at(m_packetIndex);
                    trace.debug(sActivateNextPacket, m_packetIndex, current.m_set.m_index, last.m_set.m_count);
                }
                activatePacket(m_packets.at(m_packetIndex), m_packets.at(m_packetIndex).m_version,
                               m_packets.at(m_packetIndex).m_device);
                return 6;
            }
            if (trace.isEnabled(64))
                trace.debug(sNoMorePackets);
        } else {
            if (trace.isEnabled(64))
                trace.debug(sErrorInChain);
            isInstalled = 0;
        }
    }
    if (isInstalled) {
        if (trace.isEnabled(64))
            trace.debug(sInstallationComplete);
        m_installedDB.m_version = m_firstPacket.m_version;
        m_installedDB.m_name = m_firstPacket.m_name;
        m_installedDB.m_description = m_firstPacket.m_description;
        m_installedDB.m_device = m_firstPacket.m_device;
        m_installedDB.m_path = m_firstPacket.m_path;
        m_installedDB.m_crc = noText;
        m_isInstalledDBKnown = 1;
    } else {
        if (trace.isEnabled(64))
            trace.debug(sInstallationFailed);
    }
    if (isInstalled)
        m_installationState = 3;
    else
        m_installationState = 2;
    return 8;
}
