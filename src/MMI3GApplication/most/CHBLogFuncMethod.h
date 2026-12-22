#ifndef CHBLOGFUNCMETHOD_H
#define CHBLOGFUNCMETHOD_H

#pragma interface
#include "CHBLogFuncBase.h"

enum {
    OPTYPE_START = 0,
    OPTYPE_ABORT = 1,
    OPTYPE_STARTRESULT = 2,
    OPTYPE_STARTRESULTACK = 6,
    OPTYPE_ABORTACK = 7,
    OPTYPE_STARTACK = 8,
    OPTYPE_ERRORINFOACK = 9,
    OPTYPE_PROCESSINGACK = 10,
    OPTYPE_PROCESSING = 11,
    OPTYPE_RESULT = 12,
    OPTYPE_RESULTACK = 13
};

enum {
    SUPPORTS_START = 1,
    SUPPORTS_ABORT = 2,
    SUPPORTS_STARTRESULT = 4,
    SUPPORTS_STARTRESULTACK = 0x40,
    SUPPORTS_ABORTACK = 0x80,
    SUPPORTS_STARTACK = 0x100,
    SUPPORTS_ERRORACK = 0x200,
    SUPPORTS_RESULT = 0x1000,
    SUPPORTS_RESULTACK = 0x2000
};

enum {
    SESSION_STARTED = 2,
    SESSION_ABORTED = 4,
    SESSION_FINISHED = 5,
    SESSION_FAILED = 6
};

class CHBMethodSession {
public:
    CHBMethodSession(unsigned short senderHandle, CHBLogFuncBase *function);
    virtual ~CHBMethodSession();

    void stopRetries()
    {
        if (m_retryLimit) {
            m_retryTimer.stop();
            m_retries = 0;
        }
    }

    unsigned short m_senderHandle;
    int m_state;
    CHBParameterList m_params;
    CHBParameterList m_startParams;
    CHBParameterList m_startResultParams;
    CHBParameterList m_resultParams;
    CHBParameterList m_errorParams;
    CHBParameterList m_abortParams;
    CHBParameterMask m_startMask;
    CHBParameterMask m_resultMask;
    CHBParameterMask m_abortMask;
    int m_abortRequested;
    CHBFuncTimer m_resultTimer;
    CHBFuncTimer m_retryTimer;
    int m_retries;
    int m_retryLimit;
    CHBMessageStream m_lastMessage;
    unsigned char m_lastOpType;
    unsigned char m_errorCode;
    CHBMessageStream m_errorInfo;
    CHBFuncTimer m_processingTimer;
    MessageStatus m_status;
    int m_284;
    CHBFuncTimer m_abortTimer;
};

struct CHBMethodSessionEntry {
    unsigned short m_senderHandle;
    CHBMethodSession *m_session;
};

class CHBMethodSessions {
public:
    CHBMethodSessions();
    ~CHBMethodSessions();
    int count() const { return m_count; }
    int find(const unsigned short &senderHandle) __asm__("FUN_08c65be4");
    CHBMethodSessionEntry &at(int index) __asm__("FUN_08c65a80");
    int insert(const unsigned short &senderHandle, CHBMethodSession *const &session) __asm__("FUN_08c683f8");
    int remove(const unsigned short &senderHandle) __asm__("FUN_08c68c04");

    int m_count;
    int m_pad4[6];
};

