/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 _ZN10MOSTHeaderC1Eiiiiit=0x0808d18c _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK16CHBMessageStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN21CHBFunctionPropRecord22canCreateSTATUSMessageEv=0x08c70de0 _ZN21CHBFunctionPropRecord11writeParamsEP16CHBMessageStreamP16CHBParameterList=0x08c70edc _ZN21CHBFunctionPropRecord14readSETMessageEP16CHBMessageStreami=0x08c70fe8 _ZN21CHBFunctionPropRecord17readSETGETMessageEP16CHBMessageStreami=0x08c71474 _ZN21CHBFunctionPropRecord14readGETMessageEP16CHBMessageStreami=0x08c718d8 _ZN21CHBFunctionPropRecord14readINCMessageEP16CHBMessageStreami=0x08c71b64 _ZN21CHBFunctionPropRecord14readDECMessageEP16CHBMessageStreami=0x08c71d2c _ZN21CHBFunctionPropRecord16sendAutoStatusAtEiihh=0x08c71f14 */
#include "CHBFunctionPropRecord.h"

extern const CHBTraceInfo traceWriteParams __asm__("d_09d0abe8");
extern const CHBTraceInfo traceSendAutoStatus __asm__("d_09d0abf4");
extern const CHBTraceInfo traceReadDec __asm__("d_09d0ac00");
extern const CHBTraceInfo traceReadInc __asm__("d_09d0ac0c");
extern const CHBTraceInfo traceReadGet __asm__("d_09d0ac18");
extern const CHBTraceInfo traceReadSetGet __asm__("d_09d0ac24");
extern const CHBTraceInfo traceReadSet __asm__("d_09d0ac30");
extern const CHBTraceInfo traceCanCreateStatus __asm__("d_09d0ac3c");
extern const unsigned char opTypeGet __asm__("d_09805298");
extern const char msgParameterSet[] __asm__("s_0980529c");
extern const char msgRecordSet[] __asm__("s_098052c4");
extern const char msgWriteError[] __asm__("s_09805314");
extern const char msgTooShort[] __asm__("s_0980532c");
extern const char msgTooLong[] __asm__("s_09805340");
extern const char msgReadError[] __asm__("s_09805354");
extern const char msgSetRead[] __asm__("s_0980536c");
extern const char msgValidateError[] __asm__("s_0980539c");
extern const char msgSetParameterRead[] __asm__("s_098053b8");
extern const char msgSetGetRead[] __asm__("s_098053e4");
extern const char msgParameterNotRead[] __asm__("s_09805418");
extern const char msgSetGetParameterRead[] __asm__("s_09805434");
extern const char msgGetTooLong[] __asm__("s_09805464");
extern const char msgAutoStatusForGetSent[] __asm__("s_09805474");
extern const char msgAutoStatusForGetNotSent[] __asm__("s_09805490");
extern const char msgIncDecTooShort[] __asm__("s_098054b4");
extern const char msgIncRead[] __asm__("s_098054c8");
extern const char msgDecRead[] __asm__("s_098054fc");
extern const char msgInitialErrorSent[] __asm__("s_09805588");
extern const char msgAutoStatusSent[] __asm__("s_098055b0");

static inline unsigned bytesLeft(const CHBMessageStream *stream)
{
    unsigned size = stream->m_size;
    unsigned position = stream->m_position;
    return size > position ? size - position : 0;
}

int CHBFunctionPropRecord::canCreateSTATUSMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanCreateStatus);
    if (supports(SUPPORTS_STATUS) && m_statusMask.count() > 0) {
        if (m_statusMask.count() == 1) {
            unsigned position = m_statusParams.indexOf(m_statusMask.first(&m_statusParams)) + 1;
            if (position <= 255) {
                m_posX = position;
                result = 1;
                trace.info(msgParameterSet, position);
            }
        } else if (m_statusParams.count() == m_statusMask.count()) {
            m_posX = 0;
            result = 1;
            m_196 = 1;
            trace.info(msgRecordSet);
        }
    }
    return result;
}

