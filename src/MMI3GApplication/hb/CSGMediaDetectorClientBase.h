#pragma interface

#include "CHBClientBase.h"

class CHBClient_08468e84;

class CSGMediaDetectorClientBaseBroker {
public:
    static CSGMediaDetectorClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_084687c4");
    void detach(CHBClient_08468e84 *client) __asm__("FUN_08468864");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_084687f4");
    void request(int id, CHBClient_08468e84 *client) __asm__("FUN_0846883c");
    void cancel(int id, CHBClient_08468e84 *client) __asm__("FUN_08468850");
    int allMediaState() const { return m_allMediaState; }

private:
    char m_0[156];
    int m_allMediaState;
};

class CHBClient_08468e84 {
public:
    CHBClient_08468e84();
    virtual ~CHBClient_08468e84();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGMediaDetectorClientBase : public CHBClient_08468e84, public CHBListener_093d4d2c {
public:
    CSGMediaDetectorClientBase(void *context);
    virtual ~CSGMediaDetectorClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fb72a8");
    virtual int vf3() __asm__("FUN_08fb7220");
    virtual int vf4() __asm__("FUN_08fb7234");
    virtual int vf5() __asm__("FUN_08fb7248");
    virtual int vf6() __asm__("FUN_08fb725c");
    virtual void notify1() __asm__("FUN_08fb727c");
    virtual void notify2() __asm__("FUN_08fb7298");

    void request(int id, bool start) __asm__("FUN_08fb71d8");
    int allMediaState() const { return m_broker->allMediaState(); }

private:
    CSGMediaDetectorClientBaseBroker *m_broker;
    int m_24;
};
