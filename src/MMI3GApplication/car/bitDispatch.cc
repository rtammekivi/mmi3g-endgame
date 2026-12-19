/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SBits {
    int pad[4];
    unsigned int count;
};

const unsigned char *bitsData(const SBits *b) __asm__("FUN_0807d964");
int handleBit(void *self, int a, int e) __asm__("FUN_08862f6c");
int handleLightBit(void *self, int a, unsigned char e) __asm__("FUN_08869880");
int handleChimeBit(void *self, int a, unsigned char e) __asm__("FUN_0886f81c");
static inline bool isClear(const SBits *bits, unsigned int idx)
{
    return !((bitsData(bits)[idx >> 3] >> (idx & 7)) & 1);
}

int dispatchBit(void *self, int a, unsigned int idx, const SBits *bits, int e) __asm__("FUN_088632e8");
int dispatchLightBit(void *self, int a, unsigned int idx, const SBits *bits, int e) __asm__("FUN_08869a60");

int dispatchChimeBit(void *self, int a, unsigned int idx, const SBits *bits, int e) __asm__("FUN_0886fd88");

int dispatchBit(void *self, int a, unsigned int idx, const SBits *bits, int e)
{
    int r = 0;
    if (bits->count * 8 > idx && !isClear(bits, idx)) {
        r = 2;
        if (handleBit(self, a, e))
            r = 1;
    }
    return r;
}

int dispatchLightBit(void *self, int a, unsigned int idx, const SBits *bits, int e)
{
    int r = 0;
    if (bits->count * 8 > idx && !isClear(bits, idx)) {
        r = 2;
        if (handleLightBit(self, a, e))
            r = 1;
    }
    return r;
}

int dispatchChimeBit(void *self, int a, unsigned int idx, const SBits *bits, int e)
{
    int r = 0;
    if (bits->count * 8 > idx && !isClear(bits, idx)) {
        r = 2;
        if (handleChimeBit(self, a, e))
            r = 1;
    }
    return r;
}

struct SSeatBits {
    char pad[36];
    unsigned char front;
    unsigned char rear;
};

extern const CHBTraceInfo traceSeatBit __asm__("d_09cfdacc");
extern const char sSeatBitUnknown[] __asm__("s_09669cfc");
int handleSeatBit(SSeatBits *self, const unsigned char *which, unsigned char e) __asm__("FUN_0884a1c8");
int dispatchSeatBit(SSeatBits *self, const unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_0884c288");

int dispatchSeatBit(SSeatBits *self, const unsigned char *which, unsigned int idx, const SBits *bits, int e)
{
    int r = 0;
    CHBTrace trace(&traceSeatBit);
    if (bits->count * 8 > idx && !isClear(bits, idx)) {
        r = 2;
        if (which == &self->front || which == &self->rear) {
            if (handleSeatBit(self, which, e) != 0 && handleSeatBit(self, which, e) != 2)
                r = 1;
        } else {
            trace.warning(sSeatBitUnknown);
        }
    }
    return r;
}
