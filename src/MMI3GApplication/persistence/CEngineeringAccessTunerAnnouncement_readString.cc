/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c atexit=0x0804bfac _ZN9CHBStringD1Ev=0x08077774 __tcf_0=0x0891fb4c _ZGVZN35CEngineeringAccessTunerAnnouncement17requestReadStringERKxE4text=0x09d04228 _ZZN35CEngineeringAccessTunerAnnouncement17requestReadStringERKxE4text=0x09d04240 */
#include "CEngineeringAccess.h"

extern const char *unknownKeyText __asm__("d_09a50340");
extern const char *inactiveText __asm__("d_09a50344");
extern const char *activeText __asm__("d_09a50348");
extern const CHBTraceInfo tiTunerReadString __asm__("d_09d041e0");
extern const char sUndefined[] __asm__("s_096ce160");
extern const char sTraffic1[] __asm__("s_096ce16c");
extern const char sPty31[] __asm__("s_096ce170");
extern const char sAlarm[] __asm__("s_096ce178");
extern const char sTraffic[] __asm__("s_096ce180");
extern const char sTransport[] __asm__("s_096ce188");
extern const char sWarning[] __asm__("s_096ce194");
extern const char sNews[] __asm__("s_096ce19c");
extern const char sAreaWeather[] __asm__("s_096ce1a4");
extern const char sEvent[] __asm__("s_096ce1b4");
extern const char sSpecialEvent[] __asm__("s_096ce1c8");
extern const char sProgramInformation[] __asm__("s_096ce1d8");
extern const char sSportReport[] __asm__("s_096ce1ec");
extern const char sFinancialReport[] __asm__("s_096ce1fc");
extern const char sNone[] __asm__("s_096ce210");
extern const char sAll[] __asm__("s_096ce218");
extern const char sReadString[] __asm__("s_096ce21c");

void CEngineeringAccessTunerAnnouncement::requestReadString(const long long &key)
{
    CHBTrace trace(&tiTunerReadString);
    static CHBString text;
    text = sUndefined;
    m_result = 0;
    if (m_tuner) {
        switch (key) {
        case 0x1f0001: {
            CTunerAnnouncement *tuner = m_tuner;
            m_value = tuner->m_stationStatus;
            text = tuner->stationName();
            break;
        }
        case 0x1f0011: {
            CTunerAnnouncement *tuner = m_tuner;
            m_value = tuner->m_typeStatus;
            switch (tuner->type()) {
            case 1:
                text = sTraffic1;
                break;
            case 2:
                text = sPty31;
                break;
            case 3:
                text = sAlarm;
                break;
            case 4:
                text = sTraffic;
                break;
            case 5:
                text = sTransport;
                break;
            case 6:
                text = sWarning;
                break;
            case 7:
                text = sNews;
                break;
            case 8:
                text = sAreaWeather;
                break;
            case 9:
                text = sEvent;
                break;
            case 10:
                text = sSpecialEvent;
                break;
            case 11:
                text = sProgramInformation;
                break;
            case 12:
                text = sSportReport;
                break;
            case 13:
                text = sFinancialReport;
                break;
            case 14:
                text = sNone;
                break;
            case 15:
                text = sAll;
                break;
            }
            break;
        }
        case 0x1f0012: {
            CTunerAnnouncement *tuner = m_tuner;
            m_value = tuner->m_maskStatus;
            text = (tuner->activeMask() & 1) > 0 ? activeText : inactiveText;
            break;
        }
        case 0x1f0013: {
            CTunerAnnouncement *tuner = m_tuner;
            m_value = tuner->m_maskStatus;
            text = (tuner->activeMask() & 8) > 0 ? activeText : inactiveText;
            break;
        }
        default:
            trace.warning(sReadString, unknownKeyText);
            m_result = 2;
            break;
        }
    } else {
        m_result = 6;
    }
    m_stub->responseReadString(1, key, text, m_result);
}
