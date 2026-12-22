/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccessPresCtrlAmFmRadio.h"

extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d04d14");
extern const char sRequestWriteIntWriteInt[] __asm__("s_096e4dc8");

extern const char *sUnhandledKey __asm__("d_09a503fc");

void CEngineeringAccessPresCtrlAmFmRadio::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    m_status = ENG_OK;
    if (mSPHAMFMTunerProxyPtr && mSPHAMFMTunerEngineeringProxyPtr) {
        const EngKey requestedKey = key;
        switch (requestedKey) {
        case 0x10210:
            mSPHAMFMTunerEngineeringProxyPtr->requestSetMode(value - 107);
            break;
        case 0x10513:
            mSPHAMFMTunerEngineeringProxyPtr->requestSetMode(value);
            break;
        case 0x10014:
            mSPHAMFMTunerEngineeringProxyPtr->requestSetDiversity(value == 0 ? 2 : 1);
            break;
        case 0x1001c:
            mSPHAMFMTunerEngineeringProxyPtr->requestSetFrequency(value * 100, 1);
            break;
        case 0x1001d:
            mSPHAMFMTunerEngineeringProxyPtr->requestSetFrequency(value * 100, 2);
            break;
        case 0x1001e:
            mSPHAMFMTunerEngineeringProxyPtr->requestSetFrequency(value * 100, 3);
            break;
        case 0x10805: {
            int factor = frequencyFactor(value, 1);
            if (factor)
                mSPHAMFMTunerProxyPtr->setFrequency(value * factor, 0);
            else
                m_status = 5;
            break;
        }
        case 0x10806:
            if (frequencyFactor(value, 3) == 1)
                mSPHAMFMTunerProxyPtr->setFrequency(value, 0);
            else
                m_status = 5;
            break;
        case 0x10807:
            if (frequencyFactor(value, 4) == 1)
                mSPHAMFMTunerProxyPtr->setFrequency(value, 0);
            else
                m_status = 5;
            break;
        case 0x10702:
            break;
        case 0x10706:
            if (hasBand(1) == 1) {
                if (currentBand() != 1) {
                    mSPHAMFMTunerProxyPtr->selectBand(1);
                    m_pendingKey = requestedKey;
                    m_pendingValue = value;
                } else {
                    m_pendingKey = 0;
                    m_pendingValue = 0;
                    mSPHAMFMTunerProxyPtr->seek(value == 1 ? 1 : 2);
                }
            } else {
                m_status = 5;
            }
            break;
        case 0x10707:
            if (hasBand(3) == 1) {
                if (currentBand() != 3) {
                    mSPHAMFMTunerProxyPtr->selectBand(3);
                    m_pendingKey = requestedKey;
                    m_pendingValue = value;
                } else {
                    m_pendingKey = 0;
                    m_pendingValue = 0;
                    mSPHAMFMTunerProxyPtr->seek(value == 1 ? 1 : 2);
                }
            } else {
                m_status = 5;
            }
            break;
        case 0x10708:
            if (hasBand(4) == 1) {
                if (currentBand() != 4) {
                    mSPHAMFMTunerProxyPtr->selectBand(4);
                    m_pendingKey = requestedKey;
                    m_pendingValue = value;
                } else {
                    m_pendingKey = 0;
                    m_pendingValue = 0;
                    mSPHAMFMTunerProxyPtr->seek(value == 1 ? 1 : 2);
                }
            } else {
                m_status = 5;
            }
            break;
        case 0x10900:
            m_frequency = value * 100;
            mSPHAMFMTunerProxyPtr->requestStationType(m_frequency, 1, 0);
            break;
        case 0x10901:
            if (value > 0) {
                int type = 0;
                switch (value) {
                case 0:
                    type = 0;
                    break;
                case 1:
                    type = 1;
                    break;
                case 2:
                    type = 2;
                    break;
                case 3:
                    type = 4;
                    break;
                case 4:
                    type = 8;
                    break;
                case 5:
                    type = 16;
                    break;
                case 6:
                    type = 32;
                    break;
                case 7:
                    type = 64;
                    break;
                case 8:
                    type = 128;
                    break;
                default:
                    type = 0;
                    break;
                }
                mSPHAMFMTunerProxyPtr->requestStationType(m_frequency, type, 0);
            }
            break;
        case 0x10903:
            if (value > 0)
                mSPHAMFMTunerProxyPtr->requestStation((unsigned)value);
            break;
        case 0x10908:
            m_stationSlot = value;
            break;
        case 0x10907: {
            int id = value;
            if (id > 4)
                id = 7;
            switch (m_stationSlot) {
            case 1:
                m_station.m_ids[0] = id;
                break;
            case 2:
                m_station.m_ids[1] = id;
                break;
            case 3:
                m_station.m_ids[2] = id;
                break;
            case 4:
                m_station.m_ids[3] = id;
                break;
            }
            mSPHAMFMTunerEngineeringProxyPtr->requestSelectStation(m_station);
            break;
        }
        case 0x11028:
            mSPHAMFMTunerEngineeringProxyPtr->requestSetLinking(value > 0);
            break;
        case 0x1102a:
            mSPHAMFMTunerEngineeringProxyPtr->requestSetHdRadio(value > 0);
            break;
        default:
            trace.warning(sRequestWriteIntWriteInt, sUnhandledKey);
            m_status = ENG_INVALID_KEY;
            break;
        }
    } else {
        m_status = 6;
    }
    if (m_status != ENG_OK)
        m_listener->responseWriteInt(1, key, m_status);
}
