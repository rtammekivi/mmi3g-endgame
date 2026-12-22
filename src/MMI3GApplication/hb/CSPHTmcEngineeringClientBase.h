#pragma interface

#include "CHBClientBase.h"

class CHBClient_0906dc98;

class CSPHTmcEngineeringClientBaseBroker {
public:
    static CSPHTmcEngineeringClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0906d650");
    void detach(CHBClient_0906dc98 *client) __asm__("FUN_0906d6f4");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0906d698");
};

class CHBClient_0906dc98 {
public:
    CHBClient_0906dc98();
    virtual ~CHBClient_0906dc98();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHTmcEngineeringClientBase : public CHBClient_0906dc98, public CHBListener_093d4d2c {
public:
    CSPHTmcEngineeringClientBase(void *context);
    virtual ~CSPHTmcEngineeringClientBase();
    void requestEngineeringMode(int enable) __asm__("FUN_0893c864");
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0906cf98");
    virtual int vf3() __asm__("FUN_0906cee8");
    virtual int vf4() __asm__("FUN_0906cefc");
    virtual int vf5() __asm__("FUN_0906cf10");
    virtual int vf6() __asm__("FUN_0906cf24");
    virtual int vf7() __asm__("FUN_0906cf38");
    virtual int vf8() __asm__("FUN_0906cf4c");
    virtual void notify1() __asm__("FUN_0906cf6c");
    virtual void notify2() __asm__("FUN_0906cf88");

private:
    CSPHTmcEngineeringClientBaseBroker *m_broker;
    int m_24;
};
