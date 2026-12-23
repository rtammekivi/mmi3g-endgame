/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const char *tracePrefix __asm__("d_09a50354");
extern const char *unknownKeyText __asm__("d_09a50350");
extern const CHBTraceInfo tiSdarsReadInt __asm__("d_09d044f8");
extern const char sReadInt[] __asm__("s_096d555c");
extern const char sUnknownIntKey[] __asm__("s_096d5578");

struct SSdarsStatusPair {
    int m_0;
    int status;
};

struct SSdarsListState {
    int state;
    bool ac;
};

static inline const SSdarsStatusPair &antennaStatusPair(const CSdarsTuner *tuner)
{
    return *(const SSdarsStatusPair *)&tuner->m_144;
}

static inline const SSdarsStatusPair &statusPair154(const CSdarsTuner *tuner)
{
    return *(const SSdarsStatusPair *)&tuner->m_servicesStatus;
}

static inline const SSdarsStatusPair &statusPair164(const CSdarsTuner *tuner)
{
    return *(const SSdarsStatusPair *)&tuner->m_160;
}

static inline const SSdarsListState &channelListState(const CSdarsTuner *tuner)
{
    return *(const SSdarsListState *)&tuner->m_channelListState;
}

void CEngineeringAccessSdars::requestReadInt(const long long &key)
{
    CHBTrace trace(&tiSdarsReadInt);
    trace.info(sReadInt, tracePrefix, key);
    int value = 0;
    m_result = 0;
    if (m_tuner) {
        switch (key) {
        case 0x12000a: {
            CSdarsTuner *tuner = m_tuner;
            m_value = antennaStatusPair(tuner).status;
            value = (unsigned char)tuner->channel().m_number;
            break;
        }
        case 0x12000b: {
            CSdarsTuner *tuner = m_tuner;
            m_value = antennaStatusPair(tuner).status;
            value = (unsigned char)tuner->channel().m_category;
            break;
        }
        case 0x12000f: {
            CSdarsTuner *tuner = m_tuner;
            m_value = antennaStatusPair(tuner).status;
            value = (unsigned char)tuner->channel().m_10;
            break;
        }
        case 0x120011: {
            CSdarsTuner *tuner = m_tuner;
            m_value = statusPair154(tuner).status;
            value = tuner->is118();
            break;
        }
        case 0x12001c: {
            CSdarsTuner *tuner = m_tuner;
            m_value = statusPair164(tuner).status;
            value = channelListState(tuner).ac;
            break;
        }
        default:
            trace.warning(sUnknownIntKey, tracePrefix, unknownKeyText);
            m_result = 2;
            break;
        }
    } else {
        m_result = 6;
    }
    m_stub->responseReadInt(1, key, value, m_result);
}
