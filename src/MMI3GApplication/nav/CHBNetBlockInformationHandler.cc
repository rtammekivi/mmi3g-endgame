/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN12CHBMprcEventC1Ev=0x08de9112 _ZN12CHBMprcEventD1Ev=0x08de9144 _ZN18CHBNetBlockRequestC1Eii16CHBMessageStreamP8CHBTimeri=0x08dd78c4 */
#include "CHBNetBlockInformationHandler.h"

extern const CHBTraceInfo traceReset __asm__("d_09d0fcb4");
extern const CHBTraceInfo traceRequest __asm__("d_09d0fcc0");
extern const CHBTraceInfo traceDeviceInfo __asm__("d_09d0fccc");
extern const CHBTraceInfo traceGetDeviceInfo __asm__("d_09d0fcd8");
extern const CHBTraceInfo traceNetBlockMessage __asm__("d_09d0fce4");
extern const CHBTraceInfo traceErrorResponse __asm__("d_09d0fcf0");
extern const CHBTraceInfo traceEvent __asm__("d_09d0fcfc");
extern const unsigned short unknownDevice __asm__("d_0985368c");
extern const char s_file[] __asm__("s_09853690");
extern const char s_mpr[] __asm__("s_098536b4");
extern const char s_mprc[] __asm__("s_098536f4");
extern const char s_mprcSize[] __asm__("s_09853740");
extern const char s_sbc[] __asm__("s_09853794");
extern const char s_reset[] __asm__("s_098537ec");
extern const char s_sendError[] __asm__("s_09853848");
extern const char s_unknownFunction[] __asm__("s_09853898");
extern const char s_requesting[] __asm__("s_098538e0");
extern const char s_netNotReady[] __asm__("s_09853974");
extern const char s_noSuchNode[] __asm__("s_098539d8");
extern const char s_timeoutGivingUp[] __asm__("s_09853a38");
extern const char s_timeoutRetrying[] __asm__("s_09853aac");
extern const char s_noRequest[] __asm__("s_09853b14");
extern const char s_sendResult[] __asm__("s_09853b78");
extern const char s_infoError[] __asm__("s_09853bcc");
extern const char s_noRequester[] __asm__("s_09853c1c");
extern const char s_ignoredMessage[] __asm__("s_09853c6c");
extern const char s_getDeviceInfo[] __asm__("s_09853cdc");

enum {
    EVENT_MPR = 9,
    EVENT_MPRC = 11,
    EVENT_SBC = 22
};

enum {
    FBLOCK_NET_BLOCK = 1,
    FUNCTION_DEVICE_INFO = 1,
    NODE_ADDRESS_BASE = 0x400,
    REQUEST_TIMEOUT = 2000,
    MAX_RETRIES = 3
};

void CHBNetBlockInformationHandler::processEvent(const CHBMostChipEvent &event)
{
    CHBTrace trace(&traceEvent);
    const unsigned char &type = event.type;
    const unsigned char *data = streamBytes(&event.data);
    unsigned char size = event.data.m_size;
    switch (type) {
    case EVENT_MPR:
        if (size == 0) {
            hbAssertFailed(125, s_file);
        } else {
            trace.info(s_mpr, data[0]);
            m_information->stub()->updateMaxPosition(data[0]);
        }
        break;
    case EVENT_MPRC:
        if (size == 3) {
            trace.info(s_mprc, data[0]);
            CHBMprcEvent mprc;
            mprc.deviceId = data[2] | data[1] << 8;
            mprc.position = data[0];
            m_information->stub()->updateMprc(mprc);
        } else {
            trace.info(s_mprcSize);
        }
        break;
    case EVENT_SBC:
        trace.info(s_sbc, data[0]);
        m_information->stub()->updateSbc(data[0]);
        break;
    }
}

void CHBNetBlockInformationHandler::resetNetblockRequest(CHBNetBlockRequest &request)
{
    CHBTrace trace(&traceReset);
    trace.info(s_reset);
    for (int i = 0; i < m_requests.count(); i++) {
        CHBNetBlockRequest &pending = m_requests[0];
        if (request.key.position == pending.key.position && request.key.functionId == pending.key.functionId &&
            request.data.m_size != 0 &&
            *streamBytes(&pending.data) == *streamBytes(&pending.data)) {
            pending.timer->cancel();
            m_requests.remove(i, i);
            return;
        }
    }
}

void CHBNetBlockInformationHandler::sendErrorResponse(CHBNetBlockRequest &request)
{
    CHBTrace trace(&traceErrorResponse);
    CHBMessageStream data;
    switch (request.key.functionId) {
    case FUNCTION_DEVICE_INFO:
        trace.info(s_sendError);
        m_information->stub()->selectToken(request.token);
        m_information->stub()->responseDeviceInfo(0, unknownDevice, request.key.position, 0xff, data);
        break;
    default:
        trace.warning(s_unknownFunction);
        break;
    }
    resetNetblockRequest(request);
}

