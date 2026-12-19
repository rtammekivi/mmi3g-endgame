/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SClimaStateC1Ev=0x0914442c _ZN11SClimaStateD1Ev=0x09144484 */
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
    int ready;
    int enabled;
    int pad2;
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

struct SRangeSink {
    void (**vt)(SRangeSink *, const int &);
};

struct SRangeOwner {
    int pad[4];
    SRangeSink *sink;
    int target;
};

extern const CHBTraceInfo traceRangeFlag __asm__("d_09cfdb44");
char *resolveRange(int target) __asm__("FUN_091e43b4");
void applyRangeFlag(SRangeOwner *self) __asm__("FUN_0884a220");

void applyRangeFlag(SRangeOwner *self)
{
    CHBTrace trace(&traceRangeFlag);
    unsigned char mode = propByte(resolveRange(self->target) + 0x328);
    unsigned char mask = propByte(resolveRange(self->target) + 0x340);
    if ((mode == 1 || mode == 2) && (mask & 63) != 0)
        self->sink->vt[24](self->sink, 1);
    else
        self->sink->vt[24](self->sink, 0);
}

int isKindReady(SKindSender *self) __asm__("FUN_0884bc18");
void splitKindFlags(SKindSender *self, unsigned char *a, unsigned char *b, unsigned char *c, unsigned int code) __asm__("FUN_08849784");
void markKindSent(SKindSender *self, int id) __asm__("FUN_08849808");
int setKindA1(int obj, unsigned char v) __asm__("FUN_088484a8");
int setKindA2(int obj, unsigned char v) __asm__("FUN_08848500");
int setKindA3(int obj, unsigned char v) __asm__("FUN_08848558");
int setKindB1(int obj, unsigned char v) __asm__("FUN_08848138");
int setKindB2(int obj, unsigned char v) __asm__("FUN_08848190");
int setKindB3(int obj, unsigned char v) __asm__("FUN_088481e8");
int commitKind(int obj, int a, int b) __asm__("FUN_08c5c738");
void applyKindA(SKindSender *self, unsigned int code) __asm__("FUN_0884c100");
void applyKindB(SKindSender *self, unsigned int code) __asm__("FUN_0884c1c4");

void applyKindA(SKindSender *self, unsigned int code)
{
    if (isKindReady(self) == 1) {
        unsigned char a = 0;
        unsigned char b = 0;
        unsigned char c = 0;
        int obj = resolveKind7(self->target);
        splitKindFlags(self, &a, &b, &c, code);
        markKindSent(self, 40);
        markKindSent(self, 41);
        markKindSent(self, 42);
        sendKind(self, 7);
        setKindA1(obj, a);
        setKindA2(obj, b);
        setKindA3(obj, c);
        commitKind(obj, 0, -1);
    }
}

void applyKindB(SKindSender *self, unsigned int code)
{
    if (isKindReady(self) == 1) {
        unsigned char a = 0;
        unsigned char b = 0;
        unsigned char c = 0;
        int obj = resolveKind7(self->target);
        splitKindFlags(self, &a, &b, &c, code);
        markKindSent(self, 30);
        markKindSent(self, 31);
        markKindSent(self, 32);
        sendKind(self, 7);
        setKindB1(obj, a);
        setKindB2(obj, b);
        setKindB3(obj, c);
        commitKind(obj, 0, -1);
    }
}

struct SSeatTarget {
    int pad[13];
    int handle;
    int ready;
    int pad2[8];
    int enabled;
};

extern const CHBTraceInfo traceSeatA __asm__("d_09cfda68");
extern const char sSeatA[] __asm__("s_096679f8");
extern const CHBTraceInfo traceSeatB __asm__("d_09cfda74");
extern const char sSeatB[] __asm__("s_09667a20");
extern const char sSeatC[] __asm__("s_096679d0");
char *resolveSeat(int handle) __asm__("FUN_091f366a");
int propValue(const void *element) __asm__("FUN_0809e6ec");
int setSeatPos(char *obj, int v) __asm__("FUN_088425b0");
int setSeatTilt(char *obj, int v) __asm__("FUN_088425f0");
int setSeatHeat(char *obj, int v) __asm__("FUN_08842530");
int setSeatVent(char *obj, int v) __asm__("FUN_08842570");
int commitSeat(char *obj, int a) __asm__("FUN_08c5ae20");
void applySeatHeat(SSeatTarget *self, int v) __asm__("FUN_0884378c");
void applySeatVent(SSeatTarget *self, int v) __asm__("FUN_08843884");
void applySeatTilt(SSeatTarget *self, int v) __asm__("FUN_088436b0");

void applySeatHeat(SSeatTarget *self, int v)
{
    CHBTrace trace(&traceSeatA);
    trace.info(sSeatA, v);
    if (self->enabled && self->ready) {
        char *obj = resolveSeat(self->handle);
        setSeatPos(obj, propValue(obj + 0x1d0));
        setSeatTilt(obj, propByte(obj + 0x1e4));
        setSeatHeat(obj, v);
        if (v && propValue(obj + 0x1bc))
            setSeatVent(obj, 0);
        else
            setSeatVent(obj, propValue(obj + 0x1bc));
        commitSeat(resolveSeat(self->handle), 0);
    }
}

