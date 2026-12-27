/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN10SStationHDC1Ev=0x08f6c558 _ZN10SStationHDD1Ev=0x08f6c570 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

struct SStationHD {
    SStationHD();
    ~SStationHD();
    const int m_frequency;
    int m_subChannel;
    char m_active;
};

class IExclusiveActionHandler {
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
    virtual void selectHDStation(const int &select, const SStationHD &station);
};

extern const char sWorking2[] __asm__("s_09491598");
extern const char sHDSelection22[] __asm__("s_0949165c");
extern const char sTransition[] __asm__("s_0949172c");
extern const CHBTraceInfo traceExclusiveFSM __asm__("d_09cd8e8c");
extern const char *const stateNames[] __asm__("d_09491bcc");
extern const char sSourceFile[] __asm__("s_09491678");
extern const char sNotProcessed[] __asm__("s_09491754");
extern const char sTriggerCalled[] __asm__("s_09491800");
extern const char sAbortSelectStation[] __asm__("s_09491818");
extern const char sIllegalCall[] __asm__("s_094916e8");
extern const char sFSMName[] __asm__("s_0949171c");

int isExclusiveInState(int fsm, int state) __asm__("FUN_08351b5c");

class CGExclusiveFSM {
public:
    char m_0[32];
    IExclusiveActionHandler *m_handler;
    char m_36[72];
    int m_state;
    int m_busy;
    void abortSelectStation() __asm__("FUN_08352328");
};

void CGExclusiveFSM::abortSelectStation()
{
    CHBTrace trace(&traceExclusiveFSM);
    trace.info(sTriggerCalled, sAbortSelectStation);
    if (m_state == 17) {
        hbAssertFailed(1661, sSourceFile);
    } else if (m_busy) {
        CHBFormatString msg(sIllegalCall, sFSMName, sAbortSelectStation);
        hbErrorMsg(1664, sSourceFile, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            int processed = 1;
            if (isExclusiveInState((int)this, 16)) {
                trace.info(sTransition, sHDSelection22, sHDSelection22, sWorking2);
                m_handler->selectHDStation(0, SStationHD());
            } else {
                processed = 0;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(sNotProcessed, stateNames[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}
