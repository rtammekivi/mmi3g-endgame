/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SLevelLight {
    int pad[5];
    int enabled;
    int handle;
    int pad2;
    int connected;
    int ready;
    int active;
};

extern const CHBTraceInfo traceLevelLight __asm__("d_09cfedb4");
extern const char sLevelSet[] __asm__("s_0967926c");
extern const char sLevelClamped[] __asm__("s_096792a0");
extern const CHBTraceInfo traceLightLevel __asm__("d_09cfeb44");
extern const char sLightLevel[] __asm__("s_09676b00");
extern const CHBTraceInfo traceLevelLight2 __asm__("d_09cfedc0");
extern const char sLevelSet2[] __asm__("s_096791e4");
extern const char sLevelClamped2[] __asm__("s_0967921c");
extern const CHBTraceInfo traceLevelLight3 __asm__("d_09cfeda8");
extern const char sLevelSet3[] __asm__("s_096792f0");
extern const char sLevelClamped3[] __asm__("s_09679320");
extern const CHBTraceInfo traceLevelLight4 __asm__("d_09cfed9c");
extern const char sLevelSet4[] __asm__("s_09679368");
extern const char sLevelClamped4[] __asm__("s_09679398");

int isLevelLightReady(SLevelLight *self) __asm__("FUN_0886cd78");
int resolveLevelLight(int handle) __asm__("FUN_091f384a");
void setLevelLight(int target, unsigned char v) __asm__("FUN_0886c9c8");
int commitLevelLight(int target, int a) __asm__("FUN_08c5ae20");
void traceLightSwitch(SLevelLight *self, int set, const char *where, int value) __asm__("FUN_0886ae7c");
int resolveLightLevel(int handle) __asm__("FUN_091e44a2");
int setLightLevel(int target, unsigned char v) __asm__("FUN_08868e6c");
int commitTarget(int target, int a, int b) __asm__("FUN_08c5c738");
void applyLevel(SLevelLight *self, const int &v) __asm__("FUN_0886d050");
void setLevelLight2(int target, unsigned char v) __asm__("FUN_0886ca08");
void applyLevel2(SLevelLight *self, const int &v) __asm__("FUN_0886cfac");
void setLevelLight3(int target, unsigned char v) __asm__("FUN_0886ca88");
void applyLevel3(SLevelLight *self, const int &v) __asm__("FUN_0886d0f0");
void setLevelLight4(int target, unsigned char v) __asm__("FUN_0886ca48");
void applyLevel4(SLevelLight *self, const int &v) __asm__("FUN_0886d194");
extern const CHBTraceInfo traceLightCopy __asm__("d_09cfea60");
extern const char sLightCopy[] __asm__("s_09676060");
int resolveLightCopy(int handle) __asm__("FUN_091f3822");
int propByte(const void *element) __asm__("FUN_0809d03c");
int setLightCopyByte(int target, unsigned char v) __asm__("FUN_08866fb0");
int setLightCopyValue(int target, int v) __asm__("FUN_08866ff0");
void applyLightCopy(SLevelLight *self, const int &v) __asm__("FUN_088671e4");
void applyLightLevel(SLevelLight *self, const int &v) __asm__("FUN_08868f74");

void applyLevel(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceLevelLight);
    if (isLevelLightReady(self) == 1) {
        int target = resolveLevelLight(self->handle);
        if (v <= 9) {
            setLevelLight(target, v);
            trace.info(sLevelSet, v);
        } else {
            setLevelLight(target, 9);
            trace.warning(sLevelClamped);
        }
        commitLevelLight(target, 0);
    }
}

void applyLightLevel(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceLightLevel);
    traceLightSwitch(self, 0, sLightLevel, self->connected);
    if (self->enabled == 1 && self->connected == 1) {
        setLightLevel(resolveLightLevel(self->handle), v);
        commitTarget(resolveLightLevel(self->handle), 0, 4);
    }
}

void applyLevel2(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceLevelLight2);
    if (isLevelLightReady(self) == 1) {
        int target = resolveLevelLight(self->handle);
        if (v <= 9) {
            trace.info(sLevelSet2, v);
            setLevelLight2(target, v);
        } else {
            trace.warning(sLevelClamped2);
            setLevelLight2(target, 9);
        }
        commitLevelLight(target, 0);
    }
}

void applyLevel3(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceLevelLight3);
    if (isLevelLightReady(self) == 1) {
        int target = resolveLevelLight(self->handle);
        if (v <= 9) {
            trace.info(sLevelSet3, v);
            setLevelLight3(target, v);
        } else {
            trace.warning(sLevelClamped3);
            setLevelLight3(target, 9);
        }
        commitLevelLight(target, 0);
    }
}

void applyLevel4(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceLevelLight4);
    if (isLevelLightReady(self) == 1) {
        int target = resolveLevelLight(self->handle);
        if (v <= 9) {
            trace.info(sLevelSet4, v);
            setLevelLight4(target, v);
        } else {
            trace.warning(sLevelClamped4);
            setLevelLight4(target, 9);
        }
        commitLevelLight(target, 0);
    }
}

void applyLightCopy(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceLightCopy);
    traceLightSwitch(self, 1, sLightCopy, self->active);
    if (self->enabled == 1 && self->active == 1) {
        unsigned char b = propByte((char *)resolveLightCopy(self->handle) + 0x1a8);
        setLightCopyByte(resolveLightCopy(self->handle), b);
        setLightCopyValue(resolveLightCopy(self->handle), v);
        commitLevelLight(resolveLightCopy(self->handle), 0);
    }
}
