/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CCarPresCtrl00C2Ev=0x08075388 _ZN14CCarPresCtrl00D2Ev=0x080753b4 _ZN14CCarPresCtrl20C2Ev=0x09150eec _ZN14CCarPresCtrl20D2Ev=0x09150fa4 _ZN18CCarListenerBaseDAC2EP14CCarPresCtrl20=0x0885c6b0 _ZN8CVMValueC1Ei=0x0807dc60 _ZTV28CCarDriverAssistanceListener=0x0966fe4c _ZN28CCarDriverAssistanceListenerC1EP14CCarPresCtrl20=0x0885ae58 _ZN27CCarDriverAssistanceStorageC1EP14CCarPresCtrl20=0x0885bf60 _ZTV28CCarDriverAssistancePresCtrl=0x0966f5e4 _ZN28CCarDriverAssistancePresCtrlC1Ev=0x08857b00 _ZN28CCarDriverAssistancePresCtrlD1Ev=0x08857bd8 _ZN28CCarDriverAssistancePresCtrlD0Ev=0x08857c54 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#pragma interface
#include "CHBTrace.h"

void *operator new(unsigned int size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceDriverAssistancePresCtrl __asm__("d_09cfe1a0");
extern const char sDriverAssistancePresCtrlFile[] __asm__("s_0966f6e0");

class CCarPresCtrl00 {
public:
    CCarPresCtrl00();
    virtual ~CCarPresCtrl00();
    char m_pad4[16];
};

class CCarPresCtrl20 {
public:
    CCarPresCtrl20();
    virtual ~CCarPresCtrl20();
    char m_pad4[0x138];
};

extern const CHBTraceInfo traceDriverAssistanceListener __asm__("d_09cfe2c0");

class CCarDriverAssistanceModel;

class CCarRecord {
public:
    void addListener(void *listener) __asm__("FUN_08c6dc20");
};

CCarDriverAssistanceModel *createCarModel(int kind, void *client, int flags) __asm__("FUN_0884d544");
CCarRecord *daRecord0(CCarDriverAssistanceModel *model) __asm__("FUN_091e4402");
CCarRecord *daRecord1(CCarDriverAssistanceModel *model) __asm__("FUN_091e4698");
CCarRecord *daRecord2(CCarDriverAssistanceModel *model) __asm__("FUN_091e46c8");
CCarRecord *daRecord3(CCarDriverAssistanceModel *model) __asm__("FUN_091e46f8");
CCarRecord *daRecord4(CCarDriverAssistanceModel *model) __asm__("FUN_091e4770");

class CCarListenerBaseDA {
public:
    CCarListenerBaseDA(CCarPresCtrl20 *owner);
    virtual ~CCarListenerBaseDA();
    char m_pad4[20];
};

class CVMValue {
public:
    CVMValue(int type);
    char m_pad[24];
};

class CCarDriverAssistanceListener : public CCarListenerBaseDA {
public:
    CCarDriverAssistanceListener(CCarPresCtrl20 *owner);
    virtual ~CCarDriverAssistanceListener();
    virtual void l2(); virtual void l3(); virtual void l4(); virtual void l5();
    virtual void l6(); virtual void l7(); virtual void l8(); virtual void l9();
    virtual void l10(); virtual void l11(); virtual void l12(); virtual void l13();
    virtual void l14();
    virtual void refresh15();
    virtual void refresh16();

    CCarDriverAssistanceModel *m_model;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    unsigned char m_52;
    int m_56;
    unsigned char m_60;
    unsigned char m_61;
    unsigned char m_62;
    unsigned char m_63;
    unsigned char m_64;
    int m_68;
    int m_72;
    int m_76;
    CVMValue m_value;
};

CCarDriverAssistanceListener::CCarDriverAssistanceListener(CCarPresCtrl20 *owner)
    : CCarListenerBaseDA(owner), m_model(createCarModel(1, this, 0)), m_28(0), m_32(0), m_36(0), m_40(0), m_44(0),
      m_48(0), m_52(0), m_56(0), m_60(0), m_61(0), m_62(0), m_63(0), m_64(0), m_68(0), m_value(7)
{
    CHBTrace trace(&traceDriverAssistanceListener);
    daRecord0(m_model)->addListener(this);
    daRecord1(m_model)->addListener(this);
    daRecord2(m_model)->addListener(this);
    daRecord3(m_model)->addListener(this);
    daRecord4(m_model)->addListener(this);
}

class CCarDriverAssistanceStorage {
public:
    CCarDriverAssistanceStorage(CCarPresCtrl20 *owner);
    virtual ~CCarDriverAssistanceStorage();
    char m_pad4[32];
};

class CCarDriverAssistancePresCtrl : public CCarPresCtrl00, public CCarPresCtrl20 {
public:
    CCarDriverAssistancePresCtrl();
    virtual ~CCarDriverAssistancePresCtrl();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14();
    virtual void refresh15() __asm__("FUN_088582d8");
    virtual void refresh16() __asm__("FUN_08858300");
    virtual void v17();

    CCarDriverAssistanceListener *m_listener;
    CCarDriverAssistanceStorage *m_storage;
};

CCarDriverAssistancePresCtrl::CCarDriverAssistancePresCtrl()
    : m_listener(0), m_storage(0)
{
    CHBTrace trace(&traceDriverAssistancePresCtrl);
    m_listener = new CCarDriverAssistanceListener(this);
    m_storage = new CCarDriverAssistanceStorage(this);
    if (m_listener == 0)
        hbAssertFailed(55, sDriverAssistancePresCtrlFile);
    if (m_storage == 0)
        hbAssertFailed(56, sDriverAssistancePresCtrlFile);
}

CCarDriverAssistancePresCtrl::~CCarDriverAssistancePresCtrl()
{
    delete m_listener;
    m_listener = 0;
    delete m_storage;
    m_storage = 0;
}

void CCarDriverAssistancePresCtrl::refresh15()
{
    m_listener->refresh15();
}

void CCarDriverAssistancePresCtrl::refresh16()
{
    m_listener->refresh16();
}
