/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fcheck-new */
/* asmtree-syms: _ZN17CHBFunctionMethodD0Ev=0x080ae9d8 _ZN17CHBFunctionMethodD1Ev=0x080aeae4 _ZN17CHBFunctionMethodD2Ev=0x080aebd8 _ZThn140_N17CHBFunctionMethodD0Ev=0x080ae9c8 _ZThn140_N17CHBFunctionMethodD1Ev=0x080aead4 _ZN17CHBMethodSessionsD1Ev=0x080ad1d0 _ZN12CHBFuncTimerD1Ev=0x08094ab4 _ZN16CHBParameterMaskD1Ev=0x0809b4c4 _ZN16CHBParameterListD1Ev=0x0809e0c0 _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN15CHBFunctionBaseD2Ev=0x08099da4 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN10MOSTHeaderC1Eiiiiit=0x0808d18c _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK16CHBMessageStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN16CHBParameterListC1Ev=0x0809e100 _ZN16CHBParameterMaskC1Ev=0x0809b4a8 _ZN12CHBFuncTimerC1EP14CHBLogFuncBase=0x08094968 _ZN15CHBFunctionBaseC2Ev=0x08099e08 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN17CHBMethodSessionsC1Ev=0x080ad228 _ZTV17CHBFunctionMethod=0x093db1bc _ZTV16CHBMethodSession=0x093db250 _ZN17CHBFunctionMethodC2Ev=0x080ad240 _ZN16CHBMethodSessionC1EP16CHBTimerListener=0x080acd38 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 */
#include "CHBFunctionMethod.h"


extern const CHBTraceInfo traceValidateParams __asm__("d_09a6bbf0");
extern const CHBTraceInfo traceSendSessionResult __asm__("d_09a6bc5c");
extern const CHBTraceInfo traceSend __asm__("d_09a6bc68");
extern const char msgValidateError[] __asm__("s_093dad44");
extern const char msgStreamWriteError[] __asm__("s_093dad60");
extern const char msgNothingToSend[] __asm__("s_093db260");
extern const char msgNoSessionToSend[] __asm__("s_093db2e8");
extern const char fileFunctionMethod[] __asm__("s_093db2d0");

extern const int timerForever __asm__("d_093d7ab4");

int functionIdOf(const CHBFunctionBase *function) __asm__("FUN_0808e864");
void *operator new(unsigned size);

enum {
    OPTYPE_RESULTACK = 13
};

enum { ERROR_NOT_PROCESSED = 65 };

enum {
    EVENT_SESSION_FAILED = 21,
    EVENT_SESSION_EXISTS = 22
};

extern const CHBTraceInfo traceCanCreateResult __asm__("d_09a6bc50");
extern const CHBTraceInfo traceWriteResult __asm__("d_09a6bbfc");
extern const CHBTraceInfo traceReadParams __asm__("d_09a6bc14");
extern const CHBTraceInfo traceSetErrorInfo __asm__("d_09a6bc8c");
extern const CHBTraceInfo traceSetErrorCode __asm__("d_09a6bc98");
extern const CHBTraceInfo traceClearResult __asm__("d_09a6bca4");
extern const char msgResultSet[] __asm__("s_093dabac");
extern const char msgResultMissing[] __asm__("s_093dabe4");
extern const char msgWriteParameterError[] __asm__("s_093daccc");
extern const char msgReadParameterError[] __asm__("s_093dad78");
extern const char msgNoSession[] __asm__("s_093db2a0");
extern const char msgSessionNotAvailable[] __asm__("s_093db2b8");

int CHBFunctionMethod::canCreateRESULTMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanCreateResult);
    int set = 0;
    if (supports(SUPPORTS_STATUS)) {
        for (int i = 0; i < m_resultParams.count(); i++) {
            CHBParameterList *parameters = &m_resultParams;
            if (m_resultMask.contains(parameters->at(i), parameters))
                set++;
        }
        if (set == m_resultParams.count()) {
            result = 1;
            trace.info(msgResultSet);
        } else {
            trace.info(msgResultMissing);
        }
    }
    return result;
}

void CHBFunctionMethod::writeResult(CHBMessageStream *stream)
{
    CHBTrace trace(&traceWriteResult);
    int count = m_resultParams.count();
    for (int i = 0; i < count; i++) {
        if (!m_resultParams.at(i)->writeToStream(stream))
            trace.error(msgWriteParameterError, i);
    }
}

void CHBFunctionMethod::readParams(CHBMessageStream *stream, CHBParameterList *parameters)
{
    CHBTrace trace(&traceReadParams);
    int count = parameters->count();
    for (int i = 0; i < count; i++) {
        if (!parameters->at(i)->readFromStream(stream, 0))
            trace.error(msgReadParameterError, i);
    }
}

