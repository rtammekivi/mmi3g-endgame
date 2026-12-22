/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1ERKS_=0x084442e8 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN12CTriggerListC1Ev=0x0810f770 _ZN12CTriggerListD1Ev=0x08111b6c */
#include "CInfotainmentRecorderPresCtrl.h"

extern const char textReadBuffer[] __asm__("s_096a50e4");
extern const char textOperatingTime[] __asm__("s_096a5118");
extern const char textMileage[] __asm__("s_096a5158");
extern const char textReadBufferError[] __asm__("s_096a5170");
extern const char textWriteDefaults[] __asm__("s_096a5194");
extern const char textReadString[] __asm__("s_096a51cc");
extern const char textReadStringSucceeded[] __asm__("s_096a51e8");
extern const char textReadStringError[] __asm__("s_096a5210");
extern const char textWriteBuffer[] __asm__("s_096a5234");
extern const char textWriteBufferSucceeded[] __asm__("s_096a5250");
extern const char textWriteBufferError[] __asm__("s_096a5274");
extern const char textReadInt[] __asm__("s_096a5298");
extern const char textTemperature[] __asm__("s_096a52c8");
extern const char textVoltage[] __asm__("s_096a52d0");
extern const char textUnknownEvent[] __asm__("s_096a52d8");

void CInfotainmentRecorderPresCtrl::processPersistenceEvent(const CEventMessage *msg)
{
    CHBTrace trace(&traceDsi);
    int result = m_persistence->result();
    switch (msg->m_id) {
    case 0x80000003: {
        int nameSpace = m_persistence->nameSpace();
        long long key = m_persistence->key();
        trace.info(textReadBuffer, nameSpace, key);
        switch (nameSpace) {
        case 3:
            switch (key) {
            case 0x30000b:
                if (m_recorderReady) {
                    CPersistenceData data;
                    m_operatingTimeRead = 1;
                    data = m_persistence->data();
                    int minutes = (unsigned char)data.at(2)
                        + 60 * (((unsigned char)data.at(0) << 8) | (unsigned char)data.at(1));
                    int high = data.at(0);
                    int low = data.at(1);
                    int rest = data.at(2);
                    trace.info(textOperatingTime, minutes, high, low, rest);
                    logOperatingTime(minutes, 0, 0);
                }
                break;
            case 0x400008:
                if (m_recorderReady) {
                    CPersistenceData data;
                    m_serialRead = 1;
                    data = m_persistence->data();
                    int kilometers = ((data.at(3) & 15) << 16) | ((unsigned char)data.at(2) << 8)
                        | (unsigned char)data.at(1);
                    trace.info(textMileage, kilometers);
                    logMileage(kilometers, 0, 0);
                }
                break;
            case 18:
                m_serialRead = 1;
                m_serial = m_persistence->data();
                break;
            }
            break;
        case 4:
            if (key == 0x3003) {
                m_triggersRead = 1;
                if (result == 0) {
                    CPersistenceData data(m_persistence->data());
                    for (int i = 0; i < data.size() && i < TRIGGER_COUNT; i++)
                        m_triggers[i] = data.at(i) != 0;
                } else {
                    trace.info(textReadBufferError);
                    CPersistenceData data;
                    for (int i = 0; i < TRIGGER_COUNT; i++) {
                        char value = m_triggers[i];
                        data.insert(i, 1, &value);
                    }
                    trace.info(textWriteDefaults);
                    m_persistence->request(0x80000002, this);
                    m_persistence->writeData(4, 0x3003, data);
                }
                applyTriggers(m_triggers);
                CTriggerList triggers;
                triggers.insert(0, TRIGGER_COUNT, m_triggers);
                CSPHInfotainmentRecorderStub *stub = this;
                stub->updateTriggers(triggers);
            }
            break;
        }
        if (m_triggersRead && m_serialRead && m_operatingTimeRead && m_mileageRead)
            m_persistence->cancel(0x80000003, this);
        break;
    }
    case 0x80000005:
        trace.info(textReadString);
        if (result == 0) {
            m_ident = m_persistence->string();
            m_identRead = 1;
            m_persistence->cancel(0x80000005, this);
            if (trace.isEnabled(64))
                trace.debug(textReadStringSucceeded, m_ident.text());
        } else {
            trace.info(textReadStringError);
        }
        break;
    case 0x80000002:
        trace.info(textWriteBuffer);
        m_persistence->cancel(0x80000002, this);
        if (result == 0)
            trace.info(textWriteBufferSucceeded);
        else
            trace.info(textWriteBufferError);
        break;
    case 0x80000001: {
        int nameSpace = m_persistence->nameSpace();
        long long key = m_persistence->key();
        trace.info(textReadInt, nameSpace, key);
        if (nameSpace == 3) {
            switch (key) {
            case 0x30000c: {
                int value = m_persistence->intValue() - 100;
                trace.info(textTemperature, value);
                logEnvironment(1, value, 0, 0);
                break;
            }
            case 0x300003: {
                int value = m_persistence->intValue();
                trace.info(textVoltage, value);
                logEnvironment(0, value, 0, 0);
                break;
            }
            }
        }
        break;
    }
    default:
        trace.info(textUnknownEvent);
        break;
    }
}
