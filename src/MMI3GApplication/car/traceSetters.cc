/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SLight {
    int pad[5];
    int enabled;
    int handle;
    int pad2;
    int connected;
};

struct SFlagT {
    int f[16];
};

struct SDiagT {
    int pad[5];
    int handle;
    int enabled;
    int connected;
};

struct SDiagU {
    int pad[5];
    int handle;
    int enabled;
    int pad2;
    int connected;
};

extern const CHBTraceInfo traceFlags2 __asm__("d_09cfe254");
extern const char sFlags2[] __asm__("s_09670128");
extern const char sFlagAOff[] __asm__("s_0966feac");
extern const char sFlagAOn[] __asm__("s_0966feb4");
extern const char sFlagBOff[] __asm__("s_0966feb8");
extern const char sFlagBOn[] __asm__("s_0966fec0");
extern const CHBTraceInfo traceLightA __asm__("d_09cfecb8");
extern const char sLightA[] __asm__("s_096786dc");
extern const CHBTraceInfo traceDiagA __asm__("d_09cfdbc8");
extern const char sDiagA[] __asm__("s_09669550");
extern const char sDiagOff[] __asm__("s_09669540");
extern const char sDiagOn[] __asm__("s_09669548");
extern const CHBTraceInfo traceLightB __asm__("d_09cfecac");
extern const char sLightB[] __asm__("s_09678718");
extern const CHBTraceInfo traceLightC __asm__("d_09cfeca0");
extern const char sLightC[] __asm__("s_09678754");
extern const CHBTraceInfo traceDiagB __asm__("d_09cfdaf0");
extern const char sDiagB[] __asm__("s_09669574");
extern const CHBTraceInfo traceDiagC __asm__("d_09cfdae4");
extern const char sDiagC[] __asm__("s_0966959c");

int isLightReady(SLight *self) __asm__("FUN_0886c0f0");
int resolveLight(int handle) __asm__("FUN_091e451a");
int setLightA(int target, int v) __asm__("FUN_0886bd88");
int commitTarget(int target, int a, int b) __asm__("FUN_08c5c738");
int resolveDiagT(int handle) __asm__("FUN_091e43c6");
int setDiagA(int target, int v) __asm__("FUN_088487c0");
int resolveDiagU(int handle) __asm__("FUN_091e43ee");
int setDiagB(int target, bool on) __asm__("FUN_08848d40");
int setDiagC(int target, bool on) __asm__("FUN_08848e48");
int setDiagMode(int target, int mode) __asm__("FUN_08848ef8");
void commitDiag(int target, int a, int b) __asm__("FUN_08c5c738");
void applyDiagMode(SDiagU *self, unsigned int mode) __asm__("FUN_08849da8");
void applyDiagMode2(SDiagU *self, int mode) __asm__("FUN_08849e28");
int resolveOnOff(int handle) __asm__("FUN_091e46b0");
int setOnOff3(int target, int v) __asm__("FUN_08858790");
void applyOnOff3(SLight *self, const int &v) __asm__("FUN_088594dc");
int resolveFlags2(int handle) __asm__("FUN_091e4416");
int setFlags2(int target, unsigned char v) __asm__("FUN_08858630");
void applyFlags2(SDiagT *self, int v) __asm__("FUN_08859000");
extern const CHBTraceInfo traceFlags3 __asm__("d_09cfe26c");
extern const char sFlags3[] __asm__("s_09670090");
int resolveFlags3(int handle) __asm__("FUN_091e46e0");
int setFlags3(int target, int v) __asm__("FUN_08858840");
void applyFlags3(SFlagT *self, int v) __asm__("FUN_08858e88");
extern const CHBTraceInfo traceFlags4 __asm__("d_09cfe1ac");
extern const char sFlags4[] __asm__("s_09670288");
int resolveFlags4(int handle) __asm__("FUN_091e46b0");
int setFlags4(int target, int v) __asm__("FUN_08858738");
void applyFlags4(SFlagT *self, const int &v) __asm__("FUN_08859430");
void applyLightA(SLight *self, const int &v) __asm__("FUN_0886c100");
void applyLightB(SLight *self, const int &v) __asm__("FUN_0886c188");
void applyLightC(SLight *self, const int &v) __asm__("FUN_0886c210");
void applyDiagB(SDiagU *self, int on) __asm__("FUN_08849c18");
void applyDiagC(SDiagU *self, int on) __asm__("FUN_08849cb0");
void applyDiagA(SDiagT *self, int on) __asm__("FUN_08849b1c");

