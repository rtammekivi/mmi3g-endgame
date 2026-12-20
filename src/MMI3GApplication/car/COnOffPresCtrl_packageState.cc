/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffPresCtrl.h"

extern const CHBTraceInfo tiPackageStateChanged __asm__("d_09d01bf0");
extern const char sHddParked[] __asm__("s_096a8a24");
extern const char sHandlePersistenceData[] __asm__("s_096a8a60");
extern const char sStartEjectLoaded[] __asm__("s_096a8aa8");
extern const char sStartEjectStopped[] __asm__("s_096a8aec");
extern const char sStopEjectLoaded[] __asm__("s_096a8b30");
extern const char sRequestFinalShutdown[] __asm__("s_096a8b70");
extern const char sStopEjectStopped[] __asm__("s_096a8b90");

void setEject(int worker, int on) __asm__("FUN_0876bb70");
void requestWorkerShutdown(int worker) __asm__("FUN_0876bb48");
void handleOnOffPersistenceData(COnOffPresCtrl *self) __asm__("FUN_088d98f0");
int readAdjustData(COnOffPresCtrl *self) __asm__("FUN_088db9d4");

void packageStateChanged(COnOffPresCtrl *self, int package, int loaded) __asm__("FUN_088dbd18");
void packageStateChanged(COnOffPresCtrl *self, int package, int loaded)
{
    CHBTrace t(&tiPackageStateChanged);
    switch (package) {
    case 23:
        if (loaded && !self->parkHddState) {
            self->parkHddState = 1;
            t.info(sHddParked);
            if (self->parkHddState)
                CStarterHandler::getInstance()->stopPackage(24);
        }
        break;
    case 20:
        if (loaded && !self->memIfsState) {
            self->memIfsState = 1;
            t.info(sHandlePersistenceData);
            handleOnOffPersistenceData(self);
            readAdjustData(self);
        }
        break;
    case 24:
        if (loaded && !self->startEjectState) {
            self->startEjectState = 1;
            t.info(sStartEjectLoaded);
            setEject(self->worker, 0);
        } else {
            if (self->startEjectState)
                CStarterHandler::getInstance()->startPackage(25);
            self->startEjectState = 0;
            t.info(sStartEjectStopped);
        }
        break;
    case 25:
        if (loaded && !self->stopEjectState && !self->startEjectState) {
            self->stopEjectState = 1;
            t.info(sStopEjectLoaded);
            setEject(self->worker, 1);
            t.info(sRequestFinalShutdown);
            if (self->stopEjectState)
                requestWorkerShutdown(self->worker);
        } else {
            self->stopEjectState = 0;
            t.info(sStopEjectStopped);
        }
        break;
    }
}
