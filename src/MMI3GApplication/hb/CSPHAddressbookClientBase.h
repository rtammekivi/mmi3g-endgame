#pragma interface

#include "CHBClientBase.h"

class CHBClient_09126d78;

class CSPHAddressbookClientBaseBroker {
public:
    static CSPHAddressbookClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091257d8");
    void detach(CHBClient_09126d78 *client) __asm__("FUN_09125890");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_09125820");
    void request(int id, CHBClient_09126d78 *client) __asm__("FUN_09125868");
    void cancel(int id, CHBClient_09126d78 *client) __asm__("FUN_0912587c");
};

class CHBClient_09126d78 {
public:
    CHBClient_09126d78();
    virtual ~CHBClient_09126d78();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHAddressbookClientBase : public CHBClient_09126d78, public CHBListener_093d4d2c {
public:
    CSPHAddressbookClientBase(void *context);
    virtual ~CSPHAddressbookClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09122f78");
    virtual int vf3() __asm__("FUN_09122ab8");
    virtual int vf4() __asm__("FUN_09122acc");
    virtual int vf5() __asm__("FUN_09122ae0");
    virtual int vf6() __asm__("FUN_09122af4");
    virtual int vf7() __asm__("FUN_09122b08");
    virtual int vf8() __asm__("FUN_09122b1c");
    virtual int vf9() __asm__("FUN_09122b30");
    virtual int vf10() __asm__("FUN_09122b44");
    virtual int vf11() __asm__("FUN_09122b58");
    virtual int vf12() __asm__("FUN_09122b6c");
    virtual int vf13() __asm__("FUN_09122b80");
    virtual int vf14() __asm__("FUN_09122b94");
    virtual int vf15() __asm__("FUN_09122ba8");
    virtual int vf16() __asm__("FUN_09122bbc");
    virtual int vf17() __asm__("FUN_09122bd0");
    virtual int vf18() __asm__("FUN_09122be4");
    virtual int vf19() __asm__("FUN_09122bf8");
    virtual int vf20() __asm__("FUN_09122c0c");
    virtual int vf21() __asm__("FUN_09122c20");
    virtual int vf22() __asm__("FUN_09122c34");
    virtual int vf23() __asm__("FUN_09122c48");
    virtual int vf24() __asm__("FUN_09122c5c");
    virtual int vf25() __asm__("FUN_09122c70");
    virtual int vf26() __asm__("FUN_09122c84");
    virtual int vf27() __asm__("FUN_09122c98");
    virtual int vf28() __asm__("FUN_09122cac");
    virtual int vf29() __asm__("FUN_09122cc0");
    virtual int vf30() __asm__("FUN_09122cd4");
    virtual int vf31() __asm__("FUN_09122ce8");
    virtual int vf32() __asm__("FUN_09122cfc");
    virtual int vf33() __asm__("FUN_09122d10");
    virtual int vf34() __asm__("FUN_09122d24");
    virtual int vf35() __asm__("FUN_09122d38");
    virtual int vf36() __asm__("FUN_09122d4c");
    virtual int vf37() __asm__("FUN_09122d60");
    virtual int vf38() __asm__("FUN_09122d74");
    virtual int vf39() __asm__("FUN_09122d88");
    virtual int vf40() __asm__("FUN_09122d9c");
    virtual int vf41() __asm__("FUN_09122db0");
    virtual int vf42() __asm__("FUN_09122dc4");
    virtual int vf43() __asm__("FUN_09122dd8");
    virtual int vf44() __asm__("FUN_09122dec");
    virtual int vf45() __asm__("FUN_09122e00");
    virtual int vf46() __asm__("FUN_09122e14");
    virtual int vf47() __asm__("FUN_09122e28");
    virtual int vf48() __asm__("FUN_09122e3c");
    virtual int vf49() __asm__("FUN_09122e50");
    virtual int vf50() __asm__("FUN_09122e64");
    virtual int vf51() __asm__("FUN_09122e78");
    virtual int vf52() __asm__("FUN_09122e8c");
    virtual int vf53() __asm__("FUN_09122ea0");
    virtual int vf54() __asm__("FUN_09122eb4");
    virtual int vf55() __asm__("FUN_09122ec8");
    virtual int vf56() __asm__("FUN_09122edc");
    virtual int vf57() __asm__("FUN_09122ef0");
    virtual int vf58() __asm__("FUN_09122f04");
    virtual int vf59() __asm__("FUN_09122f18");
    virtual int vf60() __asm__("FUN_09122f2c");
    virtual void notify1() __asm__("FUN_09122f4c");
    virtual void notify2() __asm__("FUN_09122f68");

    void request(int id, bool start) __asm__("FUN_09122a70");

private:
    CSPHAddressbookClientBaseBroker *m_broker;
    int m_24;
};
