/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CIOCPresCtrlDevices.h"

struct SDataSetDefault {
    int m_0;
    unsigned char m_value;
    char m_5;
};

class CDataSetDefaults {
public:
    SDataSetDefault &at(int index) __asm__("FUN_0890f0e8");
};

class CPersistenceDefaults {
public:
    static CPersistenceDefaults *instance() __asm__("FUN_0907a2d4");
    CDataSetDefaults &dataSet(unsigned id) __asm__("FUN_09079504");
};

extern const CHBTraceInfo traceResponseDataSetReadInt __asm__("d_09d03a24");
extern const char sourceFileName[] __asm__("s_096c303c");
extern const char textResponse[] __asm__("s_096c4d54");
extern const char textCrc[] __asm__("s_096c4d64");
extern const char textCarMenu[] __asm__("s_096c4d90");
extern const char textVaueReceived[] __asm__("s_096c4e0c");
extern const char textIdValue[] __asm__("s_096c4e20");
extern const char textWrongCrcDefault[] __asm__("s_096c4e38");
extern const char textMultimedia[] __asm__("s_096c4eac");
extern const char textMultimediaValue[] __asm__("s_096c4ee4");
extern const char textAmiAux[] __asm__("s_096c4f14");
extern const char textValueReceived[] __asm__("s_096c4f3c");
extern const char textSdsSetting[] __asm__("s_096c4f50");
extern const char textWrongCrcValue[] __asm__("s_096c4f7c");
extern const char textTelSettings[] __asm__("s_096c4ffc");
extern const char textValuesReceived[] __asm__("s_096c5028");
extern const char textWrongData[] __asm__("s_096c5048");
extern const char textWrongCrc[] __asm__("s_096c50fc");
extern const char textSendDefault[] __asm__("s_096c5158");
extern const char textUnknownId[] __asm__("s_096c51b8");

void CIOCPresCtrlPersistence::processResponseDataSetReadInt(const unsigned char *data)
{
    CHBTrace trace(&traceResponseDataSetReadInt);
    if (!data)
        hbAssertFailed(5177, sourceFileName);
    switch (data[0]) {
    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
    case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31:
    case 32: case 41: {
        trace.info(textResponse);
        unsigned char value = data[5];
        unsigned short crc = getCRC16(0xffff, &value, 1);
        unsigned short received = data[7] | (data[6] << 8);
        trace.info(textCrc, crc, received);
        if (crc == received) {
            if (data[5] > 31)
                trace.warning(textCarMenu, data[5], data[0]);
            else
                trace.info(textVaueReceived, data[5]);
            char id = data[0];
            m_stub->responseReadInt(3, persistenceKey(id), data[5] & 31, 0);
            if (trace.isEnabled(64))
                trace.debug(textIdValue, persistenceKey(data[0]), data[5]);
        } else {
            trace.warning(textWrongCrcDefault);
            int fallback = CPersistenceDefaults::instance()->dataSet(1).at(0).m_value;
            m_stub->responseReadInt(3, persistenceKey(data[0]), fallback, 0);
        }
        break;
    }
    case 5: {
        trace.info(textMultimedia);
        char value = data[5];
        unsigned short crc = getCRC16(0xffff, (unsigned char *)&value, 1);
        unsigned short received = data[7] | (data[6] << 8);
        trace.info(textCrc, crc, received);
        if (crc == received) {
            trace.info(textVaueReceived, data[5]);
            m_stub->responseReadInt(3, 0x140025, char(value % 4), 0);
            trace.info(textMultimediaValue, value);
        } else {
            trace.warning(textWrongCrcDefault);
            int fallback = CPersistenceDefaults::instance()->dataSet(6).at(0).m_value;
            m_stub->responseReadInt(3, 0x140025, fallback, 0);
        }
        break;
    }
    case 34: {
        trace.info(textAmiAux);
        trace.info(textValueReceived, data[5]);
        m_amiAux[0] = data[5];
        m_amiAux[1] = data[6];
        m_amiAux[2] = data[7];
        unsigned short crc = getCRC16(0xffff, m_amiAux, 3);
        unsigned short received = data[9] | (data[8] << 8);
        trace.info(textCrc, crc, received);
        if (crc != received) {
            trace.warning(textWrongCrcDefault);
            int fallback = CPersistenceDefaults::instance()->dataSet(9).at(0).m_value;
            m_stub->responseReadInt(3, 0x140028, fallback, 0);
        } else {
            m_stub->responseReadInt(3, 0x140028, char((char)m_amiAux[0] % 8), 0);
        }
        break;
    }
    case 38: {
        trace.info(textSdsSetting);
        trace.info(textValueReceived, data[5]);
        char value = data[5];
        unsigned short crc = getCRC16(0xffff, (unsigned char *)&value, 1);
        unsigned short received = data[7] | (data[6] << 8);
        trace.info(textCrc, crc, received);
        if (crc != received) {
            trace.warning(textWrongCrcValue, 0);
            m_stub->responseReadInt(3, 0x140032, 0, 0);
        } else {
            m_stub->responseReadInt(3, 0x140032, value, 0);
        }
        break;
    }
    case 3: {
        trace.info(textTelSettings);
        m_pendingReads[TEL_SETTINGS] = 0;
        unsigned valid = 1;
        if (data[5] <= 12 && data[6] <= 12) {
            trace.info(textValuesReceived, data[5], data[6], data[7]);
            m_telSettings[0] = data[5];
            m_telSettings[1] = data[6];
            m_telSettings[2] = data[7];
            m_telSettings[3] = data[8];
            m_telSettings[4] = data[9];
        } else {
            trace.warning(textWrongData, data[5], 12, data[6], 12);
            valid = 0;
        }
        unsigned short crc = getCRC16(0xffff, m_telSettings, 5);
        unsigned short received = data[11] | (data[10] << 8);
        trace.info(textCrc, crc, received);
        if (crc != received) {
            trace.warning(textWrongCrc);
            valid = 0;
        }
        if (valid) {
            if (m_telRequests[0])
                m_stub->responseReadInt(3, 0x14002c, (char)m_telSettings[0], 0);
            if (m_telRequests[1])
                m_stub->responseReadInt(3, 0x14002d, (char)m_telSettings[1], 0);
            if (m_telRequests[2])
                m_stub->responseReadInt(3, 0x14002e, char((char)m_telSettings[2] % 16), 0);
        } else {
            trace.warning(textSendDefault);
            if (m_telRequests[0]) {
                int fallback = CPersistenceDefaults::instance()->dataSet(5).at(0).m_value;
                m_stub->responseReadInt(3, 0x14002c, fallback, valid);
            }
            if (m_telRequests[1]) {
                int fallback = CPersistenceDefaults::instance()->dataSet(5).at(1).m_value;
                m_stub->responseReadInt(3, 0x14002d, fallback, valid);
            }
            if (m_telRequests[2]) {
                int fallback = CPersistenceDefaults::instance()->dataSet(5).at(2).m_value;
                m_stub->responseReadInt(3, 0x14002e, fallback, valid);
            }
        }
        for (unsigned char i = 0; i <= 2; i++)
            m_telRequests[i] = 0;
        break;
    }
    default:
        trace.warning(textUnknownId, data[0]);
        break;
    }
    finishResponse();
}
