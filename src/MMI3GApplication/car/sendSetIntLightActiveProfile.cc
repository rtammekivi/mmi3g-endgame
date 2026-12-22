/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSetProfile __asm__("d_09cfeafc");
extern const char sSetProfile[] __asm__("s_09676bb8");

struct SLightSender {
    int f[11];
    int saved;
};

void traceLightSwitch(SLightSender *self, int set, const char *where, int value) __asm__("FUN_0886ae7c");
int resolveLight(int handle) __asm__("FUN_091e447a");
void setMaskBit(SLightSender *self, unsigned n) __asm__("FUN_08869284");
int hasSaved(SLightSender *self) __asm__("FUN_088692b0");
int copySaved(int target, int *saved) __asm__("FUN_08868944");
void clearSaved(SLightSender *self) __asm__("FUN_088692e8");
int setProfile1(int target, int on) __asm__("FUN_0886899c");
int setProfile3(int target, int on) __asm__("FUN_08868a4c");
int setProfile4(int target, int on) __asm__("FUN_08868afc");
int setProfile5(int target, int on) __asm__("FUN_08868bac");
int setProfile6(int target, int on) __asm__("FUN_08868c5c");
int setProfile7(int target, int on) __asm__("FUN_08868d0c");
int commitState3(int target, int a, int b) __asm__("FUN_08c5c738");
void sendSetIntLightActiveProfile(SLightSender *self, const int &profile) __asm__("FUN_08869308");

void sendSetIntLightActiveProfile(SLightSender *self, const int &profile)
{
    CHBTrace trace(&traceSetProfile);
    traceLightSwitch(self, 0, sSetProfile, self->f[7]);
    if (self->f[5] == 1 && self->f[7] == 1) {
        int target = resolveLight(self->f[6]);
        setMaskBit(self, 9);
        setMaskBit(self, 11);
        setMaskBit(self, 13);
        setMaskBit(self, 15);
        setMaskBit(self, 17);
        setMaskBit(self, 19);
        if (hasSaved(self) == 1) {
            copySaved(target, &self->saved);
            clearSaved(self);
        }
        setProfile1(target, 0);
        setProfile3(target, 0);
        setProfile4(target, 0);
        setProfile5(target, 0);
        setProfile6(target, 0);
        setProfile7(target, 0);
        switch (profile) {
        case 1:
            setProfile1(target, 1);
            break;
        case 2:
            setProfile1(target, 1);
            break;
        case 3:
            setProfile3(target, 1);
            break;
        case 4:
            setProfile4(target, 1);
            break;
        case 5:
            setProfile5(target, 1);
            break;
        case 6:
            setProfile6(target, 1);
            break;
        case 7:
            setProfile7(target, 1);
            break;
        }
        commitState3(target, 0, -1);
    }
}
