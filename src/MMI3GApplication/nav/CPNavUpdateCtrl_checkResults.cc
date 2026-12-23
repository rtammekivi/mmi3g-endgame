/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN16CCheckResultListC1Ev=0x085898a0 _ZN16CCheckResultListD1Ev=0x0858ad58 */
#include "CPNavUpdateCtrl.h"

extern const CHBTraceInfo traceUpdate __asm__("d_09ce0e14");
extern const CHBString navComponent __asm__("d_09ce0c4c");
extern int isAnswerSuppressed __asm__("d_09a37a7c");
extern const char sForPackage[] __asm__("s_09570694");
extern const char sSisRequestFailed[] __asm__("s_095706cc");
extern const char sDbNotFound[] __asm__("s_0957071c");
extern const char sCorruptedSig[] __asm__("s_09570764");
extern const char sCorruptedCrc[] __asm__("s_095707a8");
extern const char sVersionFailed[] __asm__("s_095707ec");
extern const char sVariantFailed[] __asm__("s_09570838");
extern const char sRegionFailed[] __asm__("s_09570884");
extern const char sLowerVersionUpgrade[] __asm__("s_095708d0");
extern const char sDowngrade[] __asm__("s_09570924");
extern const char sUpgrade[] __asm__("s_09570964");
extern const char sNoUpdate[] __asm__("s_095709a8");
extern const char sAnswerSuppressed[] __asm__("s_095709f0");

void CPNavUpdateCtrl::sendCheckResultsToSwdl(const CDBErrorList &errors)
{
    CHBTrace trace(&traceUpdate);
    CNavStringList names;
    CCheckResultList results;
    for (int i = 0; i < errors.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sForPackage, i);
        if (errors.at(i).has(4)) {
            results.append(6);
            if (trace.isEnabled(64))
                trace.debug(sSisRequestFailed, m_checker.packets().at(i).m_name.c_str());
        } else if (errors.at(i).has(3)) {
            results.append(6);
            if (trace.isEnabled(64))
                trace.debug(sDbNotFound, m_checker.packets().at(i).m_name.c_str());
        } else if (errors.at(i).has(1)) {
            results.append(7);
            if (trace.isEnabled(64))
                trace.debug(sCorruptedSig, m_checker.packets().at(i).m_name.c_str());
        } else if (errors.at(i).has(9)) {
            results.append(7);
            if (trace.isEnabled(64))
                trace.debug(sCorruptedCrc, m_checker.packets().at(i).m_name.c_str());
        } else if (errors.at(i).has(2)) {
            results.append(6);
            if (trace.isEnabled(64))
                trace.debug(sVersionFailed, m_checker.packets().at(i).m_name.c_str());
        } else if (errors.at(i).has(8)) {
            results.append(6);
            if (trace.isEnabled(64))
                trace.debug(sVariantFailed, m_checker.packets().at(i).m_name.c_str());
        } else if (errors.at(i).has(5)) {
            results.append(3);
            if (trace.isEnabled(64))
                trace.debug(sRegionFailed, m_checker.packets().at(i).m_name.c_str());
        } else if (errors.at(i).has(6)) {
            if (m_model == 0) {
                results.append(2);
                if (trace.isEnabled(64))
                    trace.debug(sLowerVersionUpgrade, m_checker.packets().at(i).m_name.c_str());
            } else {
                results.append(4);
                if (trace.isEnabled(64))
                    trace.debug(sDowngrade, m_checker.packets().at(i).m_name.c_str());
            }
        } else if (errors.at(i).has(7)) {
            results.append(2);
            if (trace.isEnabled(64))
                trace.debug(sUpgrade, m_checker.packets().at(i).m_name.c_str());
        } else if ((errors.at(i).m_bits & ~0x401) == 0) {
            results.append(2);
            if (trace.isEnabled(64))
                trace.debug(sUpgrade, m_checker.packets().at(i).m_name.c_str());
        } else {
            results.append(3);
            if (trace.isEnabled(64))
                trace.debug(sNoUpdate, m_checker.packets().at(i).m_name.c_str());
        }
        names.append(m_checker.packets().at(i).m_name);
        if (m_checker.m_isCheckEnabled == 0) {
            results.clear();
            results.append(2);
        }
    }
    if (isAnswerSuppressed) {
        if (trace.isEnabled(64))
            trace.debug(sAnswerSuppressed);
        isAnswerSuppressed = 0;
    } else {
        m_download.responseCheck(navComponent, names, results);
    }
}
