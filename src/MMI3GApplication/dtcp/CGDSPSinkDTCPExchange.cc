/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc strcat=0x0804a8ec sprintf=0x0804bf58 _ZN11CDTCPBufferC1Ev=0x0807dd08 _ZN11CDTCPBufferC1Ei=0x0807dc60 _ZN11CDTCPBufferD1Ev=0x0807d524 */
#include "CGDSPSinkDTCPExchange.h"

extern const CHBTraceInfo traceOnStatusError __asm__("d_09d7cd18");
extern const CHBTraceInfo traceSendMessage __asm__("d_09d7cd54");

extern const char sUnknown[] __asm__("s_0997162c");
extern const char sControl[] __asm__("s_09971634");
extern const char sStatus[] __asm__("s_0997163c");
extern const char sChallenge[] __asm__("s_09971644");
extern const char sResponse[] __asm__("s_09971650");
extern const char sExchangeKey[] __asm__("s_0997165c");
extern const char sSrm[] __asm__("d_0997166c");
extern const char sContentKeyReq[] __asm__("s_09971670");
extern const char sSetDtcpMode[] __asm__("s_09971680");
extern const char sAkeCancel[] __asm__("s_09971690");
extern const char sDspDTCPStatusError[] __asm__("s_0997169c");
extern const char sDtcpSinkRoutingAddressX[] __asm__("s_099716b4");
extern const char sDspDTCPCipherStatusError[] __asm__("s_099716d4");
extern const char sDspDTCPControlPacketStartResult[] __asm__("s_099716f4");
extern const char sCGDSPSinkDTCPExchangeCpp[] __asm__("s_09971718");
extern const char sControl0Control2[] __asm__("s_09971734");
extern const char sSuccessful[] __asm__("s_09971754");
extern const char sFailed[] __asm__("s_09971760");
extern const char sSentToDtcpSink[] __asm__("s_09971768");
extern const char sDspDTCPControlPacketError[] __asm__("s_09971784");
extern const char sDspDTCPControlPacketResult[] __asm__("s_099717a4");
extern const char sResponderFBlockIDXInstIDX[] __asm__("s_099717c4");
extern const char sControl0Control22[] __asm__("s_099717e8");
extern const char sDtcpSinkRoutingAddressX2[] __asm__("s_0997180c");
extern const char sDspDTCPControlPacket02xUndefined[] __asm__("s_0997182c");
extern const char sDspDTCPStatusStartResult[] __asm__("s_09971854");
extern const char sStatus0Status2[] __asm__("s_09971874");
extern const char sSentToDtcpSinkSuccessfully[] __asm__("s_09971894");
extern const char sDspDTCPStatusResult[] __asm__("s_099718b8");
extern const char sStatus0Status22[] __asm__("s_099718d0");
extern const char sDspDTCPStatus02xUndefined[] __asm__("s_099718f0");
extern const char sDspDTCPCipherStatusGet[] __asm__("s_09971910");
extern const char sSourceSinkNrD[] __asm__("s_0997192c");
extern const char sDspDTCPCipherStatusStatus[] __asm__("s_09971940");
extern const char sSourceSinkNrDStateDKeyD[] __asm__("s_09971960");
extern const char sSentToOfDtcpSinkSuccessfully[] __asm__("s_09971998");
extern const char sResponseDtcpInfoFromDsp[] __asm__("s_099719c0");
extern const char sDspUnimplementedFunctionId03x[] __asm__("s_099719dc");
extern const char s02hX[] __asm__("s_09971a24");
extern const char sMmeMostDevSendMessageToDSPLengthOfMessageDReturnCode[] __asm__("s_09971cc8");
extern const char sFailedToSendMessageRcI[] __asm__("s_09971d18");
extern const char sMmeMostDevSendMessageToDSP1[] __asm__("s_09971d38");
extern const char sMmeMostDevSendMessageToDSP2[] __asm__("s_09971d60");
extern const char sMmeMostDevSendMessageToDSPSentSuccessfully[] __asm__("s_09971d88");
extern const CHBTraceInfo traceProcessMessage __asm__("d_09d7cd60");
extern const char sMessageFromDSPLength[] __asm__("s_09971a04");
extern const char sProcessEvent1[] __asm__("s_09971a2c");
extern const char sProcessEvent2[] __asm__("s_09971a50");
extern const char sInAnswer[] __asm__("s_09971a74");
extern const char sInvalidFBlockID[] __asm__("s_09971a8c");
extern const char sNoLogDev[] __asm__("s_09971abc");

