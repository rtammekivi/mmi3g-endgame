#pragma interface

#include "CHBClientBase.h"

class CHBClient_08dcc350;

class CSGMapAppClientBaseBroker {
public:
    static CSGMapAppClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08dca7e0");
    void detach(CHBClient_08dcc350 *client) __asm__("FUN_08dca880");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08dca810");
    void request(int id, CHBClient_08dcc350 *client) __asm__("FUN_08dca858");
    void cancel(int id, CHBClient_08dcc350 *client) __asm__("FUN_08dca86c");
};

class CHBClient_08dcc350 {
public:
    CHBClient_08dcc350();
    virtual ~CHBClient_08dcc350();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGMapAppClientBase : public CHBClient_08dcc350, public CHBListener_093d4d2c {
public:
    CSGMapAppClientBase(void *context);
    virtual ~CSGMapAppClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08dc9d20");
    virtual int vf3() __asm__("FUN_08dc9464");
    virtual int vf4() __asm__("FUN_08dc9478");
    virtual int vf5() __asm__("FUN_08dc948c");
    virtual int vf6() __asm__("FUN_08dc94a0");
    virtual int vf7() __asm__("FUN_08dc94b4");
    virtual int vf8() __asm__("FUN_08dc94c8");
    virtual int vf9() __asm__("FUN_08dc94dc");
    virtual int vf10() __asm__("FUN_08dc94f0");
    virtual int vf11() __asm__("FUN_08dc9504");
    virtual int vf12() __asm__("FUN_08dc9518");
    virtual int vf13() __asm__("FUN_08dc952c");
    virtual int vf14() __asm__("FUN_08dc9540");
    virtual int vf15() __asm__("FUN_08dc9554");
    virtual int vf16() __asm__("FUN_08dc9568");
    virtual int vf17() __asm__("FUN_08dc957c");
    virtual int vf18() __asm__("FUN_08dc9590");
    virtual int vf19() __asm__("FUN_08dc95a4");
    virtual int vf20() __asm__("FUN_08dc95b8");
    virtual int vf21() __asm__("FUN_08dc95cc");
    virtual int vf22() __asm__("FUN_08dc95e0");
    virtual int vf23() __asm__("FUN_08dc95f4");
    virtual int vf24() __asm__("FUN_08dc9608");
    virtual int vf25() __asm__("FUN_08dc961c");
    virtual int vf26() __asm__("FUN_08dc9630");
    virtual int vf27() __asm__("FUN_08dc9644");
    virtual int vf28() __asm__("FUN_08dc9658");
    virtual int vf29() __asm__("FUN_08dc966c");
    virtual int vf30() __asm__("FUN_08dc9680");
    virtual int vf31() __asm__("FUN_08dc9694");
    virtual int vf32() __asm__("FUN_08dc96a8");
    virtual int vf33() __asm__("FUN_08dc96bc");
    virtual int vf34() __asm__("FUN_08dc96d0");
    virtual int vf35() __asm__("FUN_08dc96e4");
    virtual int vf36() __asm__("FUN_08dc96f8");
    virtual int vf37() __asm__("FUN_08dc970c");
    virtual int vf38() __asm__("FUN_08dc9720");
    virtual int vf39() __asm__("FUN_08dc9734");
    virtual int vf40() __asm__("FUN_08dc9748");
    virtual int vf41() __asm__("FUN_08dc975c");
    virtual int vf42() __asm__("FUN_08dc9770");
    virtual int vf43() __asm__("FUN_08dc9784");
    virtual int vf44() __asm__("FUN_08dc9798");
    virtual int vf45() __asm__("FUN_08dc97ac");
    virtual int vf46() __asm__("FUN_08dc97c0");
    virtual int vf47() __asm__("FUN_08dc97d4");
    virtual int vf48() __asm__("FUN_08dc97e8");
    virtual int vf49() __asm__("FUN_08dc97fc");
    virtual int vf50() __asm__("FUN_08dc9810");
    virtual int vf51() __asm__("FUN_08dc9824");
    virtual int vf52() __asm__("FUN_08dc9838");
    virtual int vf53() __asm__("FUN_08dc984c");
    virtual int vf54() __asm__("FUN_08dc9860");
    virtual int vf55() __asm__("FUN_08dc9874");
    virtual int vf56() __asm__("FUN_08dc9888");
    virtual int vf57() __asm__("FUN_08dc989c");
    virtual int vf58() __asm__("FUN_08dc98b0");
    virtual int vf59() __asm__("FUN_08dc98c4");
    virtual int vf60() __asm__("FUN_08dc98d8");
    virtual int vf61() __asm__("FUN_08dc98ec");
    virtual int vf62() __asm__("FUN_08dc9900");
    virtual int vf63() __asm__("FUN_08dc9914");
    virtual int vf64() __asm__("FUN_08dc9928");
    virtual int vf65() __asm__("FUN_08dc993c");
    virtual int vf66() __asm__("FUN_08dc9950");
    virtual int vf67() __asm__("FUN_08dc9964");
    virtual int vf68() __asm__("FUN_08dc9978");
    virtual int vf69() __asm__("FUN_08dc998c");
    virtual int vf70() __asm__("FUN_08dc99a0");
    virtual int vf71() __asm__("FUN_08dc99b4");
    virtual int vf72() __asm__("FUN_08dc99c8");
    virtual int vf73() __asm__("FUN_08dc99dc");
    virtual int vf74() __asm__("FUN_08dc99f0");
    virtual int vf75() __asm__("FUN_08dc9a04");
    virtual int vf76() __asm__("FUN_08dc9a18");
    virtual int vf77() __asm__("FUN_08dc9a2c");
    virtual int vf78() __asm__("FUN_08dc9a40");
    virtual int vf79() __asm__("FUN_08dc9a54");
    virtual int vf80() __asm__("FUN_08dc9a68");
    virtual int vf81() __asm__("FUN_08dc9a7c");
    virtual int vf82() __asm__("FUN_08dc9a90");
    virtual int vf83() __asm__("FUN_08dc9aa4");
    virtual int vf84() __asm__("FUN_08dc9ab8");
    virtual int vf85() __asm__("FUN_08dc9acc");
    virtual int vf86() __asm__("FUN_08dc9ae0");
    virtual int vf87() __asm__("FUN_08dc9af4");
    virtual int vf88() __asm__("FUN_08dc9b08");
    virtual int vf89() __asm__("FUN_08dc9b1c");
    virtual int vf90() __asm__("FUN_08dc9b30");
    virtual int vf91() __asm__("FUN_08dc9b44");
    virtual int vf92() __asm__("FUN_08dc9b58");
    virtual int vf93() __asm__("FUN_08dc9b6c");
    virtual int vf94() __asm__("FUN_08dc9b80");
    virtual int vf95() __asm__("FUN_08dc9b94");
    virtual int vf96() __asm__("FUN_08dc9ba8");
    virtual int vf97() __asm__("FUN_08dc9bbc");
    virtual int vf98() __asm__("FUN_08dc9bd0");
    virtual int vf99() __asm__("FUN_08dc9be4");
    virtual int vf100() __asm__("FUN_08dc9bf8");
    virtual int vf101() __asm__("FUN_08dc9c0c");
    virtual int vf102() __asm__("FUN_08dc9c20");
    virtual int vf103() __asm__("FUN_08dc9c34");
    virtual int vf104() __asm__("FUN_08dc9c48");
    virtual int vf105() __asm__("FUN_08dc9c5c");
    virtual int vf106() __asm__("FUN_08dc9c70");
    virtual int vf107() __asm__("FUN_08dc9c84");
    virtual int vf108() __asm__("FUN_08dc9c98");
    virtual int vf109() __asm__("FUN_08dc9cac");
    virtual int vf110() __asm__("FUN_08dc9cc0");
    virtual int vf111() __asm__("FUN_08dc9cd4");
    virtual void notify1() __asm__("FUN_08dc9cf4");
    virtual void notify2() __asm__("FUN_08dc9d10");

    void request(int id, bool start) __asm__("FUN_08dc941c");

private:
    CSGMapAppClientBaseBroker *m_broker;
    int m_24;
};
