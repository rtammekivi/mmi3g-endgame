#pragma interface

#include "CHBClientBase.h"

class CHBClient_09167a98;

class CSPHConManClientBaseBroker {
public:
    static CSPHConManClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091674d4");
    void detach(CHBClient_09167a98 *client) __asm__("FUN_0916754c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_09167504");
};

class CHBClient_09167a98 {
public:
    CHBClient_09167a98();
    virtual ~CHBClient_09167a98();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHConManClientBase : public CHBClient_09167a98, public CHBListener_093d4d2c {
public:
    CSPHConManClientBase(void *context);
    virtual ~CSPHConManClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09166ec0");
    virtual int vf3() __asm__("FUN_09166e4c");
    virtual int vf4() __asm__("FUN_09166e60");
    virtual int vf5() __asm__("FUN_09166e74");
    virtual void notify1() __asm__("FUN_09166e94");
    virtual void notify2() __asm__("FUN_09166eb0");

private:
    CSPHConManClientBaseBroker *m_broker;
    int m_24;
};
