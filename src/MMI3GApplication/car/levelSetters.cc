/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10SCdefErrorD1Ev=0x0807d524 */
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

struct SAmbientSub {
    int pad[6];
    int mode;
};

struct SAmbientListener {
    struct VT {
        void *pad[4];
        void (*update)(SAmbientListener *self, SAmbientSub *sub);
        void *pad2[13];
        void (*setOn)(SAmbientListener *self, const int *on);
        void *pad3[17];
        void (*setLevel)(SAmbientListener *self, const int *level);
        void (*ackSvc)(SAmbientListener *self, const int *state);
    } *vt;
    char pad[108 - 4];
    SAmbientSub sub;
};

struct SAmbientOwner {
    struct VT {
        void *pad[15];
        void (*ackSvc)(SAmbientOwner *self, const int *a, const int *b);
        void *pad2[4];
        void (*refresh)(SAmbientOwner *self);
    } *vt;
    int pad[3];
    SAmbientListener *listener;
    int pad2;
    int handle;
    int ready;
    unsigned char dark;
    char pad3[8];
    unsigned char flags;
};

extern const CHBTraceInfo traceAmbientSync __asm__("d_09cfecd0");
extern const char sAmbientSync[] __asm__("s_09678794");
extern const char sAmbientOn[] __asm__("s_096787d4");
extern const char sAmbientOff[] __asm__("s_0967881c");
extern const char sAmbientLevel[] __asm__("s_0967886c");
extern int ambientState __asm__("d_09a3bb60");
int resolveAmbientSync(int handle) __asm__("FUN_091e4506");
void syncAmbient(SAmbientOwner *self) __asm__("FUN_0886c298");

void syncAmbient(SAmbientOwner *self)
{
    CHBTrace trace(&traceAmbientSync);
    trace.info(sAmbientSync);
    char *obj = (char *)resolveAmbientSync(self->handle);
    if (!self->ready)
        return;
    SAmbientSub &sub = self->listener->sub;
    sub.mode = self->dark == 0 ? 2 : 1;
    self->listener->vt->update(self->listener, &sub);
    char *p = obj + 0x2c8;
    if (propByte(p) == 1) {
        ambientState = 1;
        self->listener->vt->setOn(self->listener, &ambientState);
        self->vt->refresh(self);
        trace.info(sAmbientOn);
    } else {
        int v = propByte(p);
        if (!v) {
            trace.info(sAmbientOff);
            self->listener->vt->setLevel(self->listener, &ambientState);
            ambientState = v;
            self->listener->vt->setOn(self->listener, &ambientState);
            self->vt->refresh(self);
            self->flags &= ~4;
        } else if (trace.isEnabled(64)) {
            trace.debug(sAmbientLevel, propByte(p));
        }
    }
}

struct SLevelLink {
    int pad[5];
    int enabled;
    int handle;
    int handle2;
    int connected;
    int ready;
    int active;
    SLevelLight *peer;
};

extern const CHBTraceInfo traceLevelLink __asm__("d_09cfef7c");
extern const char sLevelLink[] __asm__("s_0967a478");
void traceKombiSwitch(char *self, int set, const char *where, int value) __asm__("FUN_08872378");
int resolveLevelLink(int handle) __asm__("FUN_091e44ca");
int setLevelLinkMode(int target, int mode) __asm__("FUN_0886e9ac");
void applyLevelLink(SLevelLink *self, const int &v) __asm__("FUN_0886ef64");

void applyLevelLink(SLevelLink *self, const int &v)
{
    CHBTrace trace(&traceLevelLink);
    traceKombiSwitch((char *)self, 0, sLevelLink, self->connected);
    if (self->enabled && self->ready &&
        (!isLevelLightOn(self->peer) || (isLevelLightOn(self->peer) && isLevelIdle(self->peer))) &&
        (!isLevelBusyReady((SLevelLight *)self) || isLevelFree((SLevelLight *)self))) {
        char *obj = (char *)resolveLevelIdleB(self->handle);
        int level = 0;
        if (v != 0) {
            if (v >= 0) {
                if (v <= 3)
                    level = 1;
            }
        }
        setLevelSeedB(obj, propByte(obj + 0x1c0));
        setLevelSeedA(obj, level);
        commitLevelLight((int)obj, 0);
    } else if (self->enabled == 1 && self->connected == 1) {
        int mode = 0;
        switch (v) {
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 2;
            break;
        case 3:
            mode = 3;
            break;
        }
        setLevelLinkMode(resolveLevelLink(self->handle), mode);
        commitTarget(resolveLevelLink(self->handle), 0, 8);
    }
}

struct SLevelPushSub {
    int a;
    int b;
    int c;
    int mode;
    int d;
};

struct SLevelPushListener {
    struct VT {
        void *pad[4];
        void (*update)(SLevelPushListener *self, SLevelPushSub *sub);
        void (*setStatus)(SLevelPushListener *self, const int &status);
    } *vt;
    char pad[108 - 4];
    SLevelPushSub sub;
};