void applySeatVent(SSeatTarget *self, int v)
{
    CHBTrace trace(&traceSeatB);
    trace.info(sSeatB, v);
    if (self->enabled && self->ready) {
        char *obj = resolveSeat(self->handle);
        setSeatPos(obj, propValue(obj + 0x1d0));
        setSeatTilt(obj, propByte(obj + 0x1e4));
        setSeatVent(obj, v);
        if (v && propValue(obj + 0x1a8))
            setSeatHeat(obj, 0);
        else
            setSeatHeat(obj, propValue(obj + 0x1a8));
        commitSeat(resolveSeat(self->handle), 0);
    }
}

void applySeatTilt(SSeatTarget *self, int v)
{
    CHBTrace trace(&traceSeatB);
    trace.info(sSeatC, v);
    if (self->enabled && self->ready) {
        char *obj = resolveSeat(self->handle);
        setSeatPos(obj, propValue(obj + 0x1d0));
        setSeatHeat(obj, propValue(obj + 0x1a8));
        setSeatVent(obj, propValue(obj + 0x1bc));
        int f;
        if (v != 0)
            f = 1;
        else
            f = 0;
        setSeatTilt(obj, f);
        commitSeat(resolveSeat(self->handle), 0);
    }
}

struct SPropSink {
    void (**vt)(SPropSink *, unsigned char);
};

struct SPropOwner {
    int pad[4];
    SPropSink *sink;
    int pad1[8];
    int handle;
    int pad2[10];
    int sentA;
    int sentB;
};

extern const CHBTraceInfo tracePropA __asm__("d_09cfd9c0");
extern const char sPropA[] __asm__("s_09667b54");
extern const CHBTraceInfo tracePropB __asm__("d_09cfd9b4");
char *resolvePropA(int handle) __asm__("FUN_091f36e2");
char *resolvePropB(int handle) __asm__("FUN_091f36f6");
void sendPropsA(SPropOwner *self, int v) __asm__("FUN_08844280");
void sendPropsB(SPropOwner *self, int v) __asm__("FUN_0884434c");

void sendPropsA(SPropOwner *self, int v)
{
    CHBTrace trace(&tracePropA);
    trace.info(sPropA, v);
    if (v == 0) {
        self->sentA = 1;
        if (self->sink) {
            char *obj = resolvePropA(self->handle);
            unsigned char heat = propByte(obj + 0x1a8);
            self->sink->vt[35](self->sink, heat);
            unsigned char vent = propByte(obj + 0x1c0);
            self->sink->vt[36](self->sink, vent);
            unsigned char tilt = propByte(obj + 0x1d8);
            self->sink->vt[37](self->sink, tilt);
            unsigned char pos = propByte(obj + 0x1f0);
            self->sink->vt[38](self->sink, pos);
        }
    }
}

void sendPropsB(SPropOwner *self, int v)
{
    CHBTrace trace(&tracePropB);
    if (v == 0) {
        self->sentB = 1;
        if (self->sink) {
            char *obj = resolvePropB(self->handle);
            unsigned char heat = propByte(obj + 0x1a8);
            self->sink->vt[39](self->sink, heat);
            unsigned char vent = propByte(obj + 0x1c0);
            self->sink->vt[40](self->sink, vent);
            unsigned char tilt = propByte(obj + 0x1d8);
            self->sink->vt[41](self->sink, tilt);
            unsigned char pos = propByte(obj + 0x1f0);
            self->sink->vt[42](self->sink, pos);
        }
    }
}

int setKindLevel(int obj, int level) __asm__("FUN_08847bb8");
int setKindMask(int obj, int mask) __asm__("FUN_08847c10");
void applyKindLevel(SKindSender *self, unsigned int mode) __asm__("FUN_0884c044");

void applyKindLevel(SKindSender *self, unsigned int mode)
{
    if (self->ready == 1 && self->enabled == 1) {
        int obj = resolveKind7(self->target);
        if (isKindReady(self) == 1) {
            int level = 0;
            switch (mode) {
            case 0:
                level = 0;
                break;
            case 2:
                level = 12;
                break;
            case 1:
                level = 1;
                break;
            case 3:
                level = 15;
                break;
            }
            markKindSent(self, 14);
            markKindSent(self, 15);
            sendKind(self, 7);
            setKindLevel(obj, level);
            setKindMask(obj, 63);
            commitKind(obj, 0, -1);
        }
    }
}

class SClimaState {
public:
    SClimaState();
    ~SClimaState();
    int d[4];
};

struct SClimaSink {
    void (**vt)(SClimaSink *, const SClimaState &);
};

struct SClimaOwner {
    int pad[4];
    SClimaSink *sink;
    int pad1[8];
    int handle;
};

