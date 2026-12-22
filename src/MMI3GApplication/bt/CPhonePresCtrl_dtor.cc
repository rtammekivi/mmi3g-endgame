/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZTV14CPhonePresCtrl=0x096f3f6c _ZN14CPhonePresCtrlD1Ev=0x089814b0 _ZN14CPhonePresCtrlD0Ev=0x089810f4 _ZdlPv=0x0807e414 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN10CPhoneBaseD2Ev=0x091b27b0 _ZN13CPhoneClientAD2Ev=0x09180978 _ZN13CPhoneClientBD2Ev=0x091333b8 _ZN19CPhoneTimerListenerD2Ev=0x080857fc _ZN16CPhoneDeviceBaseD2Ev=0x080753b4 _ZN10CPhoneStubD2Ev=0x08983774 _ZN14CPhoneListenerD2Ev=0x0913c370 _ZN13CPhoneClientCD2Ev=0x09160198 _ZN11CPhonePart1D1Ev=0x08993c7c _ZN11CPhonePart2D1Ev=0x089935b0 _ZN11CPhonePart3D1Ev=0x08990318 _ZN11CPhonePart4D1Ev=0x0898d568 _ZN11CPhonePart5D1Ev=0x0897c5ac _ZN11CPhonePart6D1Ev=0x0897e47c _ZN11CPhonePart7D1Ev=0x0898cbbc _ZN11CPhonePart8D1Ev=0x08980f64 _ZN11CPhonePart9D1Ev=0x0897e3ec _ZN12CPhonePart10D1Ev=0x08988f1c _ZN12CPhonePart11D1Ev=0x08987e60 _ZN12CPhonePart12D1Ev=0x08988624 _ZN12CPhonePart13D1Ev=0x08986f54 _ZN12CPhonePart14D1Ev=0x08984114 _ZN12CPhonePart15D1Ev=0x08984058 _ZN12CPhonePart16D1Ev=0x08985238 _ZN12CPhonePart17D1Ev=0x08732308 _ZN12CPhonePart18D1Ev=0x08983de0 */
class CPhoneBase {
public:
    ~CPhoneBase();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    int m_4[127];
};

class CPhoneClientAFirst {
public:
    virtual void first0();
    virtual void first1();
    virtual void first2();
    virtual void first3();
    virtual void first4();
    virtual void first5();
    virtual void first6();
    virtual void first7();
    virtual void first8();
    int m_4[3];
};

class CPhoneClientASecond {
public:
    virtual void second0();
    virtual void second1();
    virtual void second2();
    virtual void second3();
    int m_4[2];
};

class CPhoneClientA : public CPhoneClientAFirst, public CPhoneClientASecond {
public:
    ~CPhoneClientA();
    void detach(unsigned mask, int flags) __asm__("FUN_09180af4");
};

class CPhoneClientBFirst {
public:
    virtual void first0();
    virtual void first1();
    virtual void first2();
    virtual void first3();
    virtual void first4();
    virtual void first5();
    virtual void first6();
    virtual void first7();
    virtual void first8();
    virtual void first9();
    virtual void first10();
    virtual void first11();
    virtual void first12();
    virtual void first13();
    virtual void first14();
    virtual void first15();
    virtual void first16();
    virtual void first17();
    virtual void first18();
    virtual void first19();
    virtual void first20();
    virtual void first21();
    virtual void first22();
    virtual void first23();
    virtual void first24();
    virtual void first25();
    virtual void first26();
    virtual void first27();
    virtual void first28();
    virtual void first29();
    virtual void first30();
    virtual void first31();
    virtual void first32();
    virtual void first33();
    virtual void first34();
    virtual void first35();
    virtual void first36();
    virtual void first37();
    virtual void first38();
    virtual void first39();
    virtual void first40();
    virtual void first41();
    virtual void first42();
    virtual void first43();
    virtual void first44();
    virtual void first45();
    virtual void first46();
    virtual void first47();
    virtual void first48();
    int m_4[3];
};

class CPhoneClientBSecond {
public:
    virtual void second0();
    virtual void second1();
    virtual void second2();
    virtual void second3();
    int m_4[2];
};

class CPhoneClientB : public CPhoneClientBFirst, public CPhoneClientBSecond {
public:
    ~CPhoneClientB();
};

class CPhoneTimerListener {
public:
    ~CPhoneTimerListener();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    int m_4[3];
};

class CPhoneDeviceBase {
public:
    ~CPhoneDeviceBase();
    virtual void slot0();
    virtual void slot1();
    int m_4[4];
};

class CPhoneStub {
public:
    ~CPhoneStub();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    int m_4[77];
};

class CPhoneListener {
public:
    ~CPhoneListener();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    int m_4[3];
};