struct SLevelPush {
    int pad[4];
    SLevelPushListener *listener;
    int enabled;
    int handle;
    int handle2;
    int connected;
    int ready;
    int active;
    SLevelLight *peer;
    char pad2;
    unsigned char dark;
};

extern const CHBTraceInfo traceLevelPush __asm__("d_09cfeeb0");
extern const char sLevelPush[] __asm__("s_0967aa1c");
extern const char sLevelPushStatus[] __asm__("s_0967aaa8");
extern int levelPushBlocked __asm__("d_09a3bb54");
void pushLevel(SLevelPush *self, int v) __asm__("FUN_08870958");

void pushLevel(SLevelPush *self, int v)
{
    CHBTrace trace(&traceLevelPush);
    char *obj = (char *)resolveLevelIdleB(self->handle);
    trace.info(sLevelPush, v, (unsigned char)propByte(obj + 0x1c0));
    if (v == 0) {
        levelBusyState = 1;
        if (self->enabled && self->ready &&
            (!isLevelLightOn(self->peer) || (isLevelLightOn(self->peer) && isLevelIdle(self->peer))) &&
            (!isLevelBusyReady((SLevelLight *)self) || isLevelFree((SLevelLight *)self))) {
            int status = v;
            int busy = isLevelBusyReady((SLevelLight *)self);
            SLevelPushSub &sub = self->listener->sub;
            if (!busy && !isLevelLightOn(self->peer)) {
                sub.a = 0;
                sub.d = 0;
                sub.c = 0;
                sub.b = 0;
            }
            sub.mode = self->dark == 0 ? 2 : 1;
            self->listener->vt->update(self->listener, &sub);
            if ((unsigned char)propByte(obj + 0x1a8))
                status = 2;
            trace.info(sLevelPushStatus, status);
            self->listener->vt->setStatus(self->listener, status);
            levelPushBlocked = 0;
        } else if (!self->ready) {
            levelPushBlocked = 1;
        }
        if (isLevelLightOn(self->peer))
            syncDoorLight((SDoorLight *)self->peer);
        else
            seedLevel((SLevelLight *)self);
    }
}

extern const CHBTraceInfo traceLevelRestore __asm__("d_09cfed24");
extern const char sLevelRestore[] __asm__("s_0967909c");
extern const char sLevelRestoreClamp1[] __asm__("s_096790bc");
extern const char sLevelRestoreClamp4[] __asm__("s_09679108");
extern const char sLevelRestoreClamp3[] __asm__("s_09679150");
extern const char sLevelRestoreClamp2[] __asm__("s_09679198");
int restoreLevels(SLevelLight *self) __asm__("FUN_0886cd78");

int restoreLevels(SLevelLight *self)
{
    CHBTrace trace(&traceLevelRestore);
    traceKombiSwitch((char *)self, 1, sLevelRestore, self->connected);
    if (self->enabled == 1 && self->connected == 1) {
        char *obj = (char *)resolveLevelLight(self->handle);
        if ((unsigned char)propByte(obj + 0x1a8) > 9) {
            setLevelLight((int)obj, 9);
            trace.warning(sLevelRestoreClamp1);
        } else {
            setLevelLight((int)obj, propByte(obj + 0x1a8));
        }
        if ((unsigned char)propByte(obj + 0x1d8) > 9) {
            setLevelLight4((int)obj, 9);
            trace.warning(sLevelRestoreClamp4);
        } else {
            setLevelLight4((int)obj, propByte(obj + 0x1d8));
        }
        if ((unsigned char)propByte(obj + 0x1f0) > 9) {
            setLevelLight3((int)obj, 9);
            trace.warning(sLevelRestoreClamp3);
        } else {
            setLevelLight3((int)obj, propByte(obj + 0x1f0));
        }
        if ((unsigned char)propByte(obj + 0x1c0) > 9) {
            setLevelLight2((int)obj, 9);
            trace.warning(sLevelRestoreClamp2);
        } else {
            setLevelLight2((int)obj, propByte(obj + 0x1c0));
        }
        setLevelPreset((int)obj, propByte(obj + 0x208));
        return 1;
    }
    return 0;
}

class CChimeSink {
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
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void setChime(const int &mode);
};

struct SChimeOwner {
    int pad[4];
    CChimeSink *sink;
    int enabled;
    int handle;
    int pad2[3];
    int active;
    int pad3[2];
    int mode;
};

extern const CHBTraceInfo traceChime __asm__("d_09cfee50");
extern const char sChime[] __asm__("s_0967a8cc");
extern int chimeRaw __asm__("d_09a3bb48");
extern int chimeSeen __asm__("d_09a3bb44");
extern int chimeMode __asm__("d_09a3bb68");
int isChimeReady(SChimeOwner *self) __asm__("FUN_0886ead4");
int isChimeFree(SChimeOwner *self) __asm__("FUN_0886eea0");
int askChime(SChimeOwner *self, const int &v) __asm__("FUN_0887038c");
void sendChime(SChimeOwner *self, const unsigned char &v) __asm__("FUN_0886f10c");
void syncChime(SChimeOwner *self) __asm__("FUN_088703b0");

