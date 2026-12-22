#pragma interface

#include "CHBClientBase.h"

class CHBClient_08733d9c;

class CSPHTelephonyClientBaseBroker {
public:
    static CSPHTelephonyClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_087318bc");
    void detach(CHBClient_08733d9c *client) __asm__("FUN_0873198c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0873191c");
    void request(int id, CHBClient_08733d9c *client) __asm__("FUN_08731964");
    void cancel(int id, CHBClient_08733d9c *client) __asm__("FUN_08731978");

    char m_0[280];
    int m_handsFreeMode;
    char m_284[156];
    int m_handsFreeModeValidity;
};

class CHBClient_08733d9c {
public:
    CHBClient_08733d9c();
    virtual ~CHBClient_08733d9c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHTelephonyClientBase : public CHBClient_08733d9c, public CHBListener_093d4d2c {
public:
    CSPHTelephonyClientBase(void *context);
    virtual ~CSPHTelephonyClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08730f98");
    virtual int vf3() __asm__("FUN_08730a10");
    virtual int vf4() __asm__("FUN_08730a24");
    virtual int vf5() __asm__("FUN_08730a38");
    virtual int vf6() __asm__("FUN_08730a4c");
    virtual int vf7() __asm__("FUN_08730a60");
    virtual int vf8() __asm__("FUN_08730a74");
    virtual int vf9() __asm__("FUN_08730a88");
    virtual int vf10() __asm__("FUN_08730a9c");
    virtual int vf11() __asm__("FUN_08730ab0");
    virtual int vf12() __asm__("FUN_08730ac4");
    virtual int vf13() __asm__("FUN_08730ad8");
    virtual int vf14() __asm__("FUN_08730aec");
    virtual int vf15() __asm__("FUN_08730b00");
    virtual int vf16() __asm__("FUN_08730b14");
    virtual int vf17() __asm__("FUN_08730b28");
    virtual int vf18() __asm__("FUN_08730b3c");
    virtual int vf19() __asm__("FUN_08730b50");
    virtual int vf20() __asm__("FUN_08730b64");
    virtual int vf21() __asm__("FUN_08730b78");
    virtual int vf22() __asm__("FUN_08730b8c");
    virtual int vf23() __asm__("FUN_08730ba0");
    virtual int vf24() __asm__("FUN_08730bb4");
    virtual int vf25() __asm__("FUN_08730bc8");
    virtual int vf26() __asm__("FUN_08730bdc");
    virtual int vf27() __asm__("FUN_08730bf0");
    virtual int vf28() __asm__("FUN_08730c04");
    virtual int vf29() __asm__("FUN_08730c18");
    virtual int vf30() __asm__("FUN_08730c2c");
    virtual int vf31() __asm__("FUN_08730c40");
    virtual int vf32() __asm__("FUN_08730c54");
    virtual int vf33() __asm__("FUN_08730c68");
    virtual int vf34() __asm__("FUN_08730c7c");
    virtual int vf35() __asm__("FUN_08730c90");
    virtual int vf36() __asm__("FUN_08730ca4");
    virtual int vf37() __asm__("FUN_08730cb8");
    virtual int vf38() __asm__("FUN_08730ccc");
    virtual int vf39() __asm__("FUN_08730ce0");
    virtual int vf40() __asm__("FUN_08730cf4");
    virtual int vf41() __asm__("FUN_08730d08");
    virtual int vf42() __asm__("FUN_08730d1c");
    virtual int vf43() __asm__("FUN_08730d30");
    virtual int vf44() __asm__("FUN_08730d44");
    virtual int vf45() __asm__("FUN_08730d58");
    virtual int vf46() __asm__("FUN_08730d6c");
    virtual int vf47() __asm__("FUN_08730d80");
    virtual int vf48() __asm__("FUN_08730d94");
    virtual int vf49() __asm__("FUN_08730da8");
    virtual int vf50() __asm__("FUN_08730dbc");
    virtual int vf51() __asm__("FUN_08730dd0");
    virtual int vf52() __asm__("FUN_08730de4");
    virtual int vf53() __asm__("FUN_08730df8");
    virtual int vf54() __asm__("FUN_08730e0c");
    virtual int vf55() __asm__("FUN_08730e20");
    virtual int vf56() __asm__("FUN_08730e34");
    virtual int vf57() __asm__("FUN_08730e48");
    virtual int vf58() __asm__("FUN_08730e5c");
    virtual int vf59() __asm__("FUN_08730e70");
    virtual int vf60() __asm__("FUN_08730e84");
    virtual int vf61() __asm__("FUN_08730e98");
    virtual int vf62() __asm__("FUN_08730eac");
    virtual int vf63() __asm__("FUN_08730ec0");
    virtual int vf64() __asm__("FUN_08730ed4");
    virtual int vf65() __asm__("FUN_08730ee8");
    virtual int vf66() __asm__("FUN_08730efc");
    virtual int vf67() __asm__("FUN_08730f10");
    virtual int vf68() __asm__("FUN_08730f24");
    virtual int vf69() __asm__("FUN_08730f38");
    virtual int vf70() __asm__("FUN_08730f4c");
    virtual void notify1() __asm__("FUN_08730f6c");
    virtual void notify2() __asm__("FUN_08730f88");

    void request(int id, bool start) __asm__("FUN_087309c8");
    void requestSetHandsFreeMode(const int &mode) __asm__("FUN_08824ddc");
    const int &getHandsFreeMode(int &validity) const
    {
        validity = m_broker->m_handsFreeModeValidity;
        return m_broker->m_handsFreeMode;
    }

private:
    CSPHTelephonyClientBaseBroker *m_broker;
    int m_24;
};
