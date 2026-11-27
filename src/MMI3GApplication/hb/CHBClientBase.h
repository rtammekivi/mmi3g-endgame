#ifndef CHBCLIENTBASE_H
#define CHBCLIENTBASE_H

#pragma interface

class CHBMessage;
class CHBClient_093d6fb8;
class CHBListener_093d4d2c;

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbNotSupported() __asm__("FUN_08070064");

class CHBMOSTServiceBroker {
public:
    static CHBMOSTServiceBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08089fec");
    void detach(CHBClient_093d6fb8 *client) __asm__("FUN_0808a0bc");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0808a04c");
    void request(int id, CHBClient_093d6fb8 *client) __asm__("FUN_0808a094");
    void cancel(int id, CHBClient_093d6fb8 *client) __asm__("FUN_0808a0a8");
};

class CHBClient_093d6fb8 {
public:
    CHBClient_093d6fb8();
    virtual ~CHBClient_093d6fb8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CHBListener_093d4d2c {
public:
    CHBListener_093d4d2c();
    virtual ~CHBListener_093d4d2c();
    virtual void notify1() = 0;
    virtual void notify2() = 0;
};

#endif
