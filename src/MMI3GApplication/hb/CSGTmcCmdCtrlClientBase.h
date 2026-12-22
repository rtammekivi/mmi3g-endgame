#pragma interface

#include "CHBClientBase.h"

class CHBClient_080f33e8;
class CHBString;
struct CTmcCmdCtrlAttributes;

class CSGTmcCmdCtrlClientBaseBroker {
public:
    static CSGTmcCmdCtrlClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_080f2af4");
    void detach(CHBClient_080f33e8 *client) __asm__("FUN_080f2bac");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_080f2b3c");
    void request(int id, CHBClient_080f33e8 *client) __asm__("FUN_080f2b84");
    void cancel(int id, CHBClient_080f33e8 *client) __asm__("FUN_080f2b98");
};

class CHBClient_080f33e8 {
public:
    CHBClient_080f33e8();
    virtual ~CHBClient_080f33e8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGTmcCmdCtrlClientBase : public CHBClient_080f33e8, public CHBListener_093d4d2c {
public:
    CSGTmcCmdCtrlClientBase(void *context);
    virtual ~CSGTmcCmdCtrlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_080f1ae4");
    virtual int vf3() __asm__("FUN_080f1980");
    virtual int vf4() __asm__("FUN_080f1994");
    virtual int vf5() __asm__("FUN_080f19a8");
    virtual int vf6() __asm__("FUN_080f19bc");
    virtual int vf7() __asm__("FUN_080f19d0");
    virtual int vf8() __asm__("FUN_080f19e4");
    virtual int vf9() __asm__("FUN_080f19f8");
    virtual int vf10() __asm__("FUN_080f1a0c");
    virtual int vf11() __asm__("FUN_080f1a20");
    virtual int vf12() __asm__("FUN_080f1a34");
    virtual int vf13() __asm__("FUN_080f1a48");
    virtual int vf14() __asm__("FUN_080f1a5c");
    virtual int vf15() __asm__("FUN_080f1a70");
    virtual int vf16() __asm__("FUN_080f1a84");
    virtual int vf17() __asm__("FUN_080f1a98");
    virtual void notify1() __asm__("FUN_080f1ab8");
    virtual void notify2() __asm__("FUN_080f1ad4");

    void request(int id, bool start) __asm__("FUN_080f1938");
    void registerClient(const CHBString &name) __asm__("FUN_080e1bac");
    const CTmcCmdCtrlAttributes *attributes() const { return (const CTmcCmdCtrlAttributes *)m_broker; }

private:
    CSGTmcCmdCtrlClientBaseBroker *m_broker;
    int m_24;
};
