/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN14CHBLogFuncBaseC2EP16CHBLogFuncConfig=0x08c6db48 _ZN14CHBLogFuncBaseD2Ev=0x08c6daac _ZN14CHBLogFuncBase7onTimerEP13CHBTimerEvent=0x08c6d54c _ZN16CHBParameterListC1Ev=0x0809e100 _ZN16CHBParameterListD1Ev=0x0809e0c0 _ZN16CHBParameterMaskC1Ev=0x0809b4a8 _ZN16CHBParameterMaskD1Ev=0x0809b4c4 _ZN12CHBFuncTimerC1EP14CHBLogFuncBase=0x08094968 _ZN12CHBFuncTimerD1Ev=0x08094ab4 _ZN17CHBMethodSessionsC1Ev=0x08c67434 _ZN17CHBMethodSessionsD1Ev=0x08c673dc _ZN16CHBMethodSessionC1EtP14CHBLogFuncBase=0x08c66898 _ZTV16CHBLogFuncMethod=0x09803ea0 _ZN16CHBLogFuncMethodC2EP16CHBLogFuncConfig=0x08c6744c _ZN16CHBLogFuncMethodD1Ev=0x08c68dc4 _ZN16CHBLogFuncMethodD0Ev=0x08c68ce4 _ZN16CHBLogFuncMethodD2Ev=0x08c68e9c _ZN16CHBLogFuncMethod7onTimerEP13CHBTimerEvent=0x08c67070 _ZN16CHBLogFuncMethod20sendAvailableMessageEv=0x08c66b28 _ZN16CHBLogFuncMethod13onHandleEventEt=0x08c67b88 _ZN16CHBLogFuncMethod15onHandleRemovedEt=0x08c67b00 _ZN16CHBLogFuncMethod19readERRORACKMessageEP16CHBMessageStream=0x08c67824 _ZN16CHBLogFuncMethod21readPROCESSINGMessageEP16CHBMessageStream=0x08c66ec4 _ZN16CHBLogFuncMethod24readPROCESSINGACKMessageEP16CHBMessageStream=0x08c67630 */
#include "CHBLogFuncMethod.h"
#include "CHBParaTag.h"

extern const CHBTraceInfo traceSend __asm__("d_09d0ab28");
extern const CHBTraceInfo traceSendAck __asm__("d_09d0ab1c");
extern const CHBTraceInfo traceStopProcessing __asm__("d_09d0ab10");
extern const CHBTraceInfo traceReadProcessingAck __asm__("d_09d0ab04");
extern const CHBTraceInfo traceReadErrorAck __asm__("d_09d0aaf8");
extern const CHBTraceInfo traceStopTimer __asm__("d_09d0aaa4");
extern const CHBTraceInfo traceTimer __asm__("d_09d0aa50");
extern const char msgStartResult[] __asm__("s_09803f48");
extern const char msgStart[] __asm__("s_09803f6c");
extern const char msgAbort[] __asm__("s_09803f88");
extern const char msgNothingToSend[] __asm__("s_09803fa4");
extern const char msgRetryFailed[] __asm__("s_09803fe4");
extern const char msgReadHandleError[] __asm__("s_09803ffc");
extern const char msgInvalidSession[] __asm__("s_09804018");
extern const char msgNoSession[] __asm__("s_09804028");
extern const char msgInvalidFunctionSession[] __asm__("s_09804058");
extern const char msgStartResultAck[] __asm__("s_09804080");
extern const char msgStartAck[] __asm__("s_098040a0");
extern const char msgAbortAck[] __asm__("s_098040b8");
extern const char msgNothingToSendAck[] __asm__("s_098040d0");
extern const char fileName[] __asm__("s_09804040");

int currentProcessId() __asm__("FUN_08083014");

enum {
    EVENT_ERRORACK = 0,
    EVENT_PROCESSINGACK = 5,
    EVENT_PROCESSING = 6,
    EVENT_RESULT_TIMEOUT = 8,
    EVENT_SEND_FAILED = 20,
    EVENT_ABORT_TIMEOUT = 25
};

