/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 atexit=0x0804bfac __tcf_0=0x0890d290 .text.FUN_0890d290=0x0890d290 _ZGVZN23CIOCPresCtrlPersistence14processReadIntERKxiE7request=0x09d03c34 _ZZN23CIOCPresCtrlPersistence14processReadIntERKxiE7request=0x09d03d4c _ZN11SIOCRequestD1Ev=0x09078d6c */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceReadInt __asm__("d_09d03b74");
extern const char textCountryVariant[] __asm__("s_096c6d48");
extern const char textSteeringWheel[] __asm__("s_096c6d90");
extern const char textConfigurationLine[] __asm__("s_096c6db4");
extern const char textModelLine[] __asm__("s_096c6dd4");
extern const char textVehicleDerivat[] __asm__("s_096c6df4");
extern const char textDisplayCount[] __asm__("s_096c6e10");
extern const char textMicrophone[] __asm__("s_096c6e34");
extern const char textDeviceList[] __asm__("s_096c6e58");
extern const char textExtDeviceList[] __asm__("s_096c6e70");
extern const char textFunctionList[] __asm__("s_096c6e8c");
extern const char textProtocolSwitch[] __asm__("s_096c6ea4");
extern const char textCarMenu[] __asm__("s_096c59e0");
extern const char textByte[] __asm__("s_096c5974");
extern const char textImportMultimedia[] __asm__("s_096c5a00");
extern const char textAmiAux[] __asm__("s_096c5a24");
extern const char textSdsSetting[] __asm__("s_096c5a3c");
extern const char textTelSettings[] __asm__("s_096c6ec0");
extern const char textWrongCase[] __asm__("s_096c6ee0");
extern const char textCountDown[] __asm__("s_096c5bf8");
extern const char textHardwareIndex[] __asm__("s_096c5c94");
extern const char textUnexpectedResets[] __asm__("s_096c5cb0");
extern const char textSystemReset[] __asm__("s_096c5ccc");
extern const char textLastOn[] __asm__("s_096c5cec");
extern const char textBemTimer[] __asm__("s_096c5d04");
extern const char textMultimediaLock[] __asm__("s_096c6f1c");
extern const char textWatchdog[] __asm__("s_096c6f38");
extern const char textRegionCode[] __asm__("s_096c6f4c");
extern const char textProductionMode[] __asm__("s_096c6f8c");
extern const char textInternalModules[] __asm__("s_096c6fa4");
extern const char textWrongKey[] __asm__("s_096c6fe4");
extern const char textSend[] __asm__("s_096c69c0");
extern const char textStartTimer[] __asm__("s_096c5da8");
extern const char textTrue[] __asm__("s_096c5dc0");
extern const char textFalse[] __asm__("s_096c5dc8");
extern const char textBusy[] __asm__("s_096c7024");

#define TRACE_BYTES(bytes, size) \
    if (trace.isEnabled(8)) { \
        for (unsigned char i = 0; i < size; ++i) \
            trace.info(textByte, i, bytes[i]); \
    }

