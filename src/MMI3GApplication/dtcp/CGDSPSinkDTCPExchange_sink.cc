/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CDTCPBufferC1Ev=0x0807dd08 _ZN11CDTCPBufferC1Ei=0x0807dc60 _ZN11CDTCPBufferD1Ev=0x0807d524 _ZN15CGMmeDSPMessageC1Ev=0x08fe9640 _ZN15CGMmeDSPMessageD1Ev=0x08fe9714 */
#include "CGDSPSinkDTCPExchange.h"

extern const unsigned char dtcpTimeoutError __asm__("d_099715ac");

extern const CHBTraceInfo traceUpdateFromControlPacketResult __asm__("d_09d7cd0c");
extern const CHBTraceInfo traceProcessSinkRequest __asm__("d_09d7cd24");
extern const CHBTraceInfo traceProcessTimerEvent __asm__("d_09d7cd30");
extern const CHBTraceInfo traceProcessLogDevInfoEvent __asm__("d_09d7cd3c");
extern const CHBTraceInfo traceProcessDeviceInfoEvent __asm__("d_09d7cd48");

extern const char sCGDSPSinkDTCPExchangeCpp[] __asm__("s_09971718");
extern const char sStatus0Status2[] __asm__("s_099718d0");
extern const char sSinkDTCPControlPacketResult[] __asm__("s_09971af4");
extern const char sMmeMostDevUpdateMessageDataFromControlPacketResult0MDTCPSinkLogDevPtr[] __asm__("s_09971b14");
extern const char sResponseFBlockIDXInstIDD[] __asm__("s_09971b68");
extern const char sControl0Control2[] __asm__("s_09971b8c");
extern const char sDtcpSinkDTCPControlPacketErrorFuncSpecific02hX[] __asm__("s_09971bac");
extern const char sDtcpSinkDTCPControlPacketErrorBusy[] __asm__("s_09971be8");
extern const char sDtcpSinkDTCPControlPacketError02hX[] __asm__("s_09971c14");
extern const char sDtcpSinkDTCPStatusErrorFuncSpecific02hX[] __asm__("s_09971c44");
extern const char sDtcpSinkDTCPStatusErrorBusy[] __asm__("s_09971c78");
extern const char sDtcpSinkDTCPStatusError02hX[] __asm__("s_09971ca0");
extern const char sDtcpSinkUnexpectedReason03x[] __asm__("s_09971dc0");
extern const char sDtcpSinkUnexpectedFunctionId03x[] __asm__("s_09971de4");
extern const char sMmeMostDevProcessTimerEvent[] __asm__("s_09971e0c");
extern const char sProcessingForDTCPControlPacketMissing[] __asm__("s_09971e2c");
extern const char sSinkDTCPControlStartResultMDTCPSinkRoutingAddressX[] __asm__("s_09971f5c");
extern const char sSinkDTCPControlStartResultSetMDTCPSinkRoutingAddressX[] __asm__("s_09971f9c");
extern const char sRequestFBlockIDXRequestInstIDD[] __asm__("s_09971fdc");
extern const char sControl0Control1[] __asm__("s_09972008");
extern const char sSinkDTCPStatusStartResult[] __asm__("s_09972028");
extern const char sSinkDTCPStatusStartResultSetMDTCPSinkRoutingAddressX[] __asm__("s_09972048");
extern const char sStatus0Status1[] __asm__("s_09972088");
extern const char sUnhandledRequestForFuncID03x[] __asm__("s_099720a8");
extern const char sMmeMostDevProcessDeviceInfoEventFBlockKey0xXFuncID0x[] __asm__("s_099720cc");
extern const char sReceivedReasonActivatedOfFBlockKeyX[] __asm__("s_09972118");
extern const char sReceivedMmeReasonDeactivated[] __asm__("s_09972144");
extern const char sUnhandledFuncID04xReceived[] __asm__("s_09972164");
extern const char sMmeMostDevProcessLogDevInfoEventFBlockKey0xXFuncID0x[] __asm__("s_09972184");
extern const char sUnexpectedFBlock0xX[] __asm__("s_099721d0");
extern const char sDtcpSinkDTCPControlPacketProcessing[] __asm__("s_099721e8");
extern const char sProcessingForFuncID03x[] __asm__("s_09972214");
extern const char sInternalErrorForFuncID03x[] __asm__("s_09972230");
extern const char sDtcpLogDevReceivedReasonI[] __asm__("s_09972250");

