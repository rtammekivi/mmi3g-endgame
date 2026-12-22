/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094eb5a0");
extern const char s_notProcessed[] __asm__("s_094eb5b8");

int CHBEZWorkerThread::execute()
{
    CBrowserMsg *msg = 0;
    if (!m_queue->waitEmpty(500)) {
        m_queue->take(&msg);
        if (msg) {
            if (msg->m_kind == 2)
                m_history.add(2, ((CBrowserStateMsg *)msg)->m_event);
            else if (msg->m_kind == 9)
                m_history.add(9, ((CBrowserKeyMsg *)msg)->m_key);
            else if (msg->m_kind != 15)
                m_history.add(msg->m_kind, 0);
            if (!m_front && msg->m_kind != 5 && msg->m_kind != 25 && msg->m_kind != 15)
                m_history.dump();
            switch (msg->m_kind) {
            case 2:
                processCommand((CBrowserCommandMsg *)msg);
                break;
            case 10:
                processMessage10(msg);
                break;
            case 5:
                processInit(static_cast<const CBrowserInitMsg *>(msg));
                break;
            case 11:
                processMouse((CBrowserMouseMsg *)msg);
                break;
            case 14:
                processPreferences((CBrowserPreferencesMsg *)msg);
                break;
            case 12:
                processNewWindow((CBrowserNewWindowMsg *)msg);
                break;
            case 9:
                processKey((CBrowserKeyMsg *)msg);
                break;
            case 3:
                processHtmlSpeller((CBrowserHtmlSpellerMsg *)msg);
                break;
            case 4:
                processHttpLogin((CBrowserHttpLoginMsg *)msg);
                break;
            case 6:
                if (!m_front)
                    hbAssertFailed(182, s_file);
                else
                    m_front->close();
                break;
            case 7:
                processMessage7(msg);
                break;
            case 8:
                processScriptPrompt((CBrowserScriptPromptMsg *)msg);
                break;
            case 1:
                processCanOpen((CBrowserCanOpenMsg *)msg);
                break;
            case 15:
                processIdle(msg);
                break;
            case 16:
                processConfigureEfi((CBrowserConfigureEfiMsg *)msg);
                break;
            case 17:
                processMessage17(msg);
                break;
            case 18:
                processAddCookie((CBrowserAddCookieMsg *)msg);
                break;
            case 19:
                processDeleteCookie((CBrowserDeleteCookieMsg *)msg);
                break;
            case 20:
                processModifyCookie((CBrowserModifyCookieMsg *)msg);
                break;
            case 21:
                processMessage21(msg);
                break;
            case 22:
                processAcceptCookie((CBrowserConfirmMsg *)msg);
                break;
            case 23:
                processAddCertificate((CBrowserAddCertificateMsg *)msg);
                break;
            case 24:
                processRemoveCertificates(msg);
                break;
            case 25:
                processDns((CBrowserDnsMsg *)msg);
                break;
            case 26:
                processMessage26(msg);
                break;
            case 27:
                processHistory((CBrowserHistoryMsg *)msg);
                break;
            case 28:
                processMessage28(msg);
                break;
            case 29:
                processLeaveSecure((CBrowserConfirmMsg *)msg);
                break;
            case 30:
                processSearch((CBrowserSearchMsg *)msg);
                break;
            case 31:
                processHighlight((CBrowserHighlightMsg *)msg);
                break;
            default: {
                CHBTrace trace(&traceWorker);
                trace.warning(s_notProcessed, msg->m_kind);
                break;
            }
            }
            delete msg;
        }
    }
    if (m_engine && m_redraw) {
        if (m_waitReady) {
            if (m_engine->m_ready) {
                m_engine->redraw();
                m_redraw = 0;
            }
        } else {
            m_engine->redraw();
            m_redraw = 0;
        }
    }
    return 0;
}