CDTCPBuffer CGDSPSinkDTCPExchange::payload(const CGMmeDSPMessage &message)
{
    CDTCPBuffer data((unsigned char)message.m_dataSize);
    for (unsigned short i = 0; i < (unsigned char)message.m_dataSize; i++)
        data.writeByte(message.m_data[i]);
    return data;
}

const char *CGDSPSinkDTCPExchange::packetType(unsigned char type)
{
    const char *name = sUnknown;
    switch (type) {
    case 0:
        name = sControl;
        break;
    case 9:
        name = sStatus;
        break;
    }
    return name;
}

const char *CGDSPSinkDTCPExchange::subFunction(unsigned char function)
{
    const char *name = sUnknown;
    switch (function) {
    case 1:
        name = sChallenge;
        break;
    case 2:
        name = sResponse;
        break;
    case 3:
        name = sExchangeKey;
        break;
    case 4:
        name = sSrm;
        break;
    case 128:
        name = sContentKeyReq;
        break;
    case 129:
        name = sSetDtcpMode;
        break;
    case 192:
        name = sAkeCancel;
        break;
    }
    return name;
}

void CGDSPSinkDTCPExchange::onStatusError(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    trace.info(sDspDTCPStatusError);
    CDTCPSourceStatus &property = m_source->m_status;
    property.setReceiver(m_routingAddress);
    trace.info(sDtcpSinkRoutingAddressX, m_routingAddress);
    property.setErrorCode(message.m_data[0]);
    property.setErrorInfo(message.m_data[1]);
    property.sendError();
}

void CGDSPSinkDTCPExchange::onCipherStatusError(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    trace.info(sDspDTCPCipherStatusError);
    CDTCPSourceCipherStatus &property = m_source->m_cipherStatus;
    property.setReceiver(m_routingAddress);
    trace.info(sDtcpSinkRoutingAddressX, m_routingAddress);
    property.setErrorCode(message.m_data[0]);
    property.setErrorInfo(message.m_data[1]);
    property.sendError();
}

void CGDSPSinkDTCPExchange::onControlPacketStartResult(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    trace.info(sDspDTCPControlPacketStartResult);
    unsigned char fblockId;
    unsigned char instanceId;
    CDTCPBuffer packet;
    CDTCPBuffer data = payload(message);
    CDTCPBuffer &stream = data;
    stream.readByte(fblockId);
    stream.readByte(instanceId);
    for (unsigned char i = 0; i < stream.size() - 2; i++) {
        unsigned char value;
        stream.readByte(value);
        packet.writeByte(value);
    }
    if (packet.size() <= 2)
        hbAssertFailed(569, sCGDSPSinkDTCPExchangeCpp);
    else {
        const char *type = packetType(packet.data()[0]);
        trace.info(sControl0Control2, type, subFunction(packet.data()[2]));
    }
    if (!m_sink)
        hbAssertFailed(575, sCGDSPSinkDTCPExchangeCpp);
    else {
        CDTCPSinkControlPacket &function = m_sink->controlPacket();
        function.setFblockId(fblockId);
        function.setInstanceId(instanceId);
        function.setPacket(packet);
        function.validate();
        trace.info(sSentToDtcpSink, function.request(DTCP_START_RESULT) ? sSuccessful : sFailed);
    }
}

void CGDSPSinkDTCPExchange::onControlPacketError(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    trace.info(sDspDTCPControlPacketError);
    CDTCPSourceControlPacket &property = m_source->m_controlPacket;
    property.setReceiver(m_routingAddress);
    trace.info(sDtcpSinkRoutingAddressX, m_routingAddress);
    CDTCPBuffer data = payload(message);
    CDTCPBuffer &stream = data;
    CDTCPBuffer info;
    unsigned char code;
    stream.readByte(code);
    for (unsigned i = 0; i < stream.size() - 1; i++) {
        unsigned char value;
        stream.readByte(value);
        info.writeByte(value);
    }
    property.setErrorCode(code);
    property.setErrorData(info);
    property.sendMessage(DTCP_ERROR);
}