void syncChime(SChimeOwner *self)
{
    CHBTrace trace(&traceChime);
    char *obj = (char *)resolveLevelBusy(self->handle);
    if (!self->sink)
        return;
    if (!isChimeReady(self) || isChimeFree(self))
        return;
    if ((unsigned)(self->mode - 4) <= 1)
        return;
    if (propByte(obj + 952) != chimeRaw) {
        if (propByte(obj + 952) == 3) {
            if (askChime(self, 1))
                sendChime(self, 4);
        }
        chimeRaw = propByte(obj + 952);
    }
    if (chimeSeen == chimeMode)
        return;
    chimeSeen = chimeMode;
    switch (propByte(obj + 952)) {
    case 1:
        chimeMode = 1;
        break;
    case 2:
        chimeMode = 2;
        break;
    case 3:
        chimeMode = 3;
        break;
    default:
        chimeMode = 0;
        break;
    }
    trace.info(sChime, 1998, chimeMode);
    if (chimeMode && self->active)
        self->sink->setChime(chimeMode);
}

struct SParkCfgSub {
    int w[6];
};

class SParkAidSink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void setParkingMode(const int &mode);
    virtual void setFront(unsigned char v);
    virtual void setRear(unsigned char v);
    virtual void setVolumeFront(unsigned char v);
    virtual void setVolumeRear(unsigned char v);
    virtual void setTone(int v);

    char pad[0x6c - 4];
    SParkCfgSub cfg;
    char pad1[0x8c - 0x84];
    int front;
    int rear;
    int volumeFront;
    int volumeRear;
    int frontTone;
    char pad2[0xc4 - 0xa0];
    int rearTone;
};

struct SParkAidOwner {
    int pad[4];
    SParkAidSink *sink;
    int pad2;
    int handle;
    int pad3;
    int received;
};

extern const CHBTraceInfo traceParkAid __asm__("d_09cfed60");
extern const char sParkAidMode[] __asm__("s_096794b0");
extern const char sParkAidDebug[] __asm__("s_09679524");
int isParkAidOn(SParkAidOwner *self) __asm__("FUN_0886cc10");
int isParkAidIdle(SParkAidOwner *self) __asm__("FUN_0886ccb8");
int restoreParkAid(SParkAidOwner *self) __asm__("FUN_0886cd78");
const char *frontToneName(int v) __asm__("FUN_0887220c");
const char *rearToneName(int v) __asm__("FUN_088721b4");
void processStatusEinParkHilfe(SParkAidOwner *self, int error) __asm__("FUN_0886d478");

void processStatusEinParkHilfe(SParkAidOwner *self, int error)
{
    CHBTrace trace(&traceParkAid);
    if (error == 0) {
        self->received = 1;
        if (self->sink) {
            char *obj = (char *)resolveLevelLight(self->handle);
            unsigned char front = propByte(obj + 0x1c0);
            self->sink->setFront(front);
            unsigned char rear = propByte(obj + 0x1a8);
            self->sink->setRear(rear);
            unsigned char volumeFront = propByte(obj + 0x1f0);
            self->sink->setVolumeFront(volumeFront);
            unsigned char volumeRear = propByte(obj + 0x1d8);
            self->sink->setVolumeRear(volumeRear);
            if (isParkAidOn(self) && !isParkAidIdle(self)) {
                int mode = 0;
                switch (propByte(obj + 0x208)) {
                case 1:
                    mode = 1;
                    break;
                case 2:
                    mode = 2;
                    break;
                case 3:
                    mode = 3;
                    break;
                }
                int tone = propValue(obj + 0x220);
                self->sink->setTone(tone);
                trace.info(sParkAidMode, mode);
                if (mode == 3) {
                    restoreParkAid(self);
                    setLevelPreset(resolveLevelLight(self->handle), 2);
                    commitLevelLight(resolveLevelLight(self->handle), 0);
                }
                self->sink->setParkingMode(mode);
            }
            if (trace.isEnabled(64)) {
                const int &a = self->sink->front;
                const int &b = self->sink->rear;
                const int &c = self->sink->volumeFront;
                const int &d = self->sink->volumeRear;
                const int &t = self->sink->frontTone;
                const char *ft = frontToneName(t);
                const char *rt = rearToneName(self->sink->rearTone);
                trace.debug(sParkAidDebug, a, b, c, d, ft, rt);
            }
        }
    }
}

class SSoundInfoBase {
public:
    virtual void b0();
    char pad[16];
};

class SBlowerSink {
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
    virtual void setBlowerActive(int on);
    virtual void setApsActive(int on);
};

struct SSoundInfoLink {
    int pad[5];
    int handle;
    int pad2[5];
    int received;
};

struct SSoundInfoOwner : SSoundInfoBase, SBlowerSink {
    char pad[0x1fc - 24];
    SSoundInfoLink link;
};

