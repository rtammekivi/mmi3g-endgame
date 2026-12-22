#pragma interface

#include "CHBClientBase.h"

class CHBClient_091d03dc;

class CSPProfMgrAdbClientBaseBroker {
public:
    static CSPProfMgrAdbClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091cfc44");
    void detach(CHBClient_091d03dc *client) __asm__("FUN_091cfce4");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_091cfc74");
    void request(int id, CHBClient_091d03dc *client) __asm__("FUN_091cfcbc");
    void cancel(int id, CHBClient_091d03dc *client) __asm__("FUN_091cfcd0");

    int m_0[25];
    int m_activeLocStorage;
    int m_104[3];
    int m_language;
    int m_120;
    int m_activeLocStorageValidity;
};

class CHBClient_091d03dc {
public:
    CHBClient_091d03dc();
    virtual ~CHBClient_091d03dc();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPProfMgrAdbClientBase : public CHBClient_091d03dc, public CHBListener_093d4d2c {
public:
    CSPProfMgrAdbClientBase(void *context);
    virtual ~CSPProfMgrAdbClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091ced20");
    virtual int vf3() __asm__("FUN_091ceb94");
    virtual int vf4() __asm__("FUN_091ceba8");
    virtual int vf5() __asm__("FUN_091cebbc");
    virtual int vf6() __asm__("FUN_091cebd0");
    virtual int vf7() __asm__("FUN_091cebe4");
    virtual int vf8() __asm__("FUN_091cebf8");
    virtual int vf9() __asm__("FUN_091cec0c");
    virtual int vf10() __asm__("FUN_091cec20");
    virtual int vf11() __asm__("FUN_091cec34");
    virtual int vf12() __asm__("FUN_091cec48");
    virtual int vf13() __asm__("FUN_091cec5c");
    virtual int vf14() __asm__("FUN_091cec70");
    virtual int vf15() __asm__("FUN_091cec84");
    virtual int vf16() __asm__("FUN_091cec98");
    virtual int vf17() __asm__("FUN_091cecac");
    virtual int vf18() __asm__("FUN_091cecc0");
    virtual int vf19() __asm__("FUN_091cecd4");
    virtual void notify1() __asm__("FUN_091cecf4");
    virtual void notify2() __asm__("FUN_091ced10");

    void request(int id, bool start) __asm__("FUN_091ceb4c");
    const int &getActiveLocStorage(int &validity) const
    {
        validity = m_broker->m_activeLocStorageValidity;
        return m_broker->m_activeLocStorage;
    }

private:
    CSPProfMgrAdbClientBaseBroker *m_broker;
    int m_24;
};