void applyLightA(SLight *self, const int &v)
{
    CHBTrace trace(&traceLightA);
    trace.info(sLightA, v);
    if (self->enabled == 1 && isLightReady(self)) {
        setLightA(resolveLight(self->handle), 1);
        commitTarget(resolveLight(self->handle), 0, 7);
    }
}

void applyDiagA(SDiagT *self, int on)
{
    CHBTrace trace(&traceDiagA);
    if (self->enabled == 1 && self->connected == 1) {
        trace.info(sDiagA, !on ? sDiagOff : sDiagOn);
        setDiagA(resolveDiagT(self->handle), on ? 2 : 0);
        commitTarget(resolveDiagT(self->handle), 0, 42);
    }
}

void applyLightB(SLight *self, const int &v)
{
    CHBTrace trace(&traceLightB);
    trace.info(sLightB, v);
    if (self->enabled == 1 && isLightReady(self)) {
        setLightA(resolveLight(self->handle), 2);
        commitTarget(resolveLight(self->handle), 0, 7);
    }
}

void applyLightC(SLight *self, const int &v)
{
    CHBTrace trace(&traceLightC);
    trace.info(sLightC, v);
    if (self->enabled == 1 && isLightReady(self)) {
        setLightA(resolveLight(self->handle), 0);
        commitTarget(resolveLight(self->handle), 0, 7);
    }
}

void applyDiagB(SDiagU *self, int on)
{
    CHBTrace trace(&traceDiagB);
    if (self->enabled == 1 && self->connected == 1) {
        trace.info(sDiagB, !on ? sDiagOff : sDiagOn);
        setDiagB(resolveDiagU(self->handle), on);
        commitTarget(resolveDiagU(self->handle), 0, 1);
    }
}

void applyDiagC(SDiagU *self, int on)
{
    CHBTrace trace(&traceDiagC);
    if (self->enabled == 1 && self->connected == 1) {
        trace.info(sDiagC, !on ? sDiagOff : sDiagOn);
        setDiagC(resolveDiagU(self->handle), on);
        commitTarget(resolveDiagU(self->handle), 0, 4);
    }
}

void applyDiagMode(SDiagU *self, unsigned int mode)
{
    if (self->enabled == 1 && self->connected == 1) {
        int v;
        switch (mode) {
        case 0:
            v = 0;
            break;
        case 1:
            v = 1;
            break;
        case 2:
            v = 2;
            break;
        case 3:
            v = 3;
            break;
        default:
            v = 0;
            break;
        }
        setDiagMode(resolveDiagU(self->handle), v);
        commitDiag(resolveDiagU(self->handle), 0, 6);
    }
}

void applyDiagMode2(SDiagU *self, int mode)
{
    if (self->enabled == 1 && self->connected == 1) {
        int v = 0;
        switch (mode) {
        case 1:
            v = 1;
            break;
        case 2:
            v = 2;
            break;
        case 3:
            v = 3;
            break;
        }
        setDiagMode(resolveDiagU(self->handle), v);
        commitDiag(resolveDiagU(self->handle), 0, 6);
    }
}

