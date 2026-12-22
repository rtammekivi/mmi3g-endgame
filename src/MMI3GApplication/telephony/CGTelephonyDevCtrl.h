#ifndef CGTELEPHONYDEVCTRL_H
#define CGTELEPHONYDEVCTRL_H

#pragma interface
#include "CGTelCallHandler.h"

extern const CHBTraceInfo traceTelephonyDevCtrl __asm__("d_09cdb510");
extern const char sourceFileTelephonyDevCtrl[] __asm__("s_0950be14");

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CMostEventClient {
public:
    CMostEventClient();
    virtual ~CMostEventClient();

private:
    int m_4[3];
};

class CMainPhoneActionHandler;
class CMostEventId;

class CMostDispatcher {
public:
    static CMostDispatcher *instance() __asm__("FUN_08063e00");
    void add(const CMostEventId *id, CMostEventClient *client) __asm__("FUN_08345694");
    void remove(const CMostEventId *id, CMostEventClient *client) __asm__("FUN_083456c8");
};

const CMostEventId *telephonyEventId() __asm__("FUN_0850a1cc");

class CFSMMainPhoneFSM {
public:
    CFSMMainPhoneFSM(CMainPhoneActionHandler *handler);
    virtual ~CFSMMainPhoneFSM();
    virtual void enterInitialState();
    void initialise() __asm__("FUN_0841a1c4");
    void setClient(const CHBString &name) __asm__("FUN_08421bd0");
    void clearClient() __asm__("FUN_08421a88");
    void shutDown() __asm__("FUN_08421d18");
    void *operator new(unsigned size) __asm__("FUN_0807e738");

private:
    enum { STATES = 18, NO_SUBSTATE = 16 };

    CMainPhoneActionHandler *m_handler;
    int m_subStates[STATES];
    int m_state;
};

class CTelStartupHandlerAccess;
class CTelGeneralHandlerAccess;
class CTelCallHandlerAccess;
class CTelNotificationsHandlerAccess;

class CMainPhoneActionHandler {
public:
    void setHandlers(CTelStartupHandlerAccess *startup, CTelGeneralHandlerAccess *general, CTelCallHandlerAccess *calls, CTelNotificationsHandlerAccess *notifications) __asm__("FUN_08416b2c");
};

class CTelephonyFactory {
public:
    virtual void vf0();
    virtual void vf4();
    virtual bool createMainActionHandler();
    virtual bool createHandlers(unsigned char instanceId, CFSMMainPhoneFSM *fsm, CTelephonyStubAccess *stub);
    virtual void destroy();
    virtual CMainPhoneActionHandler *mainActionHandler();
    virtual void vf18();
    virtual CTelStartupHandlerAccess *startupHandler();
    virtual CTelGeneralHandlerAccess *generalHandler();
    virtual CTelCallHandlerAccess *callHandler();
    virtual CTelNotificationsHandlerAccess *notificationsHandler();
};

class CGTelephonyDevCtrl : public CHBObject, public CTelephonyStubAccess, public CMostEventClient {
public:
    CGTelephonyDevCtrl(CTelephonyFactory *factory);
    virtual ~CGTelephonyDevCtrl();
    void operator delete(void *object) __asm__("FUN_0807e414");
    virtual void registerInstance(const unsigned char &instanceId);
    virtual void disconnect() __asm__("FUN_084185c4");
    virtual void registerClient(const CHBString &client);
    virtual void unregisterClient() __asm__("FUN_0841870c");
    virtual void request6();
    virtual void request7();
    virtual void request8();
    virtual void request9();
    virtual void request10();
    virtual void request11();
    virtual void request12();
    virtual void request13();
    virtual void request14();
    virtual void request15();
    virtual void request16();
    virtual void request17();
    virtual void request18();
    virtual void request19();
    virtual void request20();
    virtual void request21();
    virtual void request22();
    virtual void request23();
    virtual void request24();
    virtual void request25();
    virtual void request26();
    virtual void request27();
    virtual void request28();
    virtual void request29();
    virtual void request30();
    virtual void request31();
    virtual void request32();
    virtual void request33();
    virtual void notifyEvent();
    void connect(unsigned char instanceId) __asm__("FUN_0841874c");
    void dumpProperties() __asm__("FUN_08419760");

private:
    int isConnected() const { return m_fsm != 0; }

    CFSMMainPhoneFSM *m_fsm;
    CTelephonyFactory *m_factory;
    CHBString m_client;
};

#endif
