/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const char *unknownKeyText __asm__("d_09a50360");
extern const CHBTraceInfo tiDabReadInt __asm__("d_09d04558");
extern const char sReadInt[] __asm__("s_096d5ac0");

void CEngineeringAccessDab::requestReadInt(const long long &key)
{
    CHBTrace trace(&tiDabReadInt);
    int value = 0;
    m_result = 0;
    if (m_client && m_tuner) {
        switch (key) {
        case 0x110027:
            m_value = m_client->ensembleStatus();
            value = m_client->countryCode();
            break;
        case 0x110028:
            m_value = m_client->ensembleStatus();
            value = m_client->ensembleId();
            break;
        case 0x11002a:
            m_value = m_client->serviceStatus();
            value = m_client->service().mode();
            break;
        case 0x11002c:
            m_value = m_client->frequencyStatus();
            value = m_client->frequency();
            break;
        case 0x110007:
        case 0x110026:
            m_value = m_tuner->v190();
            value = m_tuner->seekState() == 2;
            break;
        case 0x110008:
            m_value = m_client->frequencyStatus();
            value = m_client->frequency() > 1000000;
            break;
        case 0x110009:
            m_value = m_client->frequencyStatus();
            value = m_client->frequency();
            break;
        case 0x110030:
            m_value = m_tuner->v18c();
            value = m_tuner->quality();
            break;
        case 0x110000:
            m_value = m_client->frequencyStatus();
            value = m_client->frequency();
            break;
        case 0x110001: {
            m_value = m_client->frequenciesStatus();
            const CDabFrequencyList &frequencies = m_client->frequencies();
            m_value = m_client->frequencyStatus();
            unsigned frequency = m_client->frequency();
            bool found = false;
            for (int i = 0; i < frequencies.size(); i++) {
                if (frequency == frequencies.at(i)) {
                    value = i;
                    found = true;
                    break;
                }
            }
            if (!found)
                value = 0xff;
            break;
        }
        case 0x110003:
            m_value = m_tuner->v198();
            value = m_tuner->v80();
            break;
        case 0x110004:
            m_value = m_tuner->v19c();
            value = m_tuner->v81();
            break;
        case 0x110005:
            m_value = m_client->frequenciesStatus();
            value = m_client->frequencies().size();
            break;
        case 0x110031:
            m_value = m_client->bandModeStatus();
            switch (m_client->bandMode()) {
            case 2:
                value = 1;
                break;
            case 3:
                value = 2;
                break;
            default:
                value = 0;
                break;
            }
            break;
        case 0x110033:
            m_value = m_tuner->v180();
            value = m_tuner->vc0() != 0;
            break;
        case 0x110034:
            m_value = m_client->linkingStatus();
            value = m_client->linking() != 0;
            break;
        case 0x110035:
            value = 0;
            break;
        case 0x110037:
            m_value = m_tuner->v1ac();
            switch (m_tuner->vc4()) {
            case 3:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            default:
                value = 0;
                break;
            }
            break;
        case 0x110038:
            m_value = m_tuner->v1b0();
            value = m_tuner->vd0() != 0;
            break;
        case 0x11003b:
            m_value = m_tuner->v174();
            value = m_tuner->vc8();
            break;
        case 0x11003c:
            m_value = m_tuner->v174();
            value = m_tuner->vcc();
            break;
        case 0x11003d:
            m_value = m_tuner->v174();
            value = m_tuner->vcd();
            break;
        case 0x11003e:
            m_value = m_tuner->v174();
            value = m_tuner->vce();
            break;
        case 0x11003f:
            m_value = m_tuner->v174();
            value = m_tuner->vcf();
            break;
        case 0x110048:
            m_value = m_tuner->v1c0();
            value = m_tuner->v13c() != 1;
            break;
        case 0x110049:
            m_value = m_tuner->v1a4();
            value = m_tuner->v88();
            break;
        case 0x11004a:
            m_value = m_tuner->v1a4();
            value = m_tuner->v89();
            break;
        case 0x11004b:
            m_value = m_tuner->v1a4();
            value = m_tuner->v8a();
            break;
        case 0x11004c:
            m_value = m_tuner->v1a4();
            value = m_tuner->v8b();
            break;
        case 0x11004d:
            m_value = m_tuner->v1a4();
            value = m_tuner->v8c();
            break;
        case 0x11004e: {
            m_value = m_tuner->v1a4();
            register unsigned short level __asm__("r1") = m_tuner->v8e() / 500;
            value = level;
            break;
        }
        case 0x11004f:
            m_value = m_tuner->v1a4();
            value = m_tuner->v90() / 50;
            break;
        case 0x110050:
            m_value = m_tuner->v1a4();
            value = m_tuner->v92() / 50;
            break;
        case 0x110051:
            m_value = m_tuner->v188();
            value = m_tuner->v94();
            break;
        case 0x110052:
            m_value = m_tuner->v188();
            value = m_tuner->v95();
            break;
        case 0x110053:
            m_value = m_tuner->v188();
            value = m_tuner->v96();
            break;
        case 0x110054:
            m_value = m_tuner->v188();
            value = m_tuner->v97();
            break;
        case 0x110055:
            m_value = m_tuner->v188();
            value = m_tuner->v98();
            break;
        case 0x110056:
            m_value = m_tuner->v188();
            value = m_tuner->v99();
            break;
        case 0x110057:
            m_value = m_tuner->v188();
            value = m_tuner->v9a();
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
            value = serviceEnabled(key);
            break;
        default:
            trace.warning(sReadInt, unknownKeyText);
            m_result = 2;
            break;
        }
    } else {
        m_result = 6;
    }
    m_stub->responseReadInt(1, key, value, m_result);
}
