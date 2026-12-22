#ifndef CPONOFFFSM_TRACE_H
#define CPONOFFFSM_TRACE_H

#include "CPOnOffFSM.h"

extern const CHBTraceInfo tiOnOffFSM __asm__("d_09d026b8");
extern const char *const stateNames[] __asm__("d_096b0ee8");

extern const char sFile[] __asm__("s_096b0b0c");
extern const char sClass[] __asm__("s_096b0bb8");
extern const char sIllegalCall[] __asm__("s_096b0b84");
extern const char sNotProcessed[] __asm__("s_096b0bc4");
extern const char sTransition[] __asm__("s_096b0c30");
extern const char sEventReceived[] __asm__("s_096b0b40");
extern const char sTriggerCalled[] __asm__("s_096b0c58");
extern const char sTimerExpired[] __asm__("s_096b0be0");

extern const char sPOnOff[] __asm__("s_096b07e4");
extern const char sStartup[] __asm__("s_096b07f0");
extern const char sStartupStandby[] __asm__("s_096b07fc");
extern const char sHmiInteraction[] __asm__("s_096b0810");
extern const char sInteractionInit[] __asm__("s_096b0824");
extern const char sInteractionOn[] __asm__("s_096b0838");
extern const char sInteractionSleepScreen[] __asm__("s_096b084c");
extern const char sInteractionStandby[] __asm__("s_096b0868");
extern const char sShutdown[] __asm__("s_096b0880");
extern const char sShutdownInit[] __asm__("s_096b088c");
extern const char sShutdownOff[] __asm__("s_096b089c");
extern const char sShutdownPersistenceShutdown[] __asm__("s_096b08ac");
extern const char sShutdownPersistenceReset[] __asm__("s_096b08d0");
extern const char sShutdownReset[] __asm__("s_096b08f0");
extern const char sShutdownPowerDownDelay[] __asm__("s_096b0904");
extern const char sShutdownCriticalOff[] __asm__("s_096b0920");
extern const char sShutdownPersistenceCritical[] __asm__("s_096b093c");
extern const char sShutdownFinalOff[] __asm__("s_096b0960");
extern const char sShutdownCriticalVoltageStandby[] __asm__("s_096b0978");
extern const char sShutdownOffCritical[] __asm__("s_096b09a0");
extern const char sSpecialModes[] __asm__("s_096b09bc");
extern const char sSpecialModeSwdl[] __asm__("s_096b09cc");
extern const char sSpecialModeDiag[] __asm__("s_096b09e0");
extern const char sSpecialModeBiosCtrl[] __asm__("s_096b09f4");
extern const char sSpecialModeInit[] __asm__("s_096b0a0c");
extern const char sSpecialModeTransport[] __asm__("s_096b0a20");
extern const char sIocShutdown[] __asm__("s_096b0a3c");
extern const char sIocShutdownInit[] __asm__("s_096b0a50");
extern const char sIocShutdownPersistenceShutdown[] __asm__("s_096b0a68");
extern const char sIocShutdownOff[] __asm__("s_096b0a90");
extern const char sIocShutdownFinalOff[] __asm__("s_096b0aa8");
extern const char sIocShutdownReset[] __asm__("s_096b0ac4");
extern const char sIocShutdownPersistenceReset[] __asm__("s_096b0adc");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbFatalError(int line, const char *file, const char *text) __asm__("FUN_0807eebc");

#endif
