#pragma interface

#include "CHBClientBase.h"

class CHBClient_084cf7c8;

class CSGDeviceDataClientBaseBroker {
public:
    static CSGDeviceDataClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_084ceb08");
    void detach(CHBClient_084cf7c8 *client) __asm__("FUN_084ceba8");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_084ceb38");
    void request(int id, CHBClient_084cf7c8 *client) __asm__("FUN_084ceb80");
    void cancel(int id, CHBClient_084cf7c8 *client) __asm__("FUN_084ceb94");
};

class CHBClient_084cf7c8 {
public:
    CHBClient_084cf7c8();
    virtual ~CHBClient_084cf7c8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGDeviceDataClientBase : public CHBClient_084cf7c8, public CHBListener_093d4d2c {
public:
    CSGDeviceDataClientBase(void *context);
    virtual ~CSGDeviceDataClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fdedf0");
    virtual int vf3() __asm__("FUN_08fdeb88");
    virtual int vf4() __asm__("FUN_08fdeb9c");
    virtual int vf5() __asm__("FUN_08fdebb0");
    virtual int vf6() __asm__("FUN_08fdebc4");
    virtual int vf7() __asm__("FUN_08fdebd8");
    virtual int vf8() __asm__("FUN_08fdebec");
    virtual int vf9() __asm__("FUN_08fdec00");
    virtual int vf10() __asm__("FUN_08fdec14");
    virtual int vf11() __asm__("FUN_08fdec28");
    virtual int vf12() __asm__("FUN_08fdec3c");
    virtual int vf13() __asm__("FUN_08fdec50");
    virtual int vf14() __asm__("FUN_08fdec64");
    virtual int vf15() __asm__("FUN_08fdec78");
    virtual int vf16() __asm__("FUN_08fdec8c");
    virtual int vf17() __asm__("FUN_08fdeca0");
    virtual int vf18() __asm__("FUN_08fdecb4");
    virtual int vf19() __asm__("FUN_08fdecc8");
    virtual int vf20() __asm__("FUN_08fdecdc");
    virtual int vf21() __asm__("FUN_08fdecf0");
    virtual int vf22() __asm__("FUN_08fded04");
    virtual int vf23() __asm__("FUN_08fded18");
    virtual int vf24() __asm__("FUN_08fded2c");
    virtual int vf25() __asm__("FUN_08fded40");
    virtual int vf26() __asm__("FUN_08fded54");
    virtual int vf27() __asm__("FUN_08fded68");
    virtual int vf28() __asm__("FUN_08fded7c");
    virtual int vf29() __asm__("FUN_08fded90");
    virtual int vf30() __asm__("FUN_08fdeda4");
    virtual void notify1() __asm__("FUN_08fdedc4");
    virtual void notify2() __asm__("FUN_08fdede0");

    void request(int id, bool start) __asm__("FUN_08fdeb40");

private:
    CSGDeviceDataClientBaseBroker *m_broker;
    int m_24;
};
