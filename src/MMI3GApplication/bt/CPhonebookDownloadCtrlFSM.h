#ifndef CPHONEBOOKDOWNLOADCTRLFSM_H
#define CPHONEBOOKDOWNLOADCTRLFSM_H

#pragma interface
#include "CHBString.h"

class CHBEventHandler {
public:
    CHBEventHandler();
    virtual ~CHBEventHandler();
    virtual void vf08();
    virtual void vf0c();

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBEventHandler *owner);

private:
    int m_0[4];
};

class CPhonebookDownloadCtrlFSMContext;

class CSimIdentity {
public:
    CSimIdentity();

private:
    int m_0[4];
};

class CConnectionInfo {
public:
    CConnectionInfo();

private:
    int m_0;
};

class CPhonebookDownloadCtrlFSMTriggers {
public:
    CPhonebookDownloadCtrlFSMTriggers();
    virtual void vf00();
    void initialize() __asm__("FUN_0921d528");

private:
    int m_4[3];
};

class CPhonebookDownloadCtrlFSM : public CHBEventHandler, public CPhonebookDownloadCtrlFSMTriggers {
public:
    CPhonebookDownloadCtrlFSM(CPhonebookDownloadCtrlFSMContext *context);

private:
    CPhonebookDownloadCtrlFSMContext *m_context;
    int m_history[32];
    int m_state;
    int m_inAction;
    CHBTimer m_timer;
    int m_timeout;
    CHBString m_device;
    int m_196;
    int m_200;
    int m_204;
    int m_208;
    CSimIdentity m_sim;
    int m_228;
    CConnectionInfo m_connection;
};

#endif
