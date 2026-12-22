/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN28CHBLogFuncMethodUnclassified21canCreateSTARTMessageEv=0x08c64cb0 _ZN28CHBLogFuncMethodUnclassified24canCreateSTARTACKMessageEt=0x08c64d30 _ZN28CHBLogFuncMethodUnclassified27canCreateSTARTRESULTMessageEv=0x08c64df4 _ZN28CHBLogFuncMethodUnclassified30canCreateSTARTRESULTACKMessageEt=0x08c64ec0 _ZN28CHBLogFuncMethodUnclassified21canCreateABORTMessageEv=0x08c64fcc _ZN28CHBLogFuncMethodUnclassified24canCreateABORTACKMessageEt=0x08c65050 _ZN28CHBLogFuncMethodUnclassified11writeParamsEP16CHBMessageStreami=0x08c65118 _ZN28CHBLogFuncMethodUnclassified14writeAckParamsEtP16CHBMessageStreami=0x08c651ec _ZN28CHBLogFuncMethodUnclassified17readRESULTMessageEP16CHBMessageStream=0x08c65334 _ZN28CHBLogFuncMethodUnclassified20readRESULTACKMessageEP16CHBMessageStream=0x08c654b4 */
#include "CHBLogFuncMethodUnclassified.h"
#include "CHBParaTag.h"

extern const CHBTraceInfo traceCanCreateAbortAck __asm__("d_09d0a9b4");
extern const CHBTraceInfo traceCanCreateStartResultAck __asm__("d_09d0a9c0");
extern const CHBTraceInfo traceCanCreateStartAck __asm__("d_09d0a9cc");
extern const CHBTraceInfo traceWriteParams __asm__("d_09d0a9d8");
extern const CHBTraceInfo traceWriteAckParams __asm__("d_09d0a9e4");
extern const CHBTraceInfo traceSendAck __asm__("d_09d0a9f0");
extern const CHBTraceInfo traceReadResultAck __asm__("d_09d0a9fc");
extern const CHBTraceInfo traceReadResult __asm__("d_09d0aa08");
extern const char msgNoSession[] __asm__("s_0980378c");
extern const char msgNoAbortableSession[] __asm__("s_098037a4");
extern const char fileName[] __asm__("s_098037c0");
extern const char msgWriteError[] __asm__("s_098037e4");
extern const char msgWriteHandleError[] __asm__("s_098037fc");
extern const char msgWriteStreamError[] __asm__("s_09803824");
extern const char msgValidateError[] __asm__("s_09803848");
extern const char msgReadError[] __asm__("s_0980386c");
extern const char msgResultRead[] __asm__("s_09803884");
extern const char msgReadHandleError[] __asm__("s_098038a4");
extern const char msgResultAckRead[] __asm__("s_098038c0");
extern const char msgUnknownHandle[] __asm__("s_098038e4");
extern const char msgStartAck[] __asm__("s_09803900");
extern const char msgInvalidHandle[] __asm__("s_09803914");
extern const char msgStartResultAck[] __asm__("s_0980392c");
extern const char msgAbortAck[] __asm__("s_09803948");

extern const unsigned char errorInvalidHandle __asm__("d_09803f44");

enum {
    EVENT_RESULTACK = 2,
    EVENT_RESULT = 7
};

int CHBLogFuncMethodUnclassified::canCreateSTARTMessage()
{
    int count = 0;
    int result = 0;
    if (supports(SUPPORTS_START)) {
        for (int i = 0; i < m_startParams.count(); i++) {
            if (m_startMask.isSet(i))
                count++;
        }
        if (count == m_startParams.count())
            result = 1;
    }
    return result;
}

int CHBLogFuncMethodUnclassified::canCreateSTARTACKMessage(unsigned short senderHandle)
{
    int count = 0;
    int result = 0;
    CHBTrace trace(&traceCanCreateStartAck);
    if (supports(SUPPORTS_STARTACK)) {
        CHBMethodSession *session = this->session(senderHandle);
        if (session) {
            for (int i = 0; i < session->m_startParams.count(); i++) {
                if (session->m_startMask.isSet(i))
                    count++;
            }
            if (count == session->m_startParams.count())
                result = 1;
        } else {
            trace.error(msgNoSession);
        }
    }
    return result;
}

