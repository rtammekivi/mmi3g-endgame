#pragma interface

#include "CHBClientBase.h"

class CHBClient_08529de0;

class CSGPersistencyClientBaseBroker {
public:
    static CSGPersistencyClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08529578");
    void detach(CHBClient_08529de0 *client) __asm__("FUN_08529620");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_085295d8");
};

class CHBClient_08529de0 {
public:
    CHBClient_08529de0();
    virtual ~CHBClient_08529de0();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGPersistencyClientBase : public CHBClient_08529de0, public CHBListener_093d4d2c {
public:
    CSGPersistencyClientBase(void *context);
    virtual ~CSGPersistencyClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08528b7c");
    virtual int vf3() __asm__("FUN_08528a7c");
    virtual int vf4() __asm__("FUN_08528a90");
    virtual int vf5() __asm__("FUN_08528aa4");
    virtual int vf6() __asm__("FUN_08528ab8");
    virtual int vf7() __asm__("FUN_08528acc");
    virtual int vf8() __asm__("FUN_08528ae0");
    virtual int vf9() __asm__("FUN_08528af4");
    virtual int vf10() __asm__("FUN_08528b08");
    virtual int vf11() __asm__("FUN_08528b1c");
    virtual int vf12() __asm__("FUN_08528b30");
    virtual void notify1() __asm__("FUN_08528b50");
    virtual void notify2() __asm__("FUN_08528b6c");

private:
    CSGPersistencyClientBaseBroker *m_broker;
    int m_24;
};
