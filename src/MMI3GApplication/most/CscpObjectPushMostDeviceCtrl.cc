/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CscpObjectPushMostDeviceCtrl.h"

extern const char activate[] __asm__("s_09723848");
extern const char noname[] __asm__("s_09723874");
extern const char statusCalled[] __asm__("s_0972387c");
extern const char receiveStatusReason[] __asm__("s_097238b8");
extern const char sendStatusReason[] __asm__("s_097238fc");
extern const char sendAbortReason[] __asm__("s_09723940");
extern const char sendDataReason[] __asm__("s_09723980");
extern const char createObjectReason[] __asm__("s_097239c0");
extern const char receiveAbortReason[] __asm__("s_09723a08");
extern const char receiveGetDataReason[] __asm__("s_09723a4c");
extern const char receiveAcceptReason[] __asm__("s_09723a94");
extern const char commandCalled[] __asm__("s_09723ad8");
extern const char commandUnknown[] __asm__("s_09723b20");

int CscpObjectPushMostDeviceCtrl::onActivate()
{
    CHBTrace trace(&objectPushTrace);
    trace.info(activate);
    CMostProperty &sendAbort = m_fblock->sendAbort;
    CObjectPushStatusProperty &sendStatus = m_fblock->sendStatus;
    CMostProperty &sendData = m_fblock->sendData;
    CMostProperty &createObject = m_fblock->createObject;
    CMostProperty &receiveAbort = m_fblock->receiveAbort;
    CMostProperty &receiveGetData = m_fblock->receiveGetData;
    CMostProperty &receiveAccept = m_fblock->receiveAccept;
    CObjectPushReceiveProperty &receiveStatus = m_fblock->receiveStatus;
    sendAbort.registerClient(this);
    sendStatus.registerClient(this);
    sendData.registerClient(this);
    createObject.registerClient(this);
    receiveAbort.registerClient(this);
    receiveGetData.registerClient(this);
    receiveAccept.registerClient(this);
    receiveStatus.registerClient(this);
    sendStatus.setStatus(0);
    sendStatus.send();
    receiveStatus.setStatus(0);
    receiveStatus.setType(0);
    receiveStatus.setName(noname);
    receiveStatus.setSize(0);
    receiveStatus.send();
    return 1;
}

void CscpObjectPushMostDeviceCtrl::onReceiveStatus(CscpobjectpushserviceProxy *api, const CMostMessage &msg)
{
    CHBTrace trace(&objectPushTrace);
    CtemicMostHandle handle(msg);
    trace.info(statusCalled);
    switch (msg.m_opType) {
    case 1:
    case 16:
    case 17:
        break;
    default:
        trace.error(receiveStatusReason, msg.m_opType);
        break;
    }
}

void CscpObjectPushMostDeviceCtrl::onSendStatus(CscpobjectpushserviceProxy *api, const CMostMessage &msg)
{
    CHBTrace trace(&objectPushTrace);
    CObjectPushStatusProperty &prop = m_fblock->sendStatus;
    CtemicMostHandle handle(msg);
    trace.info(statusCalled);
    const int reason = msg.m_opType;
    switch (reason) {
    case 1:
    case 16:
    case 17:
        prop.setReceiver(msg.m_sender);
        prop.setOpType(32);
        prop.setData(31);
        prop.send();
        break;
    default:
        trace.error(sendStatusReason, reason);
        break;
    }
}

void CscpObjectPushMostDeviceCtrl::onSendAbort(CscpobjectpushserviceProxy *api, const CMostMessage &msg)
{
    CHBTrace trace(&objectPushTrace);
    CMostProperty &prop = m_fblock->sendAbort;
    CtemicMostHandle handle(msg);
    trace.info(statusCalled);
    switch (msg.m_opType) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (api->SendAbort(handle)) {
            prop.setOpType(32);
            prop.setData(31);
            prop.send();
        } else {
            prop.setPending(0);
        }
        break;
    default:
        trace.error(sendAbortReason, msg.m_opType);
        break;
    }
}