void CGDSPSinkDTCPExchange::onControlPacketResult(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    trace.info(sDspDTCPControlPacketResult);
    unsigned char fblockId;
    unsigned char instanceId;
    CDTCPBuffer packet;
    CDTCPBuffer data = payload(message);
    CDTCPBuffer &stream = data;
    stream.readByte(fblockId);
    stream.readByte(instanceId);
    trace.info(sResponderFBlockIDXInstIDX, fblockId, instanceId);
    for (unsigned char i = 0; i < stream.size() - 2; i++) {
        unsigned char value;
        stream.readByte(value);
        packet.writeByte(value);
    }
    if (packet.size() <= 2)
        hbAssertFailed(613, sCGDSPSinkDTCPExchangeCpp);
    else {
        const char *type = packetType(packet.data()[0]);
        trace.info(sControl0Control22, type, subFunction(packet.data()[2]));
    }
    CDTCPSourceControlPacket &property = m_source->m_controlPacket;
    property.setReceiver(m_routingAddress);
    trace.info(sDtcpSinkRoutingAddressX2, m_routingAddress);
    property.setFblockId(fblockId);
    property.setInstanceId(instanceId);
    property.setPacket(packet);
    property.sendMessage(DTCP_RESULT);
}

void CGDSPSinkDTCPExchange::processControlPacket(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    switch (message.m_opType) {
    case DTCP_START_RESULT:
        onControlPacketStartResult(message);
        m_timer.start(500, 1);
        break;
    case DTCP_RESULT:
        onControlPacketResult(message);
        break;
    case DTCP_ERROR:
        onControlPacketError(message);
        break;
    default:
        trace.error(sDspDTCPControlPacket02xUndefined, message.m_opType);
        break;
    }
}

void CGDSPSinkDTCPExchange::onStatusStartResult(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    trace.info(sDspDTCPStatusStartResult);
    unsigned char fblockId;
    unsigned char instanceId;
    CDTCPBuffer packet;
    CDTCPBuffer data = payload(message);
    CDTCPBuffer &stream = data;
    stream.readByte(fblockId);
    stream.readByte(instanceId);
    for (unsigned char i = 0; i < stream.size() - 2; i++) {
        unsigned char value;
        stream.readByte(value);
        packet.writeByte(value);
    }
    if (packet.size() <= 2)
        hbAssertFailed(691, sCGDSPSinkDTCPExchangeCpp);
    else {
        const char *type = packetType(packet.data()[0]);
        trace.info(sStatus0Status2, type, subFunction(packet.data()[2]));
    }
    if (!m_sink)
        hbAssertFailed(698, sCGDSPSinkDTCPExchangeCpp);
    else {
        CDTCPSinkStatus &function = m_sink->status();
        function.setFblockId(fblockId);
        function.setInstanceId(instanceId);
        function.setPacket(packet);
        function.validate();
        function.request(DTCP_START_RESULT);
        trace.info(sSentToDtcpSinkSuccessfully);
    }
}

void CGDSPSinkDTCPExchange::onStatusResult(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    trace.info(sDspDTCPStatusResult);
    unsigned char fblockId;
    unsigned char instanceId;
    CDTCPBuffer packet;
    CDTCPBuffer data = payload(message);
    CDTCPBuffer &stream = data;
    stream.readByte(fblockId);
    stream.readByte(instanceId);
    trace.info(sResponderFBlockIDXInstIDX, fblockId, instanceId);
    for (unsigned char i = 0; i < stream.size() - 2; i++) {
        unsigned char value;
        stream.readByte(value);
        packet.writeByte(value);
    }
    if (packet.size() <= 2)
        hbAssertFailed(737, sCGDSPSinkDTCPExchangeCpp);
    else {
        const char *type = packetType(packet.data()[0]);
        trace.info(sStatus0Status22, type, subFunction(packet.data()[2]));
    }
    CDTCPSourceStatus &property = m_source->m_status;
    property.setReceiver(m_routingAddress);
    trace.info(sDtcpSinkRoutingAddressX2, m_routingAddress);
    property.setFblockId(fblockId);
    property.setInstanceId(instanceId);
    property.setPacket(packet);
    property.sendMessage(DTCP_RESULT);
}

void CGDSPSinkDTCPExchange::processStatus(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    switch (message.m_opType) {
    case DTCP_START_RESULT:
        onStatusStartResult(message);
        break;
    case DTCP_RESULT:
        onStatusResult(message);
        break;
    case DTCP_ERROR:
        onStatusError(message);
        break;
    default:
        trace.error(sDspDTCPStatus02xUndefined, message.m_opType);
        break;
    }
}

void CGDSPSinkDTCPExchange::onCipherStatusGet(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    trace.info(sDspDTCPCipherStatusGet);
    unsigned char number;
    CDTCPBuffer data = payload(message);
    data.readByte(number);
    trace.info(sSourceSinkNrD, number);
    if (!m_sink)
        hbAssertFailed(790, sCGDSPSinkDTCPExchangeCpp);
    else {
        CDTCPSinkCipherStatus &function = m_sink->cipherStatus();
        function.setSinkNumber(number);
        function.validate();
        function.request(DTCP_GET);
        trace.info(sSentToDtcpSinkSuccessfully);
    }
}