void CHBFunctionPropRecord::writeParams(CHBMessageStream *stream, CHBParameterList *parameters)
{
    CHBTrace trace(&traceWriteParams);
    if (m_posX != 0) {
        stream->write(&m_posX, 1);
        stream->write(&m_posY, 1);
        if (parameters->count() > 0) {
            if (!parameters->at(m_posX - 1)->writeToStream(stream))
                trace.error(msgWriteError, m_posX - 1);
        }
    } else {
        stream->write(&m_posX, 1);
        stream->write(&m_posY, 1);
        for (int i = 0; i < parameters->count(); i++) {
            if (!parameters->at(i)->writeToStream(stream))
                trace.error(msgWriteError, i);
        }
    }
}

void CHBFunctionPropRecord::readSETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadSet);
    if (supports(SUPPORTS_SET)) {
        int i = 0;
        unsigned char posX = 0;
        unsigned char posY = 0;
        unsigned short position;
        unsigned start = 0;
        unsigned end = 0;
        int valid = 1;
        if (stream->m_size < 2u) {
            trace.error(msgTooShort);
            if (m_repliesToSender) {
                CHBMessageStream info;
                sendError(ERROR_INVALID_LENGTH, info, receiver);
                return;
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet);
                sendStoredError(OPTYPE_ERROR, receiver);
                return;
            }
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        if (posX == 0) {
            for (i = 0; valid && i < m_setParams.count(); i++) {
                start = stream->m_size - bytesLeft(stream);
                valid = m_setParams.at(i)->validateStream(stream);
                end = stream->m_size - bytesLeft(stream);
            }
            if (valid) {
                if (!isCompletelyRead(stream)) {
                    trace.error(msgTooLong);
                    sendLengthError(receiver);
                    return;
                }
                stream->m_position = !valid;
                stream->read(&position, 2);
                for (i = 0; i < m_setParams.count(); i++) {
                    if (!m_setParams.at(i)->readFromStream(stream, 0))
                        trace.error(msgReadError, i);
                }
                trace.info(msgSetRead);
                CHBFunctionEvent event(OPTYPE_SET);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = -1;
                event.m_receiver = receiver;
                notify(&event);
            } else {
                trace.warning(msgValidateError, i - 1);
                CHBParameter *parameter = m_setParams.at(i - 1);
                sendParameterError(parameter->m_error, i + 2, OPTYPE_SET, receiver, stream, start, end);
            }
        } else if (posX <= m_paramCount) {
            start = stream->m_size - bytesLeft(stream);
            if (m_setParams.at(posX - 1)->validateStream(stream)) {
                if (!isCompletelyRead(stream)) {
                    trace.error(msgTooLong);
                    sendLengthError(receiver);
                    return;
                }
                stream->m_position = 0;
                stream->read(&position, 2);
                if (!m_setParams.at(posX - 1)->readFromStream(stream, 0))
                    trace.error(msgReadError, posX - 1);
                trace.info(msgSetParameterRead, posX - 1);
                CHBFunctionEvent event(OPTYPE_SET);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = posX - 1;
                event.m_receiver = receiver;
                notify(&event);
            } else {
                trace.warning(msgValidateError, posX - 1);
                end = stream->m_size - bytesLeft(stream);
                CHBParameter *parameter = m_setParams.at(posX - 1);
                sendParameterError(parameter->m_error, 3, OPTYPE_SET, receiver, stream, start, end);
            }
        } else {
            sendOpTypeError(ERROR_FUNCTION_SPECIFIC, OPTYPE_SET, receiver, stream);
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_SET, receiver, stream);
    }
}

