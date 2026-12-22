/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 */
#include "CHBFunctionPropUnclassified.h"

extern const CHBTraceInfo traceReadDec __asm__("d_09a6ba70");
extern const CHBTraceInfo traceReadInc __asm__("d_09a6ba7c");
extern const CHBTraceInfo traceReadGet __asm__("d_09a6ba88");
extern const CHBTraceInfo traceReadSetGet __asm__("d_09a6ba94");
extern const CHBTraceInfo traceReadSet __asm__("d_09a6baa0");
extern const unsigned char opTypeDec __asm__("d_093d8dcc");
extern const unsigned char opTypeInc __asm__("d_093d8dcd");
extern const unsigned char opTypeGet __asm__("d_093d8dce");
extern const unsigned char opTypeSetGet __asm__("d_093d8dcf");
extern const unsigned char opTypeSet __asm__("d_093d8dd0");
extern const CHBTraceInfo traceSend __asm__("d_09a6bab8");
extern const char msgStatusValid[] __asm__("s_093d8dd4");
extern const char msgSetValid[] __asm__("s_093d8e54");
extern const char msgReadError[] __asm__("s_093d8e80");
extern const char msgValidateError[] __asm__("s_093d8e9c");
extern const char msgSetGetValid[] __asm__("s_093d8eb8");
extern const char msgAutoStatusSent[] __asm__("s_093d8ee8");
extern const char msgAutoStatusNotSent[] __asm__("s_093d8f14");
extern const char msgGetValid[] __asm__("s_093d8f48");
extern const char msgIncValid[] __asm__("s_093d8f74");
extern const char msgDecValid[] __asm__("s_093d8fac");

static inline unsigned bytesLeft(const CHBMessageStream *stream)
{
    unsigned size = stream->m_size;
    unsigned position = stream->m_position;
    return size > position ? size - position : 0;
}

