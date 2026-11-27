#pragma interface

#include "CHBClientBase.h"

class CHBClient_08391a80;

class CSGAudioManagementClientBaseBroker {
public:
    static CSGAudioManagementClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_083907b4");
    void detach(CHBClient_08391a80 *client) __asm__("FUN_08390884");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08390814");
};

class CHBClient_08391a80 {
public:
    CHBClient_08391a80();
    virtual ~CHBClient_08391a80();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGAudioManagementClientBase : public CHBClient_08391a80, public CHBListener_093d4d2c {
public:
    CSGAudioManagementClientBase(void *context);
    virtual ~CSGAudioManagementClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08f811a8");
    virtual int vf3() __asm__("FUN_08f80d88");
    virtual int vf4() __asm__("FUN_08f80d9c");
    virtual int vf5() __asm__("FUN_08f80db0");
    virtual int vf6() __asm__("FUN_08f80dc4");
    virtual int vf7() __asm__("FUN_08f80dd8");
    virtual int vf8() __asm__("FUN_08f80dec");
    virtual int vf9() __asm__("FUN_08f80e00");
    virtual int vf10() __asm__("FUN_08f80e14");
    virtual int vf11() __asm__("FUN_08f80e28");
    virtual int vf12() __asm__("FUN_08f80e3c");
    virtual int vf13() __asm__("FUN_08f80e50");
    virtual int vf14() __asm__("FUN_08f80e64");
    virtual int vf15() __asm__("FUN_08f80e78");
    virtual int vf16() __asm__("FUN_08f80e8c");
    virtual int vf17() __asm__("FUN_08f80ea0");
    virtual int vf18() __asm__("FUN_08f80eb4");
    virtual int vf19() __asm__("FUN_08f80ec8");
    virtual int vf20() __asm__("FUN_08f80edc");
    virtual int vf21() __asm__("FUN_08f80ef0");
    virtual int vf22() __asm__("FUN_08f80f04");
    virtual int vf23() __asm__("FUN_08f80f18");
    virtual int vf24() __asm__("FUN_08f80f2c");
    virtual int vf25() __asm__("FUN_08f80f40");
    virtual int vf26() __asm__("FUN_08f80f54");
    virtual int vf27() __asm__("FUN_08f80f68");
    virtual int vf28() __asm__("FUN_08f80f7c");
    virtual int vf29() __asm__("FUN_08f80f90");
    virtual int vf30() __asm__("FUN_08f80fa4");
    virtual int vf31() __asm__("FUN_08f80fb8");
    virtual int vf32() __asm__("FUN_08f80fcc");
    virtual int vf33() __asm__("FUN_08f80fe0");
    virtual int vf34() __asm__("FUN_08f80ff4");
    virtual int vf35() __asm__("FUN_08f81008");
    virtual int vf36() __asm__("FUN_08f8101c");
    virtual int vf37() __asm__("FUN_08f81030");
    virtual int vf38() __asm__("FUN_08f81044");
    virtual int vf39() __asm__("FUN_08f81058");
    virtual int vf40() __asm__("FUN_08f8106c");
    virtual int vf41() __asm__("FUN_08f81080");
    virtual int vf42() __asm__("FUN_08f81094");
    virtual int vf43() __asm__("FUN_08f810a8");
    virtual int vf44() __asm__("FUN_08f810bc");
    virtual int vf45() __asm__("FUN_08f810d0");
    virtual int vf46() __asm__("FUN_08f810e4");
    virtual int vf47() __asm__("FUN_08f810f8");
    virtual int vf48() __asm__("FUN_08f8110c");
    virtual int vf49() __asm__("FUN_08f81120");
    virtual int vf50() __asm__("FUN_08f81134");
    virtual int vf51() __asm__("FUN_08f81148");
    virtual int vf52() __asm__("FUN_08f8115c");
    virtual void notify1() __asm__("FUN_08f8117c");
    virtual void notify2() __asm__("FUN_08f81198");

private:
    CSGAudioManagementClientBaseBroker *m_broker;
    int m_24;
};
