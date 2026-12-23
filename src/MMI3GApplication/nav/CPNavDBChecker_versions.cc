/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPNavUpdateCtrl.h"

extern const CHBTraceInfo traceChecker __asm__("d_09ce0ab0");
extern const char sNoRegion[] __asm__("s_0956b030");
extern const char sRegionFailed[] __asm__("s_0956b034");
extern const char sRegionOk[] __asm__("s_0956b078");
extern const char sModelOk[] __asm__("s_0956b0b8");
extern const char sModelFailed[] __asm__("s_0956b104");
extern const char sVersionFailed[] __asm__("s_0956b15c");
extern const char sVersionPassed[] __asm__("s_0956b190");

static inline int isDifferent(const CHBString &text, const char *expected)
{
    return CHBString(expected) != text;
}

int CPNavDBChecker::checkVersions()
{
    CHBTrace trace(&traceChecker);
    for (int i = 0; i < m_packets.count(); i++) {
        if (m_packets.at(i).hasError(CDBErrorBits::eMediumMissing))
            continue;
        const CHBString &region = m_packets.at(i).m_region;
        if (m_installedRegion != region && isDifferent(m_installedRegion, sNoRegion)) {
            m_packets.at(i).m_state.m_errors.m_bits |= 1 << CDBErrorBits::eRegionCheckFailed;
            if (trace.isEnabled(64))
                trace.debug(sRegionFailed, i, m_packets.at(i).m_name.c_str(), m_packets.at(i).m_region.c_str(),
                            m_installedRegion.c_str());
        } else {
            if (trace.isEnabled(64))
                trace.debug(sRegionOk, i, m_packets.at(i).m_name.c_str(), m_packets.at(i).m_region.c_str(),
                            m_installedRegion.c_str());
        }
        if (m_parent->model() == m_packets.at(i).m_state.m_model || m_packets.at(i).m_state.m_model == 2) {
            if (trace.isEnabled(64)) {
                int model = m_parent->model();
                CPNavPacketDescriptor &packet = m_packets.at(i);
                trace.debug(sModelOk, i, model, packet.m_state.m_model, m_packets.at(i).m_name.c_str());
            }
        } else {
            m_packets.at(i).m_state.m_errors.m_bits |= 1 << CDBErrorBits::eVariantCheckFailed;
            if (trace.isEnabled(64)) {
                int model = m_parent->model();
                CPNavPacketDescriptor &packet = m_packets.at(i);
                trace.debug(sModelFailed, i, model, packet.m_state.m_model, m_packets.at(i).m_name.c_str());
            }
        }
        if (!compatibilityCheck(m_packets.at(i), m_requiredVersions)) {
            m_packets.at(i).m_state.m_errors.m_bits |= 1 << CDBErrorBits::eVersionCheckFailed;
            if (trace.isEnabled(64))
                trace.debug(sVersionFailed, i, m_packets.at(i).m_name.c_str());
        } else {
            if (trace.isEnabled(64))
                trace.debug(sVersionPassed, i, m_packets.at(i).m_name.c_str());
        }
        switch (isDownOrUpgrade(m_packets.at(i).m_version)) {
        case eUpgrade:
        case eUnknown:
            m_packets.at(i).m_state.m_errors.m_bits |= 1 << CDBErrorBits::eUpgrade;
            break;
        case eDowngrade:
            m_packets.at(i).m_state.m_errors.m_bits |= 1 << CDBErrorBits::eDowngrade;
            break;
        }
    }
    mergeChainedPackagesErrorBits();
    if (m_mode == eAutomatic)
        return automaticActivate();
    return 8;
}
