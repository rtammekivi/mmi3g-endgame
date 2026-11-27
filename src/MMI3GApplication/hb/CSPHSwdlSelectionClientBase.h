#pragma interface

#include "CHBClientBase.h"

class CHBClient_0872cff8;

class CSPHSwdlSelectionClientBaseBroker {
public:
    static CSPHSwdlSelectionClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0872bab4");
    void detach(CHBClient_0872cff8 *client) __asm__("FUN_0872bb84");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0872bb14");
    void request(int id, CHBClient_0872cff8 *client) __asm__("FUN_0872bb5c");
    void cancel(int id, CHBClient_0872cff8 *client) __asm__("FUN_0872bb70");
};

class CHBClient_0872cff8 {
public:
    CHBClient_0872cff8();
    virtual ~CHBClient_0872cff8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHSwdlSelectionClientBase : public CHBClient_0872cff8, public CHBListener_093d4d2c {
public:
    CSPHSwdlSelectionClientBase(void *context);
    virtual ~CSPHSwdlSelectionClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08728a1c");
    virtual int vf3() __asm__("FUN_087284d0");
    virtual int vf4() __asm__("FUN_087284e4");
    virtual int vf5() __asm__("FUN_087284f8");
    virtual int vf6() __asm__("FUN_0872850c");
    virtual int vf7() __asm__("FUN_08728520");
    virtual int vf8() __asm__("FUN_08728534");
    virtual int vf9() __asm__("FUN_08728548");
    virtual int vf10() __asm__("FUN_0872855c");
    virtual int vf11() __asm__("FUN_08728570");
    virtual int vf12() __asm__("FUN_08728584");
    virtual int vf13() __asm__("FUN_08728598");
    virtual int vf14() __asm__("FUN_087285ac");
    virtual int vf15() __asm__("FUN_087285c0");
    virtual int vf16() __asm__("FUN_087285d4");
    virtual int vf17() __asm__("FUN_087285e8");
    virtual int vf18() __asm__("FUN_087285fc");
    virtual int vf19() __asm__("FUN_08728610");
    virtual int vf20() __asm__("FUN_08728624");
    virtual int vf21() __asm__("FUN_08728638");
    virtual int vf22() __asm__("FUN_0872864c");
    virtual int vf23() __asm__("FUN_08728660");
    virtual int vf24() __asm__("FUN_08728674");
    virtual int vf25() __asm__("FUN_08728688");
    virtual int vf26() __asm__("FUN_0872869c");
    virtual int vf27() __asm__("FUN_087286b0");
    virtual int vf28() __asm__("FUN_087286c4");
    virtual int vf29() __asm__("FUN_087286d8");
    virtual int vf30() __asm__("FUN_087286ec");
    virtual int vf31() __asm__("FUN_08728700");
    virtual int vf32() __asm__("FUN_08728714");
    virtual int vf33() __asm__("FUN_08728728");
    virtual int vf34() __asm__("FUN_0872873c");
    virtual int vf35() __asm__("FUN_08728750");
    virtual int vf36() __asm__("FUN_08728764");
    virtual int vf37() __asm__("FUN_08728778");
    virtual int vf38() __asm__("FUN_0872878c");
    virtual int vf39() __asm__("FUN_087287a0");
    virtual int vf40() __asm__("FUN_087287b4");
    virtual int vf41() __asm__("FUN_087287c8");
    virtual int vf42() __asm__("FUN_087287dc");
    virtual int vf43() __asm__("FUN_087287f0");
    virtual int vf44() __asm__("FUN_08728804");
    virtual int vf45() __asm__("FUN_08728818");
    virtual int vf46() __asm__("FUN_0872882c");
    virtual int vf47() __asm__("FUN_08728840");
    virtual int vf48() __asm__("FUN_08728854");
    virtual int vf49() __asm__("FUN_08728868");
    virtual int vf50() __asm__("FUN_0872887c");
    virtual int vf51() __asm__("FUN_08728890");
    virtual int vf52() __asm__("FUN_087288a4");
    virtual int vf53() __asm__("FUN_087288b8");
    virtual int vf54() __asm__("FUN_087288cc");
    virtual int vf55() __asm__("FUN_087288e0");
    virtual int vf56() __asm__("FUN_087288f4");
    virtual int vf57() __asm__("FUN_08728908");
    virtual int vf58() __asm__("FUN_0872891c");
    virtual int vf59() __asm__("FUN_08728930");
    virtual int vf60() __asm__("FUN_08728944");
    virtual int vf61() __asm__("FUN_08728958");
    virtual int vf62() __asm__("FUN_0872896c");
    virtual int vf63() __asm__("FUN_08728980");
    virtual int vf64() __asm__("FUN_08728994");
    virtual int vf65() __asm__("FUN_087289a8");
    virtual int vf66() __asm__("FUN_087289bc");
    virtual int vf67() __asm__("FUN_087289d0");
    virtual void notify1() __asm__("FUN_087289f0");
    virtual void notify2() __asm__("FUN_08728a0c");

    void request(int id, bool start) __asm__("FUN_08728488");

private:
    CSPHSwdlSelectionClientBaseBroker *m_broker;
    int m_24;
};
