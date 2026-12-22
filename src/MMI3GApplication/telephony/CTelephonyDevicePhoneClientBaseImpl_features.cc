/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CTelDeviceInfoC1ERKS_=0x087366f8 _ZN14CTelDeviceInfoD1Ev=0x08736718 */

#include "CTelephonyDevicePhoneClientBaseImpl.h"

extern const CHBTraceInfo traceSupportedFeatures __asm__("d_09d06f48");
extern const char featuresReset[] __asm__("s_096ffddc");
extern const char rejectCallAdded[] __asm__("s_096ffdf8");
extern const char threeWayAdded[] __asm__("s_096ffe30");
extern const char enhancedCallAdded[] __asm__("s_096ffe64");
extern const char addToConferenceAdded[] __asm__("s_096ffe9c");
extern const char enhancedConferenceAdded[] __asm__("s_096ffedc");
extern const char enhancedStatusAdded[] __asm__("s_096fff20");
extern const char responseHoldAdded[] __asm__("s_096fff58");

static inline int hasNetwork(int mode)
{
    return mode;
}

void CTelephonyDevicePhoneClientBaseImpl::onSupportedFeaturesUpdate(const CTelSupportedFeatures &supported, const int &validity)
{
    CHBTrace trace(&traceSupportedFeatures);
    CTelDeviceInfo info = m_phone->getDeviceInfo();
    int network = m_phone->getNetworkMode();
    if (validity != 2) {
        trace.info(featuresReset);
        info.m_features &= FEATURE_INBAND;
    } else {
        if (supported.m_rejectCall) {
            info.m_features |= FEATURE_REJECT_CALL;
            trace.info(rejectCallAdded);
        } else {
            info.m_features &= ~FEATURE_REJECT_CALL;
        }
        if (supported.m_threeWay && supported.m_threeWayActive && hasNetwork(network)) {
            info.m_features |= FEATURE_THREE_WAY;
            trace.info(threeWayAdded);
        } else {
            info.m_features &= ~FEATURE_THREE_WAY;
        }
        if (supported.m_enhancedCall && supported.m_enhancedCallActive && hasNetwork(network)) {
            info.m_features |= FEATURE_ENHANCED_CALL;
            trace.info(enhancedCallAdded);
        } else {
            info.m_features &= ~FEATURE_ENHANCED_CALL;
        }
        if (supported.m_addToConference && hasNetwork(network)) {
            info.m_features |= FEATURE_ADD_TO_CONFERENCE;
            trace.info(addToConferenceAdded);
        } else {
            info.m_features &= ~FEATURE_ADD_TO_CONFERENCE;
        }
        if (supported.m_enhancedConference) {
            info.m_features |= FEATURE_ENHANCED_CONFERENCE;
            trace.info(enhancedConferenceAdded);
        } else {
            info.m_features &= ~FEATURE_ENHANCED_CONFERENCE;
        }
        if (supported.m_enhancedStatus && hasNetwork(network)) {
            info.m_features |= FEATURE_ENHANCED_STATUS;
            trace.info(enhancedStatusAdded);
        } else {
            info.m_features &= ~FEATURE_ENHANCED_STATUS;
        }
        if (supported.m_responseHold && m_phone->isResponseHoldEnabled()) {
            info.m_features |= FEATURE_RESPONSE_HOLD;
            trace.info(responseHoldAdded);
        } else {
            info.m_features &= ~FEATURE_RESPONSE_HOLD;
        }
    }
    m_phone->updateDeviceInfo(info);
}
