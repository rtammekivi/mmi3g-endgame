/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _ZN18CHBLogFuncPropertyC2EP16CHBLogFuncConfig=0x08c5cc74 _ZTV19CHBLogFuncPropArray=0x098032bc _ZN19CHBLogFuncPropArrayC2EP16CHBLogFuncConfig=0x08c628a0 _ZN19CHBLogFuncPropArray19canCreateSETMessageEv=0x08c62948 _ZN19CHBLogFuncPropArray22canCreateSETGETMessageEv=0x08c62ab0 _ZN19CHBLogFuncPropArray19canCreateGETMessageEv=0x08c62c40 _ZN19CHBLogFuncPropArray11writeParamsEP16CHBMessageStreamP16CHBParameterList=0x08c62e80 _ZN19CHBLogFuncPropArray17readSTATUSMessageEP16CHBMessageStream=0x08c6300c */
#include "CHBLogFuncPropArray.h"
#include "CHBValueParameter.h"

extern const CHBTraceInfo traceCanSet __asm__("d_09d0a99c");
extern const CHBTraceInfo traceCanSetGet __asm__("d_09d0a990");
extern const CHBTraceInfo traceCanGet __asm__("d_09d0a984");
extern const CHBTraceInfo traceWriteParams __asm__("d_09d0a96c");
extern const CHBTraceInfo traceReadStatus __asm__("d_09d0a978");
extern const char msgElementSet[] __asm__("s_0980332c");
extern const char msgSetEmpty[] __asm__("s_09803350");
extern const char msgSetArray[] __asm__("s_09803360");
extern const char msgSetGetEmpty[] __asm__("s_09803374");
extern const char msgSetGetArray[] __asm__("s_09803388");
extern const char msgGetElement[] __asm__("s_098033a0");
extern const char msgGetArray[] __asm__("s_098033c4");
extern const char msgWriteError[] __asm__("s_098033d4");
extern const char msgWriteElementError[] __asm__("s_098033ec");
extern const char msgReadArray[] __asm__("s_09803404");
extern const char msgReadError[] __asm__("s_09803428");
extern const char msgValidateError[] __asm__("s_09803444");
extern const char msgReadElement[] __asm__("s_09803460");
extern const CHBTraceInfo traceSend __asm__("d_09d0a9a8");
extern const char msgSet[] __asm__("s_09803480");
extern const char msgSetGet[] __asm__("s_09803490");
extern const char msgGet[] __asm__("s_098034a4");

int CHBLogFuncPropArray::setElement3c(CHBValueParameterList *parameters, int element, int value)
{
    int result = 0;
    if (element < m_maxSize) {
        if (parameters->at(element)->vf3c(value))
            result = setChanged(parameters->at(element));
    }
    return result;
}

int CHBLogFuncPropArray::setElement40(CHBValueParameterList *parameters, int element, int value)
{
    int result = 0;
    if (element < m_maxSize) {
        if (parameters->at(element)->vf40(value))
            result = setChanged(parameters->at(element));
    }
    return result;
}

CHBLogFuncPropArray::CHBLogFuncPropArray(CHBLogFuncConfig *config)
    : CHBLogFuncProperty(config), m_maxSize(0), m_size(0), m_emptySelected(0), m_posX(0), m_posY(0)
{
}

int CHBLogFuncPropArray::canCreateSETMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanSet);
    if (supports(SUPPORTS_SET) && m_setParams.count() > 0) {
        if (m_setMask.count() == 1) {
            unsigned position = m_setParams.indexOf(m_setMask.first(&m_setParams)) + 1;
            if (position < 256) {
                if (m_size == 1 && m_emptySelected)
                    m_posX = 0;
                else
                    m_posX = position;
                result = 1;
            }
            trace.info(msgElementSet, m_posX);
        } else if (m_setMask.count() == 0) {
            if (m_size == 0 && m_emptySelected) {
                result = 1;
                m_posX = 0;
                trace.info(msgSetEmpty);
            }
        } else {
            unsigned char count = 0;
            int incomplete = 0;
            for (int i = 0; i < m_setParams.count(); i++) {
                if (m_setMask.isSet(i)) {
                    result = 0;
                    if (!incomplete) {
                        result = 1;
                        count++;
                    }
                } else {
                    incomplete = 1;
                }
            }
            if (result) {
                trace.info(msgSetArray);
                m_size = count;
                m_emptySelected = 0;
                m_posX = 0;
            }
        }
    }
    return result;
}