class CHBLogFuncMethod : public CHBLogFuncBase {
public:
    CHBLogFuncMethod(CHBLogFuncConfig *config);
    virtual ~CHBLogFuncMethod();
    virtual void onTimer(CHBTimerEvent *event);
    virtual int processEvent(CHBLogFuncMessage *message);
    virtual int sendAvailableMessage();
    virtual void onHandleEvent(unsigned short handle);
    virtual void onHandleRemoved(unsigned short handle);
    virtual void resetAckProtocols(unsigned short senderHandle);
    virtual void readERRORACKMessage(CHBMessageStream *stream);
    virtual void readPROCESSINGMessage(CHBMessageStream *stream);
    virtual void readPROCESSINGACKMessage(CHBMessageStream *stream);
    virtual int canCreateSTARTMessage() = 0;
    virtual int canCreateSTARTACKMessage(unsigned short senderHandle) = 0;
    virtual int canCreateSTARTRESULTMessage() = 0;
    virtual int canCreateSTARTRESULTACKMessage(unsigned short senderHandle) = 0;
    virtual int canCreateABORTMessage() = 0;
    virtual int canCreateABORTACKMessage(unsigned short senderHandle) = 0;
    virtual void writeParams(CHBMessageStream *stream, int opType) = 0;
    virtual void writeAckParams(unsigned short senderHandle, CHBMessageStream *stream, int opType) = 0;
    virtual void readRESULTMessage(CHBMessageStream *stream) = 0;
    virtual void readRESULTACKMessage(CHBMessageStream *stream) = 0;
    virtual void createParams(CHBMethodSession *session) = 0;
    virtual void initParams(CHBMethodSession *session) = 0;

    unsigned nextSenderHandle() __asm__("FUN_08c66e60");
    CHBMethodSession *sessionOfTimer(int timerId) __asm__("FUN_08c66fd4");
    CHBMethodSession *session(unsigned short senderHandle) __asm__("FUN_08c67528");
    void stopProcessingSessionTimer(CHBMessageStream *stream) __asm__("FUN_08c6756c");
    int selectResultParams(unsigned short senderHandle) __asm__("FUN_08c67a48");
    int sendAvailableAckMessage(unsigned short senderHandle) __asm__("FUN_08c67cfc");
    int sendUnconnected(unsigned short senderHandle) __asm__("FUN_08c66b08");
    int sendAck(unsigned short senderHandle) __asm__("FUN_08c68130");
    unsigned createSession() __asm__("FUN_08c68b04");
    int acceptSession(unsigned short senderHandle) __asm__("FUN_08c68434");
    void removeSession(unsigned short senderHandle) __asm__("FUN_08c68c40");
    void setSessionState(unsigned short senderHandle, int state) __asm__("FUN_08c67c0c");
    int addStartAckParam(unsigned short senderHandle, CHBParameter *parameter) __asm__("FUN_08c66dac");
    int addResultAckParam(unsigned short senderHandle, CHBParameter *parameter) __asm__("FUN_08c66ddc");

    void startResultTimer(CHBFuncTimer &timer)
    {
        if (!timer.isActive() && m_config->m_methodTimeout)
            timer.start(m_config->m_methodTimeout, 1);
    }
    void stopResultTimer(CHBFuncTimer &timer)
    {
        if (timer.isActive() && m_config->m_methodTimeout)
            timer.stop();
    }
    void startProcessingTimer(CHBFuncTimer &timer)
    {
        if (!timer.isActive() && m_config->m_68)
            timer.start(m_config->m_68, 1);
    }
    void stopProcessingTimer(CHBFuncTimer &timer)
    {
        if (timer.isActive() && m_config->m_68)
            timer.stop();
    }
    void restartProcessingTimer(CHBFuncTimer &timer)
    {
        if (timer.isActive())
            timer.stop();
        if (m_config->m_72)
            timer.start(m_config->m_72, 1);
    }

    CHBParameterList m_startParams;
    CHBParameterList m_startResultParams;
    CHBParameterList m_resultParams;
    CHBParameterList m_errorParams;
    CHBParameterList m_abortParams;
    CHBParameterMask m_startMask;
    CHBParameterMask m_resultMask;
    CHBParameterMask m_abortMask;
    int m_abortRequested;
    int m_checkProcessing;
    CHBFuncTimer m_processingMessageTimer;
    unsigned char m_lastSenderHandle;
    int m_abortTimeout;
    int m_acceptSessions;
    CHBMethodSessions m_sessions;
};

#endif
