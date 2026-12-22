/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -fno-gcse -Isrc/MMI3GApplication/hb */
#include "CASWDLProcessControlEvents.h"

class CASWDownloadCtrlDataContainer {
public:
    void clearDevices() __asm__("FUN_086765c0");
};

CASWDownloadCtrlDataContainer *swdlContainer() __asm__("FUN_08681224");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char s_file[] __asm__("s_095c1008");

void CASWDLProcessMmiControlEvent::onEvent(CASWDLControlEvent *event)
{
    if (event->m_data.m_type == 0)
        m_handler->reset();
    else if (event->m_data.m_type == 1)
        m_handler->setActive(true);
    else if (event->m_data.m_type == 2)
        m_handler->setActive(false);
    else
        hbAssertFailed(52, s_file);
}

void CASWDLProcessDownloadControlEvent::onEvent(CASWDLControlEvent *event)
{
    const CASWDLControlEventData &data = event->m_data;
    m_handler->acknowledge(data.m_receiver);
    int type = data.m_type;
    int request = data.m_request;
    switch (type) {
    case 21:
        m_handler->setEnabled(1);
        break;
    case 22:
        m_handler->setEnabled(0);
        break;
    case 19:
        m_handler->onRequest(request);
        break;
    case 20:
        m_handler->onSelected(0);
        break;
    case 35:
        m_handler->setMode(2, request);
        break;
    case 23:
        m_handler->onRestart();
        swdlContainer()->clearDevices();
        m_handler->setMode(0, 0xffff);
        break;
    case 12:
        m_handler->setMode(0, request);
        break;
    case 13:
        m_handler->onDeclined();
        break;
    case 14:
        m_handler->onAccepted();
        break;
    case 15:
        m_handler->onStart(request);
        break;
    case 37:
        m_handler->onStopped();
        break;
    case 16:
        m_handler->onDeviceRemoved();
        break;
    case 30:
        m_handler->onMediaInserted();
        break;
    case 31:
        m_handler->onMediaRemoved();
        break;
    case 17:
        m_handler->onRejected(data.m_request);
        break;
    case 18:
        {
            int failed;
            if (data.m_value == 0)
                failed = 0;
            else
                failed = 1;
            m_handler->onFinished(failed);
        }
        break;
    case 32:
        m_handler->onProgress(data.m_value);
        break;
    case 34:
        m_handler->onState(data.m_value);
        break;
    case 36:
        m_handler->onSuspend();
        break;
    case 38:
        m_handler->onResume();
        break;
    case 39:
        m_handler->onShutdown();
        break;
    case 40:
        m_handler->onWakeup();
        break;
    case 41:
        m_handler->onRestart();
        m_handler->onReset();
        break;
    }
}

void CASWDLProcessDeviceControlEvent::onEvent(CASWDLControlEvent *event)
{
    const CASWDLControlEventData &data = event->m_data;
    int type = data.m_type;
    int device = data.m_value;
    switch (type) {
    case 1:
        m_handler->onAvailable(device);
        break;
    case 2:
        m_handler->onUnavailable(device);
        break;
    case 3:
        m_handler->onActivated(device);
        break;
    case 4:
        m_handler->onDeactivated(device);
        break;
    case 8:
        return;
    }
}
