/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SLevelLight {
    int pad[5];
    int enabled;
    int handle;
    int handle2;
    int connected;
    int ready;
    int active;
    int on;
    int pad3;
    int mode;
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

extern const CHBTraceInfo traceLightClamp __asm__("d_09cfea6c");
extern const char sLightClamp[] __asm__("s_09676044");
int propValue(const void *element) __asm__("FUN_0809e6ec");
void clampLightCopy(SLevelLight *self, const int &v) __asm__("FUN_08867130");

void clampLightCopy(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceLightClamp);
    traceLightSwitch(self, 1, sLightClamp, self->active);
    if (self->enabled == 1 && self->active == 1) {
        unsigned char b = v;
        if (b > 60)
            b = 60;
        setLightCopyByte(resolveLightCopy(self->handle), b);
        int value = propValue((char *)resolveLightCopy(self->handle) + 0x1c0);
        setLightCopyValue(resolveLightCopy(self->handle), value);
        commitLevelLight(resolveLightCopy(self->handle), 0);
    }
}

extern const CHBTraceInfo traceDimA __asm__("d_09cfea48");
extern const char sDimA[] __asm__("s_096760c0");
extern const CHBTraceInfo traceDimB __asm__("d_09cfea30");
extern const char sDimB[] __asm__("s_096760f8");
extern const CHBTraceInfo traceDimC __asm__("d_09cfea3c");
extern const char sDimC[] __asm__("s_096760dc");
extern const CHBTraceInfo traceDimD __asm__("d_09cfea54");
extern const char sDimD[] __asm__("s_09676080");
char *resolveDim(int handle) __asm__("FUN_091f3836");
int setDimA(char *obj, int v) __asm__("FUN_08867030");
int setDimB(char *obj, int v) __asm__("FUN_08867070");
int setDimC(char *obj, int v) __asm__("FUN_088670b0");
int setDimD(char *obj, unsigned char v) __asm__("FUN_088670f0");
void applyDimA(SLevelLight *self, const int &v) __asm__("FUN_08867358");
void applyDimB(SLevelLight *self, const int &v) __asm__("FUN_088674d4");
void applyDimC(SLevelLight *self, const int &v) __asm__("FUN_08867414");
void applyDimD(SLevelLight *self, const int &v) __asm__("FUN_08867290");

void applyDimA(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceDimA);
    traceLightSwitch(self, 1, sDimA, self->on);
    if (self->enabled == 1 && self->on == 1) {
        char *obj = resolveDim(self->handle);
        setDimA(obj, v);
        setDimB(obj, propValue(obj + 0x1d0));
        setDimC(obj, propValue(obj + 0x1f8));
        setDimD(obj, 0);
        commitLevelLight((int)obj, 0);
    }
}

void applyDimB(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceDimB);
    traceLightSwitch(self, 1, sDimB, self->on);
    if (self->enabled == 1 && self->on == 1) {
        char *obj = resolveDim(self->handle);
        setDimA(obj, v);
        setDimB(obj, propValue(obj + 0x1d0));
        setDimC(obj, propValue(obj + 0x1f8));
        setDimD(obj, 0);
        commitLevelLight((int)obj, 0);
    }
}

void applyDimC(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceDimC);
    traceLightSwitch(self, 1, sDimC, self->on);
    if (self->enabled == 1 && self->on == 1) {
        char *obj = resolveDim(self->handle);
        setDimA(obj, propValue(obj + 0x1a8));
        setDimB(obj, v);
        setDimC(obj, propValue(obj + 0x1f8));
        setDimD(obj, 0);
        commitLevelLight((int)obj, 0);
    }
}

void applyDimD(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceDimD);
    char *obj = resolveDim(self->handle);
    if (self->enabled == 1 && self->on == 1) {
        trace.info(sDimD, v);
        setDimA(obj, propValue(obj + 0x1a8));
        setDimB(obj, propValue(obj + 0x1d0));
        setDimC(obj, propValue(obj + 0x1f8));
        setDimD(obj, v);
        commitLevelLight((int)obj, 0);
    }
}