void CHBFunctionPropUnclassified::readSETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadSet);
    if (supports(SUPPORTS_SET)) {
        int valid = 1;
        unsigned start = 0;
        unsigned end = 0;
        int i = 0;
        for (; valid && i < m_setParams.count(); i++) {
            start = stream->m_size - bytesLeft(stream);
            valid = m_setParams.at(i)->validateStream(stream);
            end = stream->m_size - bytesLeft(stream);
        }
        if (valid) {
            if (!isCompletelyRead(stream)) {
                sendLengthError(receiver);
                return;
            }
            trace.info(msgSetValid);
            stream->m_position = 0;
            for (i = 0; i < m_setParams.count(); i++) {
                if (!m_setParams.at(i)->readFromStream(stream, 0))
                    trace.error(msgReadError, i);
            }
            CHBFunctionEvent event(OPTYPE_SET);
            unsigned short device = block()->address();
            event.m_device = device;
            event.m_functionId = m_functionId;
            event.m_8 = -1;
            event.m_12 = -1;
            event.m_receiver = receiver;
            notify(&event);
        } else {
            trace.warning(msgValidateError, i);
            if (m_repliesToSender) {
                int error = m_setParams.at(i - 1)->m_error;
                CHBMessageStream info;
                unsigned char position = i;
                switch (error) {
                case PARAMETER_BAD_LENGTH:
                case PARAMETER_OUT_OF_RANGE:
                    info.writeByte(position);
                    if (end > start)
                        info.write(static_cast<const char *>(streamData(stream)) + start, end - start);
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

void CHBFunctionPropUnclassified::readSETGETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadSetGet);
    if (supports(SUPPORTS_SETGET)) {
        int valid = 1;
        unsigned start = 0;
        unsigned end = 0;
        int i = 0;
        for (; valid && i < m_setGetParams.count(); i++) {
            start = stream->m_size - bytesLeft(stream);
            valid = m_setGetParams.at(i)->validateStream(stream);
            end = stream->m_size - bytesLeft(stream);
        }
        if (valid) {
            if (!isCompletelyRead(stream)) {
                sendLengthError(receiver);
                return;
            }
            trace.info(msgSetGetValid);
            stream->m_position = 0;
            for (i = 0; i < m_setGetParams.count(); i++) {
                if (!m_setGetParams.at(i)->readFromStream(stream, 0))
                    trace.error(msgReadError, i);
            }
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
            if (m_repliesToSender) {
                int error = m_setGetParams.at(i - 1)->m_error;
                CHBMessageStream info;
                unsigned char position = i;
                switch (error) {
                case PARAMETER_BAD_LENGTH:
                case PARAMETER_OUT_OF_RANGE:
                    info.writeByte(position);
                    if (end > start)
                        info.write(static_cast<const char *>(streamData(stream)) + start, end - start);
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

void CHBFunctionPropUnclassified::readGETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadGet);
    if (supports(SUPPORTS_GET)) {
        int valid = 1;
        unsigned start = 0;
        unsigned end = 0;
        int i = 0;
        for (; valid && i < m_getParams.count(); i++) {
            start = stream->m_size - bytesLeft(stream);
            valid = m_getParams.at(i)->validateStream(stream);
            end = stream->m_size - bytesLeft(stream);
        }
        if (valid) {
            if (!isCompletelyRead(stream)) {
                sendLengthError(receiver);
                return;
            }
            stream->m_position = 0;
            for (i = 0; i < m_getParams.count(); i++) {
                if (!m_getParams.at(i)->readFromStream(stream, 0))
                    trace.error(msgReadError, i);
            }
            if (m_autoStatus && m_getParams.count() == 0) {
                if (sendAutoStatus(receiver, 1))
                    trace.info(msgAutoStatusSent);
                else
                    trace.info(msgAutoStatusNotSent);
            } else {
                trace.info(msgGetValid);
                CHBFunctionEvent event(OPTYPE_GET);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = -1;
                event.m_receiver = receiver;
                notify(&event);
            }
        } else {
            trace.warning(msgValidateError, i);
            if (m_repliesToSender) {
                int error = m_getParams.at(i - 1)->m_error;
                CHBMessageStream info;
                unsigned char position = i;
                switch (error) {
                case PARAMETER_BAD_LENGTH:
                case PARAMETER_OUT_OF_RANGE:
                    info.writeByte(position);
                    if (end > start)
                        info.write(static_cast<const char *>(streamData(stream)) + start, end - start);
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
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet, stream);
                sendStoredError(OPTYPE_ERROR, receiver);
            }
        }
    } else if (m_repliesToSender) {
        CHBMessageStream info;
        info.writeByte(opTypeGet);
        sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
    } else {
        storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet, stream);
        sendStoredError(OPTYPE_ERROR, receiver);
    }
}

void CHBFunctionPropUnclassified::readINCMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadInc);
    if (supports(SUPPORTS_INC)) {
        int valid = 1;
        unsigned start = 0;
        unsigned end = 0;
        int i = 0;
        for (; valid && i < m_incParams.count(); i++) {
            start = stream->m_size - bytesLeft(stream);
            valid = m_incParams.at(i)->validateStream(stream);
            end = stream->m_size - bytesLeft(stream);
        }
        if (valid) {
            if (!isCompletelyRead(stream)) {
                sendLengthError(receiver);
                return;
            }
            trace.info(msgIncValid);
            stream->m_position = 0;
            for (i = 0; i < m_incParams.count(); i++) {
                if (!m_incParams.at(i)->readFromStream(stream, 0))
                    trace.error(msgReadError, i);
            }
            CHBFunctionEvent event(OPTYPE_INC);
            unsigned short device = block()->address();
            event.m_device = device;
            event.m_functionId = m_functionId;
            event.m_8 = -1;
            event.m_12 = -1;
            event.m_receiver = receiver;
            notify(&event);
        } else {
            trace.warning(msgValidateError, i);
            if (m_repliesToSender) {
                int error = m_incParams.at(i - 1)->m_error;
                CHBMessageStream info;
                unsigned char position = i;
                switch (error) {
                case PARAMETER_BAD_LENGTH:
                case PARAMETER_OUT_OF_RANGE:
                    info.writeByte(position);
                    if (end > start)
                        info.write(static_cast<const char *>(streamData(stream)) + start, end - start);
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

void CHBFunctionPropUnclassified::readDECMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadDec);
    if (supports(SUPPORTS_DEC)) {
        int valid = 1;
        unsigned start = 0;
        unsigned end = 0;
        int i = 0;
        for (; valid && i < m_decParams.count(); i++) {
            start = stream->m_size - bytesLeft(stream);
            valid = m_decParams.at(i)->validateStream(stream);
            end = stream->m_size - bytesLeft(stream);
        }
        if (valid) {
            if (!isCompletelyRead(stream)) {
                sendLengthError(receiver);
                return;
            }
            trace.info(msgDecValid);
            stream->m_position = 0;
            for (i = 0; i < m_decParams.count(); i++) {
                if (!m_decParams.at(i)->readFromStream(stream, 0))
                    trace.error(msgReadError, i);
            }
            CHBFunctionEvent event(OPTYPE_DEC);
            unsigned short device = block()->address();
            event.m_device = device;
            event.m_functionId = m_functionId;
            event.m_8 = -1;
            event.m_12 = -1;
            event.m_receiver = receiver;
            notify(&event);
        } else {
            trace.warning(msgValidateError, i);
            if (m_repliesToSender) {
                int error = m_decParams.at(i - 1)->m_error;
                CHBMessageStream info;
                unsigned char position = i;
                switch (error) {
                case PARAMETER_BAD_LENGTH:
                case PARAMETER_OUT_OF_RANGE:
                    info.writeByte(position);
                    if (end > start)
                        info.write(static_cast<const char *>(streamData(stream)) + start, end - start);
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

int CHBFunctionPropUnclassified::send(int opType)
{
    int result = 0;
    CHBTrace trace(&traceSend);
    switch (opType) {
    case OPTYPE_STATUS:
        if (areValid(&m_statusParams) && supports(SUPPORTS_STATUS)) {
            beforeStatus();
            trace.info(msgStatusValid);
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
