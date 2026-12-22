/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceStatusMKE __asm__("d_09cfe200");
extern const char sStatusMKENoError[] __asm__("s_09670660");
extern const char sStatusMKEError[] __asm__("s_09670690");

struct SBits;
int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *propBits(const void *element) __asm__("FUN_0809baa4");

class DSICarDriverAssistanceListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void updateMKESystem(int on);

    void sendAttribute(int id) __asm__("FUN_091512f0");

    char m_pad4[0xe4 - 4];
    int m_mkeAvailable;
};

class CCarDriverAssistanceModel;

char *mkeRecord(CCarDriverAssistanceModel *model) __asm__("FUN_091e4770");

class CCarDriverAssistanceBAPHandler {
public:
    void processStatusMKE(int pos, int error) __asm__("FUN_0885a6b8");
    void checkFunction(int function, const SBits *bits, const unsigned char &state, int *available, int both)
        __asm__("FUN_0885a5c8");

    char m_pad0[16];
    DSICarDriverAssistanceListener *m_listener;
    int m_pad20;
    CCarDriverAssistanceModel *m_model;
    char m_pad28[16];
    int m_mkeReceived;
};

static inline int isRecordPos(int pos, int wanted)
{
    return pos == -1 || pos == wanted;
}

void CCarDriverAssistanceBAPHandler::processStatusMKE(int pos, int error)
{
    CHBTrace trace(&traceStatusMKE);
    if (error == 0) {
        char *record = mkeRecord(m_model);
        trace.info(sStatusMKENoError, pos);
        m_mkeReceived = 1;
        if (m_listener) {
            if (pos >= -1 && pos <= 1) {
                int *available = &m_listener->m_mkeAvailable;
                const SBits *bits = propBits(record + 0x1ac);
                int state = propByte(record + 0x1f0);
                checkFunction(21, bits, state, available, 1);
                m_listener->sendAttribute(0xc0000012);
            }
            if (isRecordPos(pos, 2)) {
                int on = propByte(record + 0x208) >> 4 & 1;
                m_listener->updateMKESystem(on);
            }
        } else {
            trace.warning(sStatusMKEError, pos);
        }
    }
}