static inline int isEither(MessageStatus status, int first, int second)
{
    return status == first || status == second;
}

static inline int isNeither(MessageStatus status, int first, int second)
{
    return status != first && status != second;
}

static inline int isOpType(int opType, int first, int second)
{
    return opType == first || opType == second;
}

int CHBLogFuncMethod::sendAvailableMessage()
{
    int result = 0;
    CHBTrace trace(&traceSend);
    if (m_busyRetryLimit) {
        m_busyTimer.stop();
        m_busyRetries = 0;
    }
    if (canCreateSTARTRESULTMessage()) {
        trace.info(msgStartResult);
        CHBMessageStream stream;
        writeParams(&stream, OPTYPE_STARTRESULT);
        vf24();
        m_lastMessage = stream;
        m_lastOpType = OPTYPE_STARTRESULT;
        result = sendMessage(&stream, OPTYPE_STARTRESULT);
        startResultTimer(m_resultTimer);
        if (m_checkProcessing)
            startProcessingTimer(m_processingMessageTimer);
    } else if (canCreateSTARTMessage()) {
        trace.info(msgStart);
        CHBMessageStream stream;
        writeParams(&stream, OPTYPE_START);
        vf24();
        m_lastMessage = stream;
        m_lastOpType = OPTYPE_START;
        result = sendMessage(&stream, OPTYPE_START);
    } else if (canCreateABORTMessage()) {
        trace.info(msgAbort);
        CHBMessageStream stream;
        writeParams(&stream, OPTYPE_ABORT);
        vf24();
        m_lastMessage = stream;
        m_lastOpType = OPTYPE_ABORT;
        result = sendMessage(&stream, OPTYPE_ABORT);
        if (m_abortTimeout > 0)
            m_processingTimer.start(m_abortTimeout, 1);
        stopResultTimer(m_resultTimer);
        stopProcessingTimer(m_processingMessageTimer);
    }
    if (!result)
        trace.warning(msgNothingToSend, functionId());
    return result;
}

unsigned CHBLogFuncMethod::nextSenderHandle()
{
    unsigned process = 0;
    if (m_device)
        process = (unsigned char)currentProcessId();
    m_lastSenderHandle++;
    if (m_lastSenderHandle == 0xff)
        m_lastSenderHandle++;
    return m_lastSenderHandle | process << 8;
}

void CHBLogFuncMethod::readPROCESSINGMessage(CHBMessageStream *stream)
{
    if (!m_checkProcessing) {
        CHBLogFuncEvent event(EVENT_PROCESSING);
        unsigned short device = this->device()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        event.m_16 = 0;
        notify(&event);
    } else {
        restartProcessingTimer(m_processingMessageTimer);
    }
}

CHBMethodSession *CHBLogFuncMethod::sessionOfTimer(int timerId)
{
    int count = m_sessions.count();
    for (int i = 0; i < count; i++) {
        CHBMethodSession *session = m_sessions.at(i).m_session;
        if (CHBFuncTimer::matches(timerId, &session->m_resultTimer)
            || CHBFuncTimer::matches(timerId, &session->m_processingTimer)
            || CHBFuncTimer::matches(timerId, &session->m_retryTimer)
            || CHBFuncTimer::matches(timerId, &session->m_abortTimer))
            return session;
    }
    return 0;
}

