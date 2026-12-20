/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CCarBAPHandlerBaseC2EP21DSICarClimateListener=0x0884dca4 _ZN8CVMValueC1Ei=0x0807dc60 _ZTV21CCarClimateBAPHandler=0x09669480 _ZN21CCarClimateBAPHandlerC1EP21DSICarClimateListener=0x0884d650 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceClimateBAPHandler __asm__("d_09cfdbec");
extern const char sClimateBAPUsed[] __asm__("s_0966a394");

class DSICarClimateListener;
class CCarClimateModel;

class CCarRecord {
public:
    void addListener(void *listener) __asm__("FUN_08c6dc20");
};

CCarClimateModel *createCarModel(int kind, void *client, int flags) __asm__("FUN_0884d544");
CCarRecord *acMasterRecord(CCarClimateModel *model) __asm__("FUN_091e43b4");
CCarRecord *auxTimerRecord(CCarClimateModel *model) __asm__("FUN_091e43da");

class CCarBAPHandlerBase {
public:
    CCarBAPHandlerBase(DSICarClimateListener *listener);
    virtual ~CCarBAPHandlerBase();
    char m_pad4[12];
    DSICarClimateListener *m_listener;
};

class CVMValue {
public:
    CVMValue(int type);
    char m_pad[24];
};

class CCarClimateBAPHandler : public CCarBAPHandlerBase {
public:
    CCarClimateBAPHandler(DSICarClimateListener *listener);
    virtual ~CCarClimateBAPHandler();

    CCarClimateModel *m_model;
    int m_24;
    int m_28;
    int m_32;
    unsigned char m_36;
    unsigned char m_37;
    int m_40;
    int m_44;
    CVMValue m_value;
};

CCarClimateBAPHandler::CCarClimateBAPHandler(DSICarClimateListener *listener)
    : CCarBAPHandlerBase(listener), m_model(createCarModel(1, this, 0)), m_24(0), m_28(0), m_32(0), m_36(0), m_37(0),
      m_value(7)
{
    CHBTrace trace(&traceClimateBAPHandler);
    trace.info(sClimateBAPUsed);
    acMasterRecord(m_model)->addListener(this);
    auxTimerRecord(m_model)->addListener(this);
}
