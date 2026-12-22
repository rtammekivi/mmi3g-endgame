/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const char *unknownKeyText __asm__("d_09a50360");
extern SDabSelection defaultSelection __asm__("d_09a6b4c0");
extern const CHBTraceInfo tiDabWriteInt __asm__("d_09d04564");
extern const char sWriteInt[] __asm__("s_096d5b00");

void CEngineeringAccessDab::requestWriteInt(const long long &key, const int &value)
{
    CHBTrace trace(&tiDabWriteInt);
    m_result = 0;
    if (m_client && m_tuner) {
        switch (key) {
        case 0x110026:
            m_tuner->requestSeek(value == 0 ? 1 : 2);
            break;
        case 0x110001: {
            m_value = m_client->frequenciesStatus();
            const CDabFrequencyList &frequencies = m_client->frequencies();
            int count = frequencies.size();
            if (value < count && value >= 0) {
                int frequency = frequencies.at(value);
                m_client->selectFrequency(2, 0, 0, frequency, defaultSelection);
                m_ensembleSelected = 1;
            }
            break;
        }
        case 0x110000:
            m_ensembleSelected = 1;
            m_client->selectFrequency(2, 0, 0, value, defaultSelection);
            break;
        case 0x110003:
            m_indexSelected = 1;
            m_client->selectEnsemble(4, 0, 0, 0, 0, value);
            break;
        case 0x110031: {
            int mode = 0;
            switch (value) {
            case 0:
                mode = 1;
                break;
            case 1:
                mode = 2;
                break;
            case 2:
                mode = 3;
                break;
            }
            m_client->setBandMode(mode);
            break;
        }
        case 0x110033:
            m_tuner->setAnnouncements(value != 0);
            break;
        case 0x110034:
            m_client->setLinking(value != 0);
            break;
        case 0x110035:
            switch (value) {
            case 0:
                m_client->setUpdateMode(1);
                break;
            case 1:
                m_client->setUpdateMode(2);
                break;
            case 2:
                m_client->setUpdateMode(3);
                break;
            case 3:
                m_client->setUpdateMode(4);
                break;
            }
            break;
        case 0x110037:
            switch (value) {
            case 0:
                m_tuner->setFollowMode(1);
                break;
            case 1:
                m_tuner->setFollowMode(3);
                break;
            case 2:
                m_tuner->setFollowMode(2);
                break;
            }
            break;
        case 0x110038:
            m_tuner->setSwitching(value != 0);
            break;
        case 0x11003b:
            m_tuner->setThreshold(1, value);
            break;
        case 0x11003c:
            m_tuner->setThreshold(2, value);
            break;
        case 0x11003d:
            m_tuner->setThreshold(3, value);
            break;
        case 0x11003e:
            m_tuner->setThreshold(4, value);
            break;
        case 0x11003f:
            m_tuner->setThreshold(5, value);
            break;
        case 0x110048:
            m_tuner->setMonitorMode(value == 0 ? 1 : 2);
            break;
        case 0x110049:
            m_tuner->setReceptionParameter(1, value);
            break;
        case 0x11004a:
            m_tuner->setReceptionParameter(2, value);
            break;
        case 0x11004b:
            m_tuner->setReceptionParameter(3, value);
            break;
        case 0x11004c:
            m_tuner->setReceptionParameter(4, value);
            break;
        case 0x11004d:
            m_tuner->setReceptionParameter(5, value);
            break;
        case 0x11004e:
            m_tuner->setReceptionParameter(6, value * 500);
            break;
        case 0x11004f:
            m_tuner->setReceptionParameter(7, value * 50);
            break;
        case 0x110050:
            m_tuner->setReceptionParameter(8, value * 50);
            break;
        case 0x110051:
            m_tuner->setLinkingParameter(1, value);
            break;
        case 0x110052:
            m_tuner->setLinkingParameter(2, value);
            break;
        case 0x110053:
            m_tuner->setLinkingParameter(3, value);
            break;
        case 0x110054:
            m_tuner->setLinkingParameter(4, value);
            break;
        case 0x110055:
            m_tuner->setLinkingParameter(5, value);
            break;
        case 0x110056:
            m_tuner->setLinkingParameter(6, value);
            break;
        case 0x110057:
            m_tuner->setLinkingParameter(7, value);
            break;
        case 0x110058:
        case 0x110059:
        case 0x11005a:
        case 0x11005b:
        case 0x11005c:
        case 0x11005d:
        case 0x11005e:
        case 0x11005f:
        case 0x110060:
            if (!setServiceEnabled(key, value > 0))
                m_result = 4;
            break;
        default:
            trace.warning(sWriteInt, unknownKeyText);
            m_result = 2;
            break;
        }
    } else {
        m_result = 6;
    }
    if (m_result != 0)
        m_stub->responseWriteInt(1, key, m_result);
}