void CHBLogFuncMethod::onTimer(CHBTimerEvent *event)
{
    CHBTrace trace(&traceTimer);
    int timerId = event->m_timerId;
    CHBMethodSession *session = sessionOfTimer(timerId);
    if (session) {
        if (CHBFuncTimer::matches(timerId, &session->m_resultTimer)) {
            CHBMessageStream stream;
            stream.writeShort(session->m_senderHandle);
            stopBusyTimer();
            sendError(EVENT_RESULT_TIMEOUT, 0, stream);
        } else if (CHBFuncTimer::matches(timerId, &session->m_retryTimer)) {
            if (session->m_retries < session->m_retryLimit) {
                if (!sendMessage(&session->m_lastMessage, session->m_lastOpType))
                    trace.info(msgRetryFailed);
                session->m_retries++;
                if (session->m_lastOpType == OPTYPE_STARTRESULTACK && m_checkProcessing)
                    startProcessingTimer(session->m_processingTimer);
            }
        } else if (m_checkProcessing && CHBFuncTimer::matches(timerId, &session->m_processingTimer)) {
            CHBMessageStream stream;
            stream.writeShort(session->m_senderHandle);
            sendError(EVENT_RESULT_TIMEOUT, 0, stream);
        } else if (CHBFuncTimer::matches(timerId, &session->m_abortTimer)) {
            CHBMessageStream stream;
            stream.writeShort(session->m_senderHandle);
            sendError(EVENT_ABORT_TIMEOUT, 0, stream);
        }
    } else if (m_checkProcessing && CHBFuncTimer::matches(timerId, &m_processingMessageTimer)) {
        CHBMessageStream stream;
        sendError(EVENT_RESULT_TIMEOUT, 0, stream);
    } else if (CHBFuncTimer::matches(timerId, &m_busyTimer)) {
        if (m_busyRetries < m_busyRetryLimit) {
            if (!sendMessage(&m_lastMessage, m_lastOpType))
                trace.info(msgRetryFailed);
            m_busyRetries++;
            if (m_lastOpType == OPTYPE_STARTRESULT && m_checkProcessing)
                startProcessingTimer(m_processingMessageTimer);
        }
    } else {
        CHBLogFuncBase::onTimer(event);
    }
}

CHBLogFuncMethod::CHBLogFuncMethod(CHBLogFuncConfig *config)
    : CHBLogFuncBase(config), m_abortRequested(0), m_checkProcessing(0), m_processingMessageTimer(this),
      m_lastSenderHandle(0), m_abortTimeout(mostConfiguration()->abortTimeout()), m_acceptSessions(0)
{
}

CHBMethodSession *CHBLogFuncMethod::session(unsigned short senderHandle)
{
    CHBMethodSession *session = 0;
    int index = m_sessions.find(senderHandle);
    if (index != -1)
        session = m_sessions.at(index).m_session;
    return session;
}

void CHBLogFuncMethod::stopProcessingSessionTimer(CHBMessageStream *stream)
{
    CHBTrace trace(&traceStopProcessing);
    stream->m_position = 0;
    CHBParaTag handle(0);
    if (!handle.read(stream, 0)) {
        trace.error(msgReadHandleError);
        return;
    }
    CHBMethodSession *session = this->session(handle.currentValue());
    if (session) {
        if (session->m_processingTimer.isActive())
            session->m_processingTimer.stop();
    }
}

void CHBLogFuncMethod::readPROCESSINGACKMessage(CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadProcessingAck);
    CHBParaTag handle(0);
    if (!handle.read(stream, 0)) {
        trace.error(msgReadHandleError);
        return;
    }
    unsigned short senderHandle = handle.currentValue();
    if (!m_checkProcessing) {
        CHBLogFuncEvent event(EVENT_PROCESSINGACK);
        unsigned short device = this->device()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        event.m_16 = senderHandle;
        CHBMethodSession *session = this->session(senderHandle);
        if (session) {
            if (session->m_retryLimit) {
                session->m_retries = 0;
                session->m_retryTimer.stop();
            }
        } else {
            trace.error(msgNoSession);
        }
        notify(&event);
    } else {
        CHBMethodSession *session = this->session(senderHandle);
        if (session)
            restartProcessingTimer(session->m_processingTimer);
        else
            trace.error(msgNoSession);
    }
}