extern const CHBTraceInfo traceSoundInfo __asm__("d_09cff090");
extern const char sSoundInfoValid[] __asm__("s_0967c854");
extern const char sMotorRevOn[] __asm__("s_0967c88c");
extern const char sMotorRevOff[] __asm__("s_0967c8ac");
extern const char sMotorRevDebug[] __asm__("s_0967c8d0");
extern const char sApsActive[] __asm__("s_0967c910");
extern const char sApsInactive[] __asm__("s_0967c928");
extern unsigned short lastMotorRev __asm__("d_09a3bb74");
extern unsigned short motorRevActive __asm__("d_09a3bb76");
char *resolveSoundInfo(int handle) __asm__("FUN_091f7a3a");
int propWord(const void *element) __asm__("FUN_0809d2a8");
void processStatusSoundInfo(SSoundInfoOwner *self, int error) __asm__("FUN_08872d24");

void processStatusSoundInfo(SSoundInfoOwner *self, int error)
{
    CHBTrace trace(&traceSoundInfo);
    if (error == 0) {
        trace.info(sSoundInfoValid);
        self->link.received = 1;
        if ((unsigned short)propWord(resolveSoundInfo(self->link.handle) + 0x1c0) != lastMotorRev) {
            unsigned short rev = propWord(resolveSoundInfo(self->link.handle) + 0x1c0);
            if (rev) {
                motorRevActive = 1;
                self->setBlowerActive(1);
                if (trace.isEnabled(64))
                    trace.debug(sMotorRevOn, (unsigned short)propWord(resolveSoundInfo(self->link.handle) + 0x1c0));
            } else {
                motorRevActive = rev;
                self->setBlowerActive(0);
                if (trace.isEnabled(64))
                    trace.debug(sMotorRevOff, (unsigned short)propWord(resolveSoundInfo(self->link.handle) + 0x1c0));
            }
            lastMotorRev = propWord(resolveSoundInfo(self->link.handle) + 0x1c0);
        }
        if (trace.isEnabled(64)) {
            int rev = (unsigned short)propWord(resolveSoundInfo(self->link.handle) + 0x1c0);
            unsigned char blower = propByte(resolveSoundInfo(self->link.handle) + 0x1a8);
            int back = propByte(resolveSoundInfo(self->link.handle) + 0x1f0);
            int front = propByte(resolveSoundInfo(self->link.handle) + 0x1d8);
            trace.debug(sMotorRevDebug, rev, blower, back, front);
        }
        if (propByte(resolveSoundInfo(self->link.handle) + 0x1d8) == 2
            || propByte(resolveSoundInfo(self->link.handle) + 0x1f0) == 2) {
            trace.info(sApsActive);
            self->setApsActive(1);
        } else {
            trace.info(sApsInactive);
            self->setApsActive(0);
        }
    }
}

struct SRvcListener {
    struct VT {
        void *pad[13];
        void (*setDistance)(SRvcListener *self, int v);
        void *pad1[3];
        void (*setRvc)(SRvcListener *self, const int &state);
        void *pad2[16];
        void (*setRvcOff)(SRvcListener *self, const int &state);
        void (*setRvcPopup)(SRvcListener *self, const int &state);
    } *vt;
    char pad[108 - 4];
    SLevelPushSub sub;
};

struct SRvcOwner {
    int pad[4];
    SRvcListener *listener;
    int enabled;
    int handle;
    int handle2;
    int connected;
    int ready;
    int active;
    SLevelLight *peer;
    char pad2;
    unsigned char dark;
    char pad3[2];
    int popup;
};

extern const CHBTraceInfo traceRvc __asm__("d_09cfee74");
extern const char sRvcBap[] __asm__("s_0967ab10");
extern const char sRvcStandalone[] __asm__("s_0967ab68");
extern const char sRvcWait[] __asm__("s_0967abc8");
extern const char sRvcOff[] __asm__("s_0967ac24");
extern const char sRvcInvalid[] __asm__("s_0967ac64");
extern unsigned char rvcFlags __asm__("d_09a3bb5c");
extern int rvcState __asm__("d_09a3bb68");
int resolveRvc(int handle) __asm__("FUN_091e44de");
int isRvcReady(SRvcOwner *self) __asm__("FUN_0886ead4");
int isRvcFree(SRvcOwner *self) __asm__("FUN_0886eea0");
void syncRvcDim(SRvcOwner *self) __asm__("FUN_0886f854");
void playRvcChime(SRvcOwner *self, const unsigned char &v) __asm__("FUN_0886f54c");
void notifyRvc(SRvcListener *listener, int id) __asm__("FUN_0915d290");
void handleRvcRequestForBapOps(SRvcOwner *self) __asm__("FUN_08870acc");

