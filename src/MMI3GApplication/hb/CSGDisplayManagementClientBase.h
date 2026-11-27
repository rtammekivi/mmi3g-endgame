#pragma interface

#include "CHBClientBase.h"

class CHBClient_085f6238;

class CSGDisplayManagementClientBaseBroker {
public:
    static CSGDisplayManagementClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_085f5418");
    void detach(CHBClient_085f6238 *client) __asm__("FUN_085f54b8");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_085f5448");
    void request(int id, CHBClient_085f6238 *client) __asm__("FUN_085f5490");
    void cancel(int id, CHBClient_085f6238 *client) __asm__("FUN_085f54a4");
};

class CHBClient_085f6238 {
public:
    CHBClient_085f6238();
    virtual ~CHBClient_085f6238();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGDisplayManagementClientBase : public CHBClient_085f6238, public CHBListener_093d4d2c {
public:
    CSGDisplayManagementClientBase(void *context);
    virtual ~CSGDisplayManagementClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_090817ac");
    virtual int vf3() __asm__("FUN_090814f4");
    virtual int vf4() __asm__("FUN_09081508");
    virtual int vf5() __asm__("FUN_0908151c");
    virtual int vf6() __asm__("FUN_09081530");
    virtual int vf7() __asm__("FUN_09081544");
    virtual int vf8() __asm__("FUN_09081558");
    virtual int vf9() __asm__("FUN_0908156c");
    virtual int vf10() __asm__("FUN_09081580");
    virtual int vf11() __asm__("FUN_09081594");
    virtual int vf12() __asm__("FUN_090815a8");
    virtual int vf13() __asm__("FUN_090815bc");
    virtual int vf14() __asm__("FUN_090815d0");
    virtual int vf15() __asm__("FUN_090815e4");
    virtual int vf16() __asm__("FUN_090815f8");
    virtual int vf17() __asm__("FUN_0908160c");
    virtual int vf18() __asm__("FUN_09081620");
    virtual int vf19() __asm__("FUN_09081634");
    virtual int vf20() __asm__("FUN_09081648");
    virtual int vf21() __asm__("FUN_0908165c");
    virtual int vf22() __asm__("FUN_09081670");
    virtual int vf23() __asm__("FUN_09081684");
    virtual int vf24() __asm__("FUN_09081698");
    virtual int vf25() __asm__("FUN_090816ac");
    virtual int vf26() __asm__("FUN_090816c0");
    virtual int vf27() __asm__("FUN_090816d4");
    virtual int vf28() __asm__("FUN_090816e8");
    virtual int vf29() __asm__("FUN_090816fc");
    virtual int vf30() __asm__("FUN_09081710");
    virtual int vf31() __asm__("FUN_09081724");
    virtual int vf32() __asm__("FUN_09081738");
    virtual int vf33() __asm__("FUN_0908174c");
    virtual int vf34() __asm__("FUN_09081760");
    virtual void notify1() __asm__("FUN_09081780");
    virtual void notify2() __asm__("FUN_0908179c");

    void request(int id, bool start) __asm__("FUN_090814ac");

private:
    CSGDisplayManagementClientBaseBroker *m_broker;
    int m_24;
};