void CHBFunctionMethod::readSTARTMessage(CHBMessageStream *stream, int receiver)
{
    if (supports(SUPPORTS_SET)) {
        if (validateParams(stream, &m_startParams, receiver)) {
            readParams(stream, &m_startParams);
            notifySession(6, receiver, -1LL);
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_SET, receiver);
    }
}

void CHBFunctionMethod::readABORTMessage(CHBMessageStream *stream, int receiver)
{
    if (supports(SUPPORTS_GET)) {
        if (validateParams(stream, &m_abortParams, receiver))
            readParams(stream, &m_abortParams);
        notifySession(7, receiver, -1LL);
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_GET, receiver, stream);
    }
}

int CHBFunctionMethod::areValid(CHBParameterList *parameters)
{
    int result = 1;
    for (int i = 0; i < parameters->count(); i++) {
        if (!parameters->at(i)->isValidValue())
            result = 0;
    }
    return result;
}

void CHBFunctionMethod::notifySession(int type, int receiver, unsigned long long session)
{
    CHBFunctionEvent event(type);
    event.m_device = block()->address();
    event.m_functionId = m_functionId;
    event.m_receiver = receiver;
    event.m_8 = -1;
    event.m_12 = -1;
    event.m_requestId = session;
    event.m_32 = m_136;
    notifyClients(&event);
}

unsigned long long CHBFunctionMethod::sessionOf(int timerId)
{
    int count = m_sessions.count();
    for (int i = 0; i < count; i++) {
        if (CHBFuncTimer::matches(timerId, &m_sessions.at(i).m_session->m_timer))
            return m_sessions.at(i).m_id;
    }
    return 0;
}

CHBMethodSession *CHBFunctionMethod::sessionWithTimer(int timerId)
{
    int count = m_sessions.count();
    for (int i = 0; i < count; i++) {
        CHBMethodSession *session = m_sessions.at(i).m_session;
        if (CHBFuncTimer::matches(timerId, &session->m_timer))
            return session;
    }
    return 0;
}

static inline unsigned short handleOf(const unsigned long long &id)
{
    unsigned long long high = id & 0xffffffff00000000ULL;
    return static_cast<unsigned short>(static_cast<unsigned short>(id) - static_cast<unsigned short>(high));
}

CHBMethodSession *CHBFunctionMethod::sessionWithHandle(unsigned short handle)
{
    CHBMethodSession *session = 0;
    for (int i = 0; i < m_sessions.count() && !session; i++) {
        session = m_sessions.at(i).m_session;
        if (handle != handleOf(m_sessions.at(i).m_id))
            session = 0;
    }
    return session;
}

void CHBFunctionMethod::setSessionErrorInfo(unsigned long long id, const CHBMessageStream &info)
{
    CHBTrace trace(&traceSetErrorInfo);
    CHBMethodSession *session = this->session(id);
    if (session) {
        session->m_errorInfo.m_size = 0;
        session->m_errorInfo = info;
        session->m_errorPending = 1;
    } else {
        trace.error(msgNoSession);
    }
}

void CHBFunctionMethod::setSessionErrorCode(unsigned long long id, unsigned char code)
{
    CHBTrace trace(&traceSetErrorCode);
    CHBMethodSession *session = this->session(id);
    if (session) {
        session->m_errorCode = code;
        session->m_errorPending = 1;
    } else {
        trace.error(msgNoSession);
    }
}

void CHBFunctionMethod::clearSessionResult(unsigned long long id)
{
    CHBTrace trace(&traceClearResult);
    CHBMethodSession *session = this->session(id);
    if (session)
        session->m_resultMask.clear();
    else
        trace.error(msgSessionNotAvailable);
}

void CHBFunctionMethod::removeSessions()
{
    if (m_timer.isActive() && static_cast<unsigned short>(m_receiver))
        m_timer.stop();
    for (int i = m_sessions.count() - 1; i >= 0; i--) {
        unsigned long long id = m_sessions.at(i).m_id;
        if (static_cast<unsigned short>(id >> 32))
            removeSession(id);
    }
}

static inline unsigned bytesLeft(const CHBMessageStream *stream)
{
    unsigned size = stream->m_size;
    unsigned position = stream->m_position;
    return size > position ? size - position : 0;
}