void CHBFunctionPropRecord::readSETGETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadSetGet);
    if (supports(SUPPORTS_SETGET)) {
        int i = 0;
        unsigned char posX = 0;
        unsigned char posY = 0;
        unsigned short position;
        unsigned start = 0;
        unsigned end = 0;
        int valid = 1;
        if (stream->m_size < 2u) {
            trace.error(msgTooShort);
            if (m_repliesToSender) {
                CHBMessageStream info;
                sendError(ERROR_INVALID_LENGTH, info, receiver);
                return;
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet);
                sendStoredError(OPTYPE_ERROR, receiver);
                return;
            }
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        if (posX == 0) {
            for (i = 0; valid && i < m_setGetParams.count(); i++) {
                start = stream->m_size - bytesLeft(stream);
                valid = m_setGetParams.at(i)->validateStream(stream);
                end = stream->m_size - bytesLeft(stream);
            }
            if (valid) {
                if (!isCompletelyRead(stream)) {
                    sendLengthError(receiver);
                    return;
                }
                stream->m_position = !valid;
                stream->read(&position, 2);
                for (i = 0; i < m_setGetParams.count(); i++) {
                    if (!m_setGetParams.at(i)->readFromStream(stream, 0))
                        trace.error(msgReadError, i);
                }
                trace.info(msgSetGetRead);
                CHBFunctionEvent event(OPTYPE_SETGET);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = -1;
                event.m_receiver = receiver;
                notify(&event);
            } else {
                trace.warning(msgValidateError, i);
                CHBParameter *parameter = m_setGetParams.at(i - 1);
                sendParameterError(parameter->m_error, i + 2, OPTYPE_SETGET, receiver, stream, start, end);
            }
        } else if (posX <= m_paramCount) {
            start = stream->m_size - bytesLeft(stream);
            if (m_setGetParams.at(posX - 1)->validateStream(stream)) {
                if (!isCompletelyRead(stream)) {
                    sendLengthError(receiver);
                    return;
                }
                stream->m_position = 0;
                stream->read(&position, 2);
                if (!m_setGetParams.at(posX - 1)->readFromStream(stream, 0))
                    trace.error(msgParameterNotRead, posX - 1);
                trace.info(msgSetGetParameterRead, posX - 1);
                CHBFunctionEvent event(OPTYPE_SETGET);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = posX - 1;
                event.m_receiver = receiver;
                notify(&event);
            } else {
                trace.warning(msgValidateError, posX - 1);
                end = stream->m_size - bytesLeft(stream);
                CHBParameter *parameter = m_setGetParams.at(posX - 1);
                sendParameterError(parameter->m_error, 3, OPTYPE_SETGET, receiver, stream, start, end);
            }
        } else {
            sendOpTypeError(ERROR_FUNCTION_SPECIFIC, OPTYPE_SETGET, receiver, stream);
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_SETGET, receiver, stream);
    }
}

void CHBFunctionPropRecord::readGETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadGet);
    unsigned char posX = 0;
    unsigned char posY = 0;
    if (supports(SUPPORTS_GET)) {
        if (stream->m_size != 2) {
            trace.error(msgGetTooLong);
            if (m_repliesToSender) {
                CHBMessageStream info;
                sendError(ERROR_INVALID_LENGTH, info, receiver);
                return;
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet);
                sendStoredError(OPTYPE_ERROR, receiver);
                return;
            }
        }
        stream->readBytes(&posX, 1);
        stream->readBytes(&posY, 1);
        if (m_autoStatus) {
            if (sendAutoStatusAt(receiver, 1, posX, posY))
                trace.info(msgAutoStatusForGetSent);
            else
                trace.info(msgAutoStatusForGetNotSent);
        } else if (posX > m_paramCount) {
            if (m_repliesToSender) {
                CHBMessageStream info;
                unsigned char position = 1;
                info.writeByte(position);
                info.writeByte(posX);
                sendError(ERROR_WRONG_PARAMETER, info, receiver);
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet, stream);
                sendStoredError(OPTYPE_ERROR, receiver);
            }
        } else {
            CHBFunctionEvent event(OPTYPE_GET);
            unsigned short device = block()->address();
            event.m_device = device;
            event.m_functionId = m_functionId;
            event.m_8 = -1;
            event.m_12 = posX - 1;
            event.m_receiver = receiver;
            notify(&event);
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_GET, receiver, stream);
    }
}

