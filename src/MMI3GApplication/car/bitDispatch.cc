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

struct SChimeBits {
    char pad[64];
    unsigned char front;
    unsigned char rear;
    unsigned char left;
    unsigned char right;
};

extern const CHBTraceInfo traceChimeBit __asm__("d_09cfdf00");
extern const char sChimeBitZone[] __asm__("s_0966dbe8");
extern const char sChimeBitRear[] __asm__("s_0966dc0c");
extern const char sChimeBitUnknown[] __asm__("s_0966dc24");
int handleChimeZone(SChimeBits *self, const unsigned char *which, unsigned char e) __asm__("FUN_08854994");
int handleChimeRear(SChimeBits *self, const unsigned char *which, unsigned char e) __asm__("FUN_08855084");
int dispatchChimeZone(SChimeBits *self, const unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_088550f0");

int dispatchChimeZone(SChimeBits *self, const unsigned char *which, unsigned int idx, const SBits *bits, int e)
{
    int r = 0;
    CHBTrace trace(&traceChimeBit);
    if (bits->count * 8 > idx && !isClear(bits, idx)) {
        r = 2;
        if (which == &self->front || which == &self->left || which == &self->right) {
            trace.info(sChimeBitZone);
            if (handleChimeZone(self, which, e))
                r = 1;
        } else if (which == &self->rear) {
            trace.info(sChimeBitRear);
            if (handleChimeRear(self, which, e))
                r = 1;
        } else {
            trace.info(sChimeBitUnknown);
        }
    }
    return r;
}

struct SKombiBits {
    char pad[60];
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
};

extern const CHBTraceInfo traceKombiBit __asm__("d_09cfe1d0");
extern const char sKombiBit[] __asm__("s_096702e0");
extern const char sKombiBitUnknown[] __asm__("s_096702f0");
unsigned char lookupKombiC(SKombiBits *self, const unsigned char *which, unsigned char e) __asm__("FUN_088592a8");
unsigned char lookupKombiD(SKombiBits *self, const unsigned char *which, unsigned char e) __asm__("FUN_088593b4");
unsigned char lookupKombiAB(SKombiBits *self, const unsigned char *which, unsigned char e) __asm__("FUN_08859338");
int dispatchKombiBit(SKombiBits *self, const unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_08859858");

int dispatchKombiBit(SKombiBits *self, const unsigned char *which, unsigned int idx, const SBits *bits, int e)
{
    int r = 0;
    CHBTrace trace(&traceKombiBit);
    trace.info(sKombiBit);
    if (bits->count * 8 > idx && !isClear(bits, idx)) {
        r = 2;
        if (which == &self->c) {
            if (lookupKombiC(self, which, e))
                r = 1;
        } else if (which == &self->d) {
            if (lookupKombiD(self, which, e))
                r = 1;
        } else if (which == &self->a || which == &self->b) {
            if (lookupKombiAB(self, which, e))
                r = 1;
        } else {
            trace.info(sKombiBitUnknown);
        }
    }
    return r;
}

struct SBitMask {
    char pad[36];
    unsigned char bits[7];
};

void setMaskBit(SBitMask *self, unsigned n) __asm__("FUN_08869284");

void setMaskBit(SBitMask *self, unsigned n)
{
    unsigned i = n >> 3;
    if (i <= 6) {
        int m = 1 << (n & 7);
        self->bits[i] |= m;
    }
}
