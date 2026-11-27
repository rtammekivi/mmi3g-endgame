#pragma interface

#include "CHBClientBase.h"

class CHBClient_08d2d144;

class CGMap2DClientBaseBroker {
public:
    static CGMap2DClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08d2add4");
    void detach(CHBClient_08d2d144 *client) __asm__("FUN_08d2ae8c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08d2ae1c");
};

class CHBClient_08d2d144 {
public:
    CHBClient_08d2d144();
    virtual ~CHBClient_08d2d144();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CGMap2DClientBase : public CHBClient_08d2d144, public CHBListener_093d4d2c {
public:
    CGMap2DClientBase(void *context);
    virtual ~CGMap2DClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09370178");
    virtual int vf3() __asm__("FUN_0936f948");
    virtual int vf4() __asm__("FUN_0936f95c");
    virtual int vf5() __asm__("FUN_0936f970");
    virtual int vf6() __asm__("FUN_0936f984");
    virtual int vf7() __asm__("FUN_0936f998");
    virtual int vf8() __asm__("FUN_0936f9ac");
    virtual int vf9() __asm__("FUN_0936f9c0");
    virtual int vf10() __asm__("FUN_0936f9d4");
    virtual int vf11() __asm__("FUN_0936f9e8");
    virtual int vf12() __asm__("FUN_0936f9fc");
    virtual int vf13() __asm__("FUN_0936fa10");
    virtual int vf14() __asm__("FUN_0936fa24");
    virtual int vf15() __asm__("FUN_0936fa38");
    virtual int vf16() __asm__("FUN_0936fa4c");
    virtual int vf17() __asm__("FUN_0936fa60");
    virtual int vf18() __asm__("FUN_0936fa74");
    virtual int vf19() __asm__("FUN_0936fa88");
    virtual int vf20() __asm__("FUN_0936fa9c");
    virtual int vf21() __asm__("FUN_0936fab0");
    virtual int vf22() __asm__("FUN_0936fac4");
    virtual int vf23() __asm__("FUN_0936fad8");
    virtual int vf24() __asm__("FUN_0936faec");
    virtual int vf25() __asm__("FUN_0936fb00");
    virtual int vf26() __asm__("FUN_0936fb14");
    virtual int vf27() __asm__("FUN_0936fb28");
    virtual int vf28() __asm__("FUN_0936fb3c");
    virtual int vf29() __asm__("FUN_0936fb50");
    virtual int vf30() __asm__("FUN_0936fb64");
    virtual int vf31() __asm__("FUN_0936fb78");
    virtual int vf32() __asm__("FUN_0936fb8c");
    virtual int vf33() __asm__("FUN_0936fba0");
    virtual int vf34() __asm__("FUN_0936fbb4");
    virtual int vf35() __asm__("FUN_0936fbc8");
    virtual int vf36() __asm__("FUN_0936fbdc");
    virtual int vf37() __asm__("FUN_0936fbf0");
    virtual int vf38() __asm__("FUN_0936fc04");
    virtual int vf39() __asm__("FUN_0936fc18");
    virtual int vf40() __asm__("FUN_0936fc2c");
    virtual int vf41() __asm__("FUN_0936fc40");
    virtual int vf42() __asm__("FUN_0936fc54");
    virtual int vf43() __asm__("FUN_0936fc68");
    virtual int vf44() __asm__("FUN_0936fc7c");
    virtual int vf45() __asm__("FUN_0936fc90");
    virtual int vf46() __asm__("FUN_0936fca4");
    virtual int vf47() __asm__("FUN_0936fcb8");
    virtual int vf48() __asm__("FUN_0936fccc");
    virtual int vf49() __asm__("FUN_0936fce0");
    virtual int vf50() __asm__("FUN_0936fcf4");
    virtual int vf51() __asm__("FUN_0936fd08");
    virtual int vf52() __asm__("FUN_0936fd1c");
    virtual int vf53() __asm__("FUN_0936fd30");
    virtual int vf54() __asm__("FUN_0936fd44");
    virtual int vf55() __asm__("FUN_0936fd58");
    virtual int vf56() __asm__("FUN_0936fd6c");
    virtual int vf57() __asm__("FUN_0936fd80");
    virtual int vf58() __asm__("FUN_0936fd94");
    virtual int vf59() __asm__("FUN_0936fda8");
    virtual int vf60() __asm__("FUN_0936fdbc");
    virtual int vf61() __asm__("FUN_0936fdd0");
    virtual int vf62() __asm__("FUN_0936fde4");
    virtual int vf63() __asm__("FUN_0936fdf8");
    virtual int vf64() __asm__("FUN_0936fe0c");
    virtual int vf65() __asm__("FUN_0936fe20");
    virtual int vf66() __asm__("FUN_0936fe34");
    virtual int vf67() __asm__("FUN_0936fe48");
    virtual int vf68() __asm__("FUN_0936fe5c");
    virtual int vf69() __asm__("FUN_0936fe70");
    virtual int vf70() __asm__("FUN_0936fe84");
    virtual int vf71() __asm__("FUN_0936fe98");
    virtual int vf72() __asm__("FUN_0936feac");
    virtual int vf73() __asm__("FUN_0936fec0");
    virtual int vf74() __asm__("FUN_0936fed4");
    virtual int vf75() __asm__("FUN_0936fee8");
    virtual int vf76() __asm__("FUN_0936fefc");
    virtual int vf77() __asm__("FUN_0936ff10");
    virtual int vf78() __asm__("FUN_0936ff24");
    virtual int vf79() __asm__("FUN_0936ff38");
    virtual int vf80() __asm__("FUN_0936ff4c");
    virtual int vf81() __asm__("FUN_0936ff60");
    virtual int vf82() __asm__("FUN_0936ff74");
    virtual int vf83() __asm__("FUN_0936ff88");
    virtual int vf84() __asm__("FUN_0936ff9c");
    virtual int vf85() __asm__("FUN_0936ffb0");
    virtual int vf86() __asm__("FUN_0936ffc4");
    virtual int vf87() __asm__("FUN_0936ffd8");
    virtual int vf88() __asm__("FUN_0936ffec");
    virtual int vf89() __asm__("FUN_09370000");
    virtual int vf90() __asm__("FUN_09370014");
    virtual int vf91() __asm__("FUN_09370028");
    virtual int vf92() __asm__("FUN_0937003c");
    virtual int vf93() __asm__("FUN_09370050");
    virtual int vf94() __asm__("FUN_09370064");
    virtual int vf95() __asm__("FUN_09370078");
    virtual int vf96() __asm__("FUN_0937008c");
    virtual int vf97() __asm__("FUN_093700a0");
    virtual int vf98() __asm__("FUN_093700b4");
    virtual int vf99() __asm__("FUN_093700c8");
    virtual int vf100() __asm__("FUN_093700dc");
    virtual int vf101() __asm__("FUN_093700f0");
    virtual int vf102() __asm__("FUN_09370104");
    virtual int vf103() __asm__("FUN_09370118");
    virtual int vf104() __asm__("FUN_0937012c");
    virtual void notify1() __asm__("FUN_0937014c");
    virtual void notify2() __asm__("FUN_09370168");

private:
    CGMap2DClientBaseBroker *m_broker;
    int m_24;
};