void CHBLogFuncMethod::readERRORACKMessage(CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadErrorAck);
    CHBParaTag handle(0);
    if (!handle.read(stream, 0)) {
        trace.error(msgReadHandleError);
        return;
    }
    unsigned short senderHandle = handle.currentValue();
    CHBMethodSession *session = this->session(senderHandle);
    if (session) {
        if (session->m_abortTimer.isActive())
            session->m_abortTimer.stop();
        stream->readByte(session->m_errorCode);
        session->m_errorInfo.clear();
        int size = stream->m_size - 3;
        if (size > 0) {
            unsigned char *data = new unsigned char[size];
            if (data) {
                int count = stream->read(data, size);
                if (count)
                    session->m_errorInfo.write(data, count);
                delete[] data;
            }
        }
        unsigned timeout = 0;
        if (session->m_errorCode == 64) {
            session->m_retryLimit = m_config->m_retries40;
            timeout = m_config->m_timeout40;
        } else if (session->m_errorCode == 65) {
            session->m_retryLimit = m_config->m_retries41;
            timeout = m_config->m_timeout41;
        } else if (session->m_errorCode == 66) {
            session->m_retryLimit = m_config->m_retries42;
            timeout = m_config->m_timeout42;
        }
        if (timeout && session->m_retryLimit && session->m_retries < session->m_retryLimit) {
            session->m_retryTimer.start(timeout, 1);
        } else {
            CHBLogFuncEvent event(EVENT_ERRORACK);
            unsigned short device = this->device()->address();
            event.m_device = device;
            event.m_functionId = m_functionId;
            event.m_8 = -1;
            event.m_12 = -1;
            event.m_16 = senderHandle;
            if (session->m_retryLimit) {
                session->m_retries = 0;
                session->m_retryTimer.stop();
            }
            notify(&event);
        }
    } else {
        trace.error(msgInvalidSession);
    }
}

int CHBLogFuncMethod::selectResultParams(unsigned short senderHandle)
{
    int result = 1;
    CHBMethodSession *session = this->session(senderHandle);
    if (session) {
        int count = session->m_params.count();
        for (int i = 0; i < count; i++) {
            CHBParameter *parameter = session->m_params.at(i);
            if (!parameter) {
                hbAssertFailed(1063, fileName);
            } else {
                session->m_resultMask.set(i);
                if (!addResultAckParam(senderHandle, parameter))
                    result = 0;
            }
        }
    } else {
        result = 0;
    }
    return result;
}

void CHBLogFuncMethod::onHandleRemoved(unsigned short handle)
{
    CHBTrace trace(&traceStopTimer);
    CHBMethodSession *session = this->session(handle);
    if (session) {
        if (session->m_abortTimer.isActive())
            session->m_abortTimer.stop();
    } else {
        trace.error(msgInvalidFunctionSession, functionId(), handle);
    }
}

void CHBLogFuncMethod::onHandleEvent(unsigned short handle)
{
    CHBTrace trace(&traceStopTimer);
    CHBMethodSession *session = this->session(handle);
    if (session)
        stopResultTimer(session->m_resultTimer);
    else
        trace.error(msgInvalidSession);
}

int CHBLogFuncMethod::sendAck(unsigned short senderHandle)
{
    int result;
    if (m_16)
        result = sendAvailableAckMessage(senderHandle);
    else
        result = sendUnconnected(senderHandle);
    if (m_16)
        resetAckProtocols(senderHandle);
    return result;
}

unsigned CHBLogFuncMethod::createSession()
{
    unsigned result = nextSenderHandle();
    unsigned short senderHandle = result;
    if (result != 0xffff) {
        CHBMethodSession *session = new CHBMethodSession(senderHandle, this);
        if (session) {
            createParams(session);
            m_sessions.insert(senderHandle, session);
        } else {
            senderHandle = 0xffff;
        }
        result = senderHandle;
    }
    return result;
}

void CHBLogFuncMethod::removeSession(unsigned short senderHandle)
{
    CHBMethodSession *session = this->session(senderHandle);
    if (session) {
        int count = session->m_params.count();
        for (int i = 0; i < count; i++) {
            CHBParameter *parameter = session->m_params.at(i);
            if (!parameter)
                hbAssertFailed(877, fileName);
            else
                delete parameter;
        }
        delete session;
        m_sessions.remove(senderHandle);
    }
}

