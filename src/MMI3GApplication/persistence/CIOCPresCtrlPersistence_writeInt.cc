/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 _ZN16CPersistenceDataC1Ei=0x08386b84 _ZN16CPersistenceDataD1Ev=0x0835cd58 atexit=0x0804bfac __tcf_0=0x0890c334 .text.FUN_0890c334=0x0890c334 _ZGVZN23CIOCPresCtrlPersistence15processWriteIntERKxRKiiE7request=0x09d03c3c _ZZN23CIOCPresCtrlPersistence15processWriteIntERKxRKiiE7request=0x09d03cd4 _ZN11SIOCRequestD1Ev=0x09078d6c */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceWriteInt __asm__("d_09d03b80");
extern const char textWrite[] __asm__("s_096c5840");
extern const char textByte[] __asm__("s_096c5974");
extern const char textCountryVariant[] __asm__("s_096c57ec");
extern const char textSteeringWheel[] __asm__("s_096c584c");
extern const char textConfigurationLine[] __asm__("s_096c5874");
extern const char textModelLine[] __asm__("s_096c5898");
extern const char textVehicleDerivat[] __asm__("s_096c58bc");
extern const char textDisplayCount[] __asm__("s_096c58e0");
extern const char textMicrophone[] __asm__("s_096c5908");
extern const char textDeviceList[] __asm__("s_096c5930");
extern const char textExtDeviceList[] __asm__("s_096c5988");
extern const char textFunctionList[] __asm__("s_096c59a4");
extern const char textProtocolSwitch[] __asm__("s_096c59c0");
extern const char textCarMenu[] __asm__("s_096c59e0");
extern const char textImportMultimedia[] __asm__("s_096c5a00");
extern const char textAmiAux[] __asm__("s_096c5a24");
extern const char textSdsSetting[] __asm__("s_096c5a3c");
extern const char textDelayReference[] __asm__("s_096c5a58");
extern const char textWrongDelay[] __asm__("s_096c5a84");
extern const char textMicrophoneSensibility[] __asm__("s_096c5b14");
extern const char textWrongSensibility[] __asm__("s_096c5b3c");
extern const char textTelSettings[] __asm__("s_096c5bcc");
extern const char textVectorSize[] __asm__("s_096c5be4");
extern const char textCountDown[] __asm__("s_096c5bf8");
extern const char textRegionCode[] __asm__("s_096c5c1c");
extern const char textProductionMode[] __asm__("s_096c5c70");
extern const char textDecimal[] __asm__("s_096c5cac");
extern const char textHardwareIndex[] __asm__("s_096c5c94");
extern const char textUnexpectedResets[] __asm__("s_096c5cb0");
extern const char textSystemReset[] __asm__("s_096c5ccc");
extern const char textLastOn[] __asm__("s_096c5cec");
extern const char textBemTimer[] __asm__("s_096c5d04");
extern const char textMultimediaLock[] __asm__("s_096c5d1c");
extern const char mediaRecorderName[] __asm__("s_096c4cac");
extern const char textWatchdog[] __asm__("s_096c5d40");
extern const char textWrongKey[] __asm__("s_096c5d58");
extern const char textReady[] __asm__("s_096c5d9c");
extern const char textStartTimer[] __asm__("s_096c5da8");
extern const char textTrue[] __asm__("s_096c5dc0");
extern const char textFalse[] __asm__("s_096c5dc8");
extern const char textBusy[] __asm__("s_096c5dd0");

#define TRACE_BYTES(bytes, size) \
    if (trace.isEnabled(8)) { \
        for (unsigned char i = 0; i < size; ++i) \
            trace.info(textByte, i, bytes[i]); \
    }