int CHBLogFuncMethodUnclassified::canCreateSTARTRESULTMessage()
{
    int count = 0;
    int resultCount = 0;
    int result = 0;
    if (supports(SUPPORTS_STARTRESULT)) {
        for (int i = 0; i < m_startResultParams.count(); i++) {
            if (m_startMask.isSet(i))
                count++;
        }
        if (m_resultParams.count() > 0) {
            for (int i = 0; i < m_resultParams.count(); i++) {
                if (m_resultMask.isSet(i))
                    resultCount++;
            }
        }
        if (count == m_startResultParams.count() && resultCount == m_resultParams.count())
            result = 1;
    }
    return result;
}

int CHBLogFuncMethodUnclassified::canCreateSTARTRESULTACKMessage(unsigned short senderHandle)
{
    CHBTrace trace(&traceCanCreateStartResultAck);
    int result = 0;
    int count = 0;
    int resultCount = 0;
    if (supports(SUPPORTS_STARTRESULTACK)) {
        CHBMethodSession *session = this->session(senderHandle);
        if (session) {
            for (int i = 0; i < session->m_startResultParams.count(); i++) {
                if (session->m_startMask.isSet(i))
                    count++;
            }
            if (session->m_resultParams.count() > 0) {
                for (int i = 0; i < session->m_resultParams.count(); i++) {
                    if (session->m_resultMask.isSet(i))
                        resultCount++;
                }
            }
            if (count == session->m_startResultParams.count() && resultCount == session->m_resultParams.count())
                result = 1;
        } else {
            trace.error(msgNoSession);
        }
    }
    return result;
}

int CHBLogFuncMethodUnclassified::canCreateABORTMessage()
{
    int result = 0;
    int count = 0;
    if (m_abortRequested && supports(SUPPORTS_ABORT)) {
        for (int i = 0; i < m_abortParams.count(); i++) {
            if (m_abortMask.isSet(i))
                count++;
        }
        result = count == m_abortParams.count();
    }
    return result;
}

int CHBLogFuncMethodUnclassified::canCreateABORTACKMessage(unsigned short senderHandle)
{
    int result = 0;
    int count = 0;
    CHBTrace trace(&traceCanCreateAbortAck);
    if (supports(SUPPORTS_ABORTACK)) {
        CHBMethodSession *session = this->session(senderHandle);
        if (session && session->m_abortRequested) {
            for (int i = 0; i < session->m_abortParams.count(); i++) {
                if (session->m_abortMask.isSet(i))
                    count++;
            }
            result = count == session->m_abortParams.count();
        } else {
            trace.error(msgNoAbortableSession);
        }
    }
    return result;
}

void CHBLogFuncMethodUnclassified::writeParams(CHBMessageStream *stream, int opType)
{
    CHBTrace trace(&traceWriteParams);
    CHBParameterList *parameters;
    switch (opType) {
    case OPTYPE_START:
        parameters = &m_startParams;
        break;
    case OPTYPE_STARTRESULT:
        parameters = &m_startResultParams;
        break;
    case OPTYPE_ABORT:
        parameters = &m_abortParams;
        break;
    default:
        hbAssertFailed(267, fileName);
        parameters = 0;
        break;
    }
    if (parameters) {
        int count = parameters->count();
        for (int i = 0; i < count; i++) {
            if (!parameters->at(i)->writeToStream(stream))
                trace.error(msgWriteError, i);
        }
    }
}

void CHBLogFuncMethodUnclassified::writeAckParams(unsigned short senderHandle, CHBMessageStream *stream, int opType)
{
    CHBTrace trace(&traceWriteAckParams);
    CHBMethodSession *session = this->session(senderHandle);
    if (session) {
        CHBParaTag handle(0);
        int written = handle.setCurrentValue(senderHandle);
        written = written && handle.write(stream);
        if (!written)
            trace.error(msgWriteHandleError);
        CHBParameterList *parameters;
        switch (opType) {
        case OPTYPE_STARTACK:
            parameters = &session->m_startParams;
            break;
        case OPTYPE_STARTRESULTACK:
            parameters = &session->m_startResultParams;
            break;
        case OPTYPE_ABORTACK:
            parameters = &session->m_abortParams;
            break;
        default:
            hbAssertFailed(319, fileName);
            parameters = 0;
            break;
        }
        if (parameters) {
            int count = parameters->count();
            for (int i = 0; i < count; i++) {
                if (!parameters->at(i)->writeToStream(stream))
                    trace.error(msgWriteStreamError, i);
            }
        }
    } else {
        trace.error(msgNoSession);
    }
}