void CIOCPresCtrlPersistence::processReadInt(const long long &key, const int queued)
{
    CHBTrace trace(&traceReadInt);
    static SIOCRequest request;
    CDiagBusData data;
    int id;
    int index = -1;
    switch (key) {
    case 0x100000:
        trace.warning(textCountryVariant);
        id = 20;
        break;
    case 0x100002:
        trace.info(textSteeringWheel);
        id = 21;
        break;
    case 0x100004:
        trace.info(textConfigurationLine);
        id = 23;
        break;
    case 0x100006:
        trace.info(textModelLine);
        id = 24;
        break;
    case 0x100008:
        trace.info(textVehicleDerivat);
        id = 22;
        break;
    case 0x100060:
        trace.info(textDisplayCount);
        id = 29;
        break;
    case 0x100062:
        trace.info(textMicrophone);
        id = 30;
        break;
    case 0x100010 ... 0x100028:
    case 0x10002b:
    case 0x10002f:
        trace.info(textDeviceList);
        id = 25;
        index = DEVICE_LIST;
        requestDeviceList(key);
        break;
    case 0x100030 ... 0x100036:
        trace.info(textExtDeviceList);
        id = 26;
        index = EXT_DEVICE_LIST;
        requestExtDeviceList(key);
        break;
    case 0x100040 ... 0x100044:
    case 0x100046:
        trace.info(textFunctionList);
        id = 27;
        index = FUNCTION_LIST;
        requestFunctionList(key);
        break;
    case 0x100050 ... 0x10005e:
        trace.info(textProtocolSwitch);
        id = 28;
        index = PROTOCOL_SWITCH;
        requestProtocolSwitch(key);
        break;
    case 0x140000 ... 0x14001a: {
        trace.info(textCarMenu);
        unsigned char bytes[5];
        bytes[0] = carMenuDataset(key);
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        bytes[4] = 3;
        data.stream().write(bytes, 5);
        TRACE_BYTES(bytes, 5);
        id = 49;
        break;
    }
    case 0x140025: {
        trace.info(textImportMultimedia);
        unsigned char bytes[5];
        bytes[0] = 5;
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        bytes[4] = 3;
        data.stream().write(bytes, 5);
        TRACE_BYTES(bytes, 5);
        id = 49;
        break;
    }
    case 0x140028: {
        trace.info(textAmiAux);
        unsigned char bytes[5];
        bytes[0] = 34;
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        bytes[4] = 5;
        data.stream().write(bytes, 5);
        TRACE_BYTES(bytes, 5);
        id = 49;
        break;
    }
    case 0x140032: {
        trace.info(textSdsSetting);
        unsigned char bytes[5];
        bytes[0] = 38;
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        bytes[4] = 3;
        data.stream().write(bytes, 5);
        TRACE_BYTES(bytes, 5);
        id = 49;
        break;
    }
    case 0x14002c ... 0x14002e: {
        trace.info(textTelSettings);
        index = TEL_SETTINGS;
        switch (key) {
        case 0x14002c:
            m_telRequests[0] = 1;
            break;
        case 0x14002d:
            m_telRequests[1] = 1;
            break;
        case 0x14002e:
            m_telRequests[2] = 1;
            break;
        default:
            trace.warning(textWrongCase);
            break;
        }
        unsigned char bytes[5];
        bytes[0] = 3;
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        bytes[4] = 7;
        data.stream().write(bytes, 5);
        TRACE_BYTES(bytes, 5);
        id = 49;
        break;
    }
    case 0x140033 ... 0x140038:
        if (m_engineeringState == 2)
            return;
        if (m_engineeringState == 1) {
            m_stub->responseReadInt(3, key, -1, 9);
            return;
        }
        requestReadBuffer(0x140021);
        return;
    case 0x120000:
        trace.info(textCountDown);
        id = 33;
        break;
    case 0x120002:
        trace.info(textHardwareIndex);
        id = 35;
        break;
    case 0x120003:
        trace.info(textUnexpectedResets);
        id = 36;
        break;
    case 0x130000:
        trace.info(textSystemReset);
        id = 46;
        break;
    case 0x130001:
        trace.info(textLastOn);
        id = 47;
        break;
    case 0x130002:
        trace.info(textBemTimer);
        id = 48;
        break;
    case 0x11000d:
        trace.info(textMultimediaLock);
        id = 59;
        break;
    case 0x11000e:
        trace.info(textWatchdog);
        id = 56;
        break;
    case 0x11000f:
        trace.warning(textRegionCode);
        id = 57;
        break;
    case 0x110013:
        trace.info(textProductionMode);
        id = 60;
        break;
    case 0x110001:
        trace.info(textInternalModules);
        id = 31;
        break;
    default:
        trace.warning(textWrongKey, key);
        m_stub->responseReadInt(3, key, 0x7fffffff, 2);
        finishRequest(queued);
        return;
    }
    if (index == -1 || !pendingRead(index) || queued) {
        if (index != -1)
            m_pendingReads[index] = 1;
        if ((!isBusy() || queued) && isConnected()) {
            trace.info(textSend, id);
            m_key = key;
            m_id = id;
            m_operation = READ_INT;
            m_busy = 1;
            trace.info(textStartTimer);
            startTimer(RESPONSE_TIMER, 60000);
            m_device->access()->setId(id);
            m_device->access()->setData(data);
            m_device->access()->send(1);
        } else {
            if (!m_connected && !m_startup->isConnected())
                startTimer(CONNECT_TIMER, 10000);
            trace.warning(textBusy, m_busy ? textTrue : textFalse, queued ? textTrue : textFalse,
                          m_connected ? textTrue : textFalse, key, id);
            request.m_key = key;
            request.m_id = id;
            request.m_type = READ_REQUEST;
            enqueue(request);
        }
    }
}
