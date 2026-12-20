/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN15CCarHandlerBaseD2Ev=0x088578a8 _ZN15CCarHandlerBaseC2EPv=0x088578e4 _ZN8CVMValueC1Ei=0x0807dc60 _ZN8CVMValueD1Ev=0x0807d524 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21CCarComfortBAPHandlerC1EPv=0x08856bbc _ZTV21CCarComfortBAPHandler=0x0966d75c _ZN21CCarComfortBAPHandlerD0Ev=0x08854b44 _ZN21CCarComfortBAPHandlerD1Ev=0x08854c14 _ZdlPv=0x0807e414 */
#pragma interface
#include "CCarHandlerBase.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceComfortBAPHandler __asm__("d_09cfe0b0");

class CVMValue {
public:
    CVMValue(int type);
    ~CVMValue();
    char m_pad[24];
};

class CCarRecord {
public:
    void removeAllListeners() __asm__("FUN_08c5d4d0");
    void addListener(CCarHandlerBase *listener) __asm__("FUN_08c6dc20");
    void removeListener(CCarHandlerBase *listener) __asm__("FUN_08c6e32c");
};

class CCarComfortModel {
public:
    void removeClient(CCarHandlerBase *client) __asm__("FUN_08c6f068");
};

CCarComfortModel *createCarModel(int kind, void *client, int flags) __asm__("FUN_0884d544");
CCarRecord *rdkRecord(CCarComfortModel *model) __asm__("FUN_091e442a");
CCarRecord *resetRecord(CCarComfortModel *model) __asm__("FUN_091e443e");
CCarRecord *record4(CCarComfortModel *model) __asm__("FUN_091e4452");
CCarRecord *wiperRecord(CCarComfortModel *model) __asm__("FUN_091e452e");
CCarRecord *doorLockingRecord(CCarComfortModel *model) __asm__("FUN_091e4556");
CCarRecord *seatRecord(CCarComfortModel *model) __asm__("FUN_091e45ba");

class CCarComfortBAPHandler : public CCarHandlerBase {
public:
    CCarComfortBAPHandler(void *owner);
    virtual ~CCarComfortBAPHandler();
    void removeAllListeners() __asm__("FUN_08854ae0");

    CCarComfortModel *m_model;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    unsigned char m_64;
    unsigned char m_65;
    unsigned char m_66;
    unsigned char m_67;
    int m_68;
    int m_72;
    CVMValue m_value;
    int m_100;
};

CCarComfortBAPHandler::CCarComfortBAPHandler(void *owner)
    : CCarHandlerBase(owner), m_model(createCarModel(1, this, 0)), m_48(0), m_52(0), m_56(0), m_60(0), m_64(0),
      m_65(0), m_66(0), m_67(0), m_value(7), m_100(1)
{
    CHBTrace trace(&traceComfortBAPHandler);
    rdkRecord(m_model)->addListener(this);
    resetRecord(m_model)->addListener(this);
    record4(m_model)->addListener(this);
    wiperRecord(m_model)->addListener(this);
    doorLockingRecord(m_model)->addListener(this);
    seatRecord(m_model)->addListener(this);
}

void CCarComfortBAPHandler::removeAllListeners()
{
    rdkRecord(m_model)->removeAllListeners();
    wiperRecord(m_model)->removeAllListeners();
    doorLockingRecord(m_model)->removeAllListeners();
    seatRecord(m_model)->removeAllListeners();
}

CCarComfortBAPHandler::~CCarComfortBAPHandler()
{
    rdkRecord(m_model)->removeListener(this);
    resetRecord(m_model)->removeListener(this);
    record4(m_model)->removeListener(this);
    wiperRecord(m_model)->removeListener(this);
    doorLockingRecord(m_model)->removeListener(this);
    seatRecord(m_model)->removeListener(this);
    removeAllListeners();
    m_model->removeClient(this);
}