void CHBLogFuncMethodUnclassified::readRESULTMessage(CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadResult);
    if (supports(SUPPORTS_RESULT)) {
        int count = m_resultParams.count();
        int valid = 1;
        for (int i = 0; i < count;) {
            if (!m_resultParams.at(i)->validateStream(stream)) {
                valid = 0;
                trace.warning(msgValidateError, i);
                sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, i + 1);
            }
            i++;
            if (i >= count)
                break;
            if (!valid)
                break;
        }
        stream->m_position = 0;
        if (valid) {
            for (int i = 0; i < count; i++) {
                if (!m_resultParams.at(i)->readFromStream(stream, 0))
                    trace.error(msgReadError, i);
            }
            trace.info(msgResultRead);
            CHBLogFuncEvent event(EVENT_RESULT);
            unsigned short device = this->device()->address();
            event.m_device = device;
            event.m_functionId = m_functionId;
            event.m_8 = -1;
            event.m_12 = -1;
            notify(&event);
        }
    } else {
        sendErrorByte(OPTYPE_ERRORACK, ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_RESULT);
    }
}

void CHBLogFuncMethodUnclassified::readRESULTACKMessage(CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadResultAck);
    if (supports(SUPPORTS_RESULTACK)) {
        unsigned short senderHandle;
        int valid = 1;
        CHBParaTag handle(0);
        if (!handle.read(stream, 0)) {
            trace.error(msgReadHandleError);
            return;
        }
        senderHandle = handle.currentValue();
        CHBMethodSession *session = this->session(senderHandle);
        if (!session && m_acceptSessions && acceptSession(senderHandle))
            session = this->session(senderHandle);
        if (session) {
            int count = session->m_resultParams.count();
            for (int i = 0; i < count;) {
                if (!session->m_resultParams.at(i)->validateStream(stream)) {
                    valid = 0;
                    trace.warning(msgValidateError, i);
                    sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, i + 1);
                }
                i++;
                if (i >= count)
                    break;
                if (!valid)
                    break;
            }
            stream->m_position = 0;
            if (valid) {
                handle.read(stream, 0);
                for (int i = 0; i < count; i++) {
                    if (!session->m_resultParams.at(i)->readFromStream(stream, 0))
                        trace.error(msgReadError, i);
                }
                trace.info(msgResultAckRead);
                CHBLogFuncEvent event(EVENT_RESULTACK);
                unsigned short device = this->device()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = -1;
                event.m_16 = senderHandle;
                notify(&event);
                setSessionState(senderHandle, SESSION_FINISHED);
            }
        } else {
            trace.warning(msgUnknownHandle);
            sendErrorByte(OPTYPE_ERRORACK, errorInvalidHandle, 0);
        }
    } else {
        sendErrorByte(OPTYPE_ERRORACK, ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_RESULTACK);
    }
}

int CHBLogFuncMethodUnclassified::areValid(CHBParameterList *parameters)
{
    int result = 1;
    for (int i = 0; i < parameters->count(); i++) {
        if (!parameters->at(i)->isValidValue())
            result = 0;
    }
    return result;
}

int CHBLogFuncMethodUnclassified::send(int opType)
{
    int result = 0;
    switch (opType) {
    case OPTYPE_START:
        if (supports(SUPPORTS_START) && areValid(&m_startParams)) {
            CHBMessageStream stream;
            writeParams(&stream, OPTYPE_START);
            vf24();
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_START;
            result = sendMessage(&stream, OPTYPE_START);
        }
        break;
    case OPTYPE_STARTRESULT:
        if (supports(SUPPORTS_STARTRESULT) && areValid(&m_startResultParams)) {
            CHBMessageStream stream;
            writeParams(&stream, OPTYPE_STARTRESULT);
            vf24();
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_STARTRESULT;
            result = sendMessage(&stream, OPTYPE_STARTRESULT);
            startResultTimer(m_resultTimer);
            if (m_checkProcessing)
                startProcessingTimer(m_processingMessageTimer);
        }
        break;
    case OPTYPE_ABORT:
        if (supports(SUPPORTS_ABORT)) {
            CHBMessageStream stream;
            writeParams(&stream, OPTYPE_ABORT);
            vf24();
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_ABORT;
            result = sendMessage(&stream, OPTYPE_ABORT);
            stopResultTimer(m_resultTimer);
            stopProcessingTimer(m_processingMessageTimer);
        }
        break;
    }
    return result;
}