void CscpObjectPushMostDeviceCtrl::onSendData(CscpobjectpushserviceProxy *api, const CMostMessage &msg)
{
    CHBTrace trace(&objectPushTrace);
    CObjectPushDataProperty &prop = m_fblock->sendData;
    CtemicMostHandle handle(msg);
    trace.info(statusCalled);
    switch (msg.m_opType) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (api->SendData(handle)) {
            prop.setOpType(32);
            prop.setData(31);
            prop.setPosition(0);
            prop.send();
        } else {
            prop.setPending(0);
        }
        break;
    default:
        trace.error(sendDataReason, msg.m_opType);
        break;
    }
}

void CscpObjectPushMostDeviceCtrl::onSendCreateObject(CscpobjectpushserviceProxy *api, const CMostMessage &msg)
{
    CHBTrace trace(&objectPushTrace);
    CMostProperty &prop = m_fblock->createObject;
    CtemicMostHandle handle(msg);
    trace.info(statusCalled);
    switch (msg.m_opType) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (api->CreateObject(handle)) {
            prop.setOpType(32);
            prop.setData(31);
            prop.send();
        } else {
            prop.setPending(0);
        }
        break;
    default:
        trace.error(createObjectReason, msg.m_opType);
        break;
    }
}

void CscpObjectPushMostDeviceCtrl::onReceiveAbort(CscpobjectpushserviceProxy *api, const CMostMessage &msg)
{
    CHBTrace trace(&objectPushTrace);
    CMostProperty &prop = m_fblock->receiveAbort;
    CtemicMostHandle handle(msg);
    trace.info(statusCalled);
    switch (msg.m_opType) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (api->ReceiveAbort(handle)) {
            prop.setOpType(32);
            prop.setData(31);
            prop.send();
        } else {
            prop.setPending(0);
        }
        break;
    default:
        trace.error(receiveAbortReason, msg.m_opType);
        break;
    }
}

void CscpObjectPushMostDeviceCtrl::onReceiveGetData(CscpobjectpushserviceProxy *api, const CMostMessage &msg)
{
    CHBTrace trace(&objectPushTrace);
    CObjectPushGetDataProperty &prop = m_fblock->receiveGetData;
    int size = prop.size();
    CtemicMostHandle handle(msg);
    trace.info(statusCalled);
    switch (msg.m_opType) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (api->ReceiveGetData(handle, size)) {
            prop.setOpType(32);
            prop.CMostProperty::setData(31);
            prop.send();
        } else {
            prop.setPending(0);
        }
        break;
    default:
        trace.error(receiveGetDataReason, msg.m_opType);
        break;
    }
}

void CscpObjectPushMostDeviceCtrl::onReceiveAccept(CscpobjectpushserviceProxy *api, const CMostMessage &msg)
{
    CHBTrace trace(&objectPushTrace);
    CObjectPushAcceptProperty &prop = m_fblock->receiveAccept;
    int accept = prop.accept();
    CtemicMostHandle handle(msg);
    trace.info(statusCalled);
    switch (msg.m_opType) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (api->ReceiveAccept(handle, accept)) {
            prop.setOpType(32);
            prop.setData(31);
            prop.send();
        } else {
            prop.setPending(0);
        }
        break;
    default:
        trace.error(receiveAcceptReason, msg.m_opType);
        break;
    }
}

int CscpObjectPushMostDeviceCtrl::onCommand(CscpobjectpushserviceProxy *api, const CMostMessage &msg)
{
    int handled = 1;
    CHBTrace trace(&objectPushTrace);
    unsigned short address = msg.m_address;
    int functionId = msg.m_functionId;
    trace.info(commandCalled, address >> 8, functionId);
    switch (functionId) {
    case 0xc19:
        onSendAbort(api, msg);
        break;
    case 0xc10:
        onSendStatus(api, msg);
        break;
    case 0xc12:
        onSendData(api, msg);
        break;
    case 0xc11:
        onSendCreateObject(api, msg);
        break;
    case 0xc09:
        onReceiveAbort(api, msg);
        break;
    case 0xc02:
        onReceiveGetData(api, msg);
        break;
    case 0xc01:
        onReceiveAccept(api, msg);
        break;
    case 0xc00:
        onReceiveStatus(api, msg);
        break;
    default:
        trace.warning(commandUnknown, functionId);
        handled = 0;
        break;
    }
    return handled;
}
