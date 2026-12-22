/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 */
#include "CHBFunctionMethod.h"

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