class CPhoneClientCFirst {
public:
    virtual void first0();
    virtual void first1();
    virtual void first2();
    virtual void first3();
    virtual void first4();
    virtual void first5();
    virtual void first6();
    virtual void first7();
    virtual void first8();
    virtual void first9();
    virtual void first10();
    virtual void first11();
    virtual void first12();
    virtual void first13();
    virtual void first14();
    virtual void first15();
    virtual void first16();
    virtual void first17();
    virtual void first18();
    virtual void first19();
    virtual void first20();
    virtual void first21();
    virtual void first22();
    virtual void first23();
    virtual void first24();
    virtual void first25();
    virtual void first26();
    virtual void first27();
    virtual void first28();
    virtual void first29();
    virtual void first30();
    virtual void first31();
    int m_4[3];
};

class CPhoneClientCSecond {
public:
    virtual void second0();
    virtual void second1();
    virtual void second2();
    virtual void second3();
    int m_4[2];
};

class CPhoneClientC : public CPhoneClientCFirst, public CPhoneClientCSecond {
public:
    ~CPhoneClientC();
    void detach(unsigned mask, int flags) __asm__("FUN_09160314");
};

class CHBTimer {
public:
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");
    int m_0[4];
};

class CPhoneDeletable {
public:
    virtual ~CPhoneDeletable();
};

class CPhoneListenerRegistry {
public:
    void remove(CPhoneListener *listener) __asm__("FUN_0913bd40");
    void close() __asm__("FUN_0913bcb8");
};

struct CPhonePart1 {
    ~CPhonePart1();
    int m_0[15];
};

struct CPhonePart2 {
    ~CPhonePart2();
    int m_0[10];
};

struct CPhonePart3 {
    ~CPhonePart3();
    int m_0[24];
};

struct CPhonePart4 {
    ~CPhonePart4();
    int m_0[25];
};

struct CPhonePart5 {
    ~CPhonePart5();
    int m_0[3];
};

struct CPhonePart6 {
    ~CPhonePart6();
    int m_0[54];
};

struct CPhonePart7 {
    ~CPhonePart7();
    int m_0[72];
};

struct CPhonePart8 {
    ~CPhonePart8();
    int m_0[189];
};

struct CPhonePart9 {
    ~CPhonePart9();
    int m_0[48];
};

struct CPhonePart10 {
    ~CPhonePart10();
    int m_0[133];
};

struct CPhonePart11 {
    ~CPhonePart11();
    int m_0[17];
};

struct CPhonePart12 {
    ~CPhonePart12();
    int m_0[32];
};

struct CPhonePart13 {
    ~CPhonePart13();
    int m_0[9];
};

struct CPhonePart14 {
    ~CPhonePart14();
    int m_0[42];
};

struct CPhonePart15 {
    ~CPhonePart15();
    int m_0[35];
};

struct CPhonePart16 {
    ~CPhonePart16();
    int m_0[17];
};

struct CPhonePart17 {
    ~CPhonePart17();
    int m_0[12];
};

struct CPhonePart18 {
    ~CPhonePart18();
    int m_0[32];
};

class CPhonePresCtrl : public CPhoneBase,
                       public CPhoneClientA,
                       public CPhoneClientB,
                       public CPhoneTimerListener,
                       public CPhoneDeviceBase,
                       public CPhoneStub,
                       public CPhoneListener,
                       public CPhoneClientC {
public:
    virtual void initialize();
    virtual ~CPhonePresCtrl();

private:
    CPhonePart1 m_3c0;
    CPhonePart2 m_3fc;
    CPhonePart3 m_424;
    CPhonePart4 m_484;
    CPhonePart5 m_4e8;
    CPhoneDeletable *m_4f4;
    CPhonePart6 m_4f8;
    CPhoneDeletable *m_5d0;
    CPhoneListenerRegistry *m_5d4;
    CPhonePart7 m_5d8;
    CPhonePart8 m_6f8;
    CPhonePart9 m_9ec;
    CPhonePart10 m_aac;
    CPhonePart11 m_cc0;
    CPhonePart12 m_d04;
    CPhonePart13 m_d84;
    CPhonePart14 m_da8;
    void *m_e50;
    void *m_e54;
    CPhonePart15 m_e58;
    CHBTimer m_ee4;
    CHBTimer m_ef4;
    CPhonePart16 m_f04;
    CPhonePart17 m_f48;
    CPhonePart18 m_f78;
    CHBTimer m_ff8;
};

void releaseCallList(void *list) __asm__("FUN_089c82d8");
void releaseMessageList(void *list) __asm__("FUN_08fb5ee0");
extern CPhonePresCtrl *phoneInstance __asm__("d_09a50458");

CPhonePresCtrl::~CPhonePresCtrl()
{
    CPhoneListener *listener = this;
    releaseCallList(m_e50);
    releaseMessageList(m_e54);
    delete m_4f4;
    if (m_5d0 != 0) {
        CPhonePresCtrl *self = this;
        if (self)
            delete self->m_5d0;
    }
    m_5d4->remove(listener);
    m_5d4->close();
    CPhoneClientA::detach(0x80000000, 0);
    CPhoneClientC::detach(0xc0000000, 0);
    m_ff8.stop();
    phoneInstance = 0;
}
