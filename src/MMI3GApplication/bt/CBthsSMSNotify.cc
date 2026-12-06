/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSMListUpdate __asm__("d_09cfd1d8");
extern const CHBTraceInfo traceReadPDU __asm__("d_09cfd1cc");
extern const CHBTraceInfo traceInvalid __asm__("d_09cfd16c");
extern const char msgSMListUpdate[] __asm__("s_09661910");
extern const char msgReadPDU[] __asm__("s_09661930");
extern const char msgInvalid[] __asm__("s_096619e4");

struct HmiGate {
    int m_0[3];
    int busy;
    int id;
};

class CBthsHmiCtrl {
public:
    int bthsId() const __asm__("FUN_08825314");

    char m_0[0x57c];
    HmiGate gate;
};

class CBthsSMS {
public:
    void onSMListUpdate() __asm__("FUN_08833d74");
    void responseReadPDU() __asm__("FUN_08833de4");
    void responseInvalidA() __asm__("FUN_08833f44");
    void responseInvalidB() __asm__("FUN_08833fb4");

private:
    char m_0[64];
    int m_64[3];
    CBthsHmiCtrl *m_hmi;
};

void CBthsSMS::onSMListUpdate()
{
    CHBTrace trace(&traceSMListUpdate);
    if (trace.isEnabled(64))
        trace.debug(msgSMListUpdate, m_hmi->bthsId());
}

void CBthsSMS::responseReadPDU()
{
    CHBTrace trace(&traceReadPDU);
    if (trace.isEnabled(64))
        trace.debug(msgReadPDU, m_hmi->bthsId());
}

void CBthsSMS::responseInvalidA()
{
    CHBTrace trace(&traceInvalid);
    if (trace.isEnabled(64))
        trace.debug(msgInvalid, m_hmi->bthsId());
}

void CBthsSMS::responseInvalidB()
{
    CHBTrace trace(&traceInvalid);
    if (trace.isEnabled(64))
        trace.debug(msgInvalid, m_hmi->bthsId());
}

extern const CHBTraceInfo traceSelectProfileFailed __asm__("d_09cfd418");
extern const CHBTraceInfo traceSetPINFailed __asm__("d_09cfd40c");
extern const char msgSelectProfileFailed[] __asm__("s_09663eb0");
extern const char msgSetPINFailed[] __asm__("s_09663f9c");
extern const CHBTraceInfo traceNewEntry __asm__("d_09cfd568");
extern const char msgNewEntry[] __asm__("s_09663c60");

class CBthsPhonebook {
public:
    void onNewEntryAvailableUpdate() __asm__("FUN_088389a0");
    void requestSelectActiveProfileFailed() __asm__("FUN_08838e20");
    void requestSetPINFailed() __asm__("FUN_088390c4");

private:
    char m_0[0x164];
    int m_164;
    char m_168[0x300 - 0x168];
    CBthsHmiCtrl *m_hmi;
};

void CBthsPhonebook::onNewEntryAvailableUpdate()
{
    CHBTrace trace(&traceNewEntry);
    if (trace.isEnabled(64))
        trace.debug(msgNewEntry, m_hmi->bthsId());
}

void CBthsPhonebook::requestSelectActiveProfileFailed()
{
    CHBTrace trace(&traceSelectProfileFailed);
    trace.error(msgSelectProfileFailed);
    m_164 = 0;
    HmiGate *gate = &m_hmi->gate;
    gate->busy = 0;
    gate->id = -1;
}

void CBthsPhonebook::requestSetPINFailed()
{
    CHBTrace trace(&traceSetPINFailed);
    trace.error(msgSetPINFailed);
    m_164 = 0;
    HmiGate *gate = &m_hmi->gate;
    gate->busy = 0;
    gate->id = -1;
}
