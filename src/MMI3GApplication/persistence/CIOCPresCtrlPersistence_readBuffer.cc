/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN12CDiagBusDataC1Ei=0x0807dc60 _ZN12CDiagBusDataD1Ev=0x0807d524 _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 memset=0x0804b7cc atexit=0x0804bfac __tcf_0=0x0890daa8 .text.FUN_0890daa8=0x0890daa8 _ZGVZN23CIOCPresCtrlPersistence17processReadBufferERKxiE7request=0x09d03c2c _ZZN23CIOCPresCtrlPersistence17processReadBufferERKxiE7request=0x09d03d24 _ZN11SIOCRequestD1Ev=0x09078d6c */
#include "CIOCPresCtrlDevices.h"

extern "C" void *memset(void *target, int value, unsigned size);
extern const CHBTraceInfo traceReadBuffer __asm__("d_09d03a48");
extern const char textMost[] __asm__("s_096c6a9c");
extern const char textGeneralSettings[] __asm__("s_096c6ab0");
extern const char textCarDimensions[] __asm__("s_096c668c");
extern const char textTelSettings[] __asm__("s_096c6ad8");
extern const char textUnits[] __asm__("s_096c6af4");
extern const char textHystereses[] __asm__("s_096c6b08");
extern const char textSellingCountry[] __asm__("s_096c6b20");
extern const char textLanguages[] __asm__("s_096c6b40");
extern const char textCarMenuOperation[] __asm__("s_096c6b58");
extern const char textRepairShopCode[] __asm__("s_096c6934");
extern const char textHardwareNumber[] __asm__("s_096c6b70");
extern const char textHardwareVersion[] __asm__("s_096c6b88");
extern const char textDtcp[] __asm__("s_096c6ba8");
extern const char textFblockVehicle[] __asm__("s_096c6bbc");
extern const char textVisibleLanguages[] __asm__("s_096c6bd8");
extern const char textWrongKey[] __asm__("s_096c6c04");
extern const char textSend[] __asm__("s_096c69c0");
extern const char textByte[] __asm__("s_096c5974");
extern const char textStartTimer[] __asm__("s_096c5da8");
extern const char textTrue[] __asm__("s_096c5dc0");
extern const char textFalse[] __asm__("s_096c5dc8");
extern const char textBusy[] __asm__("s_096c6c40");

#define TRACE_BYTES(bytes, size) \
    if (trace.isEnabled(8)) { \
        for (unsigned char i = 0; i < size; ++i) \
            trace.info(textByte, i, bytes[i]); \
    }

void CIOCPresCtrlPersistence::processReadBuffer(const long long &key, int queued)
{
    int id = 49;
    CHBTrace trace(&traceReadBuffer);
    static SIOCRequest request;
    int hasDataset = 1;
    unsigned char bytes[5];
    memset(bytes, 0, 5);
    switch (key) {
    case 0x140020:
        trace.info(textMost);
        bytes[4] = 26;
        break;
    case 0x140021:
        trace.info(textGeneralSettings);
        if (int(m_engineeringState == 2 && queued == 0))
            return;
        if (m_engineeringState == 1) {
            CPersistenceData empty;
            m_stub->responseReadBuffer(3, key, empty, 9);
            return;
        }
        m_engineeringState = 2;
        bytes[4] = 10;
        break;
    case 0x140030:
        trace.info(textCarDimensions);
        bytes[4] = 10;
        break;
    case 0x140023:
        trace.info(textTelSettings);
        bytes[4] = 7;
        break;
    case 0x140027:
        trace.info(textUnits);
        bytes[4] = 11;
        break;
    case 0x140029:
        trace.info(textHystereses);
        bytes[4] = 16;
        break;
    case 0x140031:
        trace.info(textSellingCountry);
        bytes[4] = 4;
        break;
    case 0x14002a:
        trace.info(textLanguages);
        bytes[4] = 19;
        break;
    case 0x110012:
        trace.info(textCarMenuOperation);
        id = 64;
        hasDataset = 0;
        break;
    case 0x11000b:
        trace.info(textRepairShopCode);
        id = 15;
        hasDataset = 0;
        break;
    case 0x110010:
        trace.info(textHardwareNumber);
        id = 7;
        hasDataset = 0;
        break;
    case 0x110011:
        trace.info(textHardwareVersion);
        id = 8;
        hasDataset = 0;
        break;
    case 0x140022: {
        trace.info(textDtcp);
        CPersistenceData data;
        for (unsigned char i = 0; i <= 17; ++i)
            data.append('0' + i);
        m_stub->responseReadBuffer(3, key, data, 0);
        return;
    }
    case 0x140026: {
        trace.info(textFblockVehicle);
        bytes[1] = m_fblockData.m_count / 256;
        bytes[2] = m_fblockData.m_count % 256;
        if (132u - m_fblockData.m_count > 40)
            bytes[4] = 40;
        else
            bytes[4] = 132 - m_fblockData.m_count;
        break;
    }
    case 0x14002b:
    case 0x14002f: {
        trace.info(textVisibleLanguages);
        bytes[1] = m_languageData.m_count / 256;
        bytes[2] = m_languageData.m_count % 256;
        if (325u - m_languageData.m_count > 40)
            bytes[4] = 40;
        else
            bytes[4] = 325 - m_languageData.m_count;
        if (key == 0x14002b)
            m_languageRequests |= 2;
        else
            m_languageRequests |= 1;
        break;
    }
    default:
        trace.warning(textWrongKey, key);
        CPersistenceData empty;
        m_stub->responseReadBuffer(3, key, empty, 2);
        finishRequest(queued);
        return;
    }
    if ((!isBusy() || queued) && isConnected()) {
        trace.info(textSend, id);
        m_key = key;
        m_id = id;
        m_operation = READ_BUFFER;
        m_busy = 1;
        CDiagBusData data(5);
        if (hasDataset) {
            bytes[0] = carMenuDataset(key);
            data.stream().write(bytes, 5);
            TRACE_BYTES(bytes, 5);
        }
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
