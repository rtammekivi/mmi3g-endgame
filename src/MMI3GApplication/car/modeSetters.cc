/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SModeOwner {
    int pad[6];
    int handle;
};

struct SIdent {
    char pad[24];
    short vendor;
    short product;
};

extern const CHBTraceInfo traceIdent __asm__("d_09cff0fc");

int resolveTarget(int handle) __asm__("FUN_091e4758");
void setModeA(int target, int on) __asm__("FUN_088770a8");
void setModeB(int target, int on) __asm__("FUN_08877100");
void setModeC(int target, int on) __asm__("FUN_08877158");
void commitTarget(int target, int a, int b) __asm__("FUN_08c5c738");
void applyModeB(SModeOwner *self, const int &mode) __asm__("FUN_08877244");
void applyModeA(SModeOwner *self, const int &mode) __asm__("FUN_0887729c");
void applyModeC(SModeOwner *self, const int &mode) __asm__("FUN_088772f4");
void enableIdent(void *self, int on) __asm__("FUN_088736c8");
void checkIdent(void *self, const SIdent &id) __asm__("FUN_088736f4");

void applyModeB(SModeOwner *self, const int &mode)
{
    if (mode == 1)
        setModeB(resolveTarget(self->handle), 1);
    else
        setModeB(resolveTarget(self->handle), 0);
    commitTarget(resolveTarget(self->handle), 0, 6);
}

void applyModeA(SModeOwner *self, const int &mode)
{
    if (mode == 1)
        setModeA(resolveTarget(self->handle), 1);
    else
        setModeA(resolveTarget(self->handle), 0);
    commitTarget(resolveTarget(self->handle), 0, 4);
}

void applyModeC(SModeOwner *self, const int &mode)
{
    if (mode == 1)
        setModeC(resolveTarget(self->handle), 1);
    else
        setModeC(resolveTarget(self->handle), 0);
    commitTarget(resolveTarget(self->handle), 0, 8);
}

void checkIdent(void *self, const SIdent &id)
{
    CHBTrace trace(&traceIdent);
    if (id.vendor == (short)0xd901 && id.product == 0x0541)
        enableIdent(self, 0);
}
