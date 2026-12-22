/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CInfotainmentRecorderDevImpl.h"

extern const char msgSet[] __asm__("s_09540a8c");
extern const char msgSetSending[] __asm__("s_09540ab4");
extern const char msgNotificationControl[] __asm__("s_09540ae4");
extern const char msgStartResult[] __asm__("s_09540b3c");
extern const char msgGet[] __asm__("s_09540b6c");
extern const char msgInfo[] __asm__("s_09540b94");
extern const char msgNotificationDelete[] __asm__("s_09540bc0");
extern const char msgNotificationSet[] __asm__("s_09540bf8");
extern const char msgUnexpectedReason[] __asm__("s_09540c30");

void CInfotainmentRecorderDevImpl::processSet(const CRecorderEvent &event)
{
    CMostPayload payload;
    int functionId = event.m_functionId;
    recorderTrace.info(msgSet, functionId);
    if (openConnection()) {
        switch (functionId) {
        case 1535: {
            int value = m_fblock->m_function1535.value();
            m_fblock->m_function1535.setValue(value);
            m_fblock->m_function1535.send();
            break;
        }
        case 1536:
            payload = m_fblock->m_function1536.value();
            break;
        case 1538:
            payload = m_fblock->m_function1538.value();
            break;
        case 1539:
            payload = m_fblock->m_function1539.value();
            break;
        case 1540:
            payload = m_fblock->m_function1540.value();
            break;
        case 1542:
            payload = m_fblock->m_function1542.value();
            break;
        case 1545:
            payload = m_fblock->m_function1545.value();
            break;
        case 1546:
            payload = m_fblock->m_function1546.value();
            break;
        case 1547:
            payload = m_fblock->m_function1547.value();
            break;
        }
        if (payload.size()) {
            recorderTrace.info(msgSetSending, payload.size());
            CMostPayload entry(payload);
            sendEntry(functionId, &entry);
        }
    } else {
        switch (functionId) {
        case 1535:
            m_fblock->m_function1535.setOpType(64);
            m_fblock->m_function1535.send();
            break;
        case 1536:
            m_fblock->m_function1536.setOpType(64);
            m_fblock->m_function1536.send();
            break;
        case 1538:
            m_fblock->m_function1538.setOpType(64);
            m_fblock->m_function1538.send();
            break;
        case 1539:
            m_fblock->m_function1539.setOpType(64);
            m_fblock->m_function1539.send();
            break;
        case 1540:
            m_fblock->m_function1540.setOpType(64);
            m_fblock->m_function1540.send();
            break;
        case 1542:
            m_fblock->m_function1542.setOpType(64);
            m_fblock->m_function1542.send();
            break;
        case 1545:
            m_fblock->m_function1545.setOpType(64);
            m_fblock->m_function1545.send();
            break;
        case 1546:
            m_fblock->m_function1546.setOpType(64);
            m_fblock->m_function1546.send();
            break;
        case 1547:
            m_fblock->m_function1547.setOpType(64);
            m_fblock->m_function1547.send();
            break;
        }
    }
}

void CInfotainmentRecorderDevImpl::processNotificationControl(const CRecorderEvent &event)
{
    int functionId = m_fblock->m_notificationControl.function();
    int device = m_fblock->m_notificationControl.device();
    unsigned char control = m_fblock->m_notificationControl.control();
    recorderTrace.info(msgNotificationControl, control, device, functionId);
    switch (control) {
    case 1:
        notificationSet(functionId, device, 0);
        break;
    case 3:
        notificationDelete(functionId, device, 0);
        break;
    }
}

void CInfotainmentRecorderDevImpl::processStartResult(const CRecorderEvent &event)
{
    int value = 0;
    const CRecorderEventData &data = event.data();
    int functionId = data.m_functionId;
    recorderTrace.info(msgStartResult, functionId);
    if (functionId == 3840)
        processNotificationControl(event);
    if (openConnection()) {
        switch (functionId) {
        case 1282:
            m_fblock->m_function1282.setReceiver(data.m_device);
            value = (unsigned short)m_fblock->m_function1282.value();
            break;
        case 1283:
            m_fblock->m_function1283.setReceiver(data.m_device);
            value = m_fblock->m_function1283.value();
            break;
        case 1284:
            m_fblock->m_function1284.setReceiver(data.m_device);
            value = m_fblock->m_function1284.value();
            break;
        }
        switch (functionId) {
        case 1282:
            sendStartResult(functionId, value);
            break;
        case 1283:
            sendStartResult(functionId, value);
            break;
        case 1284:
            sendStartResult(functionId, value);
            break;
        }
    } else {
        switch (functionId) {
        case 1282:
            m_fblock->m_function1282.setOpType(64);
            m_fblock->m_function1282.send();
            break;
        case 1283:
            m_fblock->m_function1283.setOpType(64);
            m_fblock->m_function1283.send();
            break;
        case 1284:
            m_fblock->m_function1284.setOpType(64);
            m_fblock->m_function1284.send();
            break;
        }
    }
}

void CInfotainmentRecorderDevImpl::processGet(const CRecorderEvent &event)
{
    const CRecorderEventData &data = event.data();
    int functionId = data.m_functionId;
    recorderTrace.info(msgGet, functionId);
    if (openConnection()) {
        switch (functionId) {
        case 1281: {
            m_fblock->m_function1281.setReceiver(data.m_device);
            int first = m_fblock->m_function1281.first();
            int count = m_fblock->m_function1281.count();
            int limit = m_fblock->m_function1281.limit();
            sendGetData(first, count, limit);
            break;
        }
        case 1280:
            m_fblock->m_function1280.setReceiver(data.m_device);
            sendGetBlockInfo();
            break;
        case 1535:
            m_fblock->m_function1535.CRecorderProperty::send(12);
            break;
        }
    } else {
        switch (functionId) {
        case 1281:
            m_fblock->m_function1281.setOpType(64);
            m_fblock->m_function1281.send();
            break;
        case 1280:
            m_fblock->m_function1280.setOpType(64);
            m_fblock->m_function1280.send();
            break;
        case 1535:
            m_fblock->m_function1535.setOpType(64);
            m_fblock->m_function1535.send();
            break;
        }
    }
}

void CInfotainmentRecorderDevImpl::processEvent(const CRecorderEvent &event)
{
    int reason = event.m_reason;
    recorderTrace.info(msgInfo, reason);
    switch (reason) {
    case 12:
        m_fblock->deviceDetached(this);
        break;
    case 13:
        m_fblock->deviceAttached(this);
        break;
    case 8:
        processStartResult(event);
        break;
    case 0:
        processSet(event);
        break;
    case 1:
        processGet(event);
        break;
    case 2:
        processSet(event);
        processGet(event);
        break;
    case 18: {
        int device = event.m_device;
        int functionId = event.m_functionId;
        recorderTrace.info(msgNotificationDelete, functionId);
        notificationDelete(functionId, device, 1);
        break;
    }
    case 17: {
        int device = event.m_device;
        int functionId = event.m_functionId;
        recorderTrace.info(msgNotificationSet, functionId);
        notificationSet(functionId, device, 1);
        break;
    }
    default:
        recorderTrace.info(msgUnexpectedReason, event.m_reason);
        break;
    case 16:
        break;
    }
}
