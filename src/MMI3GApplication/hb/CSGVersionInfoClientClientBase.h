#pragma interface

#include "CHBClientBase.h"

class CHBClient_08fba4c4;

class CSGVersionInfoClientClientBaseBroker {
public:
    static CSGVersionInfoClientClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08fb9e5c");
    void detach(CHBClient_08fba4c4 *client) __asm__("FUN_08fb9f2c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08fb9ebc");
};

class CHBClient_08fba4c4 {
public:
    CHBClient_08fba4c4();
    virtual ~CHBClient_08fba4c4();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGVersionInfoClientClientBase : public CHBClient_08fba4c4, public CHBListener_093d4d2c {
public:
    CSGVersionInfoClientClientBase(void *context);
    virtual ~CSGVersionInfoClientClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fb9660");
    virtual int vf3() __asm__("FUN_08fb95ec");
    virtual int vf4() __asm__("FUN_08fb9600");
    virtual int vf5() __asm__("FUN_08fb9614");
    virtual void notify1() __asm__("FUN_08fb9634");
    virtual void notify2() __asm__("FUN_08fb9650");

    int requestVersionList() __asm__("FUN_086ad23c");

private:
    CSGVersionInfoClientClientBaseBroker *m_broker;
    int m_24;
};