void handleRvcRequestForBapOps(SRvcOwner *self)
{
    CHBTrace trace(&traceRvc);
    trace.info(sRvcBap);
    char *obj = (char *)resolveRvc(self->handle);
    if (!self->ready)
        return;
    if (propByte(obj + 0x2c8) == 1) {
        rvcFlags |= 1;
        if (((rvcFlags >> 1) & 1) || !isRvcReady(self) || isRvcFree(self)) {
            if ((rvcFlags >> 1) & 1) {
                if (rvcState == 0) {
                    rvcState = 2;
                    self->listener->vt->setRvc(self->listener, rvcState);
                    syncRvcDim(self);
                }
            } else {
                trace.info(sRvcStandalone);
                SLevelPushSub &sub = self->listener->sub;
                pushLevel((SLevelPush *)self, 0);
                if (!isRvcReady(self)) {
                    sub.a = 0;
                    sub.d = 0;
                    sub.c = 0;
                    sub.b = 0;
                }
                sub.mode = self->dark == 0 ? 2 : 1;
                notifyRvc(self->listener, 0xc0000000);
                if ((unsigned char)propByte((char *)resolveLevelIdleB(self->handle) + 0x1a8)) {
                    rvcState = 2;
                    self->listener->vt->setRvc(self->listener, rvcState);
                    syncRvcDim(self);
                } else if (!isRvcReady(self) || isRvcFree(self)) {
                    unsigned char v = 4;
                    playRvcChime(self, v);
                }
            }
        } else {
            trace.info(sRvcWait);
        }
    } else {
        int v = propByte(obj + 0x2c8);
        if (v == 0) {
            if (!isRvcReady(self) || isRvcFree(self)) {
                trace.info(sRvcOff);
                self->listener->vt->setRvcOff(self->listener, rvcState);
                rvcState = v;
                self->listener->vt->setRvc(self->listener, rvcState);
                syncRvcDim(self);
                self->active = v;
            }
            rvcFlags &= ~1;
        } else if (trace.isEnabled(64)) {
            trace.debug(sRvcInvalid, propByte(obj + 0x2c8));
        }
    }
}

class SCdefError {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int read(void *buf, int len);
    ~SCdefError();
    int pad[3];
    int kind;
    int pad2;
};

extern const CHBTraceInfo traceSideViewCamera __asm__("d_09cfecdc");
extern const char sSvcRecord[] __asm__("s_096788a0");
extern const char sSvcNotNormal[] __asm__("s_096788d8");
extern const char sSvcAsgResponse[] __asm__("s_09678924");
extern const char sSvcAck[] __asm__("s_09678994");
extern const char sSvcNotBuilt[] __asm__("s_09678a20");
extern const char sSvcInvalid[] __asm__("s_09678a6c");
extern const char sSvcData[] __asm__("s_09678ac4");
extern const char sSvcError[] __asm__("s_09678b04");
SCdefError cdefError(void *obj) __asm__("FUN_08409f6c");
unsigned char lookupSvcCode(SAmbientOwner *self, unsigned char *out, unsigned char v) __asm__("FUN_0886c0b8");
void prepareSvc(SAmbientOwner *self, int pos) __asm__("FUN_0886be7c");
int isSvcNormal(SAmbientOwner *self, int pos) __asm__("FUN_0886bed4");
void processStatusSideViewCamera(SAmbientOwner *self, int pos, int error) __asm__("FUN_0886c3d8");

static inline int isSvcPos(int pos, int which)
{
    return pos == -1 || pos == which;
}

void processStatusSideViewCamera(SAmbientOwner *self, int pos, int error)
{
    CHBTrace trace(&traceSideViewCamera);
    if (error == 0) {
        char *obj = (char *)resolveAmbientSync(self->handle);
        trace.info(sSvcRecord, pos);
        self->ready = 1;
        unsigned char code = propByte(obj + 0x1f0);
        lookupSvcCode(self, &self->dark, code);
        if (self->listener) {
            prepareSvc(self, pos);
            int normal = isSvcNormal(self, pos);
            if (!normal) {
                trace.info(sSvcNotNormal);
                int a = normal;
                int b = normal;
                self->vt->ackSvc(self, &a, &b);
                return;
            }
            if (isSvcPos(pos, 9) || pos == 10) {
                trace.info(sSvcAsgResponse, propByte(obj + 0x2b0), propByte(obj + 0x2c8));
                if (propByte(obj + 0x2b0) == 1 && propByte(obj + 0x2c8) == 1) {
                    if (trace.isEnabled(64))
                        trace.debug(sSvcAck, propByte(obj + 0x2b0), propByte(obj + 0x2c8));
                    if (ambientState)
                        self->listener->vt->ackSvc(self->listener, &ambientState);
                }
            }
            if (isSvcPos(pos, 10))
                syncAmbient(self);
        }
    } else {
        SCdefError err = cdefError((void *)resolveAmbientSync(self->handle));
        SCdefError *e = &err;
        unsigned char buf[2] = {0, 0};
        if (e->kind == 2) {
            e->read(buf, 2);
            if (!buf[1]) {
                if (!ambientState) {
                    self->listener->vt->setOn(self->listener, &ambientState);
                    self->vt->refresh(self);
                }
                trace.warning(sSvcNotBuilt);
            } else {
                trace.warning(sSvcInvalid);
                self->ready = 1;
            }
            trace.info(sSvcData, buf[0], buf[1]);
        } else {
            trace.warning(sSvcError, pos);
        }
    }
}

