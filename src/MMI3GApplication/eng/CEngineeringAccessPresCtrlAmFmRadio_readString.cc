/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 atexit=0x0804bfac __tcf_0=0x0894d15c _ZZN35CEngineeringAccessPresCtrlAmFmRadio17requestReadStringERKxE4text=0x09d04d44 _ZGVZN35CEngineeringAccessPresCtrlAmFmRadio17requestReadStringERKxE4text=0x09d04d2c */
#include "CEngineeringAccessPresCtrlAmFmRadio.h"

extern const CHBTraceInfo traceRequestReadString __asm__("d_09d04ce4");
extern const char sUndefined[] __asm__("s_096e4ce0");
extern const char sModeA[] __asm__("s_096e4cec");
extern const char sModeB[] __asm__("s_096e4cf4");
extern const char sModeC[] __asm__("s_096e4cfc");
extern const char sModeD[] __asm__("s_096e4d04");
extern const char sModeE[] __asm__("s_096e4d0c");
extern const char sModeV[] __asm__("s_096e4d14");
extern const char sSingleTuner[] __asm__("s_096e4d1c");
extern const char sYes[] __asm__("s_096e4d2c");
extern const char sNo[] __asm__("s_096e4d30");
extern const char sRequestReadStringReadString[] __asm__("s_096e4d34");

extern const char *sUnhandledKey __asm__("d_09a503fc");
extern const char *sOff __asm__("d_09a50400");

const char *programmeTypeName(int type) __asm__("FUN_09073fdc");

void CEngineeringAccessPresCtrlAmFmRadio::requestReadString(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadString);
    static CHBString text;
    text = sUndefined;
    m_status = ENG_OK;
    if (mSPHAMFMTunerProxyPtr && mSPHAMFMTunerEngineeringProxyPtr) {
        switch (key) {
        case 0x10008: {
            const int &antennaMode = mSPHAMFMTunerEngineeringProxyPtr->getAntennaMode(m_60);
            int tunerMode = mSPHAMFMTunerEngineeringProxyPtr->getTunerMode(m_60);
            if (tunerMode == 0 || (tunerMode == 2 && antennaMode != 0)) {
                switch (antennaMode) {
                case 1:
                    text = sOff;
                    break;
                case 2:
                    text = sModeA;
                    break;
                case 3:
                    text = sModeB;
                    break;
                case 4:
                    text = sModeC;
                    break;
                case 5:
                    text = sModeD;
                    break;
                case 6:
                    text = sModeE;
                    break;
                case 7:
                    text = sModeV;
                    break;
                }
            } else {
                switch (tunerMode) {
                case 1:
                    text = sSingleTuner;
                    break;
                case 2:
                    text = sOff;
                    break;
                }
            }
            break;
        }
        case 0x10601:
            text = mSPHAMFMTunerEngineeringProxyPtr->getAlternativeName(m_60);
            break;
        case 0x10811:
            text = programmeTypeName(mSPHAMFMTunerEngineeringProxyPtr->getProgrammeType(m_60));
            break;
        case 0x1090e:
            text = mSPHAMFMTunerProxyPtr->getStation(m_60).m_trafficProgramme == 1 ? sYes : sNo;
            break;
        case 0x1090f:
            text = mSPHAMFMTunerProxyPtr->getStation(m_60).m_trafficAnnouncement == 1 ? sYes : sNo;
            break;
        case 0x11003:
            text = mSPHAMFMTunerProxyPtr->getStation(m_60).m_name;
            break;
        case 0x11004:
            text = mSPHAMFMTunerProxyPtr->getStation(m_60).m_longName;
            break;
        case 0x11005:
            text = mSPHAMFMTunerProxyPtr->getStation(m_60).m_radioText;
            break;
        case 0x11006:
            text = mSPHAMFMTunerProxyPtr->getStation(m_60).m_programmeType;
            break;
        case 0x1100c:
            text = mSPHAMFMTunerEngineeringProxyPtr->getHdStatus(m_60).m_acquired == 1 ? sYes : sNo;
            break;
        case 0x1100d:
            text = mSPHAMFMTunerEngineeringProxyPtr->getHdStatus(m_60).m_digitalAudio == 1 ? sYes : sNo;
            break;
        case 0x1100e:
            text = mSPHAMFMTunerEngineeringProxyPtr->getHdStatus(m_60).m_sisAcquired == 1 ? sYes : sNo;
            break;
        case 0x1100f:
            text = mSPHAMFMTunerEngineeringProxyPtr->getHdStatus(m_60).m_blending == 1 ? sYes : sNo;
            break;
        case 0x1102b:
            text = mSPHAMFMTunerProxyPtr->getHdStation(m_60).m_name;
            break;
        case 0x1102d:
            text = mSPHAMFMTunerProxyPtr->getHdStation(m_60).m_slogan;
            break;
        case 0x1102e:
            text = mSPHAMFMTunerProxyPtr->getHdStation(m_60).m_message;
            break;
        case 0x1102f:
            text = mSPHAMFMTunerProxyPtr->getHdStation(m_60).m_title;
            break;
        case 0x11030:
            text = mSPHAMFMTunerProxyPtr->getHdStation(m_60).m_artist;
            break;
        case 0x11031:
            text = mSPHAMFMTunerProxyPtr->getHdStation(m_60).m_album;
            break;
        case 0x11033:
            text = mSPHAMFMTunerProxyPtr->getHdStation(m_60).m_genre;
            break;
        case 0x11034:
            text = mSPHAMFMTunerProxyPtr->getHdStation(m_60).m_comment;
            break;
        case 0x11035:
            text = mSPHAMFMTunerProxyPtr->getHdStation(m_60).m_commercial;
            break;
        default:
            trace.warning(sRequestReadStringReadString, sUnhandledKey);
            m_status = ENG_INVALID_KEY;
            break;
        }
    } else {
        m_status = 6;
    }
    m_listener->responseReadString(1, key, text, m_status);
}
