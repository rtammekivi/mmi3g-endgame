/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _ZN20CHBLogFuncPropSingle17readSTATUSMessageEP16CHBMessageStream=0x08c5ba30 _ZN20CHBLogFuncPropSingle22canCreateSETGETMessageEv=0x08c5b520 _ZN20CHBLogFuncPropSingle19canCreateGETMessageEv=0x08c5b580 */
#include "CHBLogFuncPropSingle.h"

extern const CHBTraceInfo traceSend __asm__("d_09d0a864");
extern const CHBTraceInfo traceReadStatus __asm__("d_09d0a858");
extern const char msgSet[] __asm__("s_09801fb4");
extern const char msgSetGet[] __asm__("s_09801fcc");
extern const char msgGet[] __asm__("s_09801fe4");
extern const char msgInc[] __asm__("s_09801ffc");
extern const char msgDec[] __asm__("s_09802014");
extern const char msgValidateError[] __asm__("s_09802054");
extern const char msgStatusRead[] __asm__("s_09802040");

int CHBLogFuncPropSingle::canCreateSETGETMessage()
{
    int result = 0;
    if (m_setGetParams.count() && m_setMask.isSet(0) && m_getMask.isSet(0))
        result = 1;
    return result;
}

int CHBLogFuncPropSingle::canCreateGETMessage()
{
    int result = 0;
    if (m_statusParams.count() && m_getMask.isSet(0))
        result = 1;
    return result;
}

int CHBLogFuncPropSingle::areValid(CHBParameterList *parameters)
{
    int result = 1;
    for (int i = 0; i < parameters->count(); i++) {
        if (!parameters->at(i)->isValidValue())
            result = 0;
    }
    return result;
}

int CHBLogFuncPropSingle::send(unsigned opType)
{
    int result = 0;
    CHBTrace trace(&traceSend);
    switch (opType) {
    case OPTYPE_SET:
        if (areValid(&m_setParams) && supports(SUPPORTS_SET)) {
            trace.info(msgSet);
            CHBMessageStream stream;
            writeParams(&stream, &m_setParams);
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_SET;
            result = sendMessage(&stream, OPTYPE_SET);
        }
        break;
    case OPTYPE_SETGET:
        if (areValid(&m_setGetParams) && supports(SUPPORTS_SETGET)) {
            trace.info(msgSetGet);
            CHBMessageStream stream;
            writeParams(&stream, &m_setGetParams);
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_SETGET;
            result = sendMessage(&stream, OPTYPE_SETGET);
            startResponseTimer();
            startRetryTimer();
        }
        break;
    case OPTYPE_GET:
        if (areValid(&m_getParams) && supports(SUPPORTS_GET)) {
            trace.info(msgGet);
            CHBMessageStream stream;
            writeParams(&stream, &m_getParams);
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_GET;
            result = sendMessage(&stream, OPTYPE_GET);
            startResponseTimer();
            startRetryTimer();
        }
        break;
    case OPTYPE_INC:
        if (areValid(&m_incParams) && supports(SUPPORTS_INC)) {
            trace.info(msgInc);
            CHBMessageStream stream;
            writeParams(&stream, &m_incParams);
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_INC;
            result = sendMessage(&stream, OPTYPE_INC);
        }
        break;
    case OPTYPE_DEC:
        if (areValid(&m_decParams) && supports(SUPPORTS_DEC)) {
            trace.info(msgDec);
            CHBMessageStream stream;
            writeParams(&stream, &m_decParams);
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_DEC;
            result = sendMessage(&stream, OPTYPE_DEC);
        }
        break;
    default:
        sendErrorByte(OPTYPE_ERRORACK, ERROR_OPTYPE_NOT_AVAILABLE, 0);
        break;
    }
    return result;
}

void CHBLogFuncPropSingle::readSTATUSMessage(CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadStatus);
    if (supports(SUPPORTS_STATUS)) {
        CHBParameter *parameter = m_statusParams.at(0);
        if (parameter->validateStream(stream)) {
            stream->m_position = 0;
            if (parameter->readFromStream(stream, 0)) {
                trace.info(msgStatusRead);
                CHBLogFuncEvent event(1);
                unsigned short device = this->device()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = -1;
                notify(&event);
            }
        } else {
            trace.warning(msgValidateError);
            switch (parameter->m_error) {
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
    } else {
        sendErrorByte(OPTYPE_ERRORACK, ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_STATUS);
    }
}
