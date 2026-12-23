/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CHBListIcEC1Ev=0x0835cd10 atexit=0x0804bfac memcpy=0x08049910 memset=0x0804b7cc _ZGVZN29CEngineeringAccessPresCtrlDab17requestReadBufferERKxE6buffer=0x09d0458c _ZZN29CEngineeringAccessPresCtrlDab17requestReadBufferERKxE6buffer=0x09d04598 _ZGVZN29CEngineeringAccessPresCtrlDab17requestReadBufferERKxE4text=0x09d04584 _ZZN29CEngineeringAccessPresCtrlDab17requestReadBufferERKxE4text=0x09d045a8 __tcf_0=0x0892d330 __tcf_1=0x0892c020 _ZN7CHBListIcED1Ev=0x0835cd58 */
#include "CEngineeringAccessPresCtrlDab.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

void hbBufferAppend(CHBList<char> *buffer, const unsigned char &value) __asm__("FUN_09079034");
void hbBufferAppend(CHBList<char> *buffer, const short &value) __asm__("FUN_09078f1c");

extern const CHBTraceInfo readBufferTrace __asm__("d_09d0454c");
extern const CHBString hbNullString __asm__("d_09a6b4c0");
extern const char *const unhandledKeyText __asm__("d_09a50360");
extern const char hexFormat[] __asm__("s_096d5b44");
extern const char typeFormat[] __asm__("s_096d5b48");
extern const char textNo[] __asm__("s_096d5b50");
extern const char textYes[] __asm__("s_096d5b54");
extern const char stringFormat[] __asm__("s_096d5b58");
extern const char versionFormat[] __asm__("s_096d5b5c");
extern const char *const statisticNames[12] __asm__("s_096d5be0");
extern const char typeUnknown[] __asm__("s_096d5c10");
extern const char typeSls[] __asm__("s_096d5c14");
extern const char typeBws[] __asm__("s_096d5c18");
extern const char typeOther[] __asm__("s_096d5c1c");
extern const char labelSeparator[] __asm__("s_096d5c20");
extern const char hexPrefixFormat[] __asm__("s_096d5c24");
extern const char unhandledKey[] __asm__("s_096d5c2c");

