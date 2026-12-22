/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 atexit=0x0804bfac __tcf_0=0x0890dac4 .text.FUN_0890dac4=0x0890dac4 _ZGVZN23CIOCPresCtrlPersistence18processWriteBufferERKxRK16CPersistenceDataiE7request=0x09d03c24 _ZZN23CIOCPresCtrlPersistence18processWriteBufferERKxRK16CPersistenceDataiE7request=0x09d03cfc _ZN11SIOCRequestD1Ev=0x09078d6c */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceWriteBuffer __asm__("d_09d03a3c");
extern const char textMost[] __asm__("s_096c65a8");
extern const char textMostSize[] __asm__("s_096c65b8");
extern const char textGeneralSettings[] __asm__("s_096c660c");
extern const char textGeneralSettingsSize[] __asm__("s_096c662c");
extern const char textCarDimensions[] __asm__("s_096c668c");
extern const char textCarDimensionsSize[] __asm__("s_096c66a4");
extern const char textTelSettings[] __asm__("s_096c6708");
extern const char textTelSettingsSize[] __asm__("s_096c6720");
extern const char textUnits[] __asm__("s_096c677c");
extern const char textUnitsSize[] __asm__("s_096c678c");
extern const char textHystereses[] __asm__("s_096c67e0");
extern const char textHysteresesSize[] __asm__("s_096c67f4");
extern const char textSellingCountry[] __asm__("s_096c6854");
extern const char textSellingCountrySize[] __asm__("s_096c686c");
extern const char textLanguages[] __asm__("s_096c68c8");
extern const char textLanguagesSize[] __asm__("s_096c68dc");
extern const char textRepairShopCode[] __asm__("s_096c6934");
extern const char textWrongKey[] __asm__("s_096c6958");
extern const char textByte[] __asm__("s_096c5974");
extern const char textSend[] __asm__("s_096c69c0");
extern const char textStartTimer[] __asm__("s_096c5da8");
extern const char textTrue[] __asm__("s_096c5dc0");
extern const char textFalse[] __asm__("s_096c5dc8");
extern const char textBusy[] __asm__("s_096c69dc");

#define TRACE_BYTES(bytes, size) \
    if (trace.isEnabled(8)) { \
        for (unsigned char i = 0; i < size; ++i) \
            trace.info(textByte, i, bytes[i]); \
    }

