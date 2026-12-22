#pragma interface

#include "CHBClientBase.h"

class CHBClient_0902aad8;
class CErrorCodeList;
class CErrorEnvironment;
class CHBString;

class CSGErrorMemoryAppClientBaseBroker {
public:
    static CSGErrorMemoryAppClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0902a3f0");
    void detach(CHBClient_0902aad8 *client) __asm__("FUN_0902a468");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0902a420");
};

class CHBClient_0902aad8 {
public:
    CHBClient_0902aad8();
    virtual ~CHBClient_0902aad8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGErrorMemoryAppClientBase : public CHBClient_0902aad8, public CHBListener_093d4d2c {
public:
    CSGErrorMemoryAppClientBase(void *context);
    virtual ~CSGErrorMemoryAppClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09029de4");
    virtual int vf3() __asm__("FUN_09029d6c");
    virtual int vf4() __asm__("FUN_09029d80");
    virtual int vf5() __asm__("FUN_09029d94");
    virtual int vf6() __asm__("FUN_09029da8");
    virtual void notify1() __asm__("FUN_09029dbc");
    virtual void notify2() __asm__("FUN_09029dd0");

    void registerTrigger(const CErrorCodeList &codes, const CHBString &name) __asm__("FUN_0856f7c8");
    void unregisterTrigger(const CHBString &name) __asm__("FUN_0856f7fc");
    void setStatus(int code, const int &status, const CErrorEnvironment &environment) __asm__("FUN_08589080");

private:
    CSGErrorMemoryAppClientBaseBroker *m_broker;
    int m_24;
};