void CGDSPSinkDTCPExchange::onCipherStatusStatus(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    trace.info(sDspDTCPCipherStatusStatus);
    unsigned char number;
    unsigned char state;
    unsigned char key;
    unsigned char cipherError;
    CDTCPBuffer data = payload(message);
    data.readByte(number);
    data.readByte(state);
    data.readByte(key);
    data.readByte(cipherError);
    trace.info(sSourceSinkNrDStateDKeyD, number, state, key, cipherError);
    CDTCPSourceCipherStatus &property = m_source->m_cipherStatus;
    property.setSinkNumber(number);
    property.setState(state);
    property.setKey(key);
    property.setCipherError(cipherError);
    property.sendStatus(DTCP_RESULT);
    trace.info(sSentToOfDtcpSinkSuccessfully);
}

void CGDSPSinkDTCPExchange::processCipherStatus(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    switch (message.m_opType) {
    case DTCP_START_RESULT:
        onCipherStatusGet(message);
        break;
    case DTCP_RESULT:
        onCipherStatusStatus(message);
        break;
    case DTCP_ERROR:
        onCipherStatusError(message);
        break;
    default:
        trace.error(sDspDTCPStatus02xUndefined, message.m_opType);
        break;
    }
}

void CGDSPSinkDTCPExchange::processDSPMessage(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceOnStatusError);
    switch (message.m_functionId) {
    case DTCP_CONTROL_PACKET:
        processControlPacket(message);
        break;
    case DTCP_STATUS:
        processStatus(message);
        break;
    case DTCP_INFO:
        trace.info(sResponseDtcpInfoFromDsp);
        break;
    case DTCP_CIPHER_STATUS:
        processCipherStatus(message);
        break;
    default:
        trace.warning(sDspUnimplementedFunctionId03x, message.m_functionId);
        break;
    }
}

void CGDSPSinkDTCPExchange::processMessage(const CDSPMessageNotification &event)
{
    CHBTrace trace(&traceProcessMessage);
    char text[128] = {0};
    char byte[4] = {0};
    const CGMmeDSPMessage *message = &event.m_message;
    const unsigned char *bytes = message->m_bytes;
    trace.info(sMessageFromDSPLength, (unsigned char)(message->m_words * 4));
    unsigned char i;
    for (i = 0; i < (unsigned char)(message->m_words * 4); i++) {
        sprintf(byte, s02hX, bytes[i]);
        strcat(text, byte);
        if ((i & 31) == 31) {
            trace.info(sProcessEvent1, text);
            text[0] = 0;
        }
    }
    if (i & 31)
        trace.info(sProcessEvent2, text);
    if (m_sink) {
        if (m_sink->m_fblockId == message->m_fblockId || m_source->m_fblockId == message->m_fblockId) {
            trace.info(sInAnswer);
            processDSPMessage(*message);
        } else
            trace.error(sInvalidFBlockID, message->m_fblockId);
    } else
        trace.error(sNoLogDev, message->m_fblockId);
}

void CGDSPSinkDTCPExchange::sendMessage(const CGMmeDSPMessage &message)
{
    CHBTrace trace(&traceSendMessage);
    const unsigned char *bytes = message.m_bytes;
    int size = m_ipc.write(bytes, (unsigned char)(message.m_words * 4));
    trace.info(sMmeMostDevSendMessageToDSPLengthOfMessageDReturnCode,
               (unsigned char)(message.m_words * 4), size);
    if (size != (unsigned char)(message.m_words * 4)) {
        if (m_ipc.lastError())
            trace.error(sFailedToSendMessageRcI, size);
    } else {
        char line[128];
        memset(line, 0, sizeof(line));
        char text[4] = {0};
        unsigned char i;
        for (i = 0; i < (unsigned char)(message.m_words * 4); i++) {
            sprintf(text, s02hX, bytes[i]);
            strcat(line, text);
            if ((i & 31) == 31) {
                trace.info(sMmeMostDevSendMessageToDSP1, line);
                line[0] = 0;
            }
        }
        if (i & 31)
            trace.info(sMmeMostDevSendMessageToDSP2, line);
        trace.info(sMmeMostDevSendMessageToDSPSentSuccessfully);
    }
}