void CHBNetBlockInformationHandler::processEvent(CHBTimerEvent &event)
{
    CHBTrace trace(&traceEvent);
    int timerId = event.m_timerId;
    for (unsigned short i = 0; i < m_requests.count(); i++) {
        CHBNetBlockRequest &request = m_requests[i];
        if ((int)request.timer == timerId) {
            if (request.retries > MAX_RETRIES) {
                trace.info(s_timeoutGivingUp, request.key.position, request.key.functionId);
                sendErrorResponse(request);
                request.retries = 0;
                resetNetblockRequest(request);
            } else {
                trace.info(s_timeoutRetrying, request.key.position, request.key.functionId);
                requestNetBlockInformation(request);
            }
            break;
        }
    }
}

int CHBNetBlockInformationHandler::findRequest(const CHBMostChipMessage &message)
{
    const unsigned char &functionId = message.functionId();
    const unsigned char &instanceId = message.instance();
    const unsigned short &length = message.dataLength();
    const CHBMessageStream *content = &message.data;
    int i;
    for (i = 0; i < m_requests.count(); i++) {
        if (m_requests[i].matches(functionId, instanceId, length, *content))
            break;
    }
    return m_requests.count() == i ? -1 : i;
}

inline int CHBMostChipMessage::isStatus() const
{
    return opType == OPTYPE_STATUS;
}

struct CHBDeviceAddress {
    unsigned short value;
};

struct CHBFBlockInstance {
    unsigned char value;
};

void CHBNetBlockInformationHandler::processDeviceInfoResult(const CHBMostChipMessage &message)
{
    CHBTrace trace(&traceDeviceInfo);
    if (m_requests.count()) {
        unsigned size = message.data.m_size;
        const unsigned char *bytes = streamBytes(&message.data);
        CHBMessageStream data;
        int index = findRequest(message);
        if (index == -1) {
            trace.warning(s_noRequest);
            return;
        }
        CHBNetBlockRequest &request = m_requests[index];
        request.timer->stop();
        if (message.isStatus() && size > 1) {
            int position = *bytes++;
            data.write(bytes, size - 1);
            trace.info(s_sendResult);
            m_information->stub()->selectToken(request.token);
            CHBDeviceAddress device = { message.deviceId() };
            CHBFBlockInstance instance = { message.instance() };
            m_information->stub()->responseDeviceInfo(1, device.value, instance.value, position, data);
            m_requests.remove(index, index);
        } else {
            trace.info(s_infoError);
            sendErrorResponse(request);
        }
    } else {
        trace.warning(s_noRequester);
    }
}

void CHBNetBlockInformationHandler::processNetBlockMessage(const CHBMostChipMessage &message)
{
    CHBTrace trace(&traceNetBlockMessage);
    if (message.fblockId == FBLOCK_NET_BLOCK) {
        switch (message.functionId()) {
        case FUNCTION_DEVICE_INFO:
            if (message.opType == OPTYPE_STATUS)
                processDeviceInfoResult(message);
            break;
        default:
            trace.info(s_ignoredMessage);
            break;
        }
    }
}

void CHBNetBlockInformationHandler::requestNetBlockInformation(CHBNetBlockRequest &request)
{
    CHBTrace trace(&traceRequest);
    int information = reinterpret_cast<int>(m_information);
    unsigned position = request.key.position;
    struct CHBMaxPositionView {
        char m_pad[108];
        unsigned char m_maxPosition;
    };
    const CHBMaxPositionView *stub = reinterpret_cast<const CHBMaxPositionView *>(information + 468);
    if (position < stub->m_maxPosition) {
        if (reinterpret_cast<CHBMOSTInformation *>(information)->netState() == 1 ||
            m_netService->nodePosition() == request.key.position) {
            unsigned short deviceId = request.key.position + NODE_ADDRESS_BASE;
            request.timer->start(REQUEST_TIMEOUT, 1);
            request.retries++;
            trace.info(s_requesting, request.key.position, request.key.functionId, deviceId);
            unsigned short size = request.data.m_size;
            m_netService->sendMessage(deviceId, FBLOCK_NET_BLOCK, request.key.position, request.key.functionId,
                                      OPTYPE_GET, size, streamBytes(&request.data));
        } else {
            trace.info(s_netNotReady);
            sendErrorResponse(request);
        }
    } else {
        trace.info(s_noSuchNode, request.key.position);
        sendErrorResponse(request);
    }
}

void CHBNetBlockInformationHandler::getDeviceInfo(int position, int instanceId)
{
    CHBTrace trace(&traceGetDeviceInfo);
    CHBMessageStream data;
    data.writeByte(instanceId);
    CHBNetBlockInformationHandler *self = this;
    int token = m_information->stub()->createToken();
    CHBTimerListener *listener = self;
    CHBTimer *timer = new CHBTimer(listener);
    CHBNetBlockRequest request(position, FUNCTION_DEVICE_INFO, data, timer, token);
    trace.info(s_getDeviceInfo, position, (unsigned char)instanceId);
    m_requests.append(request);
    requestNetBlockInformation(request);
}
