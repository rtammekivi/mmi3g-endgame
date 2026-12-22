#ifndef CHBFUNCTIONMETHOD_H
#define CHBFUNCTIONMETHOD_H

#pragma interface
#include "CHBFunctionPropSingle.h"

class CHBMethodSession {
public:
    int m_0[21];
    CHBParameterList m_resultParams;
    int m_104[8];
    CHBParameterMask m_resultMask;
    int m_148[4];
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
    int count() const { return m_count; }
    CHBMethodSessionEntry &at(int index) __asm__("FUN_080ad320");

    int m_count;
    int m_4[7];
};

class CHBFunctionMethod : public CHBFunctionBase {
public:
    virtual int canCreateRESULTMessage() __asm__("FUN_080ab818");
    virtual int canCreateSessionRESULTMessage(unsigned long long session) __asm__("FUN_080ab8e4");
    virtual void writeResult(CHBMessageStream *stream) __asm__("FUN_080ab9e0");
    virtual void writeSessionResult(unsigned long long session, CHBMessageStream *stream) __asm__("FUN_080aba70");
    virtual void readSTARTMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080abe38");
    virtual void vf5c();
    virtual void vf60();
    virtual void readABORTMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080ac110");

    int validateParams(CHBMessageStream *stream, CHBParameterList *parameters, int receiver) __asm__("FUN_080abb7c");
    void readParams(CHBMessageStream *stream, CHBParameterList *parameters) __asm__("FUN_080abdb0");
    int areValid(CHBParameterList *parameters) __asm__("FUN_080ac19c");
    int sendResult() __asm__("FUN_080acf00");
    void notifySession(int type, int receiver, unsigned long long session) __asm__("FUN_080ad074");
    unsigned long long sessionOf(int timerId) __asm__("FUN_080ad3dc");
    CHBMethodSession *sessionWithTimer(int timerId) __asm__("FUN_080ad450");
    CHBMethodSession *sessionWithHandle(unsigned short handle) __asm__("FUN_080ad4b8");
    CHBMethodSession *session(unsigned long long id) __asm__("FUN_080ad560");
    void setSessionErrorInfo(unsigned long long id, const CHBMessageStream &info) __asm__("FUN_080ad5a8");
    void setSessionErrorCode(unsigned long long id, unsigned char code) __asm__("FUN_080ad630");
    void clearSessionResult(unsigned long long id) __asm__("FUN_080ad6a8");
    int sendSessionResult(unsigned long long id) __asm__("FUN_080ae130");
    int removeSession(unsigned long long id) __asm__("FUN_080ae7fc");
    void removeSessions() __asm__("FUN_080ae8c8");
    int finishSession(unsigned long long id) __asm__("FUN_080ae940");

    int m_140[4];
    CHBParameterList m_startParams;
    CHBParameterList m_176;
    CHBParameterList m_resultParams;
    CHBParameterList m_216;
    CHBParameterList m_abortParams;
    CHBParameterMask m_256;
    CHBParameterMask m_resultMask;
    int m_280[4];
    CHBFuncTimer m_timer;
    int m_312[2];
    int m_keepsSessions;
    CHBMethodSessions m_sessions;
};

#endif
