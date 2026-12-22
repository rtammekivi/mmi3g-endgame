/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccessPresCtrlTv.h"

extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d04b50");
extern const char sRequestReadIntKey[] __asm__("s_096e16f4");
extern const char sTvTunerState[] __asm__("s_096e172c");
extern const char sTvTunerStateInaccessible[] __asm__("s_096e1740");
extern const char sTvTunerSource[] __asm__("s_096e175c");
extern const char sTvTunerSourceInaccessible[] __asm__("s_096e1774");
extern const char sTvTunerNormArea[] __asm__("s_096e1794");
extern const char sTvTunerNormAreaInaccessible[] __asm__("s_096e17ac");
extern const char sTvTuneraudioFormat[] __asm__("s_096e17cc");
extern const char sTvTuneraudioFormatInaccessible[] __asm__("s_096e17e8");
extern const char sTvTunerTerminalMode[] __asm__("s_096e180c");
extern const char sTvTuneraudioTerminalModeInaccessible[] __asm__("s_096e1828");
extern const char sTvTunerKeyPanelState[] __asm__("s_096e1854");
extern const char sTvTuneraudioKeyPanelStateInaccessible[] __asm__("s_096e1874");
extern const char sTvTunerDiversityState[] __asm__("s_096e18a0");
extern const char sTvTunerDiversityStateInaccessible[] __asm__("s_096e18c0");
extern const char sTvTunerAv1Norm[] __asm__("s_096e18e8");
extern const char sTvTunerAv1NormInaccessible[] __asm__("s_096e1900");
extern const char sTvTunerAv2Norm[] __asm__("s_096e1920");
extern const char sTvTunerAv2NormInaccessible[] __asm__("s_096e1938");
extern const char sRequestReadIntChannelIsNotAvailableDefaultValue[] __asm__("s_096e1958");
extern const char sRequestReadIntVThresholdTvActualIsNot[] __asm__("s_096e19b4");
extern const char sRequestReadIntVThresholdTvStoredIsNot[] __asm__("s_096e1a20");
extern const char sNotInTheSwitchKey[] __asm__("s_096e1a8c");

void CEngineeringAccessPresCtrlTv::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    trace.info(sRequestReadIntKey, key);
    switch (key) {
    case 0x40000:
        if (mSPHTVTunerProxyPtr->getTunerStateState() == 2) {
            int value = mSPHTVTunerProxyPtr->getTunerState(m_60);
            trace.info(sTvTunerState, value);
            m_listener->responseReadInt(1, key, value, 0);
        } else {
            trace.info(sTvTunerStateInaccessible);
            m_listener->responseReadInt(1, key, -1, 0);
        }
        break;
    case 0x40003:
        if (mSPHTVTunerProxyPtr->getSourceState() == 2) {
            int value = mSPHTVTunerProxyPtr->getSource(m_60);
            trace.info(sTvTunerSource, value);
            m_listener->responseReadInt(1, key, value, 0);
        } else {
            trace.info(sTvTunerSourceInaccessible);
            m_listener->responseReadInt(1, key, -1, 0);
        }
        break;
    case 0x40004:
        if (mSPHTVTunerProxyPtr->getNormAreaState() == 2) {
            int value = mSPHTVTunerProxyPtr->getNormArea(m_60);
            trace.info(sTvTunerNormArea, value);
            m_listener->responseReadInt(1, key, value, 0);
        } else {
            trace.info(sTvTunerNormAreaInaccessible);
            m_listener->responseReadInt(1, key, -1, 0);
        }
        break;
    case 0x40005:
        if (mSPHTVTunerProxyPtr->getAudioFormatState() == 2) {
            int value = mSPHTVTunerProxyPtr->getAudioFormat(m_60);
            trace.info(sTvTuneraudioFormat, value);
            m_listener->responseReadInt(1, key, value, 0);
        } else {
            trace.info(sTvTuneraudioFormatInaccessible);
            m_listener->responseReadInt(1, key, -1, 0);
        }
        break;
    case 0x40006:
        if (mSPHTVTunerProxyPtr->getTerminalModeState() == 2) {
            int value = mSPHTVTunerProxyPtr->getTerminalMode(m_60);
            trace.info(sTvTunerTerminalMode, value);
            m_listener->responseReadInt(1, key, value, 0);
        } else {
            trace.info(sTvTuneraudioTerminalModeInaccessible);
            m_listener->responseReadInt(1, key, -1, 0);
        }
        break;
    case 0x40007:
        if (mSPHTVTunerProxyPtr->getKeyPanelStateState() == 2) {
            int value = mSPHTVTunerProxyPtr->getKeyPanelState(m_60);
            trace.info(sTvTunerKeyPanelState, value);
            m_listener->responseReadInt(1, key, value, 0);
        } else {
            trace.info(sTvTuneraudioKeyPanelStateInaccessible);
            m_listener->responseReadInt(1, key, -1, 0);
        }
        break;
    case 0x40008:
        if (mSPHTVTunerProxyPtr->getDiversityStateState() == 2) {
            int value = mSPHTVTunerProxyPtr->getDiversityState(m_60);
            trace.info(sTvTunerDiversityState, value);
            m_listener->responseReadInt(1, key, value, 0);
        } else {
            trace.info(sTvTunerDiversityStateInaccessible);
            m_listener->responseReadInt(1, key, -1, 0);
        }
        break;
    case 0x40009:
        if (mSPHTVTunerProxyPtr->getAv1NormState() == 2) {
            int value = mSPHTVTunerProxyPtr->getAv1Norm(m_60);
            trace.info(sTvTunerAv1Norm, value);
            m_listener->responseReadInt(1, key, value, 0);
        } else {
            trace.info(sTvTunerAv1NormInaccessible);
            m_listener->responseReadInt(1, key, -1, 0);
        }
        break;
    case 0x4000a:
        if (mSPHTVTunerProxyPtr->getAv1NormState() == 2) {
            int value = mSPHTVTunerProxyPtr->getAv2Norm(m_60);
            trace.info(sTvTunerAv2Norm, value);
            m_listener->responseReadInt(1, key, value, 0);
        } else {
            trace.info(sTvTunerAv2NormInaccessible);
            m_listener->responseReadInt(1, key, -1, 0);
        }
        break;
    case 0x4000b:
        trace.info(sRequestReadIntChannelIsNotAvailableDefaultValue);
        m_listener->responseReadInt(1, key, 2, 4);
        break;
    case 0x4000c:
        trace.info(sRequestReadIntVThresholdTvActualIsNot);
        m_listener->responseReadInt(1, key, 0, 4);
        break;
    case 0x4000d:
        trace.info(sRequestReadIntVThresholdTvStoredIsNot);
        m_listener->responseReadInt(1, key, 0, 4);
        break;
    default:
        trace.info(sNotInTheSwitchKey);
        m_listener->responseReadInt(1, key, 0, ENG_INVALID_KEY);
        break;
    }
}
