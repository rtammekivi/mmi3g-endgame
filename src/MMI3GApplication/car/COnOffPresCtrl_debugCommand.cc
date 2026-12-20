/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffPresCtrl.h"

extern const CHBTraceInfo tiDebugCommand __asm__("d_09d01bfc");
extern const char sCommands[] __asm__("s_096a82e0");
extern const char sCmdUsage[] __asm__("s_096a82ec");
extern const char sCmdSystemState[] __asm__("s_096a8300");
extern const char sCmdUptime[] __asm__("s_096a8330");
extern const char sCmdPowerState[] __asm__("s_096a8354");
extern const char sCmdResetTimers[] __asm__("s_096a837c");
extern const char sCmdProductionMode[] __asm__("s_096a83a0");
extern const char sCmdReboot[] __asm__("s_096a83cc");
extern const char sCmdDisplayReady[] __asm__("s_096a83ec");
extern const char sCmdPhoneActivity[] __asm__("s_096a840c");
extern const char sCmdQMessage[] __asm__("s_096a8444");
extern const char sCmdTerminateIOC[] __asm__("s_096a8474");
extern const char sCmdPrintFSM[] __asm__("s_096a84a0");
extern const char sCmdTimerValues[] __asm__("s_096a84c8");
extern const char sCmdUnknown[] __asm__("s_096a8508");

enum EPowerState { POWER_STATE_DUMMY };
enum EProductionMode { PRODUCTION_MODE_OFF, PRODUCTION_MODE_ON };

class COnOffPresCtrlApi {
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
    virtual void rebootSystem();
    virtual void displayReady();
    virtual void v20();
    virtual void setPowerState(const EPowerState &state);
    virtual void resetAllTimerValues();
    virtual void v23();
    virtual void setProductionMode(const EProductionMode &mode);
};

void requestTriggerDebugCommand(COnOffPresCtrl *self, const int &cmd, const int &a, const int &b) __asm__("FUN_088d9fc4");
void requestTriggerDebugCommand(COnOffPresCtrl *self, const int &cmd, const int &a, const int &b)
{
    CHBTrace t(&tiDebugCommand);
    COnOffPresCtrlApi *api = (COnOffPresCtrlApi *)self;
    switch (cmd) {
    case 0:
        t.info(sCommands);
        t.info(sCmdUsage);
        t.info(sCmdSystemState);
        t.info(sCmdUptime);
        t.info(sCmdPowerState);
        t.info(sCmdResetTimers);
        t.info(sCmdProductionMode);
        t.info(sCmdReboot);
        t.info(sCmdDisplayReady);
        t.info(sCmdPhoneActivity);
        t.info(sCmdQMessage);
        t.info(sCmdTerminateIOC);
        t.info(sCmdPrintFSM);
        t.info(sCmdTimerValues);
        break;
    case 1:
        self->fsm.trigger(a);
        break;
    case 2:
        self->dumpUptime();
        {
            CListener *l = self->listener();
            l->notify(&self->currentUptime);
        }
        break;
    case 3:
        api->setPowerState((EPowerState)a);
        break;
    case 4:
        api->resetAllTimerValues();
        break;
    case 5:
        api->setProductionMode(a ? PRODUCTION_MODE_ON : PRODUCTION_MODE_OFF);
        break;
    case 6:
        api->rebootSystem();
        break;
    case 7:
        api->displayReady();
        break;
    case 8:
        if (a == 1) {
            int active = self->fsm.isSoundActive();
            if (b == 1)
                self->fsm.setSound(1, 1);
            else
                self->fsm.setSound(1, 0);
            if (!active)
                self->fsm.trigger(22);
        } else {
            if (b == 1)
                self->fsm.setSound(0, 1);
            else
                self->fsm.setSound(0, 0);
            if (!self->fsm.isSoundActive())
                self->fsm.trigger(21);
        }
        break;
    case 9:
        self->fsm.setBreakdown(a != 0);
        break;
    case 10:
        stopWorker(self->worker);
        break;
    case 11:
        self->fsm.traceAttributes();
        break;
    case 12:
        switch (a) {
        case 0:
            self->fsm.shutdown();
            break;
        case 1:
            self->fsm.powerOn();
            break;
        case 2:
            self->fsm.productionModeOn();
            break;
        case 3:
            self->fsm.productionModeOff();
            break;
        }
        break;
    default:
        t.info(sCmdUnknown);
        break;
    }
}
