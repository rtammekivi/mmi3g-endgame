/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN16CPersistenceStubC2EPKc=0x08718948 _ZN14CTelephonyStubC2EPKc=0x091b5100 _ZTV20CBthsPersistenceData=0x0965edc8 _ZN20CBthsPersistenceDataC1EP12CBthsHmiCtrl=0x0882f498 */
#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

class CPersistenceStubSlots {
public:
    virtual ~CPersistenceStubSlots();
    virtual void persistenceStubSlot0(); virtual void persistenceStubSlot1(); virtual void persistenceStubSlot2(); virtual void persistenceStubSlot3(); virtual void persistenceStubSlot4(); virtual void persistenceStubSlot5();
    virtual void persistenceStubSlot6(); virtual void persistenceStubSlot7(); virtual void persistenceStubSlot8(); virtual void persistenceStubSlot9(); virtual void persistenceStubSlot10(); virtual void persistenceStubSlot11();
    virtual void persistenceStubSlot12(); virtual void persistenceStubSlot13(); virtual void persistenceStubSlot14(); virtual void persistenceStubSlot15(); virtual void persistenceStubSlot16(); virtual void persistenceStubSlot17();
    virtual void persistenceStubSlot18(); virtual void persistenceStubSlot19(); virtual void persistenceStubSlot20(); virtual void persistenceStubSlot21(); virtual void persistenceStubSlot22(); virtual void persistenceStubSlot23();
    virtual void persistenceStubSlot24(); virtual void persistenceStubSlot25(); virtual void persistenceStubSlot26(); virtual void persistenceStubSlot27(); virtual void persistenceStubSlot28(); virtual void persistenceStubSlot29();
    virtual void persistenceStubSlot30(); virtual void persistenceStubSlot31(); virtual void persistenceStubSlot32(); virtual void persistenceStubSlot33(); virtual void persistenceStubSlot34(); virtual void persistenceStubSlot35();
    virtual void persistenceStubSlot36();

    int m_4[3];
};

class CPersistenceStubListener {
public:
    virtual ~CPersistenceStubListener();
    virtual void persistenceStubEvent0(); virtual void persistenceStubEvent1();

    int m_4[2];
};

class CPersistenceStub : public CPersistenceStubSlots, public CPersistenceStubListener {
public:
    CPersistenceStub(const char *owner);
    virtual ~CPersistenceStub();
};

class CTelephonyStubSlots {
public:
    virtual ~CTelephonyStubSlots();
    virtual void telephonyStubSlot0(); virtual void telephonyStubSlot1(); virtual void telephonyStubSlot2(); virtual void telephonyStubSlot3(); virtual void telephonyStubSlot4(); virtual void telephonyStubSlot5();
    virtual void telephonyStubSlot6(); virtual void telephonyStubSlot7();

    int m_4[3];
};

class CTelephonyStubListener {
public:
    virtual ~CTelephonyStubListener();
    virtual void telephonyStubEvent0(); virtual void telephonyStubEvent1();

    int m_4[2];
};

class CTelephonyStub : public CTelephonyStubSlots, public CTelephonyStubListener {
public:
    CTelephonyStub(const char *owner);
    virtual ~CTelephonyStub();
};

class CBthsHmiCtrl;

class CBthsPersistenceData : public CPersistenceStub, public CTelephonyStub {
public:
    CBthsPersistenceData(CBthsHmiCtrl *ctrl);
    virtual ~CBthsPersistenceData();

    CBthsHmiCtrl *m_ctrl;
    CHBString m_language;
    int m_statesRequested;
};

extern const char persistenceOwner[] __asm__("s_0965eee8");
extern const char telephonyOwner[] __asm__("s_0965eefc");
extern const char emptyLanguage[] __asm__("d_0965ef10");
extern const CHBTraceInfo traceCtor __asm__("d_09cfcf98");
extern const char msgCtor[] __asm__("s_0965ef14");

CBthsPersistenceData::CBthsPersistenceData(CBthsHmiCtrl *ctrl)
    : CPersistenceStub(persistenceOwner), CTelephonyStub(telephonyOwner), m_ctrl(ctrl), m_language(emptyLanguage),
      m_statesRequested(0)
{
    CHBTrace trace(&traceCtor);
    trace.info(msgCtor);
}
