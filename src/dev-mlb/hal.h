#ifndef HAL_H
#define HAL_H

#include <sys/siginfo.h>

typedef struct DEVICE DEVICE;

int halInit(void);
void halDestroy(void);
int halAttachInterrupt(void);
void halDetachInterrupt(void);
unsigned halGetVersion(void);
unsigned halGetDateCode(void);
unsigned halGetIntCount(void);
void halSetEvent(unsigned mod, struct sigevent *event, DEVICE *dev);
void halClearEvent(unsigned mod);
void halDisableInterrupt(unsigned mod);
void halEnableInterrupt(unsigned mod);
unsigned halGetModuleCount(void);
unsigned halGetModuleType(unsigned mod);
unsigned halGetBufferCount(unsigned mod);
unsigned halGetBufferSize(unsigned mod);
unsigned halGetChannel(unsigned mod);
void halSetChannel(unsigned mod, unsigned channel);
unsigned halGetTag(unsigned mod);
void halSetTag(unsigned mod, unsigned tag);
void halReadData(unsigned mod, unsigned count, unsigned *buf);
void halWriteData(unsigned mod, unsigned count, unsigned *buf);
unsigned halReadWord(unsigned mod);
void halWriteWord(unsigned mod, unsigned value);
unsigned halGetDebug1(unsigned mod);
unsigned halGetDebug2(unsigned mod);
void halReset(void);
void halResetInic(void);
void halResetCore(void);
void halDumpRegisters(unsigned mod);

#endif
