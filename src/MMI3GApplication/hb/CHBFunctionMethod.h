#ifndef CHBFUNCTIONMETHOD_H
#define CHBFUNCTIONMETHOD_H

#pragma interface
#include "CHBFunctionPropSingle.h"
#include "CHBParaTag.h"

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(CHBTimerEvent *event);

private:
    int m_4[3];
};

class CHBMethodSession {
public:
    CHBMethodSession(CHBTimerListener *listener);
    virtual ~CHBMethodSession();

    CHBParameterList m_parameters;
    CHBParameterList m_startAckParams;
    CHBParameterList m_startResultAckParams;
    CHBParameterList m_abortAckParams;
    CHBParameterList m_resultParams;
    CHBParameterList m_processingParams;
    CHBParameterMask m_124;
    CHBParameterMask m_resultMask;
    CHBParameterMask m_148;
    int m_160;
    unsigned char m_errorCode;
    CHBMessageStream m_errorInfo;
    int m_errorPending;
    CHBFuncTimer m_timer;
};

struct CHBMethodSessionEntry {
    unsigned long long m_id;
    CHBMethodSession *m_session;
};

class CHBMethodSessions {
public:
    CHBMethodSessions();
    ~CHBMethodSessions();
    int count() const { return m_count; }
    CHBMethodSessionEntry &at(int index) __asm__("FUN_080ad320");
    int insert(const unsigned long long &id, CHBMethodSession *const &session) __asm__("FUN_080ae638");
    int indexOf(const unsigned long long &id) const __asm__("FUN_080ac7ec");
    int remove(const unsigned long long &id) __asm__("FUN_080ae7c0");

    int m_count;
    int m_4[7];
};

class CHBFunctionMethod : public CHBFunctionBase, public CHBTimerListener {
public:
    CHBFunctionMethod();
    virtual ~CHBFunctionMethod();
    virtual int vf0c(CHBLogFuncMessage *message, int receiver) __asm__("FUN_080ad7cc");
    virtual void onTimer(CHBTimerEvent *event) __asm__("FUN_080ade04");
    virtual int canCreateRESULTMessage() __asm__("FUN_080ab818");
    virtual int canCreateSessionRESULTMessage(unsigned long long session) __asm__("FUN_080ab8e4");
    virtual void writeResult(CHBMessageStream *stream) __asm__("FUN_080ab9e0");
    virtual void writeSessionResult(unsigned long long session, CHBMessageStream *stream) __asm__("FUN_080aba70");
    virtual void readSTARTMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080abe38");
    virtual void readSTARTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080abecc");
    virtual void readSTARTRESULTMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080ac568");
    virtual void readABORTMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080ac110");
    virtual void readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080ac30c");
    virtual void readABORTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080ac830");
    virtual void sendSessionMessage(unsigned long long id, CHBMessageStream *stream, unsigned char opType) __asm__("FUN_080ae270");
    virtual void initializeSession(CHBMethodSession *session);

    int validateParams(CHBMessageStream *stream, CHBParameterList *parameters, int receiver) __asm__("FUN_080abb7c");
    void readParams(CHBMessageStream *stream, CHBParameterList *parameters) __asm__("FUN_080abdb0");
    int areValid(CHBParameterList *parameters) __asm__("FUN_080ac19c");
    int sendResult() __asm__("FUN_080acf00");
    int sendPending(int opType) __asm__("FUN_080ac1f0");
    int sendAvailable() __asm__("FUN_080acf20");
    int sessionOwning(CHBParameterList *parameters, unsigned long long *id) __asm__("FUN_080ad334");
    int createSession(unsigned long long id) __asm__("FUN_080ae674");
    void sendProcessing() __asm__("FUN_080adce0");
    void sendSessionProcessing(unsigned long long id) __asm__("FUN_080adb30");
    void sendSessionError(unsigned long long id) __asm__("FUN_080aded8");
    void notifySession(int type, int receiver, unsigned long long session) __asm__("FUN_080ad074");
    unsigned long long sessionOf(int timerId) __asm__("FUN_080ad3dc");
    CHBMethodSession *sessionWithTimer(int timerId) __asm__("FUN_080ad450");
    CHBMethodSession *sessionWithHandle(unsigned short handle) __asm__("FUN_080ad4b8");
    CHBMethodSession *session(unsigned long long id) __asm__("FUN_080ad560");
    void setSessionErrorInfo(unsigned long long id, const CHBMessageStream &info) __asm__("FUN_080ad5a8");
    void setSessionErrorCode(unsigned long long id, unsigned char code) __asm__("FUN_080ad630");
    int setResultChanged(unsigned long long id, CHBParameter *parameter) __asm__("FUN_080ad720");
    void clearSessionResult(unsigned long long id) __asm__("FUN_080ad6a8");
    int sendSessionResult(unsigned long long id) __asm__("FUN_080ae130");
    int removeSession(unsigned long long id) __asm__("FUN_080ae7fc");
    void removeSessions() __asm__("FUN_080ae8c8");
    int finishSession(unsigned long long id) __asm__("FUN_080ae940");

    CHBParameterList m_startParams;
    CHBParameterList m_176;
    CHBParameterList m_resultParams;
    CHBParameterList m_216;
    CHBParameterList m_abortParams;
    CHBParameterMask m_256;
    CHBParameterMask m_resultMask;
    CHBParameterMask m_280;
    int m_292;
    CHBFuncTimer m_timer;
    int m_processingTimeout;
    int m_processingInterval;
    int m_keepsSessions;
    CHBMethodSessions m_sessions;
};

#endif
