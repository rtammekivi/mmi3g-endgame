/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 atexit=0x0804bfac __tcf_0=0x0892b5f0 _ZGVZN23CEngineeringAccessSdars17requestReadBufferERKxE6buffer=0x09d04518 _ZZN23CEngineeringAccessSdars17requestReadBufferERKxE6buffer=0x09d04524 */
#include "CEngineeringAccess.h"

extern const char *tracePrefix __asm__("d_09a50354");
extern const char *unknownKeyText __asm__("d_09a50350");
extern const CHBTraceInfo tiSdarsReadBuffer __asm__("d_09d044ec");
extern const char sReadBuffer[] __asm__("s_096d56d0");
extern const char sNo[] __asm__("s_096d56f0");
extern const char sYes[] __asm__("s_096d56f4");
extern const char sUnknown[] __asm__("s_096d56f8");
extern const char sUnknownKey[] __asm__("s_096d56fc");

void CEngineeringAccessSdars::requestReadBuffer(const long long &key)
{
    CHBTrace trace(&tiSdarsReadBuffer);
    trace.info(sReadBuffer, tracePrefix, key);
    static CPersistenceData buffer;
    buffer.resize(0, 0);
    m_result = 0;
    if (m_tuner && m_presets) {
        switch (key) {
        case 0x120004: {
            CSdarsTuner *tuner = m_tuner;
            m_value = tuner->m_servicesStatus;
            const CSdarsServiceList &services = tuner->services();
            for (int i = 0; i < services.size(); i++) {
                const SSdarsService &service = services.at(i);
                buffer.appendByte(service.m_number);
                buffer.appendString(service.m_name);
            }
            buffer.terminate();
            break;
        }
        case 0x120005: {
            CSdarsTuner *tuner = m_tuner;
            m_value = tuner->m_channelsStatus;
            const CSdarsChannelList &channels = tuner->channels();
            for (int i = 0; i < channels.size(); i++) {
                const SSdarsChannel &channel = channels.at(i);
                buffer.appendByte(channel.m_number);
                buffer.appendByte(channel.m_category);
                buffer.appendString(channel.m_name);
                buffer.appendText(channel.m_subscribed == 1 ? sNo : channel.m_subscribed == 2 ? sYes : sUnknown);
                buffer.appendByte(channel.m_10);
            }
            buffer.terminate();
            break;
        }
        case 0x120009: {
            CSdarsTuner *tuner = m_tuner;
            m_value = tuner->m_antennaStatus;
            const SSdarsChannel &channel = tuner->channel();
            buffer.appendByte(channel.m_number);
            buffer.appendByte(channel.m_category);
            buffer.appendString(channel.m_name);
            buffer.appendText(channel.m_subscribed == 1 ? sNo : channel.m_subscribed == 2 ? sYes : sUnknown);
            buffer.appendByte(channel.m_10);
            buffer.terminate();
            break;
        }
        case 0x12001e: {
            CSdarsPresets *favourites = m_presets;
            m_value = favourites->m_status;
            const CSdarsPresetList &presets = favourites->presets();
            for (int i = 0; i < presets.size(); i++) {
                const SSdarsPreset &preset = presets.at(i);
                buffer.appendByte(preset.m_number);
                buffer.appendByte(preset.m_band);
                buffer.appendByte(preset.m_channel);
                buffer.appendByte(preset.m_category);
                buffer.appendByte(preset.m_4);
                buffer.appendString(preset.m_name);
            }
            buffer.terminate();
            break;
        }
        default:
            trace.warning(sUnknownKey, tracePrefix, unknownKeyText);
            m_result = 2;
            break;
        }
    } else {
        m_result = 6;
    }
    m_stub->responseReadBuffer(1, key, buffer, m_result);
}