void CIOCPresCtrlPersistence::processWriteBuffer(const long long &key, const CPersistenceData &data, const int queued)
{
    CHBTrace trace(&traceWriteBuffer);
    int id = 0x131;
    CDiagBusData message;
    static SIOCRequest request;
    switch (key) {
    case 0x140020:
        trace.info(textMost);
        if (data.size() == 24) {
            unsigned char bytes[31];
            bytes[0] = 0;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
            bytes[4] = 26;
            for (unsigned char i = 0; i < data.size(); ++i)
                bytes[i + 5] = data.at(i);
            unsigned short crc = getCRC16(0xffff, &bytes[5], data.size());
            bytes[29] = crc >> 8;
            bytes[30] = crc;
            message.stream().write(bytes, 31);
            TRACE_BYTES(bytes, 31);
        } else {
            trace.warning(textMostSize, data.size());
            m_stub->responseWriteBuffer(3, key, 7);
            return;
        }
        break;
    case 0x140021:
        trace.info(textGeneralSettings);
        if (int(m_engineeringState == 1 && queued == 0))
            return;
        if (m_engineeringState == 2) {
            m_stub->responseWriteBuffer(3, key, 9);
            return;
        }
        if (data.size() == 8) {
            unsigned char bytes[15];
            bytes[0] = 1;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
            bytes[4] = 10;
            for (unsigned char i = 0; i < data.size(); ++i) {
                bytes[i + 5] = data.at(i);
                if (i <= 5)
                    m_engineeringData[i] = data.at(i);
            }
            m_engineeringState = 1;
            unsigned short crc = getCRC16(0xffff, &bytes[5], data.size());
            bytes[13] = crc >> 8;
            bytes[14] = crc;
            message.stream().write(bytes, 15);
            TRACE_BYTES(bytes, 15);
        } else {
            trace.warning(textGeneralSettingsSize, data.size());
            m_stub->responseWriteBuffer(3, key, 7);
            return;
        }
        break;
    case 0x140030:
        trace.info(textCarDimensions);
        if (data.size() == 8) {
            unsigned char bytes[15];
            bytes[0] = 39;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
            bytes[4] = 10;
            for (unsigned char i = 0; i < data.size(); ++i)
                bytes[i + 5] = data.at(i);
            unsigned short crc = getCRC16(0xffff, &bytes[5], data.size());
            bytes[13] = crc >> 8;
            bytes[14] = crc;
            message.stream().write(bytes, 15);
            TRACE_BYTES(bytes, 15);
        } else {
            trace.warning(textCarDimensionsSize, data.size());
            m_stub->responseWriteBuffer(3, key, 7);
            return;
        }
        break;
    case 0x140023:
        trace.info(textTelSettings);
        if (data.size() == 5) {
            unsigned char bytes[12];
            bytes[0] = 3;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
            bytes[4] = 7;
            for (unsigned char i = 0; i < data.size(); ++i)
                bytes[i + 5] = data.at(i);
            unsigned short crc = getCRC16(0xffff, &bytes[5], data.size());
            bytes[10] = crc >> 8;
            bytes[11] = crc;
            message.stream().write(bytes, 12);
            TRACE_BYTES(bytes, 12);
        } else {
            trace.warning(textTelSettingsSize, data.size());
            m_stub->responseWriteBuffer(3, key, 7);
            return;
        }
        break;
    case 0x140027:
        trace.info(textUnits);
        if (data.size() == 9) {
            unsigned char bytes[16];
            bytes[0] = 33;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
            bytes[4] = 11;
            for (unsigned char i = 0; i < data.size(); ++i)
                bytes[i + 5] = data.at(i);
            unsigned short crc = getCRC16(0xffff, &bytes[5], data.size());
            bytes[14] = crc >> 8;
            bytes[15] = crc;
            message.stream().write(bytes, 16);
            TRACE_BYTES(bytes, 16);
        } else {
            trace.warning(textUnitsSize, data.size());
            m_stub->responseWriteBuffer(3, key, 7);
            return;
        }
        break;
    case 0x140029:
        trace.info(textHystereses);
        if (data.size() == 14) {
            unsigned char bytes[21];
            bytes[0] = 35;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
            bytes[4] = 16;
            for (unsigned char i = 0; i < data.size(); ++i)
                bytes[i + 5] = data.at(i);
            unsigned short crc = getCRC16(0xffff, &bytes[5], data.size());
            bytes[19] = crc >> 8;
            bytes[20] = crc;
            message.stream().write(bytes, 21);
            TRACE_BYTES(bytes, 21);
        } else {
            trace.warning(textHysteresesSize, data.size());
            m_stub->responseWriteBuffer(3, key, 7);
            return;
        }
        break;
    case 0x140031:
        trace.info(textSellingCountry);
        if (data.size() == 2) {
            unsigned char bytes[9];
            bytes[0] = 40;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
            bytes[4] = 4;
            for (unsigned char i = 0; i < data.size(); ++i)
                bytes[i + 5] = data.at(i);
            unsigned short crc = getCRC16(0xffff, &bytes[5], data.size());
            bytes[7] = crc >> 8;
            bytes[8] = crc;
            message.stream().write(bytes, 9);
            TRACE_BYTES(bytes, 9);
        } else {
            trace.warning(textSellingCountrySize, data.size());
            m_stub->responseWriteBuffer(3, key, 7);
            return;
        }
        break;
    case 0x14002a:
        trace.info(textLanguages);
        if (data.size() == 17) {
            unsigned char bytes[24];
            bytes[0] = 36;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
            bytes[4] = 19;
            for (unsigned char i = 0; i < data.size(); ++i)
                bytes[i + 5] = data.at(i);
            unsigned short crc = getCRC16(0xffff, &bytes[5], data.size());
            bytes[22] = crc >> 8;
            bytes[23] = crc;
            message.stream().write(bytes, 24);
            TRACE_BYTES(bytes, 24);
        } else {
            trace.warning(textLanguagesSize, data.size());
            m_stub->responseWriteBuffer(3, key, 7);
            return;
        }
        break;
    case 0x11000b:
        trace.info(textRepairShopCode);
        for (unsigned char i = 0; i < data.size(); ++i) {
            const char &byte = data.at(i);
            message.stream().write(&byte, 1);
        }
        id = 0x10f;
        break;
    default:
        trace.warning(textWrongKey, key);
        m_stub->responseWriteBuffer(3, key, 2);
        finishRequest(queued);
        return;
    }
    if ((!isBusy() || queued) && isConnected()) {
        trace.info(textSend, id);
        m_key = key;
        m_id = id;
        m_data = data;
        m_operation = WRITE_BUFFER;
        m_busy = 1;
        trace.info(textStartTimer);
        startTimer(RESPONSE_TIMER, 60000);
        m_device->access()->setId(id);
        m_device->access()->setData(message);
        m_device->access()->send(0);
    } else {
        if (!m_connected && !m_startup->isConnected())
            startTimer(CONNECT_TIMER, 10000);
        trace.warning(textBusy, m_busy ? textTrue : textFalse, queued ? textTrue : textFalse,
                      m_connected ? textTrue : textFalse, key, id);
        request.m_key = key;
        request.m_id = id;
        request.m_data = data;
        request.m_type = WRITE_REQUEST;
        enqueue(request);
    }
}
