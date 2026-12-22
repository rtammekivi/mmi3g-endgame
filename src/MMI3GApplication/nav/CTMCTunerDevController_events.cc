/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CTMCTunerDevController.h"

void enableRing() __asm__("FUN_081b4d40");
int startupMilliseconds() __asm__("FUN_08df17e8");
void onRingFilled() __asm__("FUN_081b4f80");

extern const CHBTraceInfo updateTrace __asm__("d_09a75df8");
extern const char unhandledEvent[] __asm__("s_094099e4");
extern const char ringNotInit[] __asm__("s_09409880");
extern const char nothingToDo[] __asm__("s_09409a6c");
extern const char peekFailed[] __asm__("s_09409a7c");
extern const char stationRequested[] __asm__("s_09409aa0");
extern const char switchRequested[] __asm__("s_09409ab4");
extern const char filterRequested[] __asm__("s_09409ac8");
extern const char completeStatusRequested[] __asm__("s_09409ae4");
extern const char unknownCommand[] __asm__("s_09409afc");
extern const char tmcStarted[] __asm__("s_09409b1c");

void CTMCTunerDevController::checkRing()
{
    if (!tmcTunerRing.isInit()) {
        m_logger.warning(2, ringNotInit);
        return;
    }
    if (!tmcTunerRing.hasData()) {
        m_logger.warning(2, nothingToDo);
        return;
    }
    CSDTPHeader header;
    int offset = 0;
    if (tmcTunerRing.peek(&header, sizeof(header), offset)) {
        m_logger.warning(2, peekFailed);
    } else {
        unsigned id = header.m_id;
        const char *request = (const char *)tmcTunerRing.readData(offset, 0);
        switch (id) {
        case 5000:
            m_logger.debug(3, stationRequested);
            requestStations();
            break;
        case 5004:
            m_logger.debug(3, switchRequested, (unsigned char)request[8]);
            m_proxy->setSwitch(request[8] != 0);
            break;
        case 5006:
            m_logger.debug(3, filterRequested);
            requestSelectionFilter((const CTmcFilterRequest *)(request + 8));
            break;
        case 5001:
            m_logger.debug(3, completeStatusRequested);
            requestCompleteStatus();
            break;
        default:
            m_logger.warning(2, unknownCommand);
            break;
        }
        tmcTunerRing.releaseData();
    }
    continueRing();
}

void CTMCTunerDevController::onUpdate(const SNCUpdateEvent &event)
{
    CHBTrace trace(&updateTrace);
    unsigned id = event.m_update.m_id;
    switch (id) {
    case 0xc0000000:
        sendSwitch();
        break;
    case 0xc0000001:
        sendSelectionFilters();
        break;
    case 0xc0000003:
        sendData();
        break;
    case 0xc0000004:
        sendStatus();
        break;
    case 0xc0000005:
        sendSettings();
        break;
    default:
        m_logger.warning(2, unhandledEvent, id);
        break;
    case 0xc0000002:
    case 0xfffffffe:
        break;
    }
}

void CTMCTunerDevController::onTimer(const CHBTimerEvent &event)
{
    if (*event.m_timer == m_timer && tmcTunerRing.isInit()) {
        m_timer.stop();
        tmcTunerRing.setCallback(onRingFilled);
        int milliseconds = startupMilliseconds();
        m_logger.info(2, tmcStarted, milliseconds);
        enableRing();
    }
}