void CGDSPSinkDTCPExchange::updateFromControlPacketResult(CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceUpdateFromControlPacketResult);
    trace.info(sSinkDTCPControlPacketResult);
    if (!m_sink) {
        trace.error(sMmeMostDevUpdateMessageDataFromControlPacketResult0MDTCPSinkLogDevPtr);
        return;
    }
    CDTCPSinkControlPacket &function = m_sink->controlPacket();
    CDTCPBuffer data;
    data.writeByte(function.fblockId());
    data.writeByte(function.instanceId());
    unsigned char fblockId = function.fblockId();
    unsigned char instanceId = function.instanceId();
    trace.info(sResponseFBlockIDXInstIDD, fblockId, instanceId);
    const CDTCPBuffer &packet = function.m_packet.get();
    data.append(packet, packet.size());
    if (packet.size() <= 2)
        hbAssertFailed(958, sCGDSPSinkDTCPExchangeCpp);
    else {
        const char *type = packetType(packet.data()[0]);
        trace.info(sControl0Control2, type, subFunction(packet.data()[2]));
    }
    message.setData(data.data(), (unsigned char)data.size());
}

void CGDSPSinkDTCPExchange::updateFromControlPacketError(CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceUpdateFromControlPacketResult);
    if (!m_sink) {
        trace.error(sMmeMostDevUpdateMessageDataFromControlPacketResult0MDTCPSinkLogDevPtr);
        return;
    }
    CDTCPSinkControlPacket &function = m_sink->controlPacket();
    unsigned char code = function.errorCode();
    CDTCPBuffer info = function.errorInfo();
    CDTCPBuffer data(info.size() + 1);
    CDTCPOutputStream *stream = &data;
    stream->write(&code, 1);
    data.append(info, info.size());
    if (code == 32)
        trace.info(sDtcpSinkDTCPControlPacketErrorFuncSpecific02hX, info.data()[0]);
    else if (code == 64)
        trace.info(sDtcpSinkDTCPControlPacketErrorBusy);
    else
        trace.info(sDtcpSinkDTCPControlPacketError02hX, code);
    setPayload(message, data);
}

void CGDSPSinkDTCPExchange::updateFromStatusResult(CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceUpdateFromControlPacketResult);
    if (!m_sink) {
        trace.error(sMmeMostDevUpdateMessageDataFromControlPacketResult0MDTCPSinkLogDevPtr);
        return;
    }
    CDTCPSinkStatus &function = m_sink->status();
    CDTCPBuffer data;
    data.writeByte(function.fblockId());
    data.writeByte(function.instanceId());
    unsigned char fblockId = function.fblockId();
    unsigned char instanceId = function.instanceId();
    trace.info(sResponseFBlockIDXInstIDD, fblockId, instanceId);
    const CDTCPBuffer &packet = function.m_packet.get();
    data.append(packet, packet.size());
    if (packet.size() <= 2)
        hbAssertFailed(1025, sCGDSPSinkDTCPExchangeCpp);
    else {
        const char *type = packetType(packet.data()[0]);
        trace.info(sStatus0Status2, type, subFunction(packet.data()[2]));
    }
    message.setData(data.data(), (unsigned char)data.size());
}

void CGDSPSinkDTCPExchange::updateFromStatusError(CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceUpdateFromControlPacketResult);
    if (!m_sink) {
        trace.error(sMmeMostDevUpdateMessageDataFromControlPacketResult0MDTCPSinkLogDevPtr);
        return;
    }
    CDTCPSinkStatus &function = m_sink->status();
    unsigned char code = function.errorCode();
    CDTCPBuffer info = function.errorInfo();
    CDTCPBuffer data(info.size() + 1);
    CDTCPOutputStream *stream = &data;
    stream->write(&code, 1);
    data.append(info, info.size());
    if (code == 32)
        trace.info(sDtcpSinkDTCPStatusErrorFuncSpecific02hX, info.data()[0]);
    else if (code == 64)
        trace.info(sDtcpSinkDTCPStatusErrorBusy);
    else
        trace.info(sDtcpSinkDTCPStatusError02hX, code);
    setPayload(message, data);
}

