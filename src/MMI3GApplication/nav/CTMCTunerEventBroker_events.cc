/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CTMCTunerEventBroker.h"

extern const CHBTraceInfo brokerTrace __asm__("d_09a75db4");
extern const char sourceInfoText[] __asm__("s_094095c8");
extern const char switchText[] __asm__("s_094095dc");
extern const char filterText[] __asm__("s_094095ec");
extern const char stationsText[] __asm__("s_09409608");
extern const char dataText[] __asm__("s_0940961c");
extern const char statusText[] __asm__("s_0940962c");
extern const char unknownText[] __asm__("s_0940963c");

void CTMCTunerEventBroker::processStatusEvent(unsigned short functionId)
{
    CHBTrace trace(&brokerTrace);
    switch (functionId) {
    case 256:
        m_logger.info(2, sourceInfoText);
        break;
    case 514:
        m_logger.info(2, switchText);
        processSwitch();
        break;
    case 515:
        m_logger.info(2, filterText);
        processSelectionFilter();
        break;
    case 516:
        m_logger.info(2, stationsText);
        processStations();
        break;
    case 517:
        m_logger.info(2, dataText);
        onData();
        break;
    case 518:
        m_logger.info(2, statusText);
        processStatus();
        break;
    default:
        m_logger.warning(2, unknownText, functionId);
        break;
    }
}

void CTMCTunerEventBroker::processEvent(const CSdarsEvent &event)
{
    CHBTrace trace(&brokerTrace);
    if (event.m_notification.m_reason == 1)
        processStatusEvent(event.m_notification.m_functionId);
}