void CIOCPresCtrlPersistence::processWriteInt(const long long &key, const int &value, const int queued)
{
    CHBTrace trace(&traceWriteInt);
    static SIOCRequest request;
    CDiagBusData data;
    int id;
    switch (key) {
    case 0x110001: {
        char modules = value;
        data.stream().write(&modules, 1);
        id = 0x11f;
        break;
    }
    case 0x100000:
        trace.info(textCountryVariant, value);
        m_countryVariant = value;
        data.stream().write(&m_countryVariant, 1);
        trace.info(textWrite, m_countryVariant);
        id = 0x114;
        break;
    case 0x100002:
        trace.info(textSteeringWheel, value);
        m_steeringWheel = value;
        data.stream().write(&m_steeringWheel, 1);
        trace.info(textWrite, m_steeringWheel);
        id = 0x115;
        break;
    case 0x100004:
        trace.info(textConfigurationLine, value);
        m_configurationLine = value;
        data.stream().write(&m_configurationLine, 1);
        trace.info(textWrite, m_configurationLine);
        id = 0x117;
        break;
    case 0x100006:
        trace.info(textModelLine, value);
        m_modelLine = value;
        data.stream().write(&m_modelLine, 1);
        trace.info(textWrite, m_modelLine);
        id = 0x118;
        break;
    case 0x100008:
        trace.info(textVehicleDerivat, value);
        m_vehicleDerivat = value;
        data.stream().write(&m_vehicleDerivat, 1);
        trace.info(textWrite, m_vehicleDerivat);
        id = 0x116;
        break;
    case 0x100060:
        trace.info(textDisplayCount, value);
        m_displayCount = value;
        data.stream().write(&m_displayCount, 1);
        trace.info(textWrite, m_displayCount);
        id = 0x11d;
        break;
    case 0x100062:
        trace.info(textMicrophone, value);
        m_microphone = value;
        data.stream().write(&m_microphone, 1);
        trace.info(textWrite, m_microphone);
        id = 0x11e;
        break;
    case 0x100010 ... 0x100028:
    case 0x10002b:
    case 0x10002f: {
        trace.info(textDeviceList, (unsigned char)value, m_deviceListMask[BUILD_IN]);
        updateDeviceList(key, value);
        unsigned char bytes[4];
        bytes[3] = m_deviceListMask[BUILD_IN] >> 24;
        bytes[2] = m_deviceListMask[BUILD_IN] >> 16;
        bytes[1] = m_deviceListMask[BUILD_IN] >> 8;
        bytes[0] = m_deviceListMask[BUILD_IN];
        data.stream().write(bytes, 4);
        TRACE_BYTES(bytes, 4);
        id = 0x119;
        break;
    }
    case 0x100030 ... 0x100036:
        trace.info(textExtDeviceList, value);
        updateExtDeviceList(key, value);
        data.stream().write(&m_extDeviceListMask[BUILD_IN], 1);
        trace.info(textWrite, m_extDeviceListMask[BUILD_IN]);
        id = 0x11a;
        break;
    case 0x100040 ... 0x100044:
    case 0x100046:
        trace.info(textFunctionList, value);
        updateFunctionList(key, value);
        data.stream().write(&m_functionListMask[BUILD_IN], 1);
        trace.info(textWrite, m_functionListMask[BUILD_IN]);
        id = 0x11b;
        break;
    case 0x100050 ... 0x10005e: {
        trace.info(textProtocolSwitch, value);
        updateProtocolSwitch(key, value);
        unsigned char bytes[2];
        bytes[1] = m_protocolSwitchMask[BUILD_IN] >> 8;
        bytes[0] = m_protocolSwitchMask[BUILD_IN];
        data.stream().write(bytes, 2);
        TRACE_BYTES(bytes, 2);
        id = 0x11c;
        break;
    }
    case 0x140000 ... 0x14001a: {
        trace.info(textCarMenu);
        unsigned char bytes[8];
        bytes[0] = carMenuDataset(key);
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        bytes[4] = 3;
        bytes[5] = value;
        unsigned short crc = getCRC16(0xffff, &bytes[5], 1);
        bytes[6] = crc >> 8;
        bytes[7] = crc;
        data.stream().write(bytes, 8);
        TRACE_BYTES(bytes, 8);
        id = 0x131;
        break;
    }
    case 0x140025: {
        trace.info(textImportMultimedia);
        unsigned char bytes[8];
        bytes[0] = 5;
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        bytes[4] = 3;
        bytes[5] = value;
        unsigned short crc = getCRC16(0xffff, &bytes[5], 1);
        bytes[6] = crc >> 8;
        bytes[7] = crc;
        data.stream().write(bytes, 8);
        TRACE_BYTES(bytes, 8);
        id = 0x131;
        break;
    }
    case 0x140028: {
        trace.info(textAmiAux);
        unsigned char bytes[10];
        bytes[0] = 34;
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        bytes[4] = 5;
        m_amiAux[0] = value;
        bytes[5] = m_amiAux[0];
        bytes[6] = m_amiAux[1];
        bytes[7] = m_amiAux[2];
        unsigned short crc = getCRC16(0xffff, m_amiAux, 3);
        bytes[8] = crc >> 8;
        bytes[9] = crc;
        data.stream().write(bytes, 10);
        TRACE_BYTES(bytes, 10);
        id = 0x131;
        break;
    }
    case 0x140032: {
        trace.info(textSdsSetting);
        unsigned char bytes[8];
        bytes[0] = 38;
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        bytes[4] = 3;
        bytes[5] = value;
        unsigned short crc = getCRC16(0xffff, &bytes[5], 1);
        bytes[6] = crc >> 8;
        bytes[7] = crc;
        data.stream().write(bytes, 8);
        TRACE_BYTES(bytes, 8);
        id = 0x131;
        break;
    }
    case 0x14002c:
        if (unsigned(value) <= 12) {
            trace.info(textDelayReference);
            unsigned char bytes[12];
            bytes[0] = 3;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
            bytes[4] = 7;
            m_telSettings[0] = value;
            bytes[5] = m_telSettings[0];
            bytes[6] = m_telSettings[1];
            bytes[7] = m_telSettings[2];
            bytes[8] = m_telSettings[3];
            bytes[9] = m_telSettings[4];
            unsigned short crc = getCRC16(0xffff, m_telSettings, 5);
            bytes[10] = crc >> 8;
            bytes[11] = crc;
            data.stream().write(bytes, 12);
            TRACE_BYTES(bytes, 12);
            id = 0x131;
            break;
        } else {
            trace.warning(textWrongDelay, 12, value);
            return;
        }
    case 0x14002d:
        if (unsigned(value) <= 12) {
            trace.info(textMicrophoneSensibility);
            unsigned char bytes[12];
            bytes[0] = 3;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
            bytes[4] = 7;
            bytes[5] = m_telSettings[0];
            m_telSettings[1] = value;
            bytes[6] = m_telSettings[1];
            bytes[7] = m_telSettings[2];
            bytes[8] = m_telSettings[3];
            bytes[9] = m_telSettings[4];
            unsigned short crc = getCRC16(0xffff, m_telSettings, 5);
            bytes[10] = crc >> 8;
            bytes[11] = crc;
            data.stream().write(bytes, 12);
            TRACE_BYTES(bytes, 12);
            id = 0x131;
            break;
        } else {
            trace.warning(textWrongSensibility, 12, value);
            return;
        }
    case 0x14002e: {
        trace.info(textTelSettings);
        unsigned char bytes[12];
        bytes[0] = 3;
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        bytes[4] = 7;
        bytes[5] = m_telSettings[0];
        bytes[6] = m_telSettings[1];
        m_telSettings[2] = value;
        bytes[7] = m_telSettings[2];
        bytes[8] = m_telSettings[3];
        bytes[9] = m_telSettings[4];
        unsigned short crc = getCRC16(0xffff, m_telSettings, 5);
        bytes[10] = crc >> 8;
        bytes[11] = crc;
        data.stream().write(bytes, 12);
        TRACE_BYTES(bytes, 12);
        id = 0x131;
        break;
    }
    case 0x140033 ... 0x140038: {
        if (m_engineeringState == 1 || m_engineeringState == 2) {
            m_stub->responseWriteInt(3, key, 9);
            return;
        }
        CPersistenceData vector(8);
        vector.resize(8, 0);
        for (unsigned char i = 0; i < 6; ++i)
            vector.at(i) = m_engineeringData[i];
        vector.at(6) = m_engineeringCount >> 8;
        vector.at(7) = m_engineeringCount;
        switch (key) {
        case 0x140033:
            m_engineeringData[0] = vector.at(0) = value;
            break;
        case 0x140034:
            m_engineeringData[1] = vector.at(1) = value;
            break;
        case 0x140035:
            m_engineeringData[2] = vector.at(2) = value;
            break;
        case 0x140036:
            m_engineeringData[3] = vector.at(3) = value;
            break;
        case 0x140037:
            m_engineeringData[4] = vector.at(4) = value;
            break;
        case 0x140038:
            m_engineeringData[5] = vector.at(5) = value;
            break;
        }
        trace.info(textVectorSize, vector.size());
        requestWriteBuffer(0x140021, vector);
        return;
    }
    case 0x120000: {
        trace.info(textCountDown);
        unsigned char bytes[2];
        bytes[1] = value >> 8;
        bytes[0] = value;
        data.stream().write(bytes, 2);
        TRACE_BYTES(bytes, 2);
        id = 0x121;
        break;
    }
    case 0x11000f: {
        signed char region = value;
        trace.warning(textRegionCode, value, region);
        data.stream().write(&region, 1);
        id = 0x139;
        break;
    }
    case 0x110013: {
        signed char mode = value;
        trace.info(textProductionMode, value, mode);
        data.stream().write(&mode, 1);
        id = 0x13c;
        break;
    }
    case 0x120002: {
        trace.info(textHardwareIndex);
        char index = value;
        data.stream().write(&index, 1);
        trace.info(textDecimal, index);
        id = 0x123;
        break;
    }
    case 0x120003: {
        trace.info(textUnexpectedResets);
        char resets = value;
        data.stream().write(&resets, 1);
        trace.info(textDecimal, resets);
        id = 0x124;
        break;
    }
    case 0x130000: {
        trace.info(textSystemReset);
        char flag = value;
        data.stream().write(&flag, 1);
        trace.info(textDecimal, flag);
        id = 0x12e;
        break;
    }
    case 0x130001: {
        trace.info(textLastOn);
        char flag = value;
        data.stream().write(&flag, 1);
        trace.info(textDecimal, flag);
        id = 0x12f;
        break;
    }
    case 0x130002: {
        trace.info(textBemTimer);
        unsigned char bytes[4];
        bytes[3] = value >> 24;
        bytes[2] = value >> 16;
        bytes[1] = value >> 8;
        bytes[0] = value;
        data.stream().write(bytes, 4);
        TRACE_BYTES(bytes, 4);
        id = 0x130;
        break;
    }
    case 0x11000d: {
        trace.info(textMultimediaLock, value);
        unsigned char bytes[2];
        bytes[0] = 0;
        bytes[1] = value & 3;
        data.stream().write(bytes, 2);
        if (m_mediaRecorder == 0)
            m_mediaRecorder = CMediaRecorderPresCtrl::attach(mediaRecorderName);
        if (m_mediaRecorder != 0)
            m_mediaRecorder->requestImportLock(bytes[1]);
        id = 0x13b;
        break;
    }
    case 0x11000e: {
        trace.info(textWatchdog, value);
        char watchdog = value;
        data.stream().write(&watchdog, 1);
        trace.info(textWrite, watchdog);
        id = 0x138;
        break;
    }
    default:
        trace.warning(textWrongKey, key);
        m_stub->responseWriteInt(3, key, 2);
        finishRequest(queued);
        return;
    }
    if ((!isBusy() || queued) && isConnected()) {
        trace.info(textReady);
        m_key = key;
        m_id = id;
        m_value = value;
        m_operation = WRITE_VALUE;
        m_busy = 1;
        trace.info(textStartTimer);
        startTimer(RESPONSE_TIMER, 60000);
        m_device->access()->setId(id);
        m_device->access()->setData(data);
        m_device->access()->send(0);
    } else {
        if (!m_connected && !m_startup->isConnected())
            startTimer(CONNECT_TIMER, 10000);
        trace.warning(textBusy, m_busy ? textTrue : textFalse, queued ? textTrue : textFalse,
                      m_connected ? textTrue : textFalse, key, id);
        request.m_key = key;
        request.m_id = id;
        request.m_value = value;
        request.m_type = WRITE_REQUEST;
        enqueue(request);
    }
}
