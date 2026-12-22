#pragma interface

#include "CHBClientBase.h"

class CHBClient_0895e250;
class CHBString;
class CSmsItemList;

class CSPSmsForBthsClientBaseBroker {
public:
    static CSPSmsForBthsClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0895d778");
    void detach(CHBClient_0895e250 *client) __asm__("FUN_0895d818");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0895d7a8");
    void request(int id, CHBClient_0895e250 *client) __asm__("FUN_0895d7f0");
    void cancel(int id, CHBClient_0895e250 *client) __asm__("FUN_0895d804");
};

class CHBClient_0895e250 {
public:
    CHBClient_0895e250();
    virtual ~CHBClient_0895e250();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPSmsForBthsClientBase : public CHBClient_0895e250, public CHBListener_093d4d2c {
public:
    CSPSmsForBthsClientBase(void *context);
    virtual ~CSPSmsForBthsClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0895d528");
    virtual void smsServiceChanged(const int &available) __asm__("FUN_0895d414");
    virtual int vf4() __asm__("FUN_0895d428");
    virtual void responseMessageSent(const int &error, const int &reference) __asm__("FUN_0895d43c");
    virtual int vf6() __asm__("FUN_0895d450");
    virtual int vf7() __asm__("FUN_0895d464");
    virtual int vf8() __asm__("FUN_0895d478");
    virtual int vf9() __asm__("FUN_0895d48c");
    virtual void entryChanged(const int &change, const int &storage, const int &index, const int &status, const CHBString &data, const CHBString &name) __asm__("FUN_0895d4a0");
    virtual int vf11() __asm__("FUN_0895d4b4");
    virtual void responseList(const int &error, const CSmsItemList &items) __asm__("FUN_0895d4c8");
    virtual int vf13() __asm__("FUN_0895d4dc");
    virtual void notify1() __asm__("FUN_0895d4fc");
    virtual void notify2() __asm__("FUN_0895d518");

    void request(int id, bool start) __asm__("FUN_0895d3cc");

private:
    CSPSmsForBthsClientBaseBroker *m_broker;
    int m_24;
};
