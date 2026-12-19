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

struct SAwvState {
    int system;
    int warning;
};

class SAwvSink {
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
    virtual void setSystemOff(const int &off);
    virtual void setWarningOff(const int &off);

    char pad[0xcc - 4];
    SAwvState state;
    int systemState;
    int warningState;
};

struct SAwvOwner {
    int pad[4];
    SAwvSink *sink;
    int pad1;
    int handle;
    int pad2[3];
    int received;
    char pad3[63 - 44];
    unsigned char which;
};

extern const CHBTraceInfo traceAwv __asm__("d_09cfe200");
extern const char sAwvRecord[] __asm__("s_09670314");
extern const char sAwvSystem[] __asm__("s_09670344");
extern const char sAwvWarning[] __asm__("s_09670364");
extern const char sAwvError[] __asm__("s_09670384");
char *resolveAwv(int handle) __asm__("FUN_091e46f8");
int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *awvBits(const void *element) __asm__("FUN_0809baa4");
unsigned char lookupAwv(SAwvOwner *self, const unsigned char *which, unsigned char e) __asm__("FUN_088593b4");
int dispatchAwv(SAwvOwner *self, const unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_08859858");
void notifyAwv(SAwvSink *sink, unsigned int id) __asm__("FUN_091512f0");
const char *awvStateName(int v) __asm__("FUN_0885c364");
const char *awvSystemName(int v) __asm__("FUN_0885c3a8");
const char *awvWarningName(int v) __asm__("FUN_0885c4b8");
void processStatusAWV(SAwvOwner *self, int pos, int error) __asm__("FUN_0885995c");

static inline int isAwvPos(int pos, int which)
{
    return pos == -1 || pos == which;
}

static inline int isAwvStatePos(int pos)
{
    return (unsigned int)(pos + 1) <= 2 || pos == 6;
}

void processStatusAWV(SAwvOwner *self, int pos, int error)
{
    CHBTrace trace(&traceAwv);
    if (error == 0) {
        char *obj = resolveAwv(self->handle);
        trace.info(sAwvRecord, pos);
        self->received = 1;
        if (self->sink) {
            if (isAwvStatePos(pos)) {
                SAwvState *st = &self->sink->state;
                unsigned char c = propByte(obj + 0x1f0);
                lookupAwv(self, &self->which, c);
                const SBits *bits = awvBits(obj + 0x1ac);
                unsigned char e = propByte(obj + 0x1f0);
                st->system = dispatchAwv(self, &self->which, 24, bits, e);
                const SBits *bits2 = awvBits(obj + 0x1ac);
                unsigned char e2 = propByte(obj + 0x1f0);
                st->warning = dispatchAwv(self, &self->which, 27, bits2, e2);
                if ((propByte(obj + 0x268) & 1) && st->warning)
                    st->warning = 1;
                notifyAwv(self->sink, 0xc000000b);
                trace.info(sAwvSystem, awvStateName(st->system));
                trace.info(sAwvWarning, awvStateName(st->warning));
            }
            if (isAwvPos(pos, 2)) {
                if (propByte(obj + 0x208) & 1)
                    self->sink->setSystemOff(0);
                else
                    self->sink->setSystemOff(1);
                trace.info(sAwvSystem, awvSystemName(self->sink->systemState));
            }
            if (isAwvPos(pos, 5)) {
                if (propByte(obj + 0x250) & 1)
                    self->sink->setWarningOff(0);
                else
                    self->sink->setWarningOff(1);
                trace.info(sAwvWarning, awvWarningName(self->sink->warningState));
            }
        }
    } else {
        trace.warning(sAwvError, pos);
    }
}

struct SAccCaps {
    int gong;
    int timeGap;
    int program;
};

class SAccSink {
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
    virtual void setGongVolume(const int &v);
    virtual void setTimeGap(const int &v);
    virtual void setDrivingProgram(const int &v);

    char pad[0xb0 - 4];
    SAccCaps caps;
    int pad1;
    int gongVolume;
    int timeGap;
    int drivingProgram;
};

struct SAccOwner {
    int pad[4];
    SAccSink *sink;
    int pad1;
    int handle;
    int received;
    int pad2[7];
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
};

extern const CHBTraceInfo traceAcc __asm__("d_09cfe224");
extern const char sAccRecord[] __asm__("s_096704b8");
extern const char sAccRecordError[] __asm__("s_09670554");
extern const char sAccGong[] __asm__("s_096704e8");
extern const char sAccTimeGap[] __asm__("s_0967050c");
extern const char sAccProgram[] __asm__("s_0967052c");
char *resolveAcc(int handle) __asm__("FUN_091e4402");
unsigned char lookupAccC(SAccOwner *self, const unsigned char *which, unsigned char e) __asm__("FUN_088592a8");
int dispatchAccBit(SAccOwner *self, const unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_08859858");
const SBits *accBits(const void *element) __asm__("FUN_0809baa4");
void notifyAcc(SAccSink *sink, unsigned int id) __asm__("FUN_091512f0");
const char *accStateName(int v) __asm__("FUN_0885c364");
const char *gongName(int v) __asm__("FUN_0885c3d4");
const char *accTimeGapName(int v) __asm__("FUN_0885c424");
const char *accProgramName(int v) __asm__("FUN_0885c474");
void processStatusACC(SAccOwner *self, int pos, int error) __asm__("FUN_08859ff0");

static inline int isAccPos(int pos, int x)
{
    return pos == -1 || pos == x;
}

static inline int isAccCapsPos(int pos)
{
    return pos == -1 || pos == 0 || pos == 1 || pos == 6 || pos == 8;
}

void processStatusACC(SAccOwner *self, int pos, int error)
{
    CHBTrace trace(&traceAcc);
    if (error == 0) {
        char *obj = resolveAcc(self->handle);
        trace.info(sAccRecord, pos);
        int one = 1;
        self->received = one;
        if (self->sink) {
            if (isAccCapsPos(pos)) {
                SAccCaps *caps = &self->sink->caps;
                lookupAccC(self, &self->c, propByte(obj + 0x1f0));
                const SBits *gongBits = accBits(obj + 0x1ac);
                unsigned char gongE = propByte(obj + 0x1f0);
                caps->gong = dispatchAccBit(self, &self->c, 25, gongBits, gongE);
                const SBits *gapBits = accBits(obj + 0x1ac);
                unsigned char gapE = propByte(obj + 0x1f0);
                caps->timeGap = dispatchAccBit(self, &self->c, 27, gapBits, gapE);
                if ((propByte(obj + 0x268) & 1) && caps->timeGap)
                    caps->timeGap = one;
                const SBits *programBits = accBits(obj + 0x1ac);
                unsigned char programE = propByte(obj + 0x1f0);
                caps->program = dispatchAccBit(self, &self->c, 28, programBits, programE);
                if ((propByte(obj + 0x298) & 1) && caps->program)
                    caps->program = 1;
                notifyAcc(self->sink, 0xc000000a);
                trace.info(sAccGong, accStateName(caps->gong));
                trace.info(sAccTimeGap, accStateName(caps->timeGap));
                trace.info(sAccProgram, accStateName(caps->program));
            }
            if (isAccPos(pos, 3)) {
                switch ((unsigned char)propByte(obj + 0x220)) {
                case 1:
                    self->sink->setGongVolume(0);
                    break;
                case 2:
                    self->sink->setGongVolume(1);
                    break;
                case 3:
                    self->sink->setGongVolume(2);
                    break;
                case 4:
                    self->sink->setGongVolume(3);
                    break;
                }
                trace.info(sAccGong, gongName(self->sink->gongVolume));
            }
            if (isAccPos(pos, 5)) {
                switch ((unsigned char)propByte(obj + 0x250)) {
                case 0:
                    self->sink->setTimeGap(0);
                    break;
                case 1:
                    self->sink->setTimeGap(1);
                    break;
                case 2:
                    self->sink->setTimeGap(2);
                    break;
                default:
                    self->sink->setTimeGap(3);
                    break;
                }
                trace.info(sAccTimeGap, accTimeGapName(self->sink->timeGap));
            }
            if (isAccPos(pos, 7)) {
                switch (propByte(obj + 0x280)) {
                case 0:
                    self->sink->setDrivingProgram(0);
                    break;
                case 1:
                    self->sink->setDrivingProgram(1);
                    break;
                case 2:
                    self->sink->setDrivingProgram(2);
                    break;
                }
                trace.info(sAccProgram, accProgramName(self->sink->drivingProgram));
            }
        }
    } else {
        trace.warning(sAccRecordError, pos);
    }
}
