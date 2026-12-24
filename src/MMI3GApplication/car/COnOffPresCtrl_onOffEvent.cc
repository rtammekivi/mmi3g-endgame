/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/car */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffPresCtrl.h"

extern const CHBTraceInfo tiOnOffEvent __asm__("d_09d01de8");
extern const char sSystemStateLog[] __asm__("s_096a7340");
extern const char sSystemState[] __asm__("s_096a7360");
extern const char sStopStartupTimer[] __asm__("s_096a7384");
extern const char sIocBoloMode[] __asm__("s_096a73ac");
extern const char sHwIdent[] __asm__("s_096a73cc");
extern const char sHwSample[] __asm__("s_096a7410");
extern const char sHwVariant[] __asm__("s_096a7444");

enum { AttributeEvent = 514, StateValid = 2, SystemStateStartup = 15, SystemStateBreakdown = 28, SystemStateBreakdownOff = 30 };
enum { NameSpaceIoc = 3, KeyHwIdent = 37, HwUnknown = 255 };

void traceTimerStart(int timer, int value, int a, int b) __asm__("FUN_090278e4");
void setFsmBoloMode(COnOffFSM *fsm, int mode) __asm__("FUN_088e2ce4");
void setFsmClampState(COnOffFSM *fsm, int state) __asm__("FUN_088e2b60");
void processOnOffEvent(COnOffPresCtrl *self, const SOnOffEvent *e) __asm__("FUN_088d8398");


void processOnOffEvent(COnOffPresCtrl *self, const SOnOffEvent *e)
{
    CHBTrace trace(&tiOnOffEvent);
    if (e->getType() == AttributeEvent) {
        switch (e->getId()) {
        case 0xc0000002: {
            int state = self->devCtrlStatus->systemStateState;
            int systemState = self->devCtrlStatus->getSystemState();
            if (state == StateValid) {
                hbErrorLog(0, 5, sSystemStateLog, systemState);
                trace.info(sSystemState, systemState);
                if (systemState == SystemStateBreakdownOff) {
                    if (!self->breakdown) {
                        self->breakdown = 1;
                        self->breakdownTimer.start(self->breakdownTimeout, 1);
                        traceTimerStart(7, self->breakdownTimeout, 0, 0);
                    }
                    self->fsm.setBreakdown(1);
                    self->fsm.trigger(SystemStateBreakdownOff);
                } else if (systemState == SystemStateBreakdown) {
                    if (!self->breakdown) {
                        self->breakdown = 1;
                        self->breakdownTimer.start(self->breakdownTimeout, 1);
                        traceTimerStart(7, self->breakdownTimeout, 0, 0);
                    }
                    self->fsm.setBreakdown(1);
                } else {
                    if (systemState == SystemStateStartup && self->startupTimer.isActive()) {
                        trace.info(sStopStartupTimer);
                        self->startupTimer.stop();
                        startupTimerExpired();
                    }
                    self->fsm.trigger(systemState);
                }
            }
            if (!self->carServiceRequested) {
                CCarServiceClient *client = self;
            self->carService->request(0xc0000000, client);
                self->carServiceRequested = 1;
            }
            break;
        }
        case 0xc0000008: {
            int state = self->devCtrlStatus->getIocBoloModeState();
            self->iocBoloMode = self->devCtrlStatus->getIocBoloMode();
            if (state == StateValid) {
                trace.info(sIocBoloMode, self->iocBoloMode);
                setFsmBoloMode(&self->fsm, self->iocBoloMode);
                if (self->iocBoloMode) {
                    if (self->hwSample != HwUnknown && self->hwVariant != HwUnknown) {
                        int ident = 256;
                        ident += self->hwSample;
                        ident <<= 8;
                        ident += self->hwVariant;
                        trace.info(sHwIdent, self->hwSample, self->hwVariant, ident);
                        self->broker->requestWriteInt(NameSpaceIoc, KeyHwIdent, ident);
                    }
                    self->fsm.trigger(1);
                } else
                    self->broker->requestWriteInt(NameSpaceIoc, KeyHwIdent, 0);
            }
            break;
        }
        case 0xc0000006: {
            int state = self->devCtrlStatus->hwSampleState;
            self->hwSample = self->devCtrlStatus->hwSample;
            if (state == StateValid) {
                trace.info(sHwSample, state, self->hwSample);
                if (self->iocBoloMode && self->hwVariant != HwUnknown) {
                    int ident = 256;
                    ident += self->hwSample;
                    ident <<= 8;
                    ident += self->hwVariant;
                    trace.info(sHwIdent, self->hwSample, self->hwVariant, ident);
                    self->broker->requestWriteInt(NameSpaceIoc, KeyHwIdent, ident);
                }
            }
            break;
        }
        case 0xc0000007: {
            int state = self->devCtrlStatus->hwVariantState;
            self->hwVariant = self->devCtrlStatus->hwVariant;
            if (state == StateValid) {
                trace.info(sHwVariant, state, self->hwVariant);
                if (self->iocBoloMode && self->hwSample != HwUnknown) {
                    int ident = 256;
                    ident += self->hwSample;
                    ident <<= 8;
                    ident += self->hwVariant;
                    trace.info(sHwIdent, self->hwSample, self->hwVariant, ident);
                    self->broker->requestWriteInt(NameSpaceIoc, KeyHwIdent, ident);
                }
            }
            break;
        }
        case 0xc000000d: {
            int state = self->devCtrlStatus->get208State();
            int value = self->devCtrlStatus->get148();
            if (state == StateValid)
                setFsmClampState(&self->fsm, value);
            break;
        }
        }
    }
}