void CEngineeringAccessPresCtrlDab::requestReadBuffer(const EngKey &key)
{
    CHBTrace trace(&readBufferTrace);
    static CHBList<char> buffer;
    static CHBString text;
    hbBufferResize(&buffer, 0, 0);
    text.truncate(0);
    m_status = ENG_OK;
    if (m_tuner != 0 && m_engineering != 0) {
        switch (key) {
        case 0x11001e: {
            const CDabEnsemble &ensemble = m_tuner->getEnsemble(m_60);
            hbBufferAppend(&buffer, ensemble.m_label);
            text.format(hexFormat, ensemble.m_frequency);
            hbBufferAppend(&buffer, text);
            text.format(hexFormat, ensemble.m_id);
            hbBufferAppend(&buffer, text);
            text.format(hexFormat, ensemble.m_ecc);
            hbBufferAppend(&buffer, text);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x11001f: {
            const CDabService &service = m_tuner->getService(m_60);
            hbBufferAppend(&buffer, service.m_label);
            text.format(hexFormat, service.m_ensemble);
            hbBufferAppend(&buffer, text);
            text.format(hexFormat, service.m_id);
            hbBufferAppend(&buffer, text);
            text.format(hexFormat, service.m_serviceId);
            hbBufferAppend(&buffer, text);
            int type;
            if (service.m_programmeTypes.count() > 0)
                type = service.m_programmeTypes[0];
            else
                type = 0;
            text.format(typeFormat, type, service.language(0));
            hbBufferAppend(&buffer, text);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x110020: {
            const CDabComponent &component = m_tuner->getComponent(m_60);
            hbBufferAppend(&buffer, component.m_label);
            text.format(hexFormat, component.m_ensemble);
            hbBufferAppend(&buffer, text);
            text.format(hexFormat, component.m_id);
            hbBufferAppend(&buffer, text);
            text.format(hexFormat, component.m_serviceId);
            hbBufferAppend(&buffer, text);
            text.format(hexFormat, component.m_componentId);
            hbBufferAppend(&buffer, text);
            text.format(stringFormat, component.m_primary == 0 ? textNo : textYes);
            hbBufferAppend(&buffer, text);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x110021: {
            const CHBList<CDabEnsemble> &ensembles = m_tuner->getEnsembles(m_60);
            for (int i = 0; i < ensembles.count(); i++) {
                const CDabEnsemble &ensemble = ensembles[i];
                hbBufferAppend(&buffer, ensemble.m_label);
                text.format(hexFormat, ensemble.m_frequency);
                hbBufferAppend(&buffer, text);
                text.format(hexFormat, ensemble.m_id);
                hbBufferAppend(&buffer, text);
                text.format(hexFormat, ensemble.m_ecc);
                hbBufferAppend(&buffer, text);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x110022: {
            const CHBList<CDabService> &services = m_tuner->getServices(m_60);
            for (int i = 0; i < services.count(); i++) {
                const CDabService &service = services[i];
                hbBufferAppend(&buffer, service.m_label);
                text.format(hexFormat, service.m_ensemble);
                hbBufferAppend(&buffer, text);
                text.format(hexFormat, service.m_id);
                hbBufferAppend(&buffer, text);
                text.format(hexFormat, service.m_serviceId);
                hbBufferAppend(&buffer, text);
                int type;
                if (service.m_programmeTypes.count() > 0)
                    type = service.m_programmeTypes[0];
                else
                    type = 0;
                text.format(typeFormat, type, service.language(0));
                hbBufferAppend(&buffer, text);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x110023: {
            const CHBList<CDabComponent> &components = m_tuner->getComponents(m_60);
            for (int i = 0; i < components.count(); i++) {
                const CDabComponent &component = components[i];
                hbBufferAppend(&buffer, component.m_label);
                text.format(hexFormat, component.m_ensemble);
                hbBufferAppend(&buffer, text);
                text.format(hexFormat, component.m_id);
                hbBufferAppend(&buffer, text);
                text.format(hexFormat, component.m_serviceId);
                hbBufferAppend(&buffer, text);
                text.format(hexFormat, component.m_componentId);
                hbBufferAppend(&buffer, text);
                text.format(stringFormat, component.m_primary == 0 ? textNo : textYes);
                hbBufferAppend(&buffer, text);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x110024: {
            const CDabReception &reception = m_engineering->getReception(m_60);
            const CDabReception &background = m_engineering->getBackgroundReception(m_60);
            hbBufferAppend(&buffer, (int)reception.m_frequency);
            text.format(versionFormat, reception.m_version / 10, reception.m_version % 10, reception.m_revision);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (unsigned char)reception.m_quality);
            hbBufferAppend(&buffer, (unsigned char)reception.m_sync);
            hbBufferAppend(&buffer, (unsigned char)reception.m_mute);
            hbBufferAppend(&buffer, (signed char)reception.m_level);
            hbBufferAppend(&buffer, (int)background.m_frequency);
            text.format(versionFormat, background.m_version / 10, background.m_version % 10, background.m_revision);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (unsigned char)background.m_quality);
            hbBufferAppend(&buffer, (unsigned char)background.m_sync);
            hbBufferAppend(&buffer, (unsigned char)background.m_mute);
            hbBufferAppend(&buffer, (signed char)background.m_level);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x110002: {
            const unsigned &frequency = m_tuner->getFrequency(m_60);
            const CDabReception &reception = m_engineering->getReception(m_60);
            hbBufferAppend(&buffer, (int)frequency);
            buffer.append(frequency > 1000000);
            buffer.append(reception.m_sync);
            if (m_engineering->getAntenna(m_60) == 2)
                buffer.append(0);
            else
                buffer.append(1);
            break;
        }
        case 0x11001b: {
            const CHBList<CDabFrequency> &frequencies = m_engineering->getFrequencies(m_60);
            for (int i = 0; i < frequencies.count(); i++) {
                const CDabFrequency &frequency = frequencies[i];
                hbBufferAppend(&buffer, (int)frequency.m_frequency);
                hbBufferAppend(&buffer, frequency.m_label);
                text.format(hexFormat, frequency.m_ensemble);
                hbBufferAppend(&buffer, text);
                text.format(hexFormat, frequency.m_ecc);
                hbBufferAppend(&buffer, text);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x110039: {
            const CHBList<CDabAnnouncement> &announcements = m_engineering->getAnnouncements(m_60);
            for (int i = 0; i < announcements.count(); i++) {
                const CDabAnnouncement &announcement = announcements[i];
                text.format(hexFormat, announcement.m_serviceId);
                hbBufferAppend(&buffer, text);
                hbBufferAppend(&buffer, (short)announcement.m_flags);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x11003a: {
            const CHBList<CDabLink> &links = m_engineering->getLinks(m_60);
            char bits[9];
            bits[8] = 0;
            for (int i = 0; i < links.count(); i++) {
                const CDabLink &link = links[i];
                unsigned char flags = link.m_flags;
                unsigned char mask = 1;
                text.format(hexFormat, link.m_id);
                hbBufferAppend(&buffer, text);
                for (int bit = 7; bit >= 0; bit--) {
                    bits[bit] = (flags & mask) > 0 ? '1' : '0';
                    mask <<= 1;
                }
                text.truncate(0);
                text += bits;
                hbBufferAppend(&buffer, text);
                hbBufferAppend(&buffer, (short)link.m_count);
                text.format(hexFormat, link.m_serviceId);
                hbBufferAppend(&buffer, text);
                hbBufferAppend(&buffer, (int)link.m_frequency);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x110047: {
            const CHBList<CDabDataStatistics> &statistics = m_engineering->getDataStatistics(m_60);
            const char *names[12];
            unsigned values[12][4];
            memcpy(names, statisticNames, sizeof(names));
            memset(values, 0, sizeof(values));
            int i;
            for (i = 0; i < 4 && i < statistics.count(); i++) {
                const CDabDataStatistics &tuner = statistics[i];
                values[0][i] = tuner.m_values[0];
                values[1][i] = tuner.m_values[1];
                values[2][i] = tuner.m_values[2];
                values[3][i] = tuner.m_values[3];
                values[4][i] = tuner.m_values[4];
                values[5][i] = tuner.m_values[5];
                values[6][i] = tuner.m_values[6];
                values[7][i] = tuner.m_values[7];
                values[8][i] = tuner.m_values[8];
                values[9][i] = tuner.m_values[9];
                values[10][i] = tuner.m_values[10];
                values[11][i] = tuner.m_values[11];
            }
            for (i = 0; i < 12; i++) {
                hbBufferAppend(&buffer, names[i]);
                for (int column = 0; column < 4; column++)
                    hbBufferAppend(&buffer, (int)values[i][column]);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x110061: {
            const CHBList<CDabDataService> &services = m_tuner->getDataServices(m_60);
            for (int i = 0; i < services.count(); i++) {
                const CDabDataService &service = services[i];
                hbBufferAppend(&buffer, service.m_label);
                text.format(hexFormat, service.m_id);
                hbBufferAppend(&buffer, text);
                text.format(hexFormat, service.m_serviceId);
                hbBufferAppend(&buffer, text);
                text.format(hexFormat, service.m_componentId);
                hbBufferAppend(&buffer, text);
                switch (service.m_type) {
                case 1:
                    text = typeUnknown;
                    break;
                case 2:
                    text = typeSls;
                    break;
                case 3:
                    text = typeBws;
                    break;
                default:
                    text = typeOther;
                    break;
                }
                hbBufferAppend(&buffer, text);
                if (service.m_text.length() != 0) {
                    CHBStringIterator from = service.m_text.find(CHBString(labelSeparator));
                    text = service.m_text.mid(from);
                    hbBufferAppend(&buffer, text);
                } else {
                    hbBufferAppend(&buffer, hbNullString);
                }
                hbBufferAppend(&buffer, (unsigned char)service.m_state);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x110062: {
            const CHBList<unsigned short> &table = m_engineering->getTable(m_60);
            for (int i = 0; i < table.count(); i++) {
                text.format(hexPrefixFormat, table[i]);
                hbBufferAppend(&buffer, text);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        default:
            trace.warning(unhandledKey, unhandledKeyText);
            m_status = ENG_INVALID_KEY;
            break;
        }
    } else {
        m_status = 6;
    }
    m_listener->responseReadBuffer(1, key, buffer, m_status);
}