void CGDSPSinkDTCPExchange::processSinkResponse(const SDTCPSinkNotification &notification)
{
    CHBTrace trace(&traceUpdateFromControlPacketResult);
    if (notification.m_functionId == DTCP_CONTROL_PACKET
        || (hbAssertFailed(873, sCGDSPSinkDTCPExchangeCpp), false)) {
        CGMmeDSPMessage message;
        int address = notification.m_address;
        message.m_fblockId = address >> 8;
        message.m_instanceId = address;
        message.m_functionId = notification.m_functionId;
        if (notification.m_reason == 7) {
            message.m_opType = DTCP_RESULT;
            m_timer.stop();
            updateFromControlPacketResult(message);
        } else if (notification.m_reason == 4) {
            message.m_opType = DTCP_ERROR;
            m_timer.stop();
            updateFromControlPacketError(message);
        } else {
            trace.info(sDtcpSinkUnexpectedReason03x, notification.m_reason);
            return;
        }
        message.appendChecksum();
        sendMessage(message);
    } else if (notification.m_functionId == DTCP_STATUS
               || (hbAssertFailed(901, sCGDSPSinkDTCPExchangeCpp), false)) {
        CGMmeDSPMessage message;
        int address = notification.m_address;
        message.m_fblockId = address >> 8;
        message.m_instanceId = address;
        message.m_functionId = notification.m_functionId;
        if (notification.m_reason == 7) {
            message.m_opType = DTCP_RESULT;
            updateFromStatusResult(message);
        } else if (notification.m_reason == 4) {
            message.m_opType = DTCP_ERROR;
            updateFromStatusError(message);
        } else {
            trace.info(sDtcpSinkUnexpectedReason03x, notification.m_reason);
            return;
        }
        message.appendChecksum();
        sendMessage(message);
    } else
        trace.error(sDtcpSinkUnexpectedFunctionId03x, notification.m_functionId);
}

void CGDSPSinkDTCPExchange::processTimerEvent(const CDTCPTimerEvent &event)
{
    CHBTrace trace(&traceProcessTimerEvent);
    trace.info(sMmeMostDevProcessTimerEvent);
    if (m_timer == event.m_id) {
        trace.warning(sProcessingForDTCPControlPacketMissing);
        m_timer.stop();
        CGMmeDSPMessage message;
        message.m_fblockId = m_source->m_fblockId;
        message.m_instanceId = m_source->m_instanceId;
        message.m_opType = DTCP_ERROR;
        message.m_functionId = DTCP_CONTROL_PACKET;
        CDTCPBuffer data;
        data.writeByte(dtcpTimeoutError);
        message.setData(data.data(), (unsigned char)data.size());
        message.appendChecksum();
        sendMessage(message);
    }
}

CDTCPSinkLogDev *CGDSPSinkDTCPExchange::attachSink(unsigned short address)
{
    if (m_sink) {
        if (m_sink->key() != address) {
            m_sink->removeFunctionHandler(this);
            m_sink->detach(this);
            m_sink = 0;
        }
    }
    if (!m_sink) {
        CGDSPSinkDTCPExchange *self = this;
        m_sink = CDTCPSinkLogDev::create(address, self, 0);
        m_sink->attach(this);
    }
    return m_sink;
}

