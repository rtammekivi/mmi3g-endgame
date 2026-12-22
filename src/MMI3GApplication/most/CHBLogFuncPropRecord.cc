/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _ZN20CHBLogFuncPropRecord19canCreateSETMessageEv=0x08c5bd10 _ZN20CHBLogFuncPropRecord22canCreateSETGETMessageEv=0x08c5bdf4 _ZN20CHBLogFuncPropRecord19canCreateGETMessageEv=0x08c5bf14 _ZN20CHBLogFuncPropRecord11writeParamsEP16CHBMessageStreamP16CHBParameterList=0x08c5c110 _ZN20CHBLogFuncPropRecord17readSTATUSMessageEP16CHBMessageStream=0x08c5c238 */
#include "CHBLogFuncPropRecord.h"

extern const CHBTraceInfo traceCanSet __asm__("d_09d0a8a0");
extern const CHBTraceInfo traceCanSetGet __asm__("d_09d0a894");
extern const CHBTraceInfo traceCanGet __asm__("d_09d0a888");
extern const CHBTraceInfo traceWriteParams __asm__("d_09d0a870");
extern const CHBTraceInfo traceReadStatus __asm__("d_09d0a87c");
extern const CHBTraceInfo traceSend __asm__("d_09d0a8ac");
extern const char msgSetElement[] __asm__("s_098021b4");
extern const char msgSetRecord[] __asm__("s_098021d4");
extern const char msgSetGetElement[] __asm__("s_098021e8");
extern const char msgSetGetRecord[] __asm__("s_0980220c");
extern const char msgGetElement[] __asm__("s_09802220");
extern const char msgGetRecord[] __asm__("s_09802240");
extern const char msgWriteError[] __asm__("s_09802254");
extern const char msgValidateError[] __asm__("s_0980226c");
extern const char msgReadRecord[] __asm__("s_09802288");
extern const char msgReadError[] __asm__("s_0980229c");
extern const char msgReadElement[] __asm__("s_098022b4");
extern const char msgSet[] __asm__("s_098022d4");
extern const char msgSetGet[] __asm__("s_098022ec");
extern const char msgGet[] __asm__("s_09802304");
extern const char msgInc[] __asm__("s_0980231c");
extern const char msgDec[] __asm__("s_09802334");

int CHBLogFuncPropRecord::canCreateSETMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanSet);
    if (supports(SUPPORTS_SET) && m_setMask.count() > 0) {
        if (m_setMask.count() == 1) {
            unsigned position = m_setParams.indexOf(m_setMask.first(&m_setParams)) + 1;
            if (position < 256) {
                m_posX = position;
                result = 1;
                trace.info(msgSetElement, m_posX);
            }
        } else if (m_setParams.count() == m_setMask.count()) {
            m_posX = 0;
            result = 1;
            trace.info(msgSetRecord);
        }
    }
    return result;
}

int CHBLogFuncPropRecord::canCreateSETGETMessage()
{
    CHBTrace trace(&traceCanSetGet);
    int result = 0;
    if (supports(SUPPORTS_SETGET) && m_setMask.count() > 0 && m_getMask.count() > 0
        && m_setMask.count() == m_getMask.count()) {
        if (m_setMask.count() == 1) {
            if (m_setMask.first(&m_setGetParams) == m_getMask.first(&m_setGetParams)) {
                unsigned position = m_setGetParams.indexOf(m_setMask.first(&m_setGetParams)) + 1;
                if (position < 256) {
                    m_posX = position;
                    trace.info(msgSetGetElement, position);
                    result = 1;
                }
            }
        } else if (m_setGetParams.count() == m_setMask.count()) {
            m_posX = 0;
            trace.info(msgSetGetRecord);
            result = 1;
        }
    }
    return result;
}

int CHBLogFuncPropRecord::canCreateGETMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanGet);
    if (supports(SUPPORTS_GET) && m_getMask.count() > 0) {
        if (m_getMask.count() == 1) {
            unsigned position = m_statusParams.indexOf(m_getMask.first(&m_statusParams)) + 1;
            if (position < 256) {
                m_posX = position;
                trace.info(msgGetElement, m_posX);
                result = 1;
            }
        } else if (m_statusParams.count() == m_getMask.count()) {
            m_posX = 0;
            result = 1;
            trace.info(msgGetRecord);
        }
    }
    return result;
}

