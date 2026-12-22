/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN13CSwdlTransferC1Ei=0x086e33a0 _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 _Znwj=0x0807e738 __floatdidf=0x08048fa8 */
#include "CASWDLCurrentDevices.h"
#include "CHBTrace.h"

void *operator new(unsigned size) throw();
extern const char sCASWDLCurrentDevicesCpp[] __asm__("s_095b324c");

CSwdlTransfer *CASWDLCurrentDevices::transfer(unsigned id)
{
    CSwdlLock lock(m_mutex);
    int i = m_transfers.find(id);
    if (i == -1) {
        CSwdlTransfer *transfer = new CSwdlTransfer(0);
        if (!transfer)
            hbAssertFailed(1627, sCASWDLCurrentDevicesCpp);
        m_transfers.set(id, transfer);
        return transfer;
    }
    return m_transfers.valueAt(i);
}

int CASWDLCurrentDevices::setUserInfo(unsigned id, int state, const CSwdlString &text)
{
    CSwdlLock lock(m_mutex);
    CSwdlString trimmed(text);
    trimmed.trim();
    m_userInfoStates.set(id, state);
    int event;
    if (state == 255) {
        m_userInfoTexts.set(id, trimmed);
        event = 16;
    } else {
        switch (state) {
        case 0:
            event = 17;
            break;
        case 1:
            event = 18;
            break;
        case 2:
            event = 19;
            break;
        case 3:
            event = 20;
            break;
        case 240:
            event = 21;
            break;
        case 241:
            event = 22;
            break;
        case 242:
            event = 23;
            break;
        case 243:
            event = 24;
            break;
        case 244:
            event = 25;
            break;
        case 245:
            event = 26;
            break;
        case 246:
            event = 27;
            break;
        case 247:
            event = 28;
            break;
        default:
            event = 29;
            break;
        }
    }
    if ((event != 16 && event != eventOf(id)) || (event == 16 && userInfoText(id) != text)) {
        m_userInfos.set(id, trimmed);
        int isNotified = 0;
        long long now = CASWDownloadCtrlDataContainer::instance()->mmiControl()->time();
        if (m_lastNotification == 0 || m_notificationInterval == 0 || (double) (now - m_lastNotification) / m_notificationInterval > 0.9)
            isNotified = 1;
        setEvent(id, event, isNotified);
        if (isNotified)
            m_lastNotification = now;
        return isNotified;
    }
    return 1;
}
