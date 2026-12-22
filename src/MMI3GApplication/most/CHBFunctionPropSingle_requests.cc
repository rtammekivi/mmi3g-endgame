/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 _ZN21CHBFunctionPropSingle17readSETGETMessageEP16CHBMessageStreami=0x08c700ac _ZN21CHBFunctionPropSingle14readGETMessageEP16CHBMessageStreami=0x08c703b4 _ZN21CHBFunctionPropSingle14readINCMessageEP16CHBMessageStreami=0x08c70550 _ZN21CHBFunctionPropSingle14readDECMessageEP16CHBMessageStreami=0x08c70858 */
#include "CHBFunctionPropSingle.h"

extern const CHBTraceInfo traceReadDec __asm__("d_09d0ab94");
extern const CHBTraceInfo traceReadInc __asm__("d_09d0aba0");
extern const CHBTraceInfo traceReadGet __asm__("d_09d0abac");
extern const CHBTraceInfo traceReadSetGet __asm__("d_09d0abb8");
extern const unsigned char opTypeDec __asm__("d_09804df0");
extern const unsigned char opTypeInc __asm__("d_09804df1");
extern const unsigned char opTypeGet __asm__("d_09804df2");
extern const unsigned char opTypeSetGet __asm__("d_09804df3");
extern const char msgTooLong[] __asm__("s_09804e98");
extern const char msgNotValid[] __asm__("s_09804eac");
extern const char msgSetGetRead[] __asm__("s_09804ed0");
extern const char msgAutoStatusSent[] __asm__("s_09804f10");
extern const char msgAutoStatusNotSent[] __asm__("s_09804f2c");
extern const char msgToLong[] __asm__("s_09804f50");
extern const char msgIncRead[] __asm__("s_09804f60");
extern const char msgDecRead[] __asm__("s_09804f9c");

static inline unsigned bytesLeft(const CHBMessageStream *stream)
{
    unsigned size = stream->m_size;
    unsigned position = stream->m_position;
    return size > position ? size - position : 0;
}

void CHBFunctionPropSingle::readSETGETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadSetGet);
    if (supports(SUPPORTS_SETGET)) {
        CHBParameter *parameter = m_setGetParameter;
        if (parameter->validateStream(stream)) {
            if (isCompletelyRead(stream)) {
                stream->m_position = 0;
                if (parameter->readFromStream(stream, 0)) {
                    trace.info(msgSetGetRead);
                    CHBFunctionEvent event(OPTYPE_SETGET);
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
            storeError(ERROR_FUNCTION_SPECIFIC, opTypeSetGet, stream);
            sendStoredError(OPTYPE_ERROR, receiver);
        }
    } else if (m_repliesToSender) {
        CHBMessageStream info;
        info.writeByte(opTypeSetGet);
        sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
    } else {
        storeError(ERROR_FUNCTION_SPECIFIC, opTypeSetGet, stream);
        sendStoredError(OPTYPE_ERROR, receiver);
    }
}

void CHBFunctionPropSingle::readGETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadGet);
    if (supports(SUPPORTS_GET)) {
        if (isCompletelyRead(stream)) {
            if (m_autoStatus) {
                if (sendAutoStatus(receiver, 1))
                    trace.info(msgAutoStatusSent);
                else
                    trace.info(msgAutoStatusNotSent);
            } else {
                CHBFunctionEvent event(OPTYPE_GET);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_receiver = receiver;
                event.m_8 = -1;
                event.m_12 = -1;
                notify(&event);
            }
        } else {
            trace.error(msgToLong);
            sendLengthError(receiver);
        }
    } else if (m_repliesToSender) {
        CHBMessageStream info;
        info.writeByte(opTypeGet);
        sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
    } else {
        m_errorCode = ERROR_FUNCTION_SPECIFIC;
        m_errorInfo.clear();
        m_errorInfo.writeByte(opTypeGet);
        sendStoredError(OPTYPE_ERROR, receiver);
    }
}

void CHBFunctionPropSingle::readINCMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadInc);
    if (supports(SUPPORTS_INC)) {
        CHBParameter *parameter = m_incParameter;
        if (parameter->validateStream(stream)) {
            if (isCompletelyRead(stream)) {
                stream->m_position = 0;
                if (parameter->readFromStream(stream, 0)) {
                    trace.info(msgIncRead);
                    CHBFunctionEvent event(OPTYPE_INC);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_receiver = receiver;
                    event.m_8 = -1;
                    event.m_12 = -1;
                    notify(&event);
                }
            } else {
                trace.error(msgToLong);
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
            storeError(ERROR_FUNCTION_SPECIFIC, opTypeInc, stream);
            sendStoredError(OPTYPE_ERROR, receiver);
        }
    } else if (m_repliesToSender) {
        CHBMessageStream info;
        info.writeByte(opTypeInc);
        sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
    } else {
        storeError(ERROR_FUNCTION_SPECIFIC, opTypeInc, stream);
        sendStoredError(OPTYPE_ERROR, receiver);
    }
}

void CHBFunctionPropSingle::readDECMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadDec);
    if (supports(SUPPORTS_DEC)) {
        CHBParameter *parameter = m_decParameter;
        if (parameter->validateStream(stream)) {
            if (isCompletelyRead(stream)) {
                stream->m_position = 0;
                if (parameter->readFromStream(stream, 0)) {
                    trace.info(msgDecRead);
                    CHBFunctionEvent event(OPTYPE_DEC);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_receiver = receiver;
                    event.m_8 = -1;
                    event.m_12 = -1;
                    notify(&event);
                }
            } else {
                trace.error(msgToLong);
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
            storeError(ERROR_FUNCTION_SPECIFIC, opTypeDec, stream);
            sendStoredError(OPTYPE_ERROR, receiver);
        }
    } else if (m_repliesToSender) {
        CHBMessageStream info;
        info.writeByte(opTypeDec);
        sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
    } else {
        storeError(ERROR_FUNCTION_SPECIFIC, opTypeDec, stream);
        sendStoredError(OPTYPE_ERROR, receiver);
    }
}