void CHBFunctionPropRecord::readINCMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadInc);
    unsigned char posX = 0;
    unsigned char posY = 0;
    unsigned short position;
    if (supports(SUPPORTS_INC)) {
        if (stream->m_size < 2u) {
            trace.error(msgIncDecTooShort);
            sendOpTypeError(ERROR_INVALID_LENGTH, OPTYPE_INC, receiver);
            return;
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        CHBParameter *parameter = m_incParams.at(0);
        unsigned start = stream->m_size - bytesLeft(stream);
        if (parameter) {
            if (parameter->validateStream(stream)) {
                stream->m_position = 0;
                stream->read(&position, 2);
                if (parameter->readFromStream(stream, 0)) {
                    trace.info(msgIncRead);
                    CHBFunctionEvent event(OPTYPE_INC);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = -1;
                    event.m_12 = posX - 1;
                    event.m_receiver = receiver;
                    notify(&event);
                }
            } else {
                sendParameterError(parameter->m_error, 3, OPTYPE_INC, receiver, stream, start, stream->m_size - bytesLeft(stream));
            }
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_INC, receiver, stream);
    }
}

void CHBFunctionPropRecord::readDECMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadDec);
    unsigned char posX = 0;
    unsigned char posY = 0;
    unsigned short position;
    if (supports(SUPPORTS_DEC)) {
        if (stream->m_size < 2u) {
            trace.error(msgIncDecTooShort);
            sendOpTypeError(ERROR_INVALID_LENGTH, OPTYPE_DEC, receiver);
            return;
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        CHBParameter *parameter = m_decParams.at(0);
        unsigned start = stream->m_size - bytesLeft(stream);
        if (parameter) {
            if (parameter->validateStream(stream)) {
                stream->m_position = 0;
                stream->read(&position, 2);
                if (parameter->readFromStream(stream, 0)) {
                    trace.info(msgDecRead);
                    CHBFunctionEvent event(OPTYPE_DEC);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = -1;
                    event.m_12 = posX - 1;
                    event.m_receiver = receiver;
                    notify(&event);
                }
            } else {
                sendParameterError(parameter->m_error, 3, OPTYPE_DEC, receiver, stream, start, stream->m_size - bytesLeft(stream));
            }
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_DEC, receiver, stream);
    }
}

int CHBFunctionPropRecord::sendAutoStatusAt(int receiver, int single, unsigned char posX, unsigned char posY)
{
    int result = 0;
    CHBTrace trace(&traceSendAutoStatus);
    if (isErrorPending() && !single) {
        trace.info(msgInitialErrorSent);
        sendError(m_pendingErrorCode, m_pendingErrorInfo, receiver);
        m_errorPending = 1;
        result = 1;
    } else if (m_196 && m_block) {
        int fblock = m_block->m_fblockId;
        int instance = m_block->m_instanceId;
        CHBMessageStream stream;
        int opType = OPTYPE_STATUS;
        if (posX > m_paramCount) {
            unsigned char info = ERROR_WRONG_PARAMETER;
            stream.write(&info, 1);
            info = 1;
            stream.write(&info, 1);
            stream.write(&posX, 1);
            opType = OPTYPE_ERROR;
        } else {
            m_posX = posX;
            m_posY = posY;
            trace.info(msgAutoStatusSent, posX, posY);
            writeParams(&stream, &m_statusParams);
        }
        unsigned short length = stream.m_size;
        MOSTHeader header((unsigned short)receiver, fblock, instance, m_functionId, opType, length);
        CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, m_priority, m_retries));
        event->post(currentThread(), queueAddress((unsigned)receiver >> 16));
        result = 1;
    } else if (single) {
        sendStoredError(16, receiver);
    }
    return result;
}