int CHBLogFuncPropArray::canCreateSETGETMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanSetGet);
    if (supports(SUPPORTS_SETGET) && m_setGetParams.count() > 0 && m_setMask.count() == m_getMask.count()) {
        if (m_setMask.count() == 1) {
            unsigned position = m_setGetParams.indexOf(m_setMask.first(&m_setGetParams)) + 1;
            if (position < 256) {
                if (m_size == 1 && m_emptySelected)
                    m_posX = 0;
                else
                    m_posX = position;
                trace.info(msgElementSet, m_posX);
                result = 1;
            }
        } else if (m_setMask.count() == 0) {
            if (m_size == 0 && m_emptySelected) {
                result = 1;
                m_posX = 0;
                trace.info(msgSetGetEmpty);
            }
        } else {
            int incomplete = 0;
            unsigned char count = 0;
            for (int i = 0; i < m_setGetParams.count(); i++) {
                if (m_setMask.isSet(i) && m_getMask.isSet(i)) {
                    result = 0;
                    if (!incomplete) {
                        result = 1;
                        count++;
                    }
                } else {
                    incomplete = 1;
                }
                if (result) {
                    m_size = count;
                    m_emptySelected = 0;
                    m_posX = 0;
                    trace.info(msgSetGetArray);
                }
            }
        }
    }
    return result;
}

int CHBLogFuncPropArray::canCreateGETMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanGet);
    if (supports(SUPPORTS_GET) && m_getMask.count() > 0) {
        if (m_getMask.count() == 1) {
            unsigned position = m_statusParams.indexOf(m_getMask.first(&m_statusParams)) + 1;
            if (position < 256) {
                m_posX = position;
                result = 1;
                trace.info(msgGetElement, m_posX);
            }
        } else if (m_statusParams.count() == m_getMask.count()) {
            m_posX = 0;
            result = 1;
            trace.info(msgGetArray);
        } else {
            int incomplete = 0;
            for (int i = 0; i < m_statusParams.count(); i++) {
                if (m_getMask.isSet(i)) {
                    if (!incomplete)
                        result = 1;
                    else
                        result = 0;
                } else {
                    incomplete = 1;
                }
                if (result)
                    m_posX = 0;
            }
        }
    }
    return result;
}

void CHBLogFuncPropArray::writeParams(CHBMessageStream *stream, CHBParameterList *parameters)
{
    CHBTrace trace(&traceWriteParams);
    if (parameters == &m_incParams || parameters == &m_decParams) {
        int i = 0;
        stream->write(&m_posX, 1);
        stream->write(&m_posY, 1);
        for (; i < parameters->count(); i++) {
            if (!parameters->at(i)->writeToStream(stream))
                trace.error(msgWriteError, i);
        }
    } else if (m_posX != 0) {
        stream->write(&m_posX, 1);
        stream->write(&m_posY, 1);
        if (parameters->count() > 0) {
            if (!parameters->at(m_posX - 1)->writeToStream(stream))
                trace.error(msgWriteElementError, m_posX - 1);
        }
    } else {
        int i = 0;
        stream->write(&m_posX, 1);
        stream->write(&m_posY, 1);
        for (; i < parameters->count(); i++) {
            if (i < m_size) {
                if (!parameters->at(i)->writeToStream(stream))
                    trace.error(msgWriteError, i);
            }
        }
    }
}

