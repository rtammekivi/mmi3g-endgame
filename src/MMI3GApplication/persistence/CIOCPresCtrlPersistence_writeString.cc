/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN11SIOCRequestD1Ev=0x09078d6c _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 memset=0x0804b7cc */
extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" void *memset(void *target, int value, unsigned size);

#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceWriteString __asm__("d_09d03a54");
extern const char textCurrentVersion[] __asm__("s_096c61dc");
extern const char textTrainName[] __asm__("s_096c61f8");
extern const char textLength[] __asm__("s_096c6364");
extern const char textTruncated[] __asm__("s_096c6384");
extern const char textBuffers[] __asm__("s_096c63a8");
extern const char textWrongKey[] __asm__("s_096c63dc");
extern const char textReady[] __asm__("s_096c5d9c");
extern const char textDataToWrite[] __asm__("s_096c6420");
extern const char textTrue[] __asm__("s_096c5dc0");
extern const char textFalse[] __asm__("s_096c5dc8");
extern const char textBusy[] __asm__("s_096c6458");

void CIOCPresCtrlPersistence::processWriteString(const long long &key, const CHBString &text, int queued)
{
    CHBTrace trace(&traceWriteString);
    SIOCRequest request;
    const char *bytes = text.text();
    char buffer[20];
    int id;
    unsigned length;
    switch (key) {
    case 0x120001:
        trace.info(textCurrentVersion);
        length = 4;
        id = 0x122;
        break;
    case 0x120004: {
        trace.info(textTrainName);
        length = 20;
        id = 0x125;
        memset(buffer, 0, 20);
        unsigned size = text.length() + 1;
        trace.info(textLength, buffer, size);
        if (size > length) {
            char cut[20];
            memcpy(cut, bytes, 19);
            cut[19] = 0;
            CHBString truncated(cut);
            memcpy(buffer, truncated.text(), truncated.length());
            trace.info(textTruncated, cut, truncated.text());
        } else {
            memcpy(buffer, bytes, size);
        }
        bytes = buffer;
        trace.info(textBuffers, text.text(), buffer, bytes);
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
        m_text = text;
        m_operation = WRITE_STRING;
        m_busy = 1;
        CDiagBusData data;
        trace.info(textDataToWrite, bytes, length, id);
        data.stream().write(bytes, length);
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
        request.m_text = text;
        request.m_type = WRITE_REQUEST;
        enqueue(request);
    }
}
