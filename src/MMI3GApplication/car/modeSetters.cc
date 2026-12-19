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

struct SStateOwner {
    int pad[13];
    int handle;
};

extern const CHBTraceInfo traceIdent __asm__("d_09cff0fc");
extern int stateReady __asm__("d_09a3bab4");

int resolveTarget(int handle) __asm__("FUN_091e4758");
void setModeA(int target, int on) __asm__("FUN_088770a8");
void setModeB(int target, int on) __asm__("FUN_08877100");
void setModeC(int target, int on) __asm__("FUN_08877158");
void commitTarget(int target, int a, int b) __asm__("FUN_08c5c738");
void applyModeB(SModeOwner *self, const int &mode) __asm__("FUN_08877244");
void applyModeA(SModeOwner *self, const int &mode) __asm__("FUN_0887729c");
void applyModeC(SModeOwner *self, const int &mode) __asm__("FUN_088772f4");
void enableIdent(void *self, int on) __asm__("FUN_088736c8");
int isStateReady(SStateOwner *self) __asm__("FUN_0884321c");
int resolveStateTarget(int handle) __asm__("FUN_091f3642");
int setStateLevel(int target, int v) __asm__("FUN_088423ec");
void commitState(int target, int a) __asm__("FUN_08c5ae20");
void applyStateLevel(SStateOwner *self, unsigned int level) __asm__("FUN_088433f0");
int isClampReady(SModeOwner *self) __asm__("FUN_0886ead4");
int resolveClampTarget(int handle) __asm__("FUN_091e44ca");
int setClampState(int target, int v) __asm__("FUN_0886e954");
void sendClampState(SModeOwner *self, const int &state) __asm__("FUN_088701fc");
int resolveClampA(int handle) __asm__("FUN_091e44b6");
int resolveClampB(int handle) __asm__("FUN_091e44de");
int propByte(const void *element) __asm__("FUN_0809d03c");
int clampBits(SModeOwner *self) __asm__("FUN_08870304");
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

void applyStateLevel(SStateOwner *self, unsigned int level)
{
    int ready = isStateReady(self);
    if (ready == 1) {
        stateReady = ready;
        int value = 0;
        switch (level) {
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
            value = 3;
            break;
        }
        setStateLevel(resolveStateTarget(self->handle), value);
        commitState(resolveStateTarget(self->handle), 0);
    }
}

void sendClampState(SModeOwner *self, const int &state)
{
    if (isClampReady(self)) {
        int value = 0;
        switch (state) {
        case 1:
            value = 1;
            break;
        case 2:
            value = 2;
            break;
        case 3:
            value = 2;
            break;
        }
        setClampState(resolveClampTarget(self->handle), value);
        commitTarget(resolveClampTarget(self->handle), 0, 7);
    }
}

int clampBits(SModeOwner *self)
{
    int bits = 0;
    if (propByte((char *)resolveClampA(self->handle) + 0x370) == 2 && propByte((char *)resolveClampA(self->handle) + 0x388) == 1)
        bits = 1;
    if (propByte((char *)resolveClampB(self->handle) + 0x2b0) == 2 && propByte((char *)resolveClampB(self->handle) + 0x2c8) == 1)
        bits |= 2;
    return bits;
}

struct SSendTarget {
    int (**vt)(SSendTarget *, unsigned char *, int);
};

struct SKindSender {
    int pad[5];
    int target;
    int pad2[3];
    char pad2b[2];
    unsigned char kind;
    char pad3[9];
    int lock;
    SSendTarget sink;
};

void takeSendLock(int *lock) __asm__("FUN_0807a1cc");
int resolveKind7(int target) __asm__("FUN_091e43c6");
int resolveKind5(int target) __asm__("FUN_091e43ee");
int sendKind7(int obj, int *lock) __asm__("FUN_08847950");
int sendKind5(int obj, int *lock) __asm__("FUN_08848ce8");
void clearSenderFlags(SKindSender *self) __asm__("FUN_0884b770");
void sendKind(SKindSender *self, int v) __asm__("FUN_0884b790");

void sendKind(SKindSender *self, int v)
{
    int is7 = v == 7;
    int is5 = v == 5;
    if (is7 || is5) {
        takeSendLock(&self->lock);
        unsigned char *kind = &self->kind;
        *kind = v;
        if (self->sink.vt[5](&self->sink, kind, v) == v) {
            if (is7 > 0)
                sendKind7(resolveKind7(self->target), &self->lock);
            else if (is5 > 0)
                sendKind5(resolveKind5(self->target), &self->lock);
        }
        clearSenderFlags(self);
    }
}
