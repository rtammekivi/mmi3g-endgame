#pragma interface

#include "CHBClientBase.h"

class CHBMOSTServiceBrokerClientBase : public CHBClient_093d6fb8, public CHBListener_093d4d2c {
public:
    CHBMOSTServiceBrokerClientBase(void *context);
    virtual ~CHBMOSTServiceBrokerClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08089cb8");
    virtual int vf3() __asm__("FUN_08089a64");
    virtual int vf4() __asm__("FUN_08089a78");
    virtual int vf5() __asm__("FUN_08089a8c");
    virtual int vf6() __asm__("FUN_08089aa0");
    virtual int vf7() __asm__("FUN_08089ab4");
    virtual int vf8() __asm__("FUN_08089ac8");
    virtual int vf9() __asm__("FUN_08089adc");
    virtual int vf10() __asm__("FUN_08089af0");
    virtual int vf11() __asm__("FUN_08089b04");
    virtual int vf12() __asm__("FUN_08089b18");
    virtual int vf13() __asm__("FUN_08089b2c");
    virtual int vf14() __asm__("FUN_08089b40");
    virtual int vf15() __asm__("FUN_08089b54");
    virtual int vf16() __asm__("FUN_08089b68");
    virtual int vf17() __asm__("FUN_08089b7c");
    virtual int vf18() __asm__("FUN_08089b90");
    virtual int vf19() __asm__("FUN_08089ba4");
    virtual int vf20() __asm__("FUN_08089bb8");
    virtual int vf21() __asm__("FUN_08089bcc");
    virtual int vf22() __asm__("FUN_08089be0");
    virtual int vf23() __asm__("FUN_08089bf4");
    virtual int vf24() __asm__("FUN_08089c08");
    virtual int vf25() __asm__("FUN_08089c1c");
    virtual int vf26() __asm__("FUN_08089c30");
    virtual int vf27() __asm__("FUN_08089c44");
    virtual int vf28() __asm__("FUN_08089c58");
    virtual int vf29() __asm__("FUN_08089c6c");
    virtual void notify1() __asm__("FUN_08089c8c");
    virtual void notify2() __asm__("FUN_08089ca8");

    void request(int id, bool start) __asm__("FUN_08089a1c");

private:
    CHBMOSTServiceBroker *m_broker;
    int m_24;
};