struct SParkViewOwner {
    int pad[4];
    SRvcListener *listener;
    int pad1;
    int handle;
    int pad2[5];
    int ready;
    int pad3;
    void *peer;
    int valid;
};

extern const CHBTraceInfo traceParkView __asm__("d_09cfed30");
extern const char sParkViewCancel[] __asm__("s_096797b8");
extern const char sParkViewOps[] __asm__("s_09679814");
extern const char sParkViewWait[] __asm__("s_09679874");
extern const char sParkViewRvc[] __asm__("s_096798c8");
extern const char sParkViewError[] __asm__("s_09679928");
extern const char sParkViewNoData[] __asm__("s_09679964");
extern const char sParkViewData[] __asm__("s_096799bc");
extern const char sParkViewInvalid[] __asm__("s_09679a00");
char *resolveParkView(int handle) __asm__("FUN_091f389a");
int isParkViewIdle(SParkViewOwner *self) __asm__("FUN_0886ccb8");
void syncParkViewDim(void *peer) __asm__("FUN_0886f854");
int isParkViewPending(void *peer) __asm__("FUN_08870198");
int setParkViewRvc(void *peer, int on) __asm__("FUN_0886fb1c");
void processStatusEinParkHilfeDarstellung(SParkViewOwner *self, int error) __asm__("FUN_0886db40");

void processStatusEinParkHilfeDarstellung(SParkViewOwner *self, int error)
{
    CHBTrace trace(&traceParkView);
    if (error == 0) {
        self->ready = 1;
        self->valid = 1;
        if (self->listener) {
            char *obj = resolveParkView(self->handle);
            rvcFlags |= 2;
            switch (propByte(obj + 0x1a8)) {
            case 0:
                if (!isParkViewIdle(self)) {
                    if (rvcState) {
                        trace.info(sParkViewCancel);
                        self->listener->vt->setRvcOff(self->listener, rvcState);
                    }
                    self->listener->vt->setRvc(self->listener, 0);
                    syncParkViewDim(self->peer);
                    rvcState = 0;
                    rvcFlags &= ~2;
                    break;
                }
            case 1:
                rvcFlags |= 2;
                if ((rvcFlags & 1) || !isParkViewPending(self->peer)) {
                    trace.info(sParkViewOps);
                    self->listener->vt->setRvc(self->listener, 1);
                    syncParkViewDim(self->peer);
                    rvcState = 1;
                    if (!isParkViewPending(self->peer))
                        self->listener->vt->setRvcPopup(self->listener, rvcState);
                } else {
                    trace.info(sParkViewWait);
                }
                break;
            case 2:
                rvcFlags |= 2;
                if ((rvcFlags & 1) || !isParkViewPending(self->peer)) {
                    if (propByte(obj + 0x1c0) != 3) {
                        rvcState = 2;
                        trace.info(sParkViewRvc);
                        self->listener->vt->setRvc(self->listener, 2);
                        syncParkViewDim(self->peer);
                        setParkViewRvc(self->peer, 1);
                    }
                } else {
                    trace.info(sParkViewWait);
                }
                break;
            default:
                trace.info(sParkViewError);
                break;
            }
            int distance = propValue(obj + 0x1d8);
            self->listener->vt->setDistance(self->listener, distance);
        }
    } else {
        SCdefError err = cdefError((void *)resolveParkView(self->handle));
        SCdefError *e = &err;
        unsigned char buf[2] = {0, 0};
        if (e->kind == 2) {
            e->read(buf, 2);
            if (buf[1] == 1) {
                self->ready = 1;
                self->valid = 1;
                trace.info(sParkViewNoData);
            }
            trace.info(sParkViewData, buf[0], buf[1]);
        } else {
            trace.info(sParkViewInvalid);
        }
    }
}

extern const CHBTraceInfo traceRearview __asm__("d_09cfeebc");
extern const char sRearviewRecord[] __asm__("s_0967ae70");
extern const char sRearviewNotNormal[] __asm__("s_0967aea4");
extern const char sRearviewAsgResponse[] __asm__("s_0967aee8");
extern const char sRearviewPopup[] __asm__("s_0967af48");
extern const char sRearviewAck[] __asm__("s_0967af74");
extern const char sRearviewNotBuilt[] __asm__("s_0967afec");
extern const char sRearviewInvalid[] __asm__("s_0967b034");
extern const char sRearviewData[] __asm__("s_0967b088");
extern const char sRearviewError[] __asm__("s_0967b0c0");
unsigned char lookupRvcCode(SRvcOwner *self, unsigned char *out, unsigned char v) __asm__("FUN_0886fae4");
void prepareRvc(SRvcOwner *self, int pos) __asm__("FUN_0886f908");
int isRvcNormal(SRvcOwner *self, int pos) __asm__("FUN_0886fa30");
int isRvcPopupPending(SRvcOwner *self) __asm__("FUN_0886f194");
void showRvcPopup(SRvcOwner *self, const unsigned char &v) __asm__("FUN_0886f24c");
void handleRvcRequestForCdefOps(SRvcOwner *self) __asm__("FUN_08870cf0");
void processStatusRearview(SRvcOwner *self, int pos, int error) __asm__("FUN_08870fa4");

