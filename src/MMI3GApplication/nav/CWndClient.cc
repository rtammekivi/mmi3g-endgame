/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV10CWndClient=0x0957a808 _ZN10CWndClientC1Ev=0x085ab740 _ZN10CWndClientD0Ev=0x085ab81c _ZN10CWndClientD1Ev=0x085ab7b4 _ZN13CHBRefCountedC2Ev=0x08075388 _ZN13CHBRefCountedD2Ev=0x080753b4 _ZN18CTmcWndServiceBaseC2Ev=0x08d5e388 _ZN18CTmcWndServiceBaseD2Ev=0x08d5e3b4 _ZN16CTmcWndReplyBaseC2Ev=0x090717e8 _ZN16CTmcWndReplyBaseD2Ev=0x09071814 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CTmcStringListC1Ev=0x080642b0 _ZN14CTmcStringListD1Ev=0x0804d4b0 _ZN9CHBStringD1Ev=0x08077774 */
#include "CWndClient.h"

extern const CHBTraceInfo traceWndClient __asm__("d_09ce14f0");
extern const char sReceiveWindowPane[] __asm__("s_0957a8a0");
extern const char sLine[] __asm__("s_0957a8d4");
extern const char sEventsReceived[] __asm__("s_0957a8d8");
extern const char sMsgId[] __asm__("s_0957a8f0");
extern const char sMsgIndex[] __asm__("s_0957a904");
extern const char sTotalEvents[] __asm__("s_0957a914");
extern const char sWrongNumber[] __asm__("s_0957a930");

CWndClient::CWndClient() : m_windowId(0), m_busy(0), m_windowSize(0)
{
}

CWndClient::~CWndClient()
{
}

void CWndClient::receiveWindowPane(const CTmcEventList &events, const int &msgId, const int &msgIndex,
                                   const int &totalEvents)
{
    CHBTrace trace(&traceWndClient);
    trace.info(sReceiveWindowPane, m_windowId);
    if (trace.isEnabled(8)) {
        for (int i = 0; i < events.size(); i++) {
            bool isShort = true;
            if (trace.isEnabled(8)) {
                isShort = false;
                CTmcStringList lines;
                events[i].dump(lines);
                for (int j = 0; j < lines.count(); j++)
                    trace.info(sLine, lines[j].c_str());
            }
            if (isShort && trace.isEnabled(64))
                trace.debug(sLine, events[i].toString().c_str());
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sEventsReceived, events.size());
    trace.info(sMsgId, msgId);
    trace.info(sMsgIndex, msgIndex);
    trace.info(sTotalEvents, totalEvents);
    if (totalEvents > msgIndex + events.size() && m_windowSize != events.size())
        trace.info(sWrongNumber);
    if (msgIndex == -1) {
        responseWindowPane(events, 0, 0, m_windowId, totalEvents);
    } else {
        responseWindowPane(events, msgIndex, msgId, m_windowId, totalEvents);
    }
    updateWindowPane();
}