void CGDSPSinkDTCPExchange::processSinkRequest(const SDTCPSinkNotification &notification)
{
    CHBTrace trace(&traceProcessSinkRequest);
    switch (notification.m_functionId) {
    case DTCP_CONTROL_PACKET:
        if (notification.m_reason != 8)
            hbAssertFailed(317, sCGDSPSinkDTCPExchangeCpp);
        else {
            trace.info(sSinkDTCPControlStartResultMDTCPSinkRoutingAddressX, notification.m_routingAddress);
            m_routingAddress = notification.m_routingAddress;
            m_source->m_controlPacket.setReceiver(m_routingAddress);
            trace.info(sSinkDTCPControlStartResultSetMDTCPSinkRoutingAddressX, m_routingAddress);
            CDTCPBuffer data;
            CGMmeDSPMessage message;
            message.m_fblockId = m_source->m_fblockId;
            message.m_instanceId = m_source->m_instanceId;
            message.m_functionId = notification.m_functionId;
            message.m_source = m_routingAddress;
            CDTCPSourceControlPacket &property = m_source->m_controlPacket;
            unsigned short address = property.fblockId() << 8;
            address |= property.instanceId();
            if (!attachSink(address))
                hbAssertFailed(348, sCGDSPSinkDTCPExchangeCpp);
            data.writeByte(property.fblockId());
            data.writeByte(property.instanceId());
            unsigned char fblockId = property.fblockId();
            trace.info(sRequestFBlockIDXRequestInstIDD, fblockId, property.instanceId());
            const CDTCPBuffer &packet = property.packet();
            data.append(packet, packet.size());
            if (packet.size() <= 2)
                hbAssertFailed(359, sCGDSPSinkDTCPExchangeCpp);
            else {
                const char *type = packetType(packet.data()[0]);
                trace.info(sControl0Control1, type, subFunction(packet.data()[2]));
            }
            message.m_opType = DTCP_START_RESULT;
            message.setData(data.data(), (unsigned char)data.size());
            message.appendChecksum();
            sendMessage(message);
        }
        break;
    case DTCP_STATUS:
        if (notification.m_reason != 8)
            hbAssertFailed(375, sCGDSPSinkDTCPExchangeCpp);
        else {
            trace.info(sSinkDTCPStatusStartResult);
            m_routingAddress = notification.m_routingAddress;
            trace.info(sSinkDTCPStatusStartResultSetMDTCPSinkRoutingAddressX, m_routingAddress);
            CDTCPBuffer data;
            CGMmeDSPMessage message;
            message.m_fblockId = m_source->m_fblockId;
            message.m_instanceId = m_source->m_instanceId;
            message.m_functionId = notification.m_functionId;
            message.m_source = m_routingAddress;
            CDTCPSourceStatus &property = m_source->m_status;
            unsigned short address = property.fblockId() << 8;
            address |= property.instanceId();
            if (!attachSink(address))
                hbAssertFailed(404, sCGDSPSinkDTCPExchangeCpp);
            data.writeByte(property.fblockId());
            data.writeByte(property.instanceId());
            unsigned char fblockId = property.fblockId();
            trace.info(sRequestFBlockIDXRequestInstIDD, fblockId, property.instanceId());
            const CDTCPBuffer &packet = property.packet();
            data.append(packet, packet.size());
            if (packet.size() <= 2)
                hbAssertFailed(415, sCGDSPSinkDTCPExchangeCpp);
            else {
                const char *type = packetType(packet.data()[0]);
                trace.info(sStatus0Status1, type, subFunction(packet.data()[2]));
            }
            message.m_opType = DTCP_START_RESULT;
            message.setData(data.data(), (unsigned char)data.size());
            message.appendChecksum();
            sendMessage(message);
        }
        break;
    default:
        trace.error(sUnhandledRequestForFuncID03x, notification.m_functionId);
        break;
    }
}

void CGDSPSinkDTCPExchange::processDeviceInfoEvent(const CDTCPSinkEvent &event)
{
    CHBTrace trace(&traceProcessDeviceInfoEvent);
    const SDTCPSinkNotification &notification = event.m_notification;
    trace.info(sMmeMostDevProcessDeviceInfoEventFBlockKey0xXFuncID0x, notification.m_address,
               notification.m_functionId, notification.m_reason);
    switch (notification.m_reason) {
    case 12:
        trace.info(sReceivedReasonActivatedOfFBlockKeyX, notification.m_address);
        break;
    case 13: {
        const unsigned short &address = notification.m_address;
        if (m_source->key() != address)
            hbAssertFailed(196, sCGDSPSinkDTCPExchangeCpp);
        else {
            trace.info(sReceivedMmeReasonDeactivated);
            CDTCPSourceProperty *property = &m_source->m_controlPacket;
            property->cancel();
        }
        break;
    }
    case 1:
    case 8:
        processSinkRequest(notification);
        break;
    default:
        trace.info(sUnhandledFuncID04xReceived, notification.m_functionId);
        break;
    }
}

void CGDSPSinkDTCPExchange::processLogDevInfoEvent(const CDTCPSinkEvent &event)
{
    CHBTrace trace(&traceProcessLogDevInfoEvent);
    const SDTCPSinkNotification &notification = event.m_notification;
    trace.info(sMmeMostDevProcessLogDevInfoEventFBlockKey0xXFuncID0x, notification.m_address,
               notification.m_functionId, notification.m_reason);
    switch (notification.m_reason) {
    case 1:
    case 4:
    case 7:
        if (attachSink(notification.m_address))
            processSinkResponse(notification);
        else
            trace.info(sUnexpectedFBlock0xX, notification.m_address);
        break;
    case 6:
        if (notification.m_functionId == DTCP_CONTROL_PACKET) {
            trace.info(sDtcpSinkDTCPControlPacketProcessing);
            if (m_timer.isRunning())
                m_timer.start(500, 1);
        } else
            trace.info(sProcessingForFuncID03x, notification.m_functionId);
        break;
    case 14:
        trace.error(sInternalErrorForFuncID03x, notification.m_functionId);
        break;
    default:
        trace.info(sDtcpLogDevReceivedReasonI, notification.m_reason);
        break;
    }
}