void CHBLogFuncPropArray::readSTATUSMessage(CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadStatus);
    if (supports(SUPPORTS_STATUS)) {
        int valid = 1;
        int i = 0;
        unsigned char posX = 0;
        unsigned char posY = 0;
        unsigned short position;
        if (stream->m_size < 2u) {
            sendError(OPTYPE_ERRORACK, ERROR_INVALID_LENGTH, CHBMessageStream());
            return;
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        if (posX == 0) {
            while (valid && i < m_statusParams.count()) {
                valid = m_statusParams.at(i++)->validateStream(stream);
            }
            if (valid || m_statusParams.at(i - 1)->m_error == PARAMETER_BAD_STREAM) {
                stream->m_position = 0;
                stream->read(&position, 2);
                if (i == m_statusParams.count())
                    m_size = i;
                else
                    m_size = i - 1;
                trace.info(msgReadArray, m_size);
                for (i = 0; i < m_size; i++) {
                    if (!m_statusParams.at(i)->readFromStream(stream, 0))
                        trace.error(msgReadError, i);
                }
                CHBLogFuncEvent event(1);
                unsigned short device = this->device()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = -1;
                notify(&event);
            } else {
                trace.warning(msgValidateError, i);
                switch (m_statusParams.at(i - 1)->m_error) {
                case PARAMETER_BAD_LENGTH:
                    sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, i);
                    break;
                case PARAMETER_OUT_OF_RANGE:
                    sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, i);
                    break;
                default:
                    sendError(OPTYPE_ERRORACK, ERROR_FUNCTION_SPECIFIC, *stream);
                    break;
                }
            }
        } else if (posX <= m_maxSize) {
            if (m_statusParams.at(posX - 1)->validateStream(stream)) {
                stream->m_position = 0;
                stream->read(&position, 2);
                trace.info(msgReadElement, posX);
                if (m_statusParams.at(posX - 1)->readFromStream(stream, 0)) {
                    CHBLogFuncEvent event(1);
                    unsigned short device = this->device()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = posX - 1;
                    event.m_12 = -1;
                    notify(&event);
                }
            } else {
                trace.warning(msgValidateError, posX - 1);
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

void CHBLogFuncPropArray::selectElements(CHBParameterList *parameters, CHBParameterMask *mask, int element)
{
    if (element < 0) {
        int size = m_size;
        mask->clear();
        for (int i = 0; i < size; i++) {
            if (parameters->at(i)->isValidValue())
                mask->set(i);
        }
    } else if (element < m_maxSize) {
        mask->clear();
        if (parameters->at(element)->isValidValue())
            mask->set(element);
    }
}

int CHBLogFuncPropArray::send(unsigned opType, int element)
{
    CHBTrace trace(&traceSend);
    int result = 0;
    switch (opType) {
    case OPTYPE_SET:
        if (supports(SUPPORTS_SET)) {
            selectElements(&m_setParams, &m_setMask, element);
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
            selectElements(&m_setGetParams, &m_setMask, element);
            selectElements(&m_setGetParams, &m_getMask, element);
            if (canCreateSETGETMessage()) {
                trace.info(msgSetGet);
                CHBMessageStream stream;
                writeParams(&stream, &m_setGetParams);
                m_lastMessage = stream;
                m_lastOpType = OPTYPE_SETGET;
                result = sendMessage(&stream, OPTYPE_SETGET);
                m_setMask.clear();
                m_getMask.clear();
                startRetryTimer();
                startResponseTimer();
            }
        }
        break;
    case OPTYPE_GET:
        if (supports(SUPPORTS_GET)) {
            if (m_size != 0) {
                selectElements(&m_statusParams, &m_getMask, element);
                if (canCreateGETMessage()) {
                    trace.info(msgGet);
                    CHBMessageStream stream;
                    writeParams(&stream, &m_getParams);
                    m_lastMessage = stream;
                    m_lastOpType = OPTYPE_GET;
                    result = sendMessage(&stream, OPTYPE_GET);
                    m_getMask.clear();
                    startResponseTimer();
                    startRetryTimer();
                }
            } else {
                m_posX = element + 1;
                CHBMessageStream stream;
                writeParams(&stream, &m_getParams);
                m_lastMessage = stream;
                m_lastOpType = OPTYPE_GET;
                result = sendMessage(&stream, OPTYPE_GET);
                m_getMask.clear();
            }
        }
        break;
    case OPTYPE_INC:
        if (canCreateINCMessage()) {
            m_posX = element + 1;
            CHBMessageStream stream;
            writeParams(&stream, &m_incParams);
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_INC;
            result = sendMessage(&stream, OPTYPE_INC);
            m_incMask.clear();
        }
        break;
    case OPTYPE_DEC:
        if (canCreateDECMessage()) {
            m_posX = element + 1;
            CHBMessageStream stream;
            writeParams(&stream, &m_decParams);
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_DEC;
            result = sendMessage(&stream, OPTYPE_DEC);
            m_decMask.clear();
        }
        break;
    default:
        sendErrorByte(OPTYPE_ERRORACK, ERROR_OPTYPE_NOT_AVAILABLE, 0);
        break;
    }
    return result;
}