extern const CHBTraceInfo traceAmbient __asm__("d_09cfea24");
extern const char sAmbient[] __asm__("s_09676118");
int resolveAmbient(int handle) __asm__("FUN_091f37fa");
int setAmbientMode(int obj, int mode) __asm__("FUN_08866dd8");
int commitAmbient(int obj, int a) __asm__("FUN_08c5b6ac");
void applyAmbient(SLevelLight *self, const int &v) __asm__("FUN_08867590");

void applyAmbient(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceAmbient);
    traceLightSwitch(self, 1, sAmbient, self->connected);
    if (self->enabled == 1 && self->connected == 1) {
        int mode = 0;
        switch (v) {
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 1;
            break;
        case 3:
            mode = 2;
            break;
        case 4:
            mode = 3;
            break;
        case 5:
            mode = 4;
            break;
        case 6:
            mode = 5;
            break;
        case 7:
            mode = 6;
            break;
        case 0:
            mode = 0;
            break;
        }
        setAmbientMode(resolveAmbient(self->handle), mode);
        commitAmbient(resolveAmbient(self->handle), 0);
    }
}

extern const CHBTraceInfo traceDimLevels __asm__("d_09cfe97c");
extern const char sDimLevels[] __asm__("s_09676138");
int resolveDimLevels(int handle) __asm__("FUN_091f380e");
int setDimLevel0(int obj, int v) __asm__("FUN_08866e30");
int setDimLevel1(int obj, int v) __asm__("FUN_08866e70");
int setDimLevel2(int obj, int v) __asm__("FUN_08866eb0");
int setDimLevel3(int obj, int v) __asm__("FUN_08866ef0");
int setDimLevel4(int obj, int v) __asm__("FUN_08866f30");
int setDimLevel5(int obj, int v) __asm__("FUN_08866f70");
void applyDimLevel(SLevelLight *self, int zone, int level) __asm__("FUN_0886764c");

void applyDimLevel(SLevelLight *self, int zone, int level)
{
    CHBTrace trace(&traceDimLevels);
    if (self->enabled == 1 && self->ready == 1) {
        int obj = resolveDimLevels(self->handle);
        unsigned char v = level * 10;
        int l0 = (unsigned char)propByte((char *)obj + 0x1a8);
        int l1 = (unsigned char)propByte((char *)obj + 0x1c0);
        int l2 = (unsigned char)propByte((char *)obj + 0x1d8);
        int l3 = (unsigned char)propByte((char *)obj + 0x1f0);
        int l4 = (unsigned char)propByte((char *)obj + 0x208);
        int l5 = (unsigned char)propByte((char *)obj + 0x220);
        if (v > 200)
            v = 200;
        switch (zone) {
        case 0:
        case 1:
            l0 = v;
            break;
        case 2:
            l1 = v;
            break;
        case 3:
            l2 = v;
            break;
        case 4:
            l3 = v;
            break;
        case 5:
            l4 = v;
            break;
        case 6:
            l5 = v;
            break;
        }
        setDimLevel0(obj, l0);
        setDimLevel1(obj, l1);
        setDimLevel2(obj, l2);
        setDimLevel3(obj, l3);
        setDimLevel4(obj, l4);
        setDimLevel5(obj, l5);
        commitLevelLight(obj, 0);
        trace.info(sDimLevels, l0, l1, l2, l3, l4, l5);
    }
}

extern const CHBTraceInfo traceLightMode __asm__("d_09cfeb2c");
extern const char sLightMode[] __asm__("s_09676b3c");
int setLightMode(int target, int mode) __asm__("FUN_08868f1c");
void applyLightMode(SLevelLight *self, const int &v) __asm__("FUN_08869088");

void applyLightMode(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceLightMode);
    traceLightSwitch(self, 0, sLightMode, self->connected);
    if (self->enabled == 1 && self->connected == 1) {
        int mode = 1;
        switch (v) {
        case 0:
            mode = 0;
            break;
        case 2:
            mode = 2;
            break;
        }
        setLightMode(resolveLightLevel(self->handle), mode);
        commitTarget(resolveLightLevel(self->handle), 0, 6);
    }
}