void applyOnOff3(SLight *self, const int &v)
{
    if (self->enabled == 1 && self->connected == 1) {
        switch (v) {
        case 0:
            setOnOff3(resolveOnOff(self->handle), 0);
            break;
        case 1:
            setOnOff3(resolveOnOff(self->handle), 2);
            break;
        }
        commitDiag(resolveOnOff(self->handle), 0, 3);
    }
}

void applyFlags2(SDiagT *self, int v)
{
    CHBTrace trace(&traceFlags2);
    trace.info(sFlags2, !self->handle ? sFlagAOff : sFlagAOn, !self->connected ? sFlagBOff : sFlagBOn);
    if (self->handle == 1 && self->connected == 1) {
        setFlags2(resolveFlags2(self->enabled), v);
        commitTarget(resolveFlags2(self->enabled), 0, 4);
    }
}

void applyFlags3(SFlagT *self, int v)
{
    CHBTrace trace(&traceFlags3);
    trace.info(sFlags3, !self->f[5] ? sFlagAOff : sFlagAOn, !self->f[9] ? sFlagBOff : sFlagBOn);
    if (self->f[5] == 1 && self->f[9] == 1) {
        int flag;
        if (v != 0)
            flag = 1;
        else
            flag = 0;
        setFlags3(resolveFlags3(self->f[6]), flag);
        commitTarget(resolveFlags3(self->f[6]), 0, 2);
    }
}

void applyFlags4(SFlagT *self, const int &v)
{
    CHBTrace trace(&traceFlags4);
    trace.info(sFlags4, !self->f[5] ? sFlagAOff : sFlagAOn, !self->f[8] ? sFlagBOff : sFlagBOn);
    if (self->f[5] == 1 && self->f[8] == 1) {
        int target = resolveFlags4(self->f[6]);
        int flag;
        if (v != 0)
            flag = 1;
        else
            flag = 0;
        setFlags4(target, flag);
        commitTarget(resolveFlags4(self->f[6]), 0, 2);
    }
}

struct SPairApply {
    int pad[5];
    int first;
    int target;
    int pad2;
    int second;
};

extern const CHBTraceInfo tracePairA __asm__("d_09cfe2fc");
extern const CHBTraceInfo tracePairB __asm__("d_09cfe2f0");
extern const char sPairA[] __asm__("s_09671528");
extern const char sPairB[] __asm__("s_09671570");
extern const char sPairOff1[] __asm__("s_0967142c");
extern const char sPairOn1[] __asm__("s_09671434");
extern const char sPairOff2[] __asm__("s_09671438");
extern const char sPairOn2[] __asm__("s_09671440");
void preparePair(SPairApply *self) __asm__("FUN_0885b630");
int resolvePair(int target) __asm__("FUN_091f3732");
int setPairA(int obj, int on) __asm__("FUN_0885b45c");
int setPairB(int obj, int on) __asm__("FUN_0885b49c");
int commitPair(int obj, int a) __asm__("FUN_08c5ae20");
void applyPairA(SPairApply *self, int on) __asm__("FUN_0885b84c");
void applyPairB(SPairApply *self, int on) __asm__("FUN_0885b8fc");

void applyPairA(SPairApply *self, int on)
{
    CHBTrace trace(&tracePairA);
    trace.info(sPairA, !self->first ? sPairOff1 : sPairOn1, !self->second ? sPairOff2 : sPairOn2);
    if (self->first == 1 && self->second == 1) {
        preparePair(self);
        setPairA(resolvePair(self->target), on != 0);
        commitPair(resolvePair(self->target), 0);
    }
}

void applyPairB(SPairApply *self, int on)
{
    CHBTrace trace(&tracePairB);
    trace.info(sPairB, !self->first ? sPairOff1 : sPairOn1, !self->second ? sPairOff2 : sPairOn2);
    if (self->first == 1 && self->second == 1) {
        preparePair(self);
        setPairB(resolvePair(self->target), on != 0);
        commitPair(resolvePair(self->target), 0);
    }
}