CHBParameter *CHBLogFuncMethodUnclassified::parameter(unsigned short senderHandle, int index, int opType,
    CHBMethodSession **session)
{
    CHBParameter *result = 0;
    *session = this->session(senderHandle);
    if (*session) {
        switch (opType) {
        case OPTYPE_STARTRESULTACK:
            result = (*session)->m_startResultParams.at(index);
            break;
        case OPTYPE_STARTACK:
            result = (*session)->m_startParams.at(index);
            break;
        case OPTYPE_RESULTACK:
            result = (*session)->m_resultParams.at(index);
            break;
        case OPTYPE_ABORTACK:
            result = (*session)->m_abortParams.at(index);
            break;
        }
    }
    return result;
}

int CHBLogFuncMethodUnclassified::sendAck(unsigned short senderHandle, int opType)
{
    int result = 0;
    CHBTrace trace(&traceSendAck);
    switch (opType) {
    case OPTYPE_STARTACK:
        if (supports(SUPPORTS_STARTACK)) {
            int index = m_sessions.find(senderHandle);
            if (index != -1) {
                CHBMethodSession *session = m_sessions.at(index).m_session;
                if (session && areValid(&session->m_startParams)) {
                    trace.info(msgStartAck);
                    CHBMessageStream stream;
                    writeAckParams(senderHandle, &stream, OPTYPE_STARTACK);
                    resetAckProtocols(senderHandle);
                    session->m_lastMessage = stream;
                    session->m_lastOpType = OPTYPE_STARTACK;
                    result = sendMessage(&stream, OPTYPE_STARTACK);
                    setSessionState(senderHandle, SESSION_STARTED);
                }
            } else {
                trace.error(msgInvalidHandle);
            }
        }
        break;
    case OPTYPE_STARTRESULTACK:
        if (supports(SUPPORTS_STARTRESULTACK)) {
            int index = m_sessions.find(senderHandle);
            if (index != -1) {
                CHBMethodSession *session = m_sessions.at(index).m_session;
                if (session && areValid(&session->m_startParams)) {
                    trace.info(msgStartResultAck);
                    CHBMessageStream stream;
                    writeAckParams(senderHandle, &stream, OPTYPE_STARTRESULTACK);
                    resetAckProtocols(senderHandle);
                    session->m_lastMessage = stream;
                    session->m_lastOpType = OPTYPE_STARTRESULTACK;
                    result = sendMessage(&stream, OPTYPE_STARTRESULTACK);
                    setSessionState(senderHandle, SESSION_STARTED);
                    startResultTimer(session->m_resultTimer);
                    if (m_checkProcessing)
                        startProcessingTimer(session->m_processingTimer);
                }
            } else {
                trace.error(msgInvalidHandle);
            }
        }
        break;
    case OPTYPE_ABORTACK:
        if (supports(SUPPORTS_ABORTACK)) {
            int index = m_sessions.find(senderHandle);
            if (index != -1) {
                CHBMethodSession *session = m_sessions.at(index).m_session;
                trace.info(msgAbortAck);
                CHBMessageStream stream;
                writeAckParams(senderHandle, &stream, OPTYPE_ABORTACK);
                resetAckProtocols(senderHandle);
                result = sendMessage(&stream, OPTYPE_ABORTACK);
                setSessionState(senderHandle, SESSION_ABORTED);
                if (session) {
                    session->m_lastMessage = stream;
                    session->m_lastOpType = OPTYPE_ABORTACK;
                    stopResultTimer(session->m_resultTimer);
                    stopProcessingTimer(session->m_processingTimer);
                }
            } else {
                trace.error(msgInvalidHandle);
            }
        }
        break;
    }
    return result;
}