void CHBLogFuncPropRecord::writeParams(CHBMessageStream *stream, CHBParameterList *parameters)
{
    CHBTrace trace(&traceWriteParams);
    if (m_posX != 0 && parameters != &m_incParams && parameters != &m_decParams) {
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

void CHBLogFuncPropRecord::readSTATUSMessage(CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadStatus);
    if (supports(SUPPORTS_STATUS)) {
        int i = 0;
        unsigned char posX = 0;
        unsigned char posY = 0;
        unsigned short position;
        int valid = 1;
        if (stream->m_size < 2u) {
            sendError(OPTYPE_ERRORACK, ERROR_INVALID_LENGTH, CHBMessageStream());
            return;
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        if (posX == 0) {
            while (valid && i < m_statusParams.count()) {
                valid = m_statusParams.at(i)->validateStream(stream);
                if (!valid)
                    trace.warning(msgValidateError, i);
                i++;
            }
            if (valid) {
                trace.info(msgReadRecord);
                stream->m_position = 0;
                stream->read(&position, 2);
                for (int j = 0; j < m_statusParams.count(); j++) {
                    if (!m_statusParams.at(j)->readFromStream(stream, 0))
                        trace.error(msgReadError, j);
                }
                CHBLogFuncEvent event(1);
                unsigned short device = this->device()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = -1;
                notify(&event);
            } else {
                switch (m_statusParams.at(i - 1)->m_error) {
                case PARAMETER_BAD_LENGTH:
                    sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, 1);
                    break;
                case PARAMETER_OUT_OF_RANGE:
                    sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, 1);
                    break;
                case PARAMETER_BAD_STREAM:
                    sendError(OPTYPE_ERRORACK, ERROR_INVALID_LENGTH, CHBMessageStream());
                    break;
                default:
                    sendError(OPTYPE_ERRORACK, ERROR_FUNCTION_SPECIFIC, *stream);
                    break;
                }
            }
        } else if (posX <= m_paramCount) {
            if (m_statusParams.at(posX - 1)->validateStream(stream)) {
                trace.info(msgReadElement, posX - 1);
                stream->m_position = 0;
                stream->read(&position, 2);
                if (!m_statusParams.at(posX - 1)->readFromStream(stream, 0))
                    trace.error(msgReadError, posX - 1);
                CHBLogFuncEvent event(1);
                unsigned short device = this->device()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = posX - 1;
                notify(&event);
            } else {
                trace.warning(msgValidateError, posX);
                switch (m_statusParams.at(posX - 1)->m_error) {
                case PARAMETER_BAD_LENGTH:
                    sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, posX - 1);
                    break;
                case PARAMETER_OUT_OF_RANGE:
                    sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, posX - 1);
                    break;
                case PARAMETER_BAD_STREAM:
                    sendError(OPTYPE_ERRORACK, ERROR_INVALID_LENGTH, CHBMessageStream());
                    break;
                default:
                    sendError(OPTYPE_ERRORACK, ERROR_FUNCTION_SPECIFIC, *stream);
                    break;
                }
            }
        } else {
            sendError(OPTYPE_ERRORACK, ERROR_FUNCTION_SPECIFIC, *stream);
        }
    } else {
        sendErrorByte(OPTYPE_ERRORACK, ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_STATUS);
    }
}

void CHBLogFuncPropRecord::selectParams(CHBParameterList *parameters, CHBParameterMask *mask, int index)
{
    if (index < 0) {
        mask->clear();
        for (int i = 0; i < m_paramCount; i++) {
            if (parameters->at(i)->isValidValue())
                mask->set(i);
        }
    } else if (index < m_paramCount) {
        mask->clear();
        if (parameters->at(index)->isValidValue())
            mask->set(index);
    }
}

int CHBLogFuncPropRecord::send(unsigned opType, int index)
{
    CHBTrace trace(&traceSend);
    int result = 0;
    switch (opType) {
    case OPTYPE_SET:
        if (supports(SUPPORTS_SET)) {
            selectParams(&m_setParams, &m_setMask, index);
            if (canCreateSETMessage()) {
                trace.info(msgSet);
                CHBMessageStream stream;
                writeParams(&stream, &m_setParams);
                m_lastMessage = stream;
                m_lastOpType = OPTYPE_SET;
                result = sendMessage(&stream, OPTYPE_SET);
                m_setMask.clear();
            }
        }
        break;
    case OPTYPE_SETGET:
        if (supports(SUPPORTS_SETGET)) {
            selectParams(&m_setGetParams, &m_setMask, index);
            selectParams(&m_setGetParams, &m_getMask, index);
            if (canCreateSETGETMessage()) {
                trace.info(msgSetGet);
                CHBMessageStream stream;
                writeParams(&stream, &m_setGetParams);
                m_lastMessage = stream;
                m_lastOpType = OPTYPE_SETGET;
                result = sendMessage(&stream, OPTYPE_SETGET);
                m_setMask.clear();
                m_getMask.clear();
                startResponseTimer();
                startRetryTimer();
            }
        }
        break;
    case OPTYPE_GET:
        if (supports(SUPPORTS_GET)) {
            trace.info(msgGet);
            selectParams(&m_statusParams, &m_getMask, index);
            if (canCreateGETMessage()) {
                CHBMessageStream stream;
                writeParams(&stream, &m_getParams);
                m_lastMessage = stream;
                m_lastOpType = OPTYPE_GET;
                result = sendMessage(&stream, OPTYPE_GET);
                m_getMask.clear();
                startResponseTimer();
                startRetryTimer();
            }
        }
        break;
    case OPTYPE_INC:
        if (supports(SUPPORTS_INC)) {
            selectParams(&m_incParams, &m_incMask, 0);
            if (canCreateINCMessage()) {
                trace.info(msgInc);
                CHBMessageStream stream;
                writeParams(&stream, &m_incParams);
                m_lastMessage = stream;
                m_lastOpType = OPTYPE_INC;
                result = sendMessage(&stream, OPTYPE_INC);
                m_incMask.clear();
            }
        }
        break;
    case OPTYPE_DEC:
        if (supports(SUPPORTS_DEC)) {
            selectParams(&m_decParams, &m_decMask, 0);
            if (canCreateDECMessage()) {
                trace.info(msgDec);
                CHBMessageStream stream;
                writeParams(&stream, &m_decParams);
                m_lastMessage = stream;
                m_lastOpType = OPTYPE_DEC;
                result = sendMessage(&stream, OPTYPE_DEC);
                m_decMask.clear();
            }
        }
        break;
    default:
        sendErrorByte(OPTYPE_ERRORACK, ERROR_OPTYPE_NOT_AVAILABLE, 0);
        break;
    }
    return result;
}