extern const CHBTraceInfo traceClima __asm__("d_09cfd93c");
extern const char sClimaOff[] __asm__("s_096686e0");
extern const char carVariant __asm__("d_09a3bae0");
char *resolveClima(int handle) __asm__("FUN_091f3642");
void fillClima(SClimaOwner *self, SClimaState *st, int v, int zone) __asm__("FUN_08846a98");
void sendClima(SClimaOwner *self) __asm__("FUN_08846bb0");

void sendClima(SClimaOwner *self)
{
    CHBTrace trace(&traceClima);
    char *obj = resolveClima(self->handle);
    SClimaState st;
    if (carVariant != 3) {
        trace.info(sClimaOff);
        return;
    }
    fillClima(self, &st, propValue(obj + 0x218), 0);
    self->sink->vt[10](self->sink, st);
    fillClima(self, &st, propValue(obj + 0x218), 1);
    self->sink->vt[48](self->sink, st);
}

struct SClimaCopy {
    int pad[13];
    int handle;
    int ready;
    int pad2[3];
    int enabled;
};

extern const CHBTraceInfo traceClimaCopy __asm__("d_09cfd960");
int propChar(const void *element) __asm__("FUN_0809d178");
int setClimaTemp(char *obj, int v) __asm__("FUN_0884236c");
int setClimaFan(char *obj, unsigned char v) __asm__("FUN_088423ac");
int setClimaMode(char *obj, int v) __asm__("FUN_088423ec");
int setClimaAir(char *obj, int v) __asm__("FUN_08842430");
int setClimaOffset(char *obj, signed char v) __asm__("FUN_08842470");
int setClimaZone(char *obj, int v) __asm__("FUN_088424b0");
int setClimaSync(char *obj, int v) __asm__("FUN_088424f0");
int copyClima(SClimaCopy *self) __asm__("FUN_0884321c");

int copyClima(SClimaCopy *self)
{
    CHBTrace trace(&traceClimaCopy);
    if (self->ready == 1 && self->enabled == 1) {
        char *obj = resolveClima(self->handle);
        setClimaTemp(obj, propValue(obj + 0x1a8));
        setClimaFan(obj, propByte(obj + 0x1bc));
        setClimaMode(obj, propByte(obj + 0x1d4));
        setClimaAir(obj, propValue(obj + 0x1ec));
        setClimaOffset(obj, propChar(obj + 0x200));
        setClimaZone(obj, propValue(obj + 0x218));
        setClimaSync(obj, propValue(obj + 0x22c));
        return 1;
    }
    return 0;
}

extern const CHBTraceInfo traceMapMode __asm__("d_09cfdafc");
extern const char sMapMode0[] __asm__("s_096696fc");
extern const char sMapMode1[] __asm__("s_0966970c");
extern const char sMapMode2[] __asm__("s_09669718");
extern const char sMapMode3[] __asm__("s_09669724");
extern const char sMapMode4[] __asm__("s_09669734");
extern const char sMapMode5[] __asm__("s_09669740");
extern const char sMapMode6[] __asm__("s_0966974c");
int mapMode(void *self, unsigned int mode) __asm__("FUN_0884a3d8");

int mapMode(void *self, unsigned int mode)
{
    CHBTrace trace(&traceMapMode);
    int r = 0;
    switch (mode) {
    case 0:
        trace.info(sMapMode0);
        r = 1;
        break;
    case 1:
        trace.info(sMapMode1);
        r = 2;
        break;
    case 2:
        trace.info(sMapMode2);
        r = 3;
        break;
    case 3:
        trace.info(sMapMode3);
        r = 4;
        break;
    case 4:
        trace.info(sMapMode4);
        r = 5;
        break;
    case 5:
        trace.info(sMapMode5);
        r = 6;
        break;
    case 6:
        trace.info(sMapMode6);
        r = 7;
        break;
    case 15:
        trace.info(sMapMode6);
        r = 0;
        break;
    }
    return r;
}

struct SSeatSink {
    void (**vt)(SSeatSink *, int);
};

struct SSeatOwner {
    int pad[4];
    SSeatSink *sink;
    int pad1[8];
    int handle;
    int pad2[7];
    int sent;
};

extern const CHBTraceInfo traceSeatSend __asm__("d_09cfda2c");
void sendSeat(SSeatOwner *self, int v) __asm__("FUN_08844158");

void sendSeat(SSeatOwner *self, int v)
{
    CHBTrace trace(&traceSeatSend);
    if (v == 0) {
        self->sent = 1;
        char *obj = resolveSeat(self->handle);
        int pos = propValue(obj + 0x1a8);
        self->sink->vt[27](self->sink, pos);
        int on = propByte(obj + 0x1e4) != 0;
        ((void (*)(SSeatSink *, const int &))self->sink->vt[30])(self->sink, on);
        int heat = propValue(obj + 0x1bc);
        self->sink->vt[28](self->sink, heat);
        int vent = propValue(obj + 0x1d0);
        self->sink->vt[29](self->sink, vent);
        int mode = propByte(obj + 0x1e4) == 0 ? 2 : 0;
        ((void (*)(SSeatSink *, const int &))self->sink->vt[31])(self->sink, mode);
    }
}
