/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 _ZN21CHBFunctionPropSingle22canCreateSTATUSMessageEv=0x08c6faac _ZN21CHBFunctionPropSingle11writeParamsEP16CHBMessageStreamP16CHBParameterList=0x08c6fd28 _ZN21CHBFunctionPropSingle14readSETMessageEP16CHBMessageStreami=0x08c6fda4 */
#include "CHBFunctionPropSingle.h"

extern const CHBTraceInfo traceWriteParams __asm__("d_09d0ab88");
extern const CHBTraceInfo traceReadSet __asm__("d_09d0abc4");
extern const CHBTraceInfo traceCanCreateStatus __asm__("d_09d0abd0");
extern const CHBTraceInfo traceSend __asm__("d_09d0abdc");
extern const unsigned char opTypeSet __asm__("d_09804df4");
extern const char msgStatusSet[] __asm__("s_09804df8");
extern const char msgStatusValid[] __asm__("s_09804e1c");
extern const char msgWriteError[] __asm__("s_09804e44");
extern const char msgSetRead[] __asm__("s_09804e5c");
extern const char msgTooLong[] __asm__("s_09804e98");
extern const char msgNotValid[] __asm__("s_09804eac");

static inline unsigned bytesLeft(const CHBMessageStream *stream)
{
    unsigned size = stream->m_size;
    unsigned position = stream->m_position;
    return size > position ? size - position : 0;
}

int CHBFunctionPropSingle::canCreateSTATUSMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanCreateStatus);
    if (m_statusMask.count() > 0) {
        if (m_statusMask.contains(m_statusParams.at(0), &m_statusParams)) {
            trace.info(msgStatusSet);
            m_196 = 1;
            result = 1;
        }
    }
    return result;
}

int CHBFunctionPropSingle::areValid(CHBParameterList *parameters)
{
    int result = 1;
    for (int i = 0; i < parameters->count(); i++) {
        if (!parameters->at(i)->isValidValue())
            result = 0;
    }
    return result;
}

int CHBFunctionPropSingle::send(int opType)
{
    int result = 0;
    CHBTrace trace(&traceSend);
    switch (opType) {
    case OPTYPE_STATUS:
        if (areValid(&m_statusParams) && supports(SUPPORTS_STATUS)) {
            trace.info(msgStatusValid);
            beforeStatus();
            CHBMessageStream stream;
            writeParams(&stream, &m_statusParams);
            int replyOnly = m_132;
            if (isReplyPending() || replyOnly) {
                sendMessage(&stream, OPTYPE_STATUS);
                m_replyPending = 0;
            }
            if (m_notifiable && (m_228 || !m_224) && !replyOnly)
                notifyReceivers(&stream, OPTYPE_STATUS);
            result = 1;
            statusSent();
            m_statusMask.clear();
        }
        break;
    case OPTYPE_ERROR:
        if (supports(SUPPORTS_ERROR) && m_errorPending && m_replyPending) {
            sendError(m_pendingErrorCode, m_pendingErrorInfo, m_receiver);
            m_replyPending = 0;
            result = 1;
        }
        break;
    }
    return result;
}

void CHBFunctionPropSingle::writeParams(CHBMessageStream *stream, CHBParameterList *parameters)
{
    CHBTrace trace(&traceWriteParams);
    int count = parameters->count();
    if (count > 0) {
        CHBParameter *parameter = parameters->at(0);
        if (!parameter->writeToStream(stream))
            trace.error(msgWriteError);
        return;
    }
}

void CHBFunctionPropSingle::readSETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadSet);
    if (supports(SUPPORTS_SET)) {
        CHBParameter *parameter = m_parameter;
        if (parameter->validateStream(stream)) {
            if (isCompletelyRead(stream)) {
                stream->m_position = 0;
                if (parameter->readFromStream(stream, 0)) {
                    trace.info(msgSetRead);
                    CHBFunctionEvent event(0);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_receiver = receiver;
                    event.m_8 = -1;
                    event.m_12 = -1;
                    notify(&event);
                }
            } else {
                trace.error(msgTooLong);
                sendLengthError(receiver);
            }
        } else if (m_repliesToSender) {
            int error = parameter->m_error;
            CHBMessageStream info;
            unsigned char position = 1;
            trace.warning(msgNotValid, error);
            switch (error) {
            case PARAMETER_BAD_LENGTH:
            case PARAMETER_OUT_OF_RANGE:
                info.writeByte(position);
                info.write(streamData(stream), stream->m_size - bytesLeft(stream));
                sendError(ERROR_WRONG_PARAMETER, info, receiver);
                break;
            case PARAMETER_BAD_STREAM:
                sendError(ERROR_INVALID_LENGTH, CHBMessageStream(), receiver);
                break;
            default:
                sendError(ERROR_FUNCTION_SPECIFIC, *stream, receiver);
                break;
            }
        } else {
            storeError(ERROR_FUNCTION_SPECIFIC, opTypeSet, stream);
            sendStoredError(OPTYPE_ERROR, receiver);
        }
    } else if (m_repliesToSender) {
        CHBMessageStream info;
        info.writeByte(opTypeSet);
        sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
    } else {
        storeError(ERROR_FUNCTION_SPECIFIC, opTypeSet, stream);
        sendStoredError(OPTYPE_ERROR, receiver);
    }
}
