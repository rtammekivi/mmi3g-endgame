/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CChannelListC1Ei=0x081b5dbc _ZN12CChannelListD1Ev=0x0808588c */
#include "CSDTPDevController.h"

void enableRing() __asm__("FUN_081b61bc");
int startupMilliseconds() __asm__("FUN_08df17e8");
void onRingFilled() __asm__("FUN_081b6414");

extern const CHBTraceInfo updateTrace __asm__("d_09a75e28");
extern const char unhandledEvent[] __asm__("s_09409ecc");
extern const char ringNotInit[] __asm__("s_09409eec");
extern const char nothingToDo[] __asm__("s_09409f04");
extern const char peekFailed[] __asm__("s_09409f14");
extern const char dataChannelRequested[] __asm__("s_09409f38");
extern const char serviceMappingRequested[] __asm__("s_09409f54");
extern const char filterPSIRequested[] __asm__("s_09409f6c");
extern const char filterGenericRequested[] __asm__("s_09409f80");
extern const char filterRateRequested[] __asm__("s_09409f98");
extern const char unknownCommand[] __asm__("s_09409fac");
extern const char tmcStarted[] __asm__("s_09409fc8");

void CSDTPDevController::requestSetFilterGeneric(const CSDTPFilterRequest *request)
{
    unsigned short channel = request->m_channel;
    int size = request->m_size;
    if (size > 128)
        size = 128;
    CChannelList filter(size);
    filter.insert(0, size, request->m_data);
    m_proxy->setFilterGeneric(channel, filter);
}

void CSDTPDevController::checkRing()
{
    if (!sdtpRing.isInit()) {
        m_logger.warning(2, ringNotInit);
        return;
    }
    if (!sdtpRing.hasData()) {
        m_logger.warning(2, nothingToDo);
        return;
    }
    CSDTPHeader header;
    int offset = 0;
    if (sdtpRing.peekData(&header, sizeof(header), offset)) {
        m_logger.warning(2, peekFailed);
    } else {
        unsigned id = header.m_id;
        const void *request = sdtpRing.readData(offset, 0);
        if (request) {
            switch (id) {
            case 5049:
                m_logger.debug(2, dataChannelRequested);
                requestDataChannel(request);
                break;
            case 5053:
                m_logger.debug(2, serviceMappingRequested);
                requestServiceMapping(request);
                break;
            case 5055:
                m_logger.debug(2, filterPSIRequested);
                requestSetFilterPSI((const CSDTPFilterRequest *)request);
                break;
            case 5057:
                m_logger.debug(2, filterGenericRequested);
                requestSetFilterGeneric((const CSDTPFilterRequest *)request);
                break;
            case 5059:
                m_logger.debug(2, filterRateRequested);
                requestSetFilterRate(request);
                break;
            default:
                m_logger.warning(2, unknownCommand);
                break;
            }
        }
        sdtpRing.releaseData();
    }
    continueRing();
}

void CSDTPDevController::onTimer(const CHBTimerEvent &event)
{
    if (*event.m_timer == m_timer && sdtpRing.isInit()) {
        m_timer.stop();
        sdtpRing.setCallback(onRingFilled);
        int milliseconds = startupMilliseconds();
        m_logger.info(2, tmcStarted, milliseconds);
        enableRing();
    }
}

void CSDTPDevController::onUpdate(const SNCUpdateEvent &event)
{
    CHBTrace trace(&updateTrace);
    unsigned id = event.m_update.m_id;
    switch (id) {
    case 0xc0000000:
        sendRxState();
        break;
    case 0xc0000001:
        sendConfigState();
        break;
    case 0xc0000002:
        sendData();
        break;
    case 0x80000004:
        sendSDTPGetDataChannel();
        break;
    case 0x80000000:
        sendServiceMapping();
        break;
    case 0x80000002:
        sendSetFilterGeneric();
        break;
    case 0x80000001:
        sendSetFilterPSI();
        break;
    case 0x80000003:
        sendSetFilterRate();
        break;
    default:
        m_logger.warning(2, unhandledEvent, id);
        break;
    case 0xfffffffe:
        break;
    }
}