void traceMixSwitch(SLevelLight *self, int set, const char *where, int value) __asm__("FUN_08879994");
int resolveMix(int handle) __asm__("FUN_091f376e");
int setMixA(int obj, int v) __asm__("FUN_08875ea8");
int setMixB(int obj, int v) __asm__("FUN_08875ee8");
int setMixC(int obj, int v) __asm__("FUN_08875f28");

extern const CHBTraceInfo traceapplyMixA __asm__("d_09cff258");
extern const char sapplyMixA[] __asm__("s_0967e640");
void applyMixA(SLevelLight *self, const int &v) __asm__("FUN_088760e0");

void applyMixA(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceapplyMixA);
    traceMixSwitch(self, 1, sapplyMixA, self->ready);
    int obj = resolveMix(self->handle);
    if (self->enabled == 1 && self->ready == 1) {
        setMixC(obj, propValue((char *)obj + 0x1f8));
        setMixB(obj, propValue((char *)obj + 0x1a8));
        setMixA(obj, v);
        commitLevelLight(obj, 0);
    }
}

extern const CHBTraceInfo traceapplyMixB __asm__("d_09cff24c");
extern const char sapplyMixB[] __asm__("s_0967e660");
void applyMixB(SLevelLight *self, const int &v) __asm__("FUN_08876194");

void applyMixB(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceapplyMixB);
    traceMixSwitch(self, 1, sapplyMixB, self->ready);
    int obj = resolveMix(self->handle);
    if (self->enabled == 1 && self->ready == 1) {
        setMixA(obj, propValue((char *)obj + 0x1bc));
        setMixC(obj, propValue((char *)obj + 0x1f8));
        setMixB(obj, v);
        commitLevelLight(obj, 0);
    }
}

extern const CHBTraceInfo traceapplyMixC __asm__("d_09cff240");
extern const char sapplyMixC[] __asm__("s_0967e680");
void applyMixC(SLevelLight *self, const int &v) __asm__("FUN_08876248");

void applyMixC(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceapplyMixC);
    traceMixSwitch(self, 1, sapplyMixC, self->ready);
    int obj = resolveMix(self->handle);
    if (self->enabled == 1 && self->ready == 1) {
        setMixA(obj, propValue((char *)obj + 0x1bc));
        setMixB(obj, propValue((char *)obj + 0x1a8));
        setMixC(obj, v);
        commitLevelLight(obj, 0);
    }
}

extern const CHBTraceInfo traceLevelIdle __asm__("d_09cfed18");
extern const char sLevelIdle[] __asm__("s_09679020");
int resolveLevelIdleA(int handle) __asm__("FUN_091f385e");
int resolveLevelIdleB(int handle) __asm__("FUN_091e4728");
int isLevelIdle(SLevelLight *self) __asm__("FUN_0886ccb8");

int isLevelIdle(SLevelLight *self)
{
    CHBTrace trace(&traceLevelIdle);
    char *a = (char *)resolveLevelIdleA(self->handle);
    char *b = (char *)resolveLevelIdleB(self->handle2) + 0x1c0;
    unsigned char flag = propByte(b);
    a += 0x1e4;
    int value = propValue(a);
    trace.info(sLevelIdle, 822, flag, value, self->mode);
    if (propValue(a) || (unsigned char)propByte(b))
        return 0;
    return 1;
}

extern const CHBTraceInfo traceLevelPreset __asm__("d_09cfedd8");
int isLevelLightOn(SLevelLight *self) __asm__("FUN_0886cc10");
int setLevelPreset(int target, int v) __asm__("FUN_0886cac8");
void applyLevelPreset(SLevelLight *self, const int &v) __asm__("FUN_0886cef8");

void applyLevelPreset(SLevelLight *self, const int &v)
{
    CHBTrace trace(&traceLevelPreset);
    if (isLevelLightReady(self) == 1 && isLevelLightOn(self) && !isLevelIdle(self)) {
        int preset = 0;
        switch (v) {
        case 1:
            preset = 1;
            break;
        case 2:
            preset = 2;
            break;
        case 3:
            preset = 3;
            break;
        }
        setLevelPreset(resolveLevelLight(self->handle), preset);
        commitLevelLight(resolveLevelLight(self->handle), 0);
    }
}