extern const CHBTraceInfo traceRvcCdef __asm__("d_09cfee80");
extern const char sRvcCdef[] __asm__("s_0967ac94");
extern const char sRvcCdefVisOn[] __asm__("s_0967acec");
extern const char sRvcCdefStandalone[] __asm__("s_0967ad38");
extern const char sRvcCdefWait[] __asm__("s_0967ada0");
extern const char sRvcCdefOff[] __asm__("s_0967adfc");
extern const char sRvcCdefInvalid[] __asm__("s_0967ae40");
int isRvcPeerReady(SLevelLight *peer) __asm__("FUN_0886e188");
int setRvcMode(SRvcOwner *self, int on) __asm__("FUN_0886fb1c");

static inline int isRvcPeerFree(SRvcOwner *self)
{
    return !isLevelLightOn(self->peer) || (isLevelLightOn(self->peer) && isLevelIdle(self->peer));
}

void handleRvcRequestForCdefOps(SRvcOwner *self)
{
    CHBTrace trace(&traceRvcCdef);
    trace.info(sRvcCdef);
    char *obj = (char *)resolveRvc(self->handle);
    if (!self->ready)
        return;
    if (propByte(obj + 0x2c8) == 1) {
        int state = 2;
        char *park = resolveParkView(self->handle2);
        rvcFlags |= 1;
        if (((rvcFlags >> 1) & 1) || isRvcPeerFree(self)) {
            if ((rvcFlags >> 1) & 1) {
                trace.info(sRvcCdefVisOn);
                switch (propByte(park + 0x1a8)) {
                case 0:
                    rvcFlags &= ~2;
                    state = 0;
                    break;
                case 2:
                    state = 2;
                    break;
                case 1:
                    state = 1;
                    break;
                }
                rvcState = state;
                self->listener->vt->setRvc(self->listener, rvcState);
                syncRvcDim(self);
                setRvcMode(self, 1);
            } else {
                trace.info(sRvcCdefStandalone);
                SLevelPushSub &sub = self->listener->sub;
                pushLevel((SLevelPush *)self, 0);
                if (!isRvcPeerReady(self->peer)) {
                    sub.a = 0;
                    sub.d = 0;
                    sub.c = 0;
                    sub.b = 0;
                }
                sub.mode = self->dark == 0 ? 2 : 1;
                notifyRvc(self->listener, 0xc0000000);
                if ((unsigned char)propByte((char *)resolveLevelIdleB(self->handle) + 0x1a8)) {
                    rvcState = 2;
                    self->listener->vt->setRvc(self->listener, rvcState);
                    syncRvcDim(self);
                } else if (isRvcPeerFree(self)) {
                    playRvcChime(self, 3);
                }
            }
        } else {
            trace.info(sRvcCdefWait);
        }
    } else {
        int v = propByte(obj + 0x2c8);
        if (v == 0) {
            if (isRvcPeerFree(self)) {
                trace.info(sRvcCdefOff);
                self->listener->vt->setRvcOff(self->listener, rvcState);
                rvcState = v;
                self->listener->vt->setRvc(self->listener, rvcState);
                syncRvcDim(self);
                self->active = v;
            }
            rvcFlags &= ~1;
        } else if (trace.isEnabled(64)) {
            trace.debug(sRvcCdefInvalid, propByte(obj + 0x2c8));
        }
    }
}

void processStatusRearview(SRvcOwner *self, int pos, int error)
{
    CHBTrace trace(&traceRearview);
    if (error == 0) {
        char *obj = (char *)resolveRvc(self->handle);
        trace.info(sRearviewRecord, pos);
        self->ready = 1;
        unsigned char code = propByte(obj + 0x1f0);
        lookupRvcCode(self, &self->dark, code);
        if (self->listener) {
            prepareRvc(self, pos);
            if (!isRvcNormal(self, pos)) {
                trace.info(sRearviewNotNormal);
                return;
            }
            if (levelPushBlocked)
                pushLevel((SLevelPush *)self, 0);
            if (isSvcPos(pos, 9) || pos == 10) {
                if (trace.isEnabled(64))
                    trace.debug(sRearviewAsgResponse, propByte(obj + 0x2b0), propByte(obj + 0x2c8));
                trace.info(sRearviewPopup, self->popup);
                if (isRvcPopupPending(self))
                    showRvcPopup(self, 3);
                if (propByte(obj + 0x2b0) == 1 && propByte(obj + 0x2c8) == 1) {
                    if (trace.isEnabled(64))
                        trace.debug(sRearviewAck, propByte(obj + 0x2b0), propByte(obj + 0x2c8));
                    if (rvcState)
                        self->listener->vt->setRvcPopup(self->listener, rvcState);
                }
            }
            if (isSvcPos(pos, 10)) {
                if (!isLevelLightOn(self->peer))
                    handleRvcRequestForBapOps(self);
                else
                    handleRvcRequestForCdefOps(self);
            }
        }
    } else {
        SCdefError err = cdefError((void *)resolveRvc(self->handle));
        SCdefError *e = &err;
        unsigned char buf[2] = {0, 0};
        if (e->kind == 2) {
            e->read(buf, 2);
            if (!buf[1]) {
                if (!rvcState) {
                    self->listener->vt->setRvc(self->listener, rvcState);
                    syncRvcDim(self);
                }
                trace.warning(sRearviewNotBuilt);
            } else {
                trace.warning(sRearviewInvalid);
            }
            trace.info(sRearviewData, buf[0], buf[1]);
        } else {
            trace.warning(sRearviewError, pos);
        }
    }
}

