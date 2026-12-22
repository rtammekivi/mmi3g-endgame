#pragma interface

#include "CHBClientBase.h"

class CHBClient_08108aec;

class CSGNavClientBaseBroker {
public:
    static CSGNavClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08105ba8");
    void detach(CHBClient_08108aec *client) __asm__("FUN_08105c78");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08105c08");
    void request(int id, CHBClient_08108aec *client) __asm__("FUN_08105c50");
    void cancel(int id, CHBClient_08108aec *client) __asm__("FUN_08105c64");

    int etcState() const { return m_etcState; }

private:
    char m_0[696];
    int m_etcState;
};

class CHBClient_08108aec {
public:
    CHBClient_08108aec();
    virtual ~CHBClient_08108aec();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGNavClientBase : public CHBClient_08108aec, public CHBListener_093d4d2c {
public:
    CSGNavClientBase(void *context);
    virtual ~CSGNavClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_080fc93c");
    virtual int vf3() __asm__("FUN_080fbbbc");
    virtual int vf4() __asm__("FUN_080fbbd0");
    virtual int vf5() __asm__("FUN_080fbbe4");
    virtual int vf6() __asm__("FUN_080fbbf8");
    virtual int vf7() __asm__("FUN_080fbc0c");
    virtual int vf8() __asm__("FUN_080fbc20");
    virtual int vf9() __asm__("FUN_080fbc34");
    virtual int vf10() __asm__("FUN_080fbc48");
    virtual int vf11() __asm__("FUN_080fbc5c");
    virtual int vf12() __asm__("FUN_080fbc70");
    virtual int vf13() __asm__("FUN_080fbc84");
    virtual int vf14() __asm__("FUN_080fbc98");
    virtual int vf15() __asm__("FUN_080fbcac");
    virtual int vf16() __asm__("FUN_080fbcc0");
    virtual int vf17() __asm__("FUN_080fbcd4");
    virtual int vf18() __asm__("FUN_080fbce8");
    virtual int vf19() __asm__("FUN_080fbcfc");
    virtual int vf20() __asm__("FUN_080fbd10");
    virtual int vf21() __asm__("FUN_080fbd24");
    virtual int vf22() __asm__("FUN_080fbd38");
    virtual int vf23() __asm__("FUN_080fbd4c");
    virtual int vf24() __asm__("FUN_080fbd60");
    virtual int vf25() __asm__("FUN_080fbd74");
    virtual int vf26() __asm__("FUN_080fbd88");
    virtual int vf27() __asm__("FUN_080fbd9c");
    virtual int vf28() __asm__("FUN_080fbdb0");
    virtual int vf29() __asm__("FUN_080fbdc4");
    virtual int vf30() __asm__("FUN_080fbdd8");
    virtual int vf31() __asm__("FUN_080fbdec");
    virtual int vf32() __asm__("FUN_080fbe00");
    virtual int vf33() __asm__("FUN_080fbe14");
    virtual int vf34() __asm__("FUN_080fbe28");
    virtual int vf35() __asm__("FUN_080fbe3c");
    virtual int vf36() __asm__("FUN_080fbe50");
    virtual int vf37() __asm__("FUN_080fbe64");
    virtual int vf38() __asm__("FUN_080fbe78");
    virtual int vf39() __asm__("FUN_080fbe8c");
    virtual int vf40() __asm__("FUN_080fbea0");
    virtual int vf41() __asm__("FUN_080fbeb4");
    virtual int vf42() __asm__("FUN_080fbec8");
    virtual int vf43() __asm__("FUN_080fbedc");
    virtual int vf44() __asm__("FUN_080fbef0");
    virtual int vf45() __asm__("FUN_080fbf04");
    virtual int vf46() __asm__("FUN_080fbf18");
    virtual int vf47() __asm__("FUN_080fbf2c");
    virtual int vf48() __asm__("FUN_080fbf40");
    virtual int vf49() __asm__("FUN_080fbf54");
    virtual int vf50() __asm__("FUN_080fbf68");
    virtual int vf51() __asm__("FUN_080fbf7c");
    virtual int vf52() __asm__("FUN_080fbf90");
    virtual int vf53() __asm__("FUN_080fbfa4");
    virtual int vf54() __asm__("FUN_080fbfb8");
    virtual int vf55() __asm__("FUN_080fbfcc");
    virtual int vf56() __asm__("FUN_080fbfe0");
    virtual int vf57() __asm__("FUN_080fbff4");
    virtual int vf58() __asm__("FUN_080fc008");
    virtual int vf59() __asm__("FUN_080fc01c");
    virtual int vf60() __asm__("FUN_080fc030");
    virtual int vf61() __asm__("FUN_080fc044");
    virtual int vf62() __asm__("FUN_080fc058");
    virtual int vf63() __asm__("FUN_080fc06c");
    virtual int vf64() __asm__("FUN_080fc080");
    virtual int vf65() __asm__("FUN_080fc094");
    virtual int vf66() __asm__("FUN_080fc0a8");
    virtual int vf67() __asm__("FUN_080fc0bc");
    virtual int vf68() __asm__("FUN_080fc0d0");
    virtual int vf69() __asm__("FUN_080fc0e4");
    virtual int vf70() __asm__("FUN_080fc0f8");
    virtual int vf71() __asm__("FUN_080fc10c");
    virtual int vf72() __asm__("FUN_080fc120");
    virtual int vf73() __asm__("FUN_080fc134");
    virtual int vf74() __asm__("FUN_080fc148");
    virtual int vf75() __asm__("FUN_080fc15c");
    virtual int vf76() __asm__("FUN_080fc170");
    virtual int vf77() __asm__("FUN_080fc184");
    virtual int vf78() __asm__("FUN_080fc198");
    virtual int vf79() __asm__("FUN_080fc1ac");
    virtual int vf80() __asm__("FUN_080fc1c0");
    virtual int vf81() __asm__("FUN_080fc1d4");
    virtual int vf82() __asm__("FUN_080fc1e8");
    virtual int vf83() __asm__("FUN_080fc1fc");
    virtual int vf84() __asm__("FUN_080fc210");
    virtual int vf85() __asm__("FUN_080fc224");
    virtual int vf86() __asm__("FUN_080fc238");
    virtual int vf87() __asm__("FUN_080fc24c");
    virtual int vf88() __asm__("FUN_080fc260");
    virtual int vf89() __asm__("FUN_080fc274");
    virtual int vf90() __asm__("FUN_080fc288");
    virtual int vf91() __asm__("FUN_080fc29c");
    virtual int vf92() __asm__("FUN_080fc2b0");
    virtual int vf93() __asm__("FUN_080fc2c4");
    virtual int vf94() __asm__("FUN_080fc2d8");
    virtual int vf95() __asm__("FUN_080fc2ec");
    virtual int vf96() __asm__("FUN_080fc300");
    virtual int vf97() __asm__("FUN_080fc314");
    virtual int vf98() __asm__("FUN_080fc328");
    virtual int vf99() __asm__("FUN_080fc33c");
    virtual int vf100() __asm__("FUN_080fc350");
    virtual int vf101() __asm__("FUN_080fc364");
    virtual int vf102() __asm__("FUN_080fc378");
    virtual int vf103() __asm__("FUN_080fc38c");
    virtual int vf104() __asm__("FUN_080fc3a0");
    virtual int vf105() __asm__("FUN_080fc3b4");
    virtual int vf106() __asm__("FUN_080fc3c8");
    virtual int vf107() __asm__("FUN_080fc3dc");
    virtual int vf108() __asm__("FUN_080fc3f0");
    virtual int vf109() __asm__("FUN_080fc404");
    virtual int vf110() __asm__("FUN_080fc418");
    virtual int vf111() __asm__("FUN_080fc42c");
    virtual int vf112() __asm__("FUN_080fc440");
    virtual int vf113() __asm__("FUN_080fc454");
    virtual int vf114() __asm__("FUN_080fc468");
    virtual int vf115() __asm__("FUN_080fc47c");
    virtual int vf116() __asm__("FUN_080fc490");
    virtual int vf117() __asm__("FUN_080fc4a4");
    virtual int vf118() __asm__("FUN_080fc4b8");
    virtual int vf119() __asm__("FUN_080fc4cc");
    virtual int vf120() __asm__("FUN_080fc4e0");
    virtual int vf121() __asm__("FUN_080fc4f4");
    virtual int vf122() __asm__("FUN_080fc508");
    virtual int vf123() __asm__("FUN_080fc51c");
    virtual int vf124() __asm__("FUN_080fc530");
    virtual int vf125() __asm__("FUN_080fc544");
    virtual int vf126() __asm__("FUN_080fc558");
    virtual int vf127() __asm__("FUN_080fc56c");
    virtual int vf128() __asm__("FUN_080fc580");
    virtual int vf129() __asm__("FUN_080fc594");
    virtual int vf130() __asm__("FUN_080fc5a8");
    virtual int vf131() __asm__("FUN_080fc5bc");
    virtual int vf132() __asm__("FUN_080fc5d0");
    virtual int vf133() __asm__("FUN_080fc5e4");
    virtual int vf134() __asm__("FUN_080fc5f8");
    virtual int vf135() __asm__("FUN_080fc60c");
    virtual int vf136() __asm__("FUN_080fc620");
    virtual int vf137() __asm__("FUN_080fc634");
    virtual int vf138() __asm__("FUN_080fc648");
    virtual int vf139() __asm__("FUN_080fc65c");
    virtual int vf140() __asm__("FUN_080fc670");
    virtual int vf141() __asm__("FUN_080fc684");
    virtual int vf142() __asm__("FUN_080fc698");
    virtual int vf143() __asm__("FUN_080fc6ac");
    virtual int vf144() __asm__("FUN_080fc6c0");
    virtual int vf145() __asm__("FUN_080fc6d4");
    virtual int vf146() __asm__("FUN_080fc6e8");
    virtual int vf147() __asm__("FUN_080fc6fc");
    virtual int vf148() __asm__("FUN_080fc710");
    virtual int vf149() __asm__("FUN_080fc724");
    virtual int vf150() __asm__("FUN_080fc738");
    virtual int vf151() __asm__("FUN_080fc74c");
    virtual int vf152() __asm__("FUN_080fc760");
    virtual int vf153() __asm__("FUN_080fc774");
    virtual int vf154() __asm__("FUN_080fc788");
    virtual int vf155() __asm__("FUN_080fc79c");
    virtual int vf156() __asm__("FUN_080fc7b0");
    virtual int vf157() __asm__("FUN_080fc7c4");
    virtual int vf158() __asm__("FUN_080fc7d8");
    virtual int vf159() __asm__("FUN_080fc7ec");
    virtual int vf160() __asm__("FUN_080fc800");
    virtual int vf161() __asm__("FUN_080fc814");
    virtual int vf162() __asm__("FUN_080fc828");
    virtual int vf163() __asm__("FUN_080fc83c");
    virtual int vf164() __asm__("FUN_080fc850");
    virtual int vf165() __asm__("FUN_080fc864");
    virtual int vf166() __asm__("FUN_080fc878");
    virtual int vf167() __asm__("FUN_080fc88c");
    virtual int vf168() __asm__("FUN_080fc8a0");
    virtual int vf169() __asm__("FUN_080fc8b4");
    virtual int vf170() __asm__("FUN_080fc8c8");
    virtual int vf171() __asm__("FUN_080fc8dc");
    virtual int vf172() __asm__("FUN_080fc8f0");
    virtual void notify1() __asm__("FUN_080fc910");
    virtual void notify2() __asm__("FUN_080fc92c");

    void request(int id, bool start) __asm__("FUN_080fbb74");
    int etcState() const { return m_broker->etcState(); }

private:
    CSGNavClientBaseBroker *m_broker;
    int m_24;
};