int CHBFunctionMethod::validateParams(CHBMessageStream *stream, CHBParameterList *parameters, int receiver)
{
    int i = 0;
    int valid = 1;
    CHBTrace trace(&traceValidateParams);
    int count = parameters->count();
    CHBMessageStream info;
    unsigned char position = 0;
    unsigned long long session = 0;
    if (i >= count)
        goto finish;
    for (;;) {
        CHBParameter *parameter = parameters->at(i);
        unsigned start = stream->m_size - bytesLeft(stream);
        if (!parameter->validateStream(stream)) {
            unsigned end = stream->m_size - bytesLeft(stream);
            trace.warning(msgValidateError, i);
            position = i + 1 > 254 ? 0 : i + 1;
            info.writeByte(position);
            if (end > start && end <= static_cast<unsigned>(stream->m_size)) {
                int size = end - start;
                if (size != info.write(static_cast<const char *>(streamData(stream)) + start, size))
                    trace.error(msgStreamWriteError);
            }
            valid = 0;
            if (sessionOwning(parameters, &session)) {
                setSessionErrorCode(session, ERROR_WRONG_PARAMETER);
                setSessionErrorInfo(session, info);
                sendSessionError(session);
            } else {
                sendError(ERROR_WRONG_PARAMETER, info, receiver);
            }
        }
        if (++i >= count || !valid)
            break;
    }
finish:
    if (valid && !isCompletelyRead(stream)) {
        valid = 0;
        if (sessionOwning(parameters, &session)) {
            setSessionErrorCode(session, ERROR_INVALID_LENGTH);
            sendSessionError(session);
        } else {
            sendLengthError(receiver);
        }
    }
    stream->m_position = 0;
    return valid;
}

int CHBFunctionMethod::sendPending(int opType)
{
    int sent = 0;
    switch (opType) {
    case OPTYPE_STATUS:
        if (supports(SUPPORTS_STATUS) && areValid(&m_resultParams)) {
            CHBMessageStream stream;
            writeResult(&stream);
            vf2c();
            if (m_replyPending || m_132) {
                sendMessage(&stream, OPTYPE_STATUS);
                m_replyPending = 0;
                sent = 1;
            }
            if (m_timer.isActive())
                m_timer.stop();
        }
        break;
    case OPTYPE_ERROR:
        if (supports(SUPPORTS_ERROR) && m_errorPending && m_replyPending) {
            sendError(m_pendingErrorCode, m_pendingErrorInfo, m_receiver);
            m_replyPending = 0;
            sent = 1;
        }
        break;
    }
    return sent;
}

CHBMethodSession::CHBMethodSession(CHBTimerListener *listener)
    : m_160(0), m_errorCode(0), m_errorPending(0), m_timer(reinterpret_cast<CHBLogFuncBase *>(listener))
{
}

int CHBFunctionMethod::sendAvailable()
{
    int sent = 0;
    CHBTrace trace(&traceSend);
    if (m_errorPending) {
        if (m_replyPending) {
            sendError(m_pendingErrorCode, m_pendingErrorInfo, m_receiver);
            m_replyPending = 0;
            if (m_timer.isActive())
                m_timer.stop();
            sent = 1;
        }
    } else if (canCreateRESULTMessage()) {
        CHBMessageStream stream;
        writeResult(&stream);
        vf2c();
        if (m_replyPending || m_132) {
            sendMessage(&stream, OPTYPE_STATUS);
            m_replyPending = 0;
            if (m_timer.isActive())
                m_timer.stop();
            sent = 1;
        }
    }
    if (!sent)
        trace.warning(msgNothingToSend, functionIdOf(this));
    return sent;
}

CHBFunctionMethod::CHBFunctionMethod()
    : m_292(0), m_timer(reinterpret_cast<CHBLogFuncBase *>(static_cast<CHBTimerListener *>(this))),
      m_processingTimeout(0), m_processingInterval(0),
      m_keepsSessions(0)
{
}

int CHBFunctionMethod::sessionOwning(CHBParameterList *parameters, unsigned long long *id)
{
    int found = 0;
    int count = m_sessions.count();
    for (int i = 0; i < count; i++) {
        CHBMethodSession *session = m_sessions.at(i).m_session;
        if (&session->m_abortAckParams == parameters)
            found = 1;
        else if (&session->m_startAckParams == parameters)
            found = 1;
        else if (&session->m_startResultAckParams == parameters)
            found = 1;
        else if (&session->m_resultParams == parameters)
            found = 1;
        else if (&session->m_processingParams == parameters)
            found = 1;
        if (found) {
            *id = m_sessions.at(i).m_id;
            break;
        }
    }
    return found;
}

