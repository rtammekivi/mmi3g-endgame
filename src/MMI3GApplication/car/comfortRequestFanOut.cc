/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SDoorPair {
    int front;
    int rear;
};

struct SComfortSink {
    void (**vt)(SComfortSink *, ...);
};

struct SComfortFan {
    char pad[0x2c8];
    SComfortSink *first;
    SComfortSink *second;
};

extern const CHBTraceInfo traceComfortFan13 __asm__("d_09cfdcc0");
extern const CHBTraceInfo traceComfortFan14 __asm__("d_09cfdcb4");
extern const CHBTraceInfo traceDoorComfort __asm__("d_09cfdc54");
extern const char sDoorComfort[] __asm__("s_0966b47c");
extern const char *sTrueName __asm__("d_09a3baec");
extern const char *sFalseName __asm__("d_09a3baf0");
void fanComfort13(SComfortFan *self) __asm__("FUN_0884e6ac");
void fanComfort14(SComfortFan *self) __asm__("FUN_0884e704");
void fanDoorComfort(SComfortFan *self, const SDoorPair &doors) __asm__("FUN_0884eb80");

void fanComfort13(SComfortFan *self)
{
    CHBTrace trace(&traceComfortFan13);
    self->first->vt[13](self->first);
    self->second->vt[13](self->second);
}

void fanComfort14(SComfortFan *self)
{
    CHBTrace trace(&traceComfortFan14);
    self->first->vt[14](self->first);
    self->second->vt[14](self->second);
}

void fanDoorComfort(SComfortFan *self, const SDoorPair &doors)
{
    CHBTrace trace(&traceDoorComfort);
    trace.info(sDoorComfort, !doors.front ? sFalseName : sTrueName, !doors.rear ? sFalseName : sTrueName);
    self->first->vt[22](self->first, &doors);
    self->second->vt[22](self->second, &doors);
}
