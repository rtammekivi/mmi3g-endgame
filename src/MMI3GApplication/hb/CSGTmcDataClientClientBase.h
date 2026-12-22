#pragma interface

#include "CHBClientBase.h"

class CHBClient_080f08d4;
class CHBString;
class CTmcEventDataList;
class CTmcIdList;
class CTmcStorageIdUpdates;

class CSGTmcDataClientClientBaseBroker {
public:
    static CSGTmcDataClientClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_080efebc");
    void detach(CHBClient_080f08d4 *client) __asm__("FUN_080eff5c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_080efeec");
    void request(int id, CHBClient_080f08d4 *client) __asm__("FUN_080eff34");
    void cancel(int id, CHBClient_080f08d4 *client) __asm__("FUN_080eff48");
    void memInit(int address, int length, int pid, const CHBString &path, int offset) __asm__("FUN_080effc8");
};

class CHBClient_080f08d4 {
public:
    CHBClient_080f08d4();
    virtual ~CHBClient_080f08d4();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGTmcDataClientClientBase : public CHBClient_080f08d4, public CHBListener_093d4d2c {
public:
    CSGTmcDataClientClientBase(void *context);
    virtual ~CSGTmcDataClientClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_080ef5fc");
    virtual int vf3() __asm__("FUN_080ef510");
    virtual int vf4() __asm__("FUN_080ef524");
    virtual int vf5() __asm__("FUN_080ef538");
    virtual int vf6() __asm__("FUN_080ef54c");
    virtual int vf7() __asm__("FUN_080ef560");
    virtual int vf8() __asm__("FUN_080ef574");
    virtual int vf9() __asm__("FUN_080ef588");
    virtual int vf10() __asm__("FUN_080ef59c");
    virtual int vf11() __asm__("FUN_080ef5b0");
    virtual void notify1() __asm__("FUN_080ef5d0");
    virtual void notify2() __asm__("FUN_080ef5ec");

    void request(int id, bool start) __asm__("FUN_080ef4c8");
    int registerClient() __asm__("FUN_080e2cfc");
    void sendDetails(int clientId, const CTmcEventDataList &events, const CTmcIdList &storageIds) __asm__("FUN_080e2cc8");
    void unregisterClient() __asm__("FUN_080e342c");
    void update(const CTmcStorageIdUpdates &updates) __asm__("FUN_080e2d38");
    void memInit(int address, int length, int pid, const CHBString &path, int offset) __asm__("FUN_080e2c8c");

private:
    CSGTmcDataClientClientBaseBroker *m_broker;
    int m_24;
};