int CHBFunctionMethod::sendSessionResult(unsigned long long id)
{
    int sent = 0;
    CHBTrace trace(&traceSendSessionResult);
    CHBMethodSession *session = this->session(id);
    if (session && session->m_errorPending) {
        sendSessionError(id);
        if (session->m_timer.isActive())
            session->m_timer.stop();
        sent = 1;
    } else if (canCreateSessionRESULTMessage(id)) {
        CHBMessageStream stream;
        writeSessionResult(id, &stream);
        vf40(id);
        sendSessionMessage(id, &stream, OPTYPE_RESULTACK);
        if (session && session->m_timer.isActive())
            session->m_timer.stop();
        sent = 1;
    } else {
        trace.warning(msgNoSessionToSend, functionIdOf(this), id);
    }
    return sent;
}

int CHBFunctionMethod::createSession(unsigned long long id)
{
    int created = 0;
    CHBMethodSession *session = new CHBMethodSession(this);
    if (session) {
        if (m_sessions.insert(id, session)) {
            initializeSession(session);
            created = 1;
        } else if (m_sessions.indexOf(id) != -1) {
            delete session;
            notifySession(EVENT_SESSION_EXISTS, id >> 32, id);
        } else {
            notifySession(EVENT_SESSION_FAILED, id >> 32, id);
        }
    }
    return created;
}

int CHBFunctionMethod::removeSession(unsigned long long id)
{
    int removed = 0;
    CHBMethodSession *session = this->session(id);
    if (session) {
        if (session->m_timer.isActive())
            session->m_timer.stop();
        int count = session->m_parameters.count();
        for (int i = 0; i < count; i++) {
            CHBParameter *parameter = session->m_parameters.at(i);
            if (!parameter)
                hbAssertFailed(576, fileFunctionMethod);
            else
                delete parameter;
        }
        delete session;
        m_sessions.remove(id);
        removed = 1;
    }
    return removed;
}

static inline int clientCount(const CHBHandlerList &clients)
{
    return clients.m_count;
}

CHBFunctionMethod::~CHBFunctionMethod()
{
    for (int i = m_sessions.count() - 1; i >= 0; i--)
        removeSession(m_sessions.at(i).m_id);
}

void CHBFunctionMethod::readSTARTRESULTMessage(CHBMessageStream *stream, int receiver)
{
    if (supports(SUPPORTS_SETGET)) {
        if (clientCount(m_clients) == 0) {
            sendError(ERROR_NOT_PROCESSED, CHBMessageStream(), receiver);
            return;
        }
        if (validateParams(stream, &m_176, receiver)) {
            readParams(stream, &m_176);
            notifySession(8, receiver, -1LL);
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_SETGET, receiver, stream);
    }
}

void CHBFunctionMethod::onTimer(CHBTimerEvent *event)
{
    int timerId = event->m_timerId;
    CHBMethodSession *session = sessionWithTimer(timerId);
    if (session) {
        if (CHBFuncTimer::matches(timerId, &session->m_timer)) {
            sendSessionProcessing(sessionOf(timerId));
            if (!session->m_timer.isActive() && m_processingInterval)
                session->m_timer.start(m_processingInterval, timerForever);
        }
    } else if (CHBFuncTimer::matches(timerId, &m_timer)) {
        sendProcessing();
        if (!m_timer.isActive() && m_processingInterval)
            m_timer.start(m_processingInterval, timerForever);
    }
}

void CHBFunctionMethod::sendProcessing()
{
    if (m_replyPending) {
        if (!m_block) {
            hbAssertFailed(700, fileFunctionMethod);
            return;
        }
        int fblock = m_block->m_fblockId;
        int instance = m_block->m_instanceId;
        CHBMessageStream stream;
        unsigned short length = stream.m_size;
        MOSTHeader header(static_cast<unsigned short>(m_receiver), fblock, instance, m_functionId, 11, length);
        CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, 0, 255));
        event->post(currentThread(), CHBQueueAddress(static_cast<unsigned>(m_receiver) >> 16, 0));
    }
}

void CHBFunctionMethod::sendSessionMessage(unsigned long long id, CHBMessageStream *stream, unsigned char opType)
{
    if (!m_block) {
        hbAssertFailed(420, fileFunctionMethod);
        return;
    }
    int fblock = m_block->m_fblockId;
    int instance = m_block->m_instanceId;
    if (m_sessions.indexOf(id) != -1) {
        if (static_cast<unsigned>(stream->m_size) <= 0x7fff || m_priority) {
            unsigned short length = stream->m_size;
            MOSTHeader header(static_cast<unsigned short>(id >> 32), fblock, instance, m_functionId, opType, length);
            CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, *stream, m_priority, m_retries));
            event->post(currentThread(), queueAddress(static_cast<unsigned>(id >> 32) >> 16));
        }
    } else {
        notifySession(EVENT_SESSION_FAILED, id >> 32, id);
    }
}
