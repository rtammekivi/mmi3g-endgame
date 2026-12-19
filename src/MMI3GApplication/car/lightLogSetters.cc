/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SLightLog {
    int f[16];
};

extern const CHBTraceInfo traceLightLog1 __asm__("d_09cfef28");
extern const char sLightLog1[] __asm__("s_0967a3dc");
extern const char sLightLog2[] __asm__("s_096793e0");

void logLight(SLightLog *self, int kind, const char *msg, int v) __asm__("FUN_08872378");
int resolveLight1(int handle) __asm__("FUN_091e44f2");
int setLight1(int target, int v) __asm__("FUN_0886ea04");
int commitLight(int target, int a, int b) __asm__("FUN_08c5c738");
void applyLight1(SLightLog *self, const int &v) __asm__("FUN_0886ee08");
int resolveLight2(int handle) __asm__("FUN_091f389a");
int isLightBusy(SLightLog *self) __asm__("FUN_0886ccb8");
int propValue(const void *element) __asm__("FUN_0809e6ec");
int setLight2Value(int target, int v) __asm__("FUN_0886cb50");
int setLight2Mode(int target, int v) __asm__("FUN_0886cb0c");
void commitLight2(int target, int a) __asm__("FUN_08c5ae20");
void applyLight2(SLightLog *self, unsigned int mode) __asm__("FUN_0886d248");
extern const CHBTraceInfo traceLightLog3 __asm__("d_09cfeee0");
extern const char sLightLog3[] __asm__("s_0967a6fc");
extern int lastLightMode __asm__("d_09a3bb64");
int isClampReady(SLightLog *self) __asm__("FUN_0886ead4");
int isChimeAvailable(SLightLog *self) __asm__("FUN_0886eae8");
void startClampChime(SLightLog *self) __asm__("FUN_0886f628");
void startModeChime(SLightLog *self) __asm__("FUN_0886f688");
void applyLight3(SLightLog *self, const int &v) __asm__("FUN_0886f6e8");

static inline int isEither(int v, int a, int b)
{
    return v == a || v == b;
}

void applyLight1(SLightLog *self, const int &v)
{
    CHBTrace trace(&traceLightLog1);
    logLight(self, 0, sLightLog1, self->f[9]);
    if (self->f[5] == 1 && self->f[9] == 1) {
        if (v == 0)
            setLight1(resolveLight1(self->f[6]), 0);
        else
            setLight1(resolveLight1(self->f[6]), 1);
        commitLight(resolveLight1(self->f[6]), 0, 3);
    }
}

void applyLight2(SLightLog *self, unsigned int mode)
{
    logLight(self, 1, sLightLog2, self->f[12]);
    if (self->f[5] == 1 && self->f[12] == 1) {
        int target = resolveLight2(self->f[6]);
        if (!isLightBusy(self)) {
            int value;
            switch (mode) {
            case 0:
                value = 0;
                break;
            case 1:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            case 3:
                value = 2;
                break;
            default:
                return;
            }
            setLight2Value(target, propValue((char *)target + 0x1d8));
            setLight2Mode(target, value);
            commitLight2(target, 0);
        }
    }
}

void applyLight3(SLightLog *self, const int &v)
{
    CHBTrace trace(&traceLightLog3);
    logLight(self, 0, sLightLog3, self->f[8]);
    if (self->f[5] == 1) {
        if (v == 4 || v == 5)
            return;
        if (isEither(v, 1, 3)) {
            if (isClampReady(self))
                startClampChime(self);
        }
        if (v == 2 || v == 3) {
            if (isChimeAvailable(self))
                startModeChime(self);
        }
        if (isChimeAvailable(self) || isClampReady(self)) {
            lastLightMode = v;
            self->f[10] = 2;
        }
    }
}