CHBLogFuncMethod::~CHBLogFuncMethod()
{
    for (int i = m_sessions.count() - 1; i >= 0; i--)
        removeSession(m_sessions.at(i).m_senderHandle);
}

int CHBLogFuncMethod::sendAvailableAckMessage(unsigned short senderHandle)
{
    CHBTrace trace(&traceSendAck);
    int result = 0;
    if (canCreateSTARTRESULTACKMessage(senderHandle)) {
        trace.info(msgStartResultAck);
        CHBMessageStream stream;
        writeAckParams(senderHandle, &stream, OPTYPE_STARTRESULTACK);
        resetAckProtocols(senderHandle);
        int index = m_sessions.find(senderHandle);
        if (index != -1) {
            CHBMethodSession *session = m_sessions.at(index).m_session;
            if (session) {
                session->m_lastMessage = stream;
                session->m_lastOpType = OPTYPE_STARTRESULTACK;
            }
        } else {
            trace.error(msgInvalidSession);
        }
        result = sendMessage(&stream, OPTYPE_STARTRESULTACK);
        setSessionState(senderHandle, SESSION_STARTED);
        if (index != -1) {
            CHBMethodSession *session = m_sessions.at(index).m_session;
            if (session) {
                if (session->m_retryLimit) {
                    session->m_retryTimer.stop();
                    session->m_retries = 0;
                }
                startResultTimer(session->m_resultTimer);
                if (m_checkProcessing)
                    startProcessingTimer(session->m_processingTimer);
            }
        } else {
            trace.error(msgInvalidSession);
        }
    } else if (canCreateSTARTACKMessage(senderHandle)) {
        trace.info(msgStartAck);
        CHBMessageStream stream;
        writeAckParams(senderHandle, &stream, OPTYPE_STARTACK);
        resetAckProtocols(senderHandle);
        int index = m_sessions.find(senderHandle);
        if (index != -1) {
            CHBMethodSession *session = m_sessions.at(index).m_session;
            if (session) {
                if (session->m_retryLimit) {
                    session->m_retryTimer.stop();
                    session->m_retries = 0;
                }
                session->m_lastMessage = stream;
                session->m_lastOpType = OPTYPE_STARTACK;
            }
        } else {
            trace.error(msgInvalidSession);
        }
        result = sendMessage(&stream, OPTYPE_STARTACK);
        setSessionState(senderHandle, SESSION_STARTED);
    } else if (canCreateABORTACKMessage(senderHandle)) {
        trace.info(msgAbortAck);
        CHBMessageStream stream;
        writeAckParams(senderHandle, &stream, OPTYPE_ABORTACK);
        resetAckProtocols(senderHandle);
        int index = m_sessions.find(senderHandle);
        if (index != -1) {
            CHBMethodSession *session = m_sessions.at(index).m_session;
            if (session) {
                if (session->m_retryLimit) {
                    session->m_retryTimer.stop();
                    session->m_retries = 0;
                }
                session->m_lastMessage = stream;
                session->m_lastOpType = OPTYPE_ABORTACK;
                if (m_abortTimeout > 0)
                    session->m_abortTimer.start(m_abortTimeout, 1);
            }
        } else {
            trace.error(msgInvalidSession);
        }
        result = sendMessage(&stream, OPTYPE_ABORTACK);
        setSessionState(senderHandle, SESSION_ABORTED);
        if (index != -1) {
            CHBMethodSession *session = m_sessions.at(index).m_session;
            if (session) {
                stopResultTimer(session->m_resultTimer);
                stopProcessingTimer(session->m_processingTimer);
            }
        } else {
            trace.error(msgInvalidSession);
        }
    }
    if (!result)
        trace.warning(msgNothingToSendAck, functionId(), senderHandle);
    return result;
}