struct SParkCfgOwner {
    int pad[4];
    SParkAidSink *sink;
    int enabled;
    int doorHandle;
    int lightHandle;
    int m_32;
    int received;
    int pad2[2];
    int m_48;
    int m_52;
    void *peer;
};

extern const CHBTraceInfo traceParkCfg __asm__("d_09cfed54");
extern const char sParkCfgCaps[] __asm__("s_09679554");
extern const char sParkCfgNoRvc[] __asm__("s_09679644");
extern const char sParkCfgDebug[] __asm__("s_096796b8");
extern const char sParkCfgMode[] __asm__("s_09679740");
void notifyParkCfg(SParkAidSink *sink, int id) __asm__("FUN_0915d290");
int isParkCfgIdle(SParkCfgOwner *self) __asm__("FUN_0886ccb8");
int restoreParkCfg(SParkCfgOwner *self) __asm__("FUN_0886cd78");
void processStatusEinParkHilfeConfig(SParkCfgOwner *self, int error) __asm__("FUN_0886d7b8");

void processStatusEinParkHilfeConfig(SParkCfgOwner *self, int error)
{
    CHBTrace trace(&traceParkCfg);
    if (error == 0) {
        self->received = 1;
        if (self->sink) {
            SParkCfgSub &cfg = self->sink->cfg;
            char *door = (char *)resolveDoor(self->doorHandle);
            int light = resolveDoorLight(self->lightHandle);
            unsigned char eeprom = propByte((char *)light + 0x1c0);
            int setup = propValue(door + 0x1e4);
            trace.info(sParkCfgCaps, 0x193, eeprom, setup, self->m_52);
            int other = 0;
            if (!propValue(door + 0x1e4) && (propValue(door + 0x1a8) || propValue(door + 0x1bc)))
                other = 1;
            char *open = door + 0x1e4;
            int isOpen = propValue(open);
            trace.info(sDoorLight, 0x19e, isOpen, other);
            if (propValue(open) == 1 || other) {
                if (!doorLightSent) {
                    if (levelBusyState) {
                        setDoorLightByte(light, propByte((char *)light + 0x1a8));
                        setDoorLightOpen(light, propValue(open));
                        commitLevelLight(light, 0);
                        doorLightSent = 1;
                        trace.info(sDoorLightSent, 0x1a8, propValue(open));
                    } else {
                        trace.info(sParkCfgNoRvc);
                    }
                }
            }
            if (trace.isEnabled(64)) {
                int a = propValue(door + 0x1d0);
                int b = propValue(door + 0x1e4);
                int c = propValue(door + 0x1a8);
                int d = propValue(door + 0x1bc);
                int e = propValue(door + 0x1f8);
                trace.debug(sParkCfgDebug, a, b, c, d, e);
            }
            if (propValue(door + 0x1a8) || propValue(door + 0x1bc))
                cfg.w[5] = 2;
            else
                cfg.w[5] = 0;
            cfg.w[4] = propValue(door + 0x1d0) ? 2 : 0;
            cfg.w[2] = propValue(door + 0x1e4) ? 2 : 0;
            cfg.w[0] = propValue(door + 0x1a8) ? 2 : 0;
            cfg.w[1] = propValue(door + 0x1bc) ? 2 : 0;
            if (!isParkViewPending(self->peer))
                cfg.w[3] = propValue(door + 0x1f8) ? 2 : 0;
            else
                cfg.w[3] = 2;
            if (cfg.w[2] != 2 && self->m_48 == 1)
                self->m_48 = 0;
            notifyParkCfg(self->sink, 0xc0000000);
            if (!isParkCfgIdle(self) && self->m_32) {
                char *park = (char *)resolveLevelLight(self->doorHandle);
                int mode = 0;
                switch (propByte(park + 0x208)) {
                case 1:
                    mode = 1;
                    break;
                case 2:
                    mode = 2;
                    break;
                case 3:
                    mode = 3;
                    break;
                }
                if (mode == 3) {
                    restoreParkCfg(self);
                    setLevelPreset(resolveLevelLight(self->doorHandle), 2);
                    commitLevelLight(resolveLevelLight(self->doorHandle), 0);
                }
                self->sink->setParkingMode(mode);
                int tone = propValue(park + 0x220);
                self->sink->setTone(tone);
                trace.info(sParkCfgMode, mode);
            }
        }
    }
}
