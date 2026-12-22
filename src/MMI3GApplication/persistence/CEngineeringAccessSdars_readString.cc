/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c atexit=0x0804bfac _ZN9CHBStringD1Ev=0x08077774 __tcf_0=0x0892b058 _ZGVZN23CEngineeringAccessSdars17requestReadStringERKxE4text=0x09d04510 _ZZN23CEngineeringAccessSdars17requestReadStringERKxE4text=0x09d04520 */
#include "CEngineeringAccess.h"

extern const char *tracePrefix __asm__("d_09a50354");
extern const char *unknownKeyText __asm__("d_09a50350");
extern const CHBTraceInfo tiSdarsReadString __asm__("d_09d044e0");
extern const char sReadString[] __asm__("s_096d55b4");
extern const char sUndefined[] __asm__("s_096d55d4");
extern const char sNone[] __asm__("s_096d55e0");
extern const char sUnknown[] __asm__("s_096d55e8");
extern const char sRadioUnit[] __asm__("s_096d55f0");
extern const char sXm[] __asm__("s_096d55fc");
extern const char sSirius[] __asm__("s_096d5600");
extern const char sNotSubscribed[] __asm__("s_096d5608");
extern const char sSubscribed[] __asm__("s_096d5618");
extern const char sMuteOn[] __asm__("s_096d5624");
extern const char sMuteOff[] __asm__("s_096d562c");
extern const char sNotConnected[] __asm__("s_096d5638");
extern const char sConnected[] __asm__("s_096d5648");
extern const char sUpdateRunning[] __asm__("s_096d5654");
extern const char sListStable[] __asm__("s_096d5664");
extern const char sDataStable[] __asm__("s_096d5670");
extern const char sSubscriptionStable[] __asm__("s_096d567c");
extern const char sUnknownKey[] __asm__("s_096d5690");

void CEngineeringAccessSdars::requestReadString(const long long &key)
{
    CHBTrace trace(&tiSdarsReadString);
    trace.info(sReadString, tracePrefix, key);
    static CHBString text;
    text = sUndefined;
    m_result = 0;
    if (m_tuner) {
        switch (key) {
        case 0x120000:
            m_value = m_tuner->deviceStatus();
            switch (m_tuner->deviceType()) {
            case 1:
                text = sNone;
                break;
            case 2:
                text = sUnknown;
                break;
            case 3:
                text = sRadioUnit;
                break;
            }
            break;
        case 0x120001:
            m_value = m_tuner->receiverStatus();
            switch (m_tuner->receiverType()) {
            case 1:
                text = sXm;
                break;
            case 2:
                text = sSirius;
                break;
            }
            break;
        case 0x120002:
            m_value = m_tuner->radioIdStatus();
            text = m_tuner->radioId();
            break;
        case 0x120003:
            m_value = m_tuner->versionStatus();
            text = m_tuner->version();
            break;
        case 0x120006:
            m_value = m_tuner->signalStatus();
            formatSignalQuality(m_tuner->signalSatellite(), text);
            break;
        case 0x120007:
            m_value = m_tuner->signalStatus();
            formatSignalQuality(m_tuner->signalTerrestrial(), text);
            break;
        case 0x120008:
            m_value = m_tuner->signalStatus();
            formatSignalQuality(m_tuner->signalOverall(), text);
            break;
        case 0x12000c:
            m_value = m_tuner->antennaStatus();
            text = m_tuner->channel().m_name;
            break;
        case 0x12000d:
            m_value = m_tuner->antennaStatus();
            text = m_tuner->channel().m_artist;
            break;
        case 0x12000e:
            m_value = m_tuner->antennaStatus();
            switch (m_tuner->channel().subscribed()) {
            case 1:
                text = sNotSubscribed;
                break;
            case 2:
                text = sSubscribed;
                break;
            }
            break;
        case 0x120012:
            m_value = m_tuner->status154();
            text = m_tuner->moduleVersion0();
            break;
        case 0x120013:
            m_value = m_tuner->status154();
            text = m_tuner->moduleVersion1();
            break;
        case 0x120014:
            m_value = m_tuner->status154();
            text = m_tuner->moduleVersion2();
            break;
        case 0x120015:
            m_value = m_tuner->status154();
            text = m_tuner->moduleVersion3();
            break;
        case 0x120016:
            m_value = m_tuner->status154();
            text = m_tuner->moduleVersion4();
            break;
        case 0x120017:
            m_value = m_tuner->status154();
            text = m_tuner->moduleVersion5();
            break;
        case 0x120018:
            m_value = m_tuner->status154();
            text = m_tuner->moduleVersion6();
            break;
        case 0x120019:
            m_value = m_tuner->status164();
            switch (m_tuner->muteState()) {
            case 1:
                text = sMuteOn;
                break;
            case 2:
                text = sMuteOff;
                break;
            }
            break;
        case 0x12001a:
            m_value = m_tuner->status164();
            switch (m_tuner->antennaState()) {
            case 1:
                text = sNotConnected;
                break;
            case 2:
                text = sConnected;
                break;
            }
            break;
        case 0x12001b:
            m_value = m_tuner->status164();
            switch (m_tuner->channelListState()) {
            case 1:
                text = sUpdateRunning;
                break;
            case 2:
                text = sListStable;
                break;
            }
            break;
        case 0x12001d:
            m_value = m_tuner->status164();
            switch (m_tuner->trafficSubscription()) {
            case 1:
                text = sNotSubscribed;
                break;
            case 2:
                text = sSubscribed;
                break;
            }
            break;
        case 0x12001f:
            m_value = m_tuner->status164();
            switch (m_tuner->trafficState()) {
            case 1:
                text = sUpdateRunning;
                break;
            case 2:
                text = sDataStable;
                break;
            }
            break;
        case 0x120020:
            m_value = m_tuner->status164();
            switch (m_tuner->weatherSubscription()) {
            case 1:
                text = sNotSubscribed;
                break;
            case 2:
                text = sSubscribed;
                break;
            }
            break;
        case 0x120021:
            m_value = m_tuner->status164();
            switch (m_tuner->weatherState()) {
            case 1:
                text = sUpdateRunning;
                break;
            case 2:
                text = sSubscriptionStable;
                break;
            }
            break;
        default:
            trace.warning(sUnknownKey, tracePrefix, unknownKeyText);
            m_result = 2;
            break;
        }
    } else {
        m_result = 6;
    }
    m_stub->responseReadString(1, key, text, m_result);
}
