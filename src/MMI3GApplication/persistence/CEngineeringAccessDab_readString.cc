/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c atexit=0x0804bfac _ZN9CHBStringD1Ev=0x08077774 __tcf_0=0x0892c18c _ZGVZN21CEngineeringAccessDab17requestReadStringERKxE4text=0x09d0457c _ZZN21CEngineeringAccessDab17requestReadStringERKxE4text=0x09d04594 */
#include "CEngineeringAccess.h"

extern const char *unknownKeyText __asm__("d_09a50360");
extern const CHBTraceInfo tiDabReadString __asm__("d_09d04534");
extern const char sUndefined[] __asm__("s_096d59cc");
extern const char sNoDevice[] __asm__("s_096d59d8");
extern const char sRadioUnit[] __asm__("s_096d59ec");
extern const char sKenwood[] __asm__("s_096d59f8");
extern const char sInvalid[] __asm__("s_096d5a00");
extern const char sValid[] __asm__("s_096d5a08");
extern const char sSwitchOff[] __asm__("s_096d5a10");
extern const char sSwitchOn[] __asm__("s_096d5a14");
extern const char sNoSync[] __asm__("s_096d5a18");
extern const char sSync[] __asm__("s_096d5a20");
extern const char sDemute[] __asm__("s_096d5a28");
extern const char sMute[] __asm__("s_096d5a30");
extern const char sOff[] __asm__("s_096d5a38");
extern const char sDabOnly[] __asm__("s_096d5a3c");
extern const char sOn[] __asm__("s_096d5a48");
extern const char sFm[] __asm__("s_096d5a4c");
extern const char sDrm[] __asm__("s_096d5a50");
extern const char sRunning[] __asm__("s_096d5a54");
extern const char sAborted[] __asm__("s_096d5a5c");
extern const char sFinished[] __asm__("s_096d5a64");
extern const char sFailure[] __asm__("s_096d5a70");
extern const char sReadString[] __asm__("s_096d5a78");

void CEngineeringAccessDab::requestReadString(const long long &key)
{
    CHBTrace trace(&tiDabReadString);
    static CHBString text;
    text = sUndefined;
    m_result = 0;
    if (m_client && m_tuner) {
        switch (key) {
        case 0x110025: {
            CDabClient *client = m_client;
            m_value = client->m_deviceStatus;
            switch (client->deviceType()) {
            case 1:
                text = sNoDevice;
                break;
            case 3:
                text = sRadioUnit;
                break;
            case 4:
                text = sKenwood;
                break;
            }
            break;
        }
        case 0x11002b: {
            CDabClient *client = m_client;
            if (client->m_ensembleStatus == 2) {
                m_value = client->m_ensembleStatus;
                text = client->ensembleName();
            }
            break;
        }
        case 0x110013: {
            CDabTuner *tuner = m_tuner;
            m_value = tuner->m_validStatus;
            text = tuner->valid() == 0 ? sInvalid : sValid;
            break;
        }
        case 0x110014: {
            CDabTuner *tuner = m_tuner;
            m_value = tuner->m_monitoringStatus;
            text = tuner->monitoring() == 0 ? sSwitchOff : sSwitchOn;
            break;
        }
        case 0x11001c: {
            CDabTuner *tuner = m_tuner;
            m_value = tuner->m_synchronisedStatus;
            text = tuner->synchronised() == 0 ? sNoSync : sSync;
            break;
        }
        case 0x11001d: {
            CDabTuner *tuner = m_tuner;
            m_value = tuner->mutedStatus();
            text = tuner->muted() == 0 ? sDemute : sMute;
            break;
        }
        case 0x110031: {
            CDabClient *client = m_client;
            m_value = client->m_bandModeStatus;
            switch (client->bandMode()) {
            case 1:
                text = sOff;
                break;
            case 2:
                text = sDabOnly;
                break;
            case 3:
                text = sOn;
                break;
            }
            break;
        }
        case 0x110032: {
            CDabClient *client = m_client;
            m_value = client->m_followModeStatus;
            switch (client->followMode()) {
            case 1:
                text = sOff;
                break;
            case 2:
                text = sFm;
                break;
            case 3:
                text = sDrm;
                break;
            }
            break;
        }
        case 0x110036: {
            CDabClient *client = m_client;
            m_value = client->m_updateStatus;
            switch (client->updateState()) {
            case 1:
                text = sRunning;
                break;
            case 2:
                text = sAborted;
                break;
            case 3:
                text = sFinished;
                break;
            case 4:
                text = sFailure;
                break;
            }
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