extern const CHBTraceInfo traceLevelBusy __asm__("d_09cfee68");
extern const char sLevelBusy[] __asm__("s_0967a3fc");
extern int levelBusyState __asm__("d_09a3bb58");
int resolveLevelBusy(int handle) __asm__("FUN_091e44b6");
int isLevelBusyReady(SLevelLight *self) __asm__("FUN_0886ead4");
int isLevelFree(SLevelLight *self) __asm__("FUN_0886eea0");

int isLevelFree(SLevelLight *self)
{
    CHBTrace trace(&traceLevelBusy);
    if (isLevelBusyReady(self)) {
        char *a = (char *)resolveLevelBusy(self->handle);
        char *b = (char *)resolveLevelIdleB(self->handle) + 0x1c0;
        unsigned char flag = propByte(b);
        a += 0x208;
        unsigned char value = propByte(a);
        trace.info(sLevelBusy, 1895, flag, value, levelBusyState);
        if ((propByte(a) & 12) || (propByte(b) & 12))
            return 0;
    }
    return 1;
}

extern const CHBTraceInfo traceLevelSeed __asm__("d_09cfedfc");
extern const char sLevelSeed[] __asm__("s_0967a814");
extern const char sLevelSeedSkip[] __asm__("s_0967a9bc");
extern int levelSeedReady __asm__("d_09a3bb40");
extern int levelSeedDone __asm__("d_09a3bb50");
int setLevelSeedA(char *obj, unsigned char v) __asm__("FUN_0886cb90");
int setLevelSeedB(char *obj, unsigned char v) __asm__("FUN_0886cbd0");
void seedLevel(SLevelLight *self) __asm__("FUN_08870868");

void seedLevel(SLevelLight *self)
{
    CHBTrace trace(&traceLevelSeed);
    char *a = (char *)resolveLevelIdleB(self->handle);
    char *b = (char *)resolveLevelBusy(self->handle);
    if (levelSeedReady && levelBusyState) {
        char *p = b + 0x208;
        if ((unsigned char)propByte(p) && !levelSeedDone) {
            setLevelSeedA(a, propByte(a + 0x1a8));
            setLevelSeedB(a, propByte(p));
            commitLevelLight((int)a, 0);
            levelSeedDone = 1;
            trace.info(sLevelSeed, 2026, (unsigned char)propByte(p));
        }
    } else {
        trace.info(sLevelSeedSkip);
    }
}

struct SDoorLight {
    int pad[6];
    int doorHandle;
    int lightHandle;
    int pad2;
    int active;
};

extern const CHBTraceInfo traceDoorLight __asm__("d_09cfed0c");
extern const char sDoorLight[] __asm__("s_096795b8");
extern const char sDoorLightSent[] __asm__("s_09679608");
extern int doorLightSent __asm__("d_09a3bb50");
int resolveDoor(int handle) __asm__("FUN_091f385e");
int resolveDoorLight(int handle) __asm__("FUN_091e4728");
int setDoorLightByte(int target, unsigned char v) __asm__("FUN_0886cb90");
int setDoorLightOpen(int target, unsigned char v) __asm__("FUN_0886cbd0");
void syncDoorLight(SDoorLight *self) __asm__("FUN_0886e1a0");

void syncDoorLight(SDoorLight *self)
{
    CHBTrace trace(&traceDoorLight);
    if (self->active) {
        int other = 0;
        char *door = (char *)resolveDoor(self->doorHandle);
        int light = resolveDoorLight(self->lightHandle);
        if (!propValue(door + 0x1e4) && (propValue(door + 0x1a8) || propValue(door + 0x1bc)))
            other = 1;
        char *open = door + 0x1e4;
        int isOpen = propValue(open);
        trace.info(sDoorLight, 0x358, isOpen, other);
        if (propValue(open) == 1 || other) {
            if (!doorLightSent) {
                setDoorLightByte(light, propByte((char *)light + 0x1a8));
                setDoorLightOpen(light, propValue(open));
                commitLevelLight(light, 0);
                doorLightSent = 1;
                trace.info(sDoorLightSent, 0x360, propValue(open));
            }
        }
    }
}
