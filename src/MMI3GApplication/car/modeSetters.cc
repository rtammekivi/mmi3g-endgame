/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SLightStateC1Ev=0x091444fc _ZN11SLightStateD1Ev=0x09144532 _ZN9SAuxStateC1Ev=0x091446e2 _ZN9SAuxStateD1Ev=0x09144734 _ZN11SClimaStateC1Ev=0x0914442c _ZN11SClimaStateD1Ev=0x09144484 _ZN14ACCapabilitiesC1Ev=0x0914421c _ZN14ACCapabilitiesD1Ev=0x09144304 _ZN10SClimaModeC1Ev=0x091443b8 _ZN10SClimaModeD1Ev=0x091443ee _ZN13SAuxTimerDataC1Ev=0x0914463a _ZN13SAuxTimerDataD1Ev=0x09144690 */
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
int setModeLevel(int target, int level) __asm__("FUN_08877050");
void applyModeLevel(SModeOwner *self, const int &mode) __asm__("FUN_088771b0");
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

void applyModeLevel(SModeOwner *self, const int &mode)
{
    int level;
    switch (mode) {
    case 0:
        goto done;
    case 4:
        level = 1;
        break;
    case 5:
        level = 2;
        break;
    case 6:
        level = 3;
        break;
    case 7:
        level = 4;
        break;
    case 1:
        level = 5;
        break;
    case 2:
        level = 6;
        break;
    case 3:
        level = 7;
        break;
    case 8:
        level = 8;
        break;
    case 9:
        level = 9;
        break;
    case 10:
        level = 10;
        break;
    default:
        return;
    }
    setModeLevel(resolveTarget(self->handle), level);
    commitTarget(resolveTarget(self->handle), 0, 1);
done:;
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
    int armed;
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
    int pad3[3];
    int mirrorA;
    int mirrorB;
    int mirrorC;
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
    int unit;
    float min;
    float max;
    int steps;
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

void setClimaFanOn(SClimaCopy *self, int on) __asm__("FUN_08843388");

void setClimaFanOn(SClimaCopy *self, int on)
{
    if (copyClima(self) == 1) {
        setClimaFan(resolveClima(self->handle), (on != 0) << 1);
        commitState((int)resolveClima(self->handle), 0);
    }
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

extern const CHBTraceInfo traceMirror __asm__("d_09cfda44");
extern const char sMirror[] __asm__("s_09667a84");
int prepareMirror(SSeatTarget *self, int a) __asm__("FUN_088439c0");
char *resolveMirror(int handle) __asm__("FUN_091f36a6");
int setMirrorA(char *obj, int v) __asm__("FUN_08842634");
int setMirrorB(char *obj, unsigned char v) __asm__("FUN_08842678");
int setMirrorC(char *obj, unsigned char v) __asm__("FUN_088426b8");
int setMirrorD(char *obj, int v) __asm__("FUN_088426f8");
int setMirrorE(char *obj, unsigned char v) __asm__("FUN_0884273c");
int setMirrorF(char *obj, unsigned char v) __asm__("FUN_0884277c");
int setMirrorG(char *obj, unsigned char v) __asm__("FUN_088427bc");
int setMirrorH(char *obj, unsigned char v) __asm__("FUN_088427fc");
extern const CHBTraceInfo tracePrepareMirror __asm__("d_09cfd954");
int setMirror2A(char *obj, int v) __asm__("FUN_0884283c");
int setMirror2B(char *obj, unsigned char v) __asm__("FUN_08842880");
int setMirror2C(char *obj, unsigned char v) __asm__("FUN_088428c0");
int setMirror2D(char *obj, int v) __asm__("FUN_08842900");
int setMirror2E(char *obj, unsigned char v) __asm__("FUN_08842944");
int setMirror2F(char *obj, unsigned char v) __asm__("FUN_08842984");
int setMirror2G(char *obj, unsigned char v) __asm__("FUN_088429c4");
int setMirror2H(char *obj, unsigned char v) __asm__("FUN_08842a04");
int setMirror3A(char *obj, int v) __asm__("FUN_08842a44");
int setMirror3B(char *obj, unsigned char v) __asm__("FUN_08842a88");
int setMirror3C(char *obj, unsigned char v) __asm__("FUN_08842ac8");
int setMirror3D(char *obj, int v) __asm__("FUN_08842b08");
int setMirror3E(char *obj, unsigned char v) __asm__("FUN_08842b4c");
int setMirror3F(char *obj, unsigned char v) __asm__("FUN_08842b8c");
int setMirror3G(char *obj, unsigned char v) __asm__("FUN_08842bcc");
int setMirror3H(char *obj, unsigned char v) __asm__("FUN_08842c0c");
char *resolveMirror2(int handle) __asm__("FUN_091f36ba");
char *resolveMirror3(int handle) __asm__("FUN_091f36ce");

int prepareMirror(SSeatTarget *self, int a)
{
    CHBTrace trace(&tracePrepareMirror);
    if (self->ready && self->mirrorA && self->mirrorB && self->mirrorC) {
        switch (a) {
        case 1: {
            char *obj = resolveMirror(self->handle);
            setMirrorA(obj, propByte(obj + 0x1a8));
            setMirrorB(obj, propByte(obj + 0x1c0));
            setMirrorC(obj, propByte(obj + 0x1d8));
            setMirrorD(obj, propByte(obj + 0x1f0));
            setMirrorE(obj, propByte(obj + 0x208));
            setMirrorF(obj, propByte(obj + 0x220));
            setMirrorG(obj, propByte(obj + 0x238));
            setMirrorH(obj, propByte(obj + 0x250));
            return 1;
        }
        case 2: {
            char *obj = resolveMirror2(self->handle);
            setMirror2A(obj, propByte(obj + 0x1a8));
            setMirror2B(obj, propByte(obj + 0x1c0));
            setMirror2C(obj, propByte(obj + 0x1d8));
            setMirror2D(obj, propByte(obj + 0x1f0));
            setMirror2E(obj, propByte(obj + 0x208));
            setMirror2F(obj, propByte(obj + 0x220));
            setMirror2G(obj, propByte(obj + 0x238));
            setMirror2H(obj, propByte(obj + 0x250));
            return 1;
        }
        case 3: {
            char *obj = resolveMirror3(self->handle);
            setMirror3A(obj, propByte(obj + 0x1a8));
            setMirror3B(obj, propByte(obj + 0x1c0));
            setMirror3C(obj, propByte(obj + 0x1d8));
            setMirror3D(obj, propByte(obj + 0x1f0));
            setMirror3E(obj, propByte(obj + 0x208));
            setMirror3F(obj, propByte(obj + 0x220));
            setMirror3G(obj, propByte(obj + 0x238));
            setMirror3H(obj, propByte(obj + 0x250));
            return 1;
        }
        default:
            return 0;
        }
    }
    return 0;
}

void applyMirror(SSeatTarget *self, int v) __asm__("FUN_08843c9c");

void applyMirror(SSeatTarget *self, int v)
{
    CHBTrace trace(&traceMirror);
    if (prepareMirror(self, 1) == 1) {
        trace.info(sMirror, v);
        char *obj = resolveMirror(self->handle);
        setMirrorA(obj, propByte(obj + 0x1a8));
        setMirrorB(obj, propByte(obj + 0x1c0));
        setMirrorC(obj, propByte(obj + 0x1d8));
        setMirrorD(obj, propByte(obj + 0x1f0));
        setMirrorE(obj, propByte(obj + 0x208));
        setMirrorF(obj, propByte(obj + 0x220));
        setMirrorG(obj, propByte(obj + 0x238));
        setMirrorH(obj, v);
        commitSeat(obj, 0);
    }
}

struct SAuxTimerData {
    SAuxTimerData();
    ~SAuxTimerData();

    int hour;
    int minute;
    int day;
    int month;
    int year;
};

extern const CHBTraceInfo traceAuxTimer __asm__("d_09cfda50");
extern const char sAuxTimer[] __asm__("s_09667aec");
extern unsigned char auxTimerYear __asm__("d_09cfdbfc");
char *resolveAuxTimer2(int handle) __asm__("FUN_091f36ba");
char *resolveAuxTimer3(int handle) __asm__("FUN_091f36ce");
int setAuxTimer1Next(char *obj, int v) __asm__("FUN_088427bc");
int setAuxTimer1Hour(char *obj, unsigned char v) __asm__("FUN_08842678");
int setAuxTimer1Minute(char *obj, unsigned char v) __asm__("FUN_088426b8");
int setAuxTimer1Day(char *obj, unsigned char v) __asm__("FUN_0884273c");
int setAuxTimer1Month(char *obj, unsigned char v) __asm__("FUN_0884277c");
int setAuxTimer2Next(char *obj, int v) __asm__("FUN_088429c4");
int setAuxTimer2Hour(char *obj, unsigned char v) __asm__("FUN_08842880");
int setAuxTimer2Minute(char *obj, unsigned char v) __asm__("FUN_088428c0");
int setAuxTimer2Day(char *obj, unsigned char v) __asm__("FUN_08842944");
int setAuxTimer2Month(char *obj, unsigned char v) __asm__("FUN_08842984");
int setAuxTimer3Next(char *obj, int v) __asm__("FUN_08842bcc");
int setAuxTimer3Hour(char *obj, unsigned char v) __asm__("FUN_08842a88");
int setAuxTimer3Minute(char *obj, unsigned char v) __asm__("FUN_08842ac8");
int setAuxTimer3Day(char *obj, unsigned char v) __asm__("FUN_08842b4c");
int setAuxTimer3Month(char *obj, unsigned char v) __asm__("FUN_08842b8c");
void sendAuxTimer(SSeatTarget *self, int timer, const SAuxTimerData &data) __asm__("FUN_08843f70");

void sendAuxTimer(SSeatTarget *self, int timer, const SAuxTimerData &data)
{
    CHBTrace trace(&traceAuxTimer);
    if (prepareMirror(self, timer) == 1) {
        trace.info(sAuxTimer, timer, data.hour, data.minute, data.day, data.month, data.year);
        int nextYear = 0;
        if (auxTimerYear != data.year && auxTimerYear < data.year)
            nextYear = 1;
        switch (timer) {
        case 1: {
            char *obj = resolveMirror(self->handle);
            setAuxTimer1Next(obj, nextYear);
            setAuxTimer1Hour(obj, data.hour);
            setAuxTimer1Minute(obj, data.minute);
            setAuxTimer1Day(obj, data.day);
            setAuxTimer1Month(obj, data.month);
            commitSeat(obj, 0);
            return;
        }
        case 2: {
            char *obj = resolveAuxTimer2(self->handle);
            setAuxTimer2Next(obj, nextYear);
            setAuxTimer2Hour(obj, data.hour);
            setAuxTimer2Minute(obj, data.minute);
            setAuxTimer2Day(obj, data.day);
            setAuxTimer2Month(obj, data.month);
            commitSeat(obj, 0);
            return;
        }
        case 3: {
            char *obj = resolveAuxTimer3(self->handle);
            setAuxTimer3Next(obj, nextYear);
            setAuxTimer3Hour(obj, data.hour);
            setAuxTimer3Minute(obj, data.minute);
            setAuxTimer3Day(obj, data.day);
            setAuxTimer3Month(obj, data.month);
            commitSeat(obj, 0);
            return;
        }
        default:
            return;
        }
    }
}

struct SResettable {
    void (**vt)(SResettable *);
    void reset() { vt[3](this); }
};

struct SCarResetOwner {
    int pad[13];
    int handle;
    int sentA;
    int sentB;
    int state[14];
};

SResettable *resetTarget0(int handle) __asm__("FUN_091f3608");
SResettable *resetTarget1(int handle) __asm__("FUN_091f361a");
SResettable *resetTarget2(int handle) __asm__("FUN_091f362e");
SResettable *resetTarget3(int handle) __asm__("FUN_091f3642");
SResettable *resetTarget4(int handle) __asm__("FUN_091f3656");
SResettable *resetTarget5(int handle) __asm__("FUN_091f366a");
SResettable *resetTarget6(int handle) __asm__("FUN_091f367e");
SResettable *resetTarget7(int handle) __asm__("FUN_091f3692");
SResettable *resetTarget8(int handle) __asm__("FUN_091f36a6");
SResettable *resetTarget9(int handle) __asm__("FUN_091f36ba");
SResettable *resetTarget10(int handle) __asm__("FUN_091f36ce");
SResettable *resetTarget11(int handle) __asm__("FUN_091f36e2");
SResettable *resetTarget12(int handle) __asm__("FUN_091f36f6");
SResettable *resetTarget13(int handle) __asm__("FUN_091f370a");
void resetDone(SCarResetOwner *self) __asm__("FUN_08846448");
void resetCar(SCarResetOwner *self) __asm__("FUN_0884652c");

void resetCar(SCarResetOwner *self)
{
    self->state[0] = 0;
    self->state[1] = 0;
    self->state[2] = 0;
    self->state[3] = 0;
    self->state[4] = 0;
    self->state[5] = 0;
    self->state[6] = 0;
    self->state[7] = 0;
    self->state[11] = 0;
    self->state[12] = 0;
    self->state[13] = 0;
    self->state[8] = 0;
    self->state[9] = 0;
    self->state[10] = 0;
    self->sentA = 0;
    self->sentB = 0;
    resetTarget0(self->handle)->reset();
    resetTarget1(self->handle)->reset();
    resetTarget2(self->handle)->reset();
    resetTarget3(self->handle)->reset();
    resetTarget4(self->handle)->reset();
    resetTarget5(self->handle)->reset();
    resetTarget6(self->handle)->reset();
    resetTarget7(self->handle)->reset();
    resetTarget8(self->handle)->reset();
    resetTarget9(self->handle)->reset();
    resetTarget10(self->handle)->reset();
    resetTarget11(self->handle)->reset();
    resetTarget12(self->handle)->reset();
    resetTarget13(self->handle)->reset();
    resetDone(self);
}

class SAuxState {
public:
    SAuxState();
    ~SAuxState();
    int front;
    int rear;
    int left;
    int right;
};

struct SAuxSink {
    void (**vt)(SAuxSink *, const SAuxState &);
};

struct SAuxOwner {
    int pad[4];
    SAuxSink *sink;
    int pad1[8];
    int handle;
    int pad2[12];
    int sent;
};

extern const CHBTraceInfo traceAux __asm__("d_09cfd9a8");
extern const char sAux[] __asm__("s_096682f4");
extern const char sAuxFront[] __asm__("s_0966831c");
extern const char sAuxRear[] __asm__("s_09668360");
extern const char sAuxLeft[] __asm__("s_096683a4");
extern const char sAuxRight[] __asm__("s_096683e8");
char *resolveTarget13(int handle) __asm__("FUN_091f370a");
void sendAux(SAuxOwner *self, int v) __asm__("FUN_08845250");

void sendAux(SAuxOwner *self, int v)
{
    CHBTrace trace(&traceAux);
    if (v == 0) {
        self->sent = 1;
        if (self->sink) {
            char *obj = resolveTarget13(self->handle);
            SAuxState st;
            st.front = propValue(obj + 0x1d0) ? 2 : 0;
            st.rear = propValue(obj + 0x1e4) ? 2 : 0;
            st.left = propValue(obj + 0x1a8) ? 2 : 0;
            st.right = propValue(obj + 0x1bc) ? 2 : 0;
            self->sink->vt[34](self->sink, st);
            trace.info(sAux);
            trace.info(sAuxFront, st.front);
            trace.info(sAuxRear, st.rear);
            trace.info(sAuxLeft, st.left);
            trace.info(sAuxRight, st.right);
        }
    }
}

extern const CHBTraceInfo traceClimaRange __asm__("d_09cfd918");
extern const char sClimaRange[] __asm__("s_09668698");
extern const char sClimaUnitF[] __asm__("s_0966868c");
extern const char sClimaUnitC[] __asm__("s_096678a8");
extern const int carRegion __asm__("d_09a3bad8");

void fillClima(SClimaOwner *self, SClimaState *st, int fahrenheit, int zone)
{
    CHBTrace trace(&traceClimaRange);
    if (!fahrenheit)
        st->unit = 0;
    else
        st->unit = 1;
    if (st->unit == 0) {
        if (zone != 0 && carRegion == 0) {
            st->min = 18.0f;
            st->max = 26.0f;
            st->steps = 16;
        } else {
            st->min = 15.5f;
            st->max = 28.5f;
            st->steps = 26;
        }
    } else {
        if (zone != 0 && carRegion == 0) {
            st->min = 64.0f;
            st->max = 80.0f;
            st->steps = 16;
        } else {
            st->min = 59.0f;
            st->max = 85.0f;
            st->steps = 26;
        }
    }
    trace.info(sClimaRange, st->unit ? sClimaUnitF : sClimaUnitC, (double)st->min, (double)st->max, st->steps);
}

struct SZoneOwner {
    int pad[13];
    int handle;
    int ready;
    int pad2;
    int enabledC;
    int pad3[7];
    int enabledA;
    int enabledB;
};

extern const CHBTraceInfo traceZoneA __asm__("d_09cfd96c");
extern const char sZoneA[] __asm__("s_09668448");
extern const CHBTraceInfo traceZoneB __asm__("d_09cfd978");
extern const char sZoneB[] __asm__("s_0966848c");
const char *zoneName(SZoneOwner *self, int which) __asm__("FUN_0884568c");
int setZoneA1(char *obj, unsigned char v) __asm__("FUN_08842d4c");
int setZoneA2(char *obj, unsigned char v) __asm__("FUN_08842d8c");
int setZoneA3(char *obj, unsigned char v) __asm__("FUN_08842dcc");
int setZoneA4(char *obj, unsigned char v) __asm__("FUN_08842e0c");
int setZoneB1(char *obj, unsigned char v) __asm__("FUN_08842c4c");
int setZoneB2(char *obj, unsigned char v) __asm__("FUN_08842c8c");
int setZoneB3(char *obj, unsigned char v) __asm__("FUN_08842ccc");
int setZoneB4(char *obj, unsigned char v) __asm__("FUN_08842d0c");
void applyZoneA(SZoneOwner *self, int which, unsigned char level) __asm__("FUN_088456d8");
void applyZoneB(SZoneOwner *self, int which, unsigned char level) __asm__("FUN_0884588c");

void applyZoneA(SZoneOwner *self, int which, unsigned char level)
{
    CHBTrace trace(&traceZoneA);
    if (self->ready == 1 && self->enabledB == 1) {
        char *obj = resolvePropB(self->handle);
        if (level > 6)
            level = 6;
        setZoneA1(obj, propByte(obj + 0x1a8));
        setZoneA2(obj, propByte(obj + 0x1c0));
        setZoneA3(obj, propByte(obj + 0x1d8));
        setZoneA4(obj, propByte(obj + 0x1f0));
        trace.info(sZoneA, zoneName(self, which), level);
        switch (which) {
        case 1:
            setZoneA1(obj, level);
            break;
        case 2:
            setZoneA2(obj, level);
            break;
        case 3:
            setZoneA3(obj, level);
            break;
        case 4:
            setZoneA4(obj, level);
            break;
        default:
            return;
        }
        commitSeat(obj, 0);
    }
}

void applyZoneB(SZoneOwner *self, int which, unsigned char level)
{
    CHBTrace trace(&traceZoneB);
    if (self->ready == 1 && self->enabledA == 1) {
        char *obj = resolvePropA(self->handle);
        if (level > 6)
            level = 6;
        setZoneB1(obj, propByte(obj + 0x1a8));
        setZoneB2(obj, propByte(obj + 0x1c0));
        setZoneB3(obj, propByte(obj + 0x1d8));
        setZoneB4(obj, propByte(obj + 0x1f0));
        trace.info(sZoneB, zoneName(self, which), level);
        switch (which) {
        case 1:
            setZoneB1(obj, level);
            break;
        case 2:
            setZoneB2(obj, level);
            break;
        case 3:
            setZoneB3(obj, level);
            break;
        case 4:
            setZoneB4(obj, level);
            break;
        default:
            return;
        }
        commitSeat(obj, 0);
    }
}

struct SClimaStatusSink {
    union {
        void (**vt)(SClimaStatusSink *, int);
        void (**vtRef)(SClimaStatusSink *, const int &);
    };
};

struct SClimaStatusOwner {
    int pad[4];
    SClimaStatusSink *sink;
    int pad1[8];
    int handle;
    int pad2[4];
    int sent;
};

extern const CHBTraceInfo traceClimaStatus __asm__("d_09cfd9f0");
extern const char sClimaStatus[] __asm__("s_0966873c");
extern int climaUnit __asm__("d_09a3bab4");
void sendClimaStatus(SClimaStatusOwner *self, int v) __asm__("FUN_08846c8c");

void sendClimaStatus(SClimaStatusOwner *self, int v)
{
    CHBTrace trace(&traceClimaStatus);
    trace.info(sClimaStatus, v);
    if (v == 0) {
        self->sent = 1;
        if (self->sink) {
            char *obj = resolveClima(self->handle);
            int temp = propValue(obj + 0x1a8);
            self->sink->vt[19](self->sink, temp);
            int on = (unsigned char)propByte(obj + 0x1bc) != 0;
            self->sink->vt[20](self->sink, on);
            int sync = propValue(obj + 0x22c);
            self->sink->vt[22](self->sink, sync);
            int air = propValue(obj + 0x1ec);
            self->sink->vt[23](self->sink, air);
            sendClima((SClimaOwner *)self);
            climaUnit = v;
            switch (propByte(obj + 0x1d4)) {
            case 0:
                self->sink->vtRef[24](self->sink, 0);
                break;
            case 1:
                self->sink->vtRef[24](self->sink, 1);
                break;
            case 2:
                self->sink->vtRef[24](self->sink, 2);
                break;
            case 3:
                self->sink->vtRef[24](self->sink, 3);
                break;
            }
        }
    }
}

struct SLightCopy {
    int pad[13];
    int handle;
    int ready;
    int pad2[2];
    int enabled;
};

extern const CHBTraceInfo traceLightCopy __asm__("d_09cfda98");
extern const char sLightCopy[] __asm__("s_0966798c");
char *resolveLight(int handle) __asm__("FUN_091f362e");
int setLightA(char *obj, int v) __asm__("FUN_088420dc");
int setLightB(char *obj, int v) __asm__("FUN_08842160");
int setLightC(char *obj, int v) __asm__("FUN_088421e4");
int setLightD(char *obj, int v) __asm__("FUN_08842268");
int setLightE(char *obj, int v) __asm__("FUN_08842120");
int setLightF(char *obj, int v) __asm__("FUN_088421a4");
int setLightG(char *obj, int v) __asm__("FUN_08842228");
int setLightH(char *obj, int v) __asm__("FUN_088422ac");
int setLightI(char *obj, unsigned char v) __asm__("FUN_088422ec");
int setLightOffset(char *obj, unsigned char v) __asm__("FUN_0884232c");
void applyLightOffset(SLightCopy *self, int v) __asm__("FUN_08843478");

void applyLightOffset(SLightCopy *self, int v)
{
    CHBTrace trace(&traceLightCopy);
    if (self->ready == 1 && self->enabled == 1) {
        trace.info(sLightCopy, v);
        char *obj = resolveLight(self->handle);
        setLightA(obj, propByte(obj + 0x1a8));
        setLightB(obj, propByte(obj + 0x1c0));
        setLightC(obj, propByte(obj + 0x1d8));
        setLightD(obj, propByte(obj + 0x1f0));
        setLightE(obj, propValue(obj + 0x208));
        setLightF(obj, propValue(obj + 0x21c));
        setLightG(obj, propValue(obj + 0x230));
        setLightH(obj, propValue(obj + 0x244));
        setLightI(obj, propByte(obj + 0x258));
        setLightOffset(obj, propByte(obj + 0x288));
        if (v < 0)
            setLightOffset(obj, v + 16);
        else
            setLightOffset(obj, v);
        commitSeat(obj, 0);
    }
}

extern const CHBTraceInfo traceLuftSend __asm__("d_09cfd984");
extern const char sLuftSend[] __asm__("s_09668518");
const char *luftZoneName(SLightCopy *self, int which) __asm__("FUN_0884568c");
int luftLevel(SLightCopy *self, unsigned int level) __asm__("FUN_08845c5c");
void sendKlimaLuftVerteilung(SLightCopy *self, int mode, int which, unsigned char level) __asm__("FUN_08845ca4");

void sendKlimaLuftVerteilung(SLightCopy *self, int mode, int which, unsigned char level)
{
    CHBTrace trace(&traceLuftSend);
    if (self->ready == 1 && self->enabled == 1) {
        char *obj = resolveLight(self->handle);
        char *clima = resolveClima(self->handle);
        setLightA(obj, propByte(obj + 0x1a8));
        setLightB(obj, propByte(obj + 0x1c0));
        setLightC(obj, propByte(obj + 0x1d8));
        setLightD(obj, propByte(obj + 0x1f0));
        setLightE(obj, propValue(obj + 0x208));
        setLightF(obj, propValue(obj + 0x21c));
        setLightG(obj, propValue(obj + 0x230));
        setLightH(obj, propValue(obj + 0x244));
        setLightI(obj, propByte(obj + 0x258));
        setLightOffset(obj, propByte(obj + 0x288));
        switch (mode) {
        case 0:
            if (level > 12)
                level = 12;
            setLightI(obj, level);
            break;
        case 1:
            trace.info(sLuftSend, luftZoneName(self, which), level);
            if ((unsigned int)(which - 1) <= 1 && (propByte(clima + 0x1d4) > 0 || climaUnit != 0))
                which = 5;
            switch (which) {
            case 1:
                setLightA(obj, luftLevel(self, level));
                if (!level)
                    setLightE(obj, 1);
                else
                    setLightE(obj, 0);
                break;
            case 2:
                setLightB(obj, luftLevel(self, level));
                if (!level)
                    setLightF(obj, 1);
                else
                    setLightF(obj, 0);
                break;
            case 3:
                setLightC(obj, luftLevel(self, level));
                if (!level)
                    setLightG(obj, 1);
                else
                    setLightG(obj, 0);
                break;
            case 4:
                setLightD(obj, luftLevel(self, level));
                if (!level)
                    setLightH(obj, 1);
                else
                    setLightH(obj, 0);
                break;
            case 5: {
                int v = luftLevel(self, level);
                setLightA(obj, v);
                setLightB(obj, v);
                if (!level) {
                    setLightE(obj, 1);
                    setLightF(obj, 1);
                } else {
                    setLightE(obj, 0);
                    setLightF(obj, 0);
                }
            }
            default:
                return;
            }
            break;
        default:
            return;
        }
        commitSeat(obj, 0);
    }
}

extern const CHBTraceInfo traceMirrorSel __asm__("d_09cfda5c");
extern const char sMirrorSel[] __asm__("s_09667abc");
char *resolveMirrorB(int handle) __asm__("FUN_091f36ba");
char *resolveMirrorC(int handle) __asm__("FUN_091f36ce");
int setMirrorSelB(char *obj, int v) __asm__("FUN_0884283c");
int setMirrorSelC(char *obj, int v) __asm__("FUN_08842a44");
void selectMirror(SSeatTarget *self, unsigned int which) __asm__("FUN_08843e04");

void selectMirror(SSeatTarget *self, unsigned int which)
{
    CHBTrace trace(&traceMirrorSel);
    trace.info(sMirrorSel, which);
    prepareMirror(self, 1);
    prepareMirror(self, 2);
    prepareMirror(self, 3);
    char *a = resolveMirror(self->handle);
    char *b = resolveMirrorB(self->handle);
    char *c = resolveMirrorC(self->handle);
    switch (which) {
    case 0:
        if (propByte(a + 0x1a8)) {
            setMirrorA(a, 0);
            commitSeat(a, 0);
        }
        if (propByte(b + 0x1a8)) {
            setMirrorSelB(b, 0);
            commitSeat(b, 0);
        }
        if (propByte(c + 0x1a8)) {
            setMirrorSelC(c, 0);
            commitSeat(c, 0);
        }
        return;
    case 1:
        setMirrorA(a, 1);
        commitSeat(a, 0);
        return;
    case 2:
        setMirrorSelB(b, 1);
        commitSeat(b, 0);
        return;
    case 3:
        setMirrorSelC(c, 1);
        commitSeat(c, 0);
        return;
    }
}

int clearKind5Field0(int obj, int v) __asm__("FUN_08848d40");
int clearKind5Field1(int obj, int v) __asm__("FUN_08848d98");
int clearKind5Field2(int obj, int v) __asm__("FUN_08848df0");
int clearKind5Field3(int obj, int v) __asm__("FUN_08848e48");
int clearKind5Field4(int obj, int v) __asm__("FUN_08848ea0");
int clearKind5Field5(int obj, int v) __asm__("FUN_08848ef8");
int clearKind5Field6(int obj, int v) __asm__("FUN_08848f50");
int clearKind5Field7(int obj, int v) __asm__("FUN_08848fa8");
int clearKind5Field8(int obj, int v) __asm__("FUN_08849000");
int clearKind5Field9(int obj, int v) __asm__("FUN_08849058");
int clearKind5Field10(int obj, int v) __asm__("FUN_088490b0");
int clearKind5Field11(int obj, int v) __asm__("FUN_08849108");
int clearKind5Field12(int obj, int v) __asm__("FUN_08849160");
int clearKind5Field13(int obj, int v) __asm__("FUN_088491b8");
int clearKind5Field14(int obj, int v) __asm__("FUN_08849210");
int clearKind5Field15(int obj, int v) __asm__("FUN_08849268");
int clearKind5Field16(int obj, int v) __asm__("FUN_088492c0");
int clearKind5Field17(int obj, int v) __asm__("FUN_08849318");
int clearKind5Field18(int obj, int v) __asm__("FUN_08849370");
int clearKind5Field19(int obj, int v) __asm__("FUN_088493c8");
int clearKind5Field20(int obj, int v) __asm__("FUN_08849420");
int clearKind5Field21(int obj, int v) __asm__("FUN_08849478");
int clearKind5Field22(int obj, int v) __asm__("FUN_088494d0");
int clearKind5Field23(int obj, int v) __asm__("FUN_08849528");
int clearKind5(SKindSender *self) __asm__("FUN_0884b840");

int clearKind5(SKindSender *self)
{
    if (self->ready == 0 || self->armed == 0)
        return 0;
    int obj = resolveKind5(self->target);
    clearKind5Field0(obj, 0);
    clearKind5Field1(obj, 0);
    clearKind5Field2(obj, 0);
    clearKind5Field3(obj, 0);
    clearKind5Field4(obj, 0);
    clearKind5Field5(obj, 0);
    clearKind5Field6(obj, 0);
    clearKind5Field7(obj, 0);
    clearKind5Field8(obj, 0);
    clearKind5Field9(obj, 0);
    clearKind5Field10(obj, 0);
    clearKind5Field11(obj, 0);
    clearKind5Field12(obj, 0);
    clearKind5Field13(obj, 0);
    clearKind5Field14(obj, 0);
    clearKind5Field15(obj, 0);
    clearKind5Field16(obj, 0);
    clearKind5Field17(obj, 0);
    clearKind5Field18(obj, 0);
    clearKind5Field19(obj, 0);
    clearKind5Field20(obj, 0);
    clearKind5Field21(obj, 0);
    clearKind5Field22(obj, 0);
    clearKind5Field23(obj, 0);
    clearSenderFlags(self);
    return 1;
}

extern const CHBTraceInfo traceAuxTimerAbs __asm__("d_09cfdad8");
extern const char sAuxTimerAbs[] __asm__("s_09669c20");
extern const char sAuxTimerCase1[] __asm__("s_09669c68");
extern const char sAuxTimerCase2[] __asm__("s_09669c80");
extern const char sAuxTimerCase3[] __asm__("s_09669c98");
extern const char sAuxTimerDefault[] __asm__("s_09669cb0");
void sendAuxTimerAbsolute(SKindSender *self, int timer, const SAuxTimerData &data) __asm__("FUN_0884b9a0");

void sendAuxTimerAbsolute(SKindSender *self, int timer, const SAuxTimerData &data)
{
    CHBTrace trace(&traceAuxTimerAbs);
    trace.info(sAuxTimerAbs, timer, data.year, data.month, data.day, data.hour, data.minute);
    if (clearKind5(self) == 1 && self->armed == 1) {
        int obj = resolveKind5(self->target);
        switch (timer) {
        case 1:
            trace.info(sAuxTimerCase1);
            clearKind5Field6(obj, (unsigned char)data.year);
            clearKind5Field7(obj, (unsigned char)data.month);
            clearKind5Field8(obj, (unsigned char)data.day);
            clearKind5Field9(obj, (unsigned char)data.hour);
            clearKind5Field10(obj, (unsigned char)data.minute);
            clearKind5Field11(obj, 0);
            markKindSent(self, 14);
            markKindSent(self, 15);
            markKindSent(self, 16);
            markKindSent(self, 17);
            markKindSent(self, 18);
            markKindSent(self, 19);
            break;
        case 2:
            trace.info(sAuxTimerCase2);
            clearKind5Field12(obj, (unsigned char)data.year);
            clearKind5Field13(obj, (unsigned char)data.month);
            clearKind5Field14(obj, (unsigned char)data.day);
            clearKind5Field15(obj, (unsigned char)data.hour);
            clearKind5Field16(obj, (unsigned char)data.minute);
            clearKind5Field17(obj, 0);
            markKindSent(self, 20);
            markKindSent(self, 21);
            markKindSent(self, 22);
            markKindSent(self, 23);
            markKindSent(self, 24);
            markKindSent(self, 25);
            break;
        case 3:
            trace.info(sAuxTimerCase3);
            clearKind5Field18(obj, (unsigned char)data.year);
            clearKind5Field19(obj, (unsigned char)data.month);
            clearKind5Field20(obj, (unsigned char)data.day);
            clearKind5Field21(obj, (unsigned char)data.hour);
            clearKind5Field22(obj, (unsigned char)data.minute);
            clearKind5Field23(obj, 0);
            markKindSent(self, 26);
            markKindSent(self, 27);
            markKindSent(self, 28);
            markKindSent(self, 29);
            markKindSent(self, 30);
            markKindSent(self, 31);
            break;
        default:
            trace.info(sAuxTimerDefault);
            return;
        }
        sendKind(self, 5);
        commitKind(obj, 0, -1);
    }
}

extern const CHBTraceInfo traceZoneTemp __asm__("d_09cfd990");
extern const char sZoneTemp[] __asm__("s_096684d0");
char *resolveZoneTemp(int handle) __asm__("FUN_091f361a");
int setZoneT1(char *obj, unsigned char v) __asm__("FUN_08841fdc");
int setZoneT2(char *obj, unsigned char v) __asm__("FUN_0884201c");
int setZoneT3(char *obj, unsigned char v) __asm__("FUN_0884205c");
int setZoneT4(char *obj, unsigned char v) __asm__("FUN_0884209c");
void applyZoneTemp(SZoneOwner *self, int which, int level) __asm__("FUN_08845a40");

void applyZoneTemp(SZoneOwner *self, int which, int level)
{
    CHBTrace trace(&traceZoneTemp);
    if (self->ready == 1 && self->enabledC == 1) {
        trace.info(sZoneTemp, zoneName(self, which), level);
        unsigned char temp = level * 5 + 55;
        char *obj = resolveZoneTemp(self->handle);
        char *clima = resolveClima(self->handle);
        if ((unsigned int)(which - 1) <= 1 && (propByte(clima + 0x1d4) > 0 || climaUnit != 0))
            which = 5;
        setZoneT1(obj, propByte(obj + 0x1a8));
        setZoneT2(obj, propByte(obj + 0x1c0));
        setZoneT3(obj, propByte(obj + 0x1d8));
        setZoneT4(obj, propByte(obj + 0x1f0));
        switch (which) {
        case 1:
            setZoneT1(obj, temp);
            break;
        case 2:
            setZoneT2(obj, temp);
            break;
        case 3:
            setZoneT3(obj, temp);
            break;
        case 4:
            setZoneT4(obj, temp);
            break;
        case 5:
            setZoneT1(obj, temp);
            setZoneT2(obj, temp);
            break;
        default:
            return;
        }
        commitSeat(obj, 0);
        trace.info(sZoneTemp, zoneName(self, which), temp);
    }
}

class SKlimaTempSink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void setTempA(int v);
    virtual void setTempB(int v);
    virtual void setTempLeft(int v);
    virtual void setTempRight(int v);
};

struct SKlimaTempOwner {
    int pad[4];
    SKlimaTempSink *sink;
    int pad1[8];
    int handle;
    int pad2[2];
    int received;
};

extern const CHBTraceInfo traceKlimaTemp __asm__("d_09cfda08");
extern const char sKlimaTempInvalid[] __asm__("s_096677ac");
extern const char sKlimaTemp[] __asm__("s_09667810");
extern int climaRegion __asm__("d_09a3bad8");
void processStatusKlimaTemperatur(SKlimaTempOwner *self, int error) __asm__("FUN_08842e4c");

void processStatusKlimaTemperatur(SKlimaTempOwner *self, int error)
{
    CHBTrace trace(&traceKlimaTemp);
    if (error == 0) {
        self->received = 1;
        if (carVariant != 3) {
            trace.info(sKlimaTempInvalid);
            return;
        }
        if (self->sink) {
            char *obj = resolveZoneTemp(self->handle);
            int a = ((unsigned char)propByte(resolveZoneTemp(self->handle) + 0x1a8) - 55) / 5;
            self->sink->setTempA(a);
            int b = ((unsigned char)propByte(obj + 0x1c0) - 55) / 5;
            self->sink->setTempB(b);
            int left = ((unsigned char)propByte(obj + 0x1d8) - 55) / 5;
            int right;
            if (climaRegion == 0) {
                if (left <= 5)
                    left = 0;
                else if (left > 21)
                    left = 21;
                else
                    left -= 5;
                self->sink->setTempLeft(left);
                right = ((unsigned char)propByte(obj + 0x1f0) - 55) / 5;
                if (right <= 5)
                    right = 0;
                else if (right > 21)
                    right = 21;
                else
                    right -= 5;
                self->sink->setTempRight(right);
            } else {
                left = ((unsigned char)propByte(obj + 0x1d8) - 55) / 5;
                right = ((unsigned char)propByte(obj + 0x1f0) - 55) / 5;
                self->sink->setTempLeft(left);
                self->sink->setTempRight(right);
            }
            trace.info(sKlimaTemp, left, right);
        }
    }
}

class ACCapabilities {
public:
    ACCapabilities();
    ~ACCapabilities();
    int econ;
    int airCirculation;
    int rearHandling;
    int solar;
    int setupButton;
    int indirectAirVentilation;
    int middleExhaustion;
    int syncMode;
    int present[8];
    int zone[8];
    int rearDefrost;
    int pad;
};

class SClimaMode {
public:
    SClimaMode();
    ~SClimaMode();
    int a;
    int b;
    int c;
};

class SKlimaConfigSink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void setMode(const SClimaMode &mode);
    virtual void setCapabilities(const ACCapabilities &caps);
};

struct SKlimaConfigState {
    int pad[3];
    int received;
    int pad2[3];
    int rearPresent;
};

struct SKlimaConfigOwner {
    int pad[4];
    SKlimaConfigSink *sink;
    int pad1[8];
    int handle;
    int pad2[2];
    SKlimaConfigState state;
};

extern const CHBTraceInfo traceKlimaConfig __asm__("d_09cfd9e4");
extern const char sKlimaConfig[] __asm__("s_09667d50");
extern const char sKlimaConfigInvalid[] __asm__("s_09667d80");
extern const char sKlimaConfigModel[] __asm__("s_09667ddc");
extern const char sCapEcon[] __asm__("s_09667e20");
extern const char sCapAirCirculation[] __asm__("s_09667e54");
extern const char sCapRearHandling[] __asm__("s_09667e8c");
extern const char sCapSolar[] __asm__("s_09667ec0");
extern const char sCapSetupButton[] __asm__("s_09667eec");
extern const char sCapIndirect[] __asm__("s_09667f20");
extern const char sCapMiddle[] __asm__("s_09667f60");
extern const char sCapSync[] __asm__("s_09667f98");
extern int klimaRegion __asm__("d_09a3bad8");
char *resolveKlimaConfig(int handle) __asm__("FUN_091f3656");
char *resolveKlimaRear(int handle) __asm__("FUN_091f3692");
void processStatusKlimaConfig(SKlimaConfigOwner *self, int error) __asm__("FUN_08844a7c");

void processStatusKlimaConfig(SKlimaConfigOwner *self, int error)
{
    CHBTrace trace(&traceKlimaConfig);
    trace.info(sKlimaConfig, error);
    if (error == 0) {
        SKlimaConfigState *st = &self->state;
        st->received = 1;
        if (self->sink) {
            char *obj = resolveKlimaConfig(self->handle);
            char *rear = resolveKlimaRear(self->handle);
            if (carVariant != 3) {
                trace.info(sKlimaConfigInvalid);
                return;
            }
            ACCapabilities caps;
            SClimaMode mode;
            caps.econ = propValue(obj + 0x1e4) ? 2 : 0;
            caps.airCirculation = propValue(obj + 0x1a8) ? 2 : 0;
            caps.rearHandling = propValue(obj + 0x1bc) ? 2 : 0;
            caps.solar = propValue(obj + 0x1d0) ? 2 : 0;
            caps.setupButton = propValue(obj + 0x224) ? 2 : 0;
            caps.indirectAirVentilation = propValue(obj + 0x238) ? 2 : 0;
            caps.middleExhaustion = propValue(obj + 0x210) ? 2 : 0;
            caps.syncMode = propByte(obj + 0x1f8) ? 2 : 0;
            trace.info(sKlimaConfigModel, klimaRegion);
            caps.present[7] = 1;
            caps.present[0] = 1;
            caps.present[6] = 1;
            caps.present[4] = 1;
            caps.present[5] = 1;
            caps.present[2] = 1;
            caps.present[1] = 1;
            caps.present[3] = 1;
            if (klimaRegion == 0) {
                caps.zone[7] = 0;
                caps.zone[0] = 1;
                caps.zone[6] = 1;
                caps.zone[4] = 1;
                caps.zone[5] = 1;
                caps.zone[2] = 0;
                caps.zone[1] = 0;
                caps.zone[3] = 0;
            } else if (klimaRegion == 4) {
                caps.zone[7] = 1;
                caps.zone[0] = 1;
                caps.zone[6] = 1;
                caps.zone[4] = 1;
                caps.zone[5] = 1;
                caps.zone[2] = 1;
                caps.zone[1] = 1;
                caps.zone[3] = 1;
            } else {
                caps.zone[7] = 0;
                caps.zone[0] = 0;
                caps.zone[6] = 0;
                caps.zone[4] = 0;
                caps.zone[5] = 0;
                caps.zone[2] = 0;
                caps.zone[1] = 0;
                caps.zone[3] = 0;
            }
            if (st->rearPresent == 1)
                caps.rearDefrost = propValue(rear + 0x20c) ? 2 : 0;
            trace.info(sCapEcon, caps.econ);
            trace.info(sCapAirCirculation, caps.airCirculation);
            trace.info(sCapRearHandling, caps.rearHandling);
            trace.info(sCapSolar, caps.solar);
            trace.info(sCapSetupButton, caps.setupButton);
            trace.info(sCapIndirect, caps.indirectAirVentilation);
            trace.info(sCapMiddle, caps.middleExhaustion);
            trace.info(sCapSync, caps.syncMode);
            self->sink->setCapabilities(caps);
            mode.a = 0;
            mode.b = 2;
            mode.c = 1;
            self->sink->setMode(mode);
        }
    }
}

struct SRearClimaOwner {
    int pad[4];
    SClimaSink *sink;
};

extern const CHBTraceInfo traceRearRange __asm__("d_09cfdac0");
extern const char sRearRange[] __asm__("s_09669b3c");
extern const char sRearUnitF[] __asm__("s_09669b28");
extern const char sRearUnitC[] __asm__("s_09669b34");
void sendRearRange(SRearClimaOwner *self, SClimaState *st, int fahrenheit) __asm__("FUN_0884b2f8");

void sendRearRange(SRearClimaOwner *self, SClimaState *st, int fahrenheit)
{
    CHBTrace trace(&traceRearRange);
    if (!fahrenheit)
        st->unit = 0;
    else
        st->unit = 1;
    if (st->unit == 0) {
        st->min = 15.5f;
        st->max = 28.5f;
        st->steps = 26;
    } else {
        st->min = 59.0f;
        st->max = 85.0f;
        st->steps = 26;
    }
    trace.info(sRearRange, st->unit ? sRearUnitF : sRearUnitC, (double)st->min, (double)st->max, st->steps);
    self->sink->vt[10](self->sink, *st);
}

class SLightState {
public:
    SLightState();
    ~SLightState();
    int level;
    int active;
    int mode;
};

struct SLightResetSink {
    union {
        void (**vt)(SLightResetSink *, int);
        void (**vtRef)(SLightResetSink *, const int &);
        void (**vtState)(SLightResetSink *, const SLightState &);
    };
};

struct SLightResetOwner {
    int pad[4];
    SLightResetSink *sink;
};

void resetLightSink(SLightResetOwner *self) __asm__("FUN_0884b0a8");

void resetLightSink(SLightResetOwner *self)
{
    if (self->sink) {
        int off = 0;
        self->sink->vt[8](self->sink, 0);
        self->sink->vt[9](self->sink, 0);
        self->sink->vtRef[13](self->sink, 0);
        self->sink->vtRef[14](self->sink, 0);
        SLightState st;
        st.level = off;
        st.active = !off;
        st.mode = off;
        self->sink->vtState[17](self->sink, st);
        st.level = off;
        st.active = !off;
        st.mode = off;
        self->sink->vtState[18](self->sink, st);
        self->sink->vt[37](self->sink, 0);
        self->sink->vt[38](self->sink, 0);
        self->sink->vt[41](self->sink, 0);
        self->sink->vt[42](self->sink, 0);
    }
}


class SLuftSink {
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
    virtual void setDistLeftUp(const int &v);
    virtual void setDistLeftMid(const int &v);
    virtual void setDistRightUp(const int &v);
    virtual void setDistRightMid(const int &v);
    virtual void setAirFlowLeft(const SLightState &st);
    virtual void setAirFlowRight(const SLightState &st);
    virtual void setAirFlowRearLeft(const SLightState &st);
    virtual void setAirFlowRearRight(const SLightState &st);
    virtual void v19();
    virtual void v20();
    virtual void setLayering(int v);
};

struct SLuftOwner {
    int pad[4];
    SLuftSink *sink;
    int pad1[8];
    int handle;
    int pad2[3];
    int received;
};

extern const CHBTraceInfo traceLuftVerteilung __asm__("d_09cfd9fc");
extern const char sLuftVerteilung[] __asm__("s_09668594");
extern const char sLuftSchichtung[] __asm__("s_096685cc");
extern const char sLuftMenge[] __asm__("s_09668610");
char *resolveLuft(int handle) __asm__("FUN_091f362e");
int remapLuft(SLuftOwner *self, unsigned int v) __asm__("FUN_08846094");
void processStatusKlimaLuftVerteilung(SLuftOwner *self, int error) __asm__("FUN_08846134");

void processStatusKlimaLuftVerteilung(SLuftOwner *self, int error)
{
    CHBTrace trace(&traceLuftVerteilung);
    if (error == 0) {
        self->received = 1;
        if (self->sink) {
            char *obj = resolveLuft(self->handle);
            if (trace.isEnabled(64))
                trace.debug(sLuftVerteilung, propByte(obj + 0x1a8), propByte(obj + 0x1c0));
            int a = remapLuft(self, (unsigned char)propByte(obj + 0x1a8));
            self->sink->setDistLeftUp(a);
            int b = remapLuft(self, (unsigned char)propByte(obj + 0x1c0));
            self->sink->setDistLeftMid(b);
            int c = remapLuft(self, (unsigned char)propByte(obj + 0x1d8));
            self->sink->setDistRightUp(c);
            int d = remapLuft(self, (unsigned char)propByte(obj + 0x1f0));
            self->sink->setDistRightMid(d);
            SLightState st;
            if (trace.isEnabled(64))
                trace.debug(sLuftSchichtung, (unsigned char)propByte(obj + 0x288));
            int layer = (unsigned char)propByte(obj + 0x288);
            if (layer > 7)
                layer -= 16;
            self->sink->setLayering(layer);
            if (trace.isEnabled(64))
                trace.debug(sLuftMenge, (unsigned char)propByte(obj + 0x258), (unsigned char)propByte(obj + 0x270));
            st.level = (unsigned char)propByte(obj + 0x258);
            st.mode = (unsigned char)propByte(obj + 0x270);
            st.active = propValue(obj + 0x2a0) != 0;
            self->sink->setAirFlowLeft(st);
            self->sink->setAirFlowLeft(st);
            self->sink->setAirFlowRight(st);
            self->sink->setAirFlowRearLeft(st);
            self->sink->setAirFlowRearRight(st);
        }
    }
}
struct SClimaUnitBits;

struct SClimaUnitOwner {
    int pad[5];
    int handle;
    int pad2[3];
    unsigned char which;
};

extern const CHBTraceInfo traceClimaUnit __asm__("d_09cfdb50");
extern const char sClimaUnitMismatch[] __asm__("s_09669f44");
extern const char sClimaUnitNotCoded[] __asm__("s_09669fa0");
const SClimaUnitBits *climaUnitBits(char *p) __asm__("FUN_0809baa4");
int dispatchClimaUnitBit(SClimaUnitOwner *self, const unsigned char *which, unsigned int idx, const SClimaUnitBits *bits, int e) __asm__("FUN_0884c288");
void sendClimaUnitRange(SClimaUnitOwner *self, SClimaState *st, int fahrenheit) __asm__("FUN_0884b2f8");
void onClimaUnit(SClimaUnitOwner *self) __asm__("FUN_0884c7b4");

void onClimaUnit(SClimaUnitOwner *self)
{
    CHBTrace trace(&traceClimaUnit);
    char *obj = resolveRange(self->handle);
    SClimaState st;
    const SClimaUnitBits *lb = climaUnitBits(obj + 0x1ac);
    unsigned char le = propByte(obj + 0x1f0);
    int left = dispatchClimaUnitBit(self, &self->which, 35, lb, le);
    const SClimaUnitBits *rb = climaUnitBits(obj + 0x1ac);
    unsigned char re = propByte(obj + 0x1f0);
    int right = dispatchClimaUnitBit(self, &self->which, 41, rb, re);
    if (((left != 0) & (right != 0)) != 0) {
        int l = propByte(obj + 0x478);
        int r = propByte(obj + 0x568);
        if ((unsigned char)l == (unsigned char)r)
            sendClimaUnitRange(self, &st, (unsigned char)propByte(obj + 0x568));
        else
            trace.info(sClimaUnitMismatch);
    } else if (((left == 0) & (right != 0)) != 0) {
        sendClimaUnitRange(self, &st, (unsigned char)propByte(obj + 0x568));
    } else if (((left != 0) & (right == 0)) != 0) {
        sendClimaUnitRange(self, &st, (unsigned char)propByte(obj + 0x478));
    } else {
        trace.info(sClimaUnitNotCoded);
    }
}

struct SAuxTimerSink {
    struct VT {
        void *pad[32];
        void (*setTimerBD)(SAuxTimerSink *self, int bd);
        void (*setTimerActive)(SAuxTimerSink *self, const int &timer);
        void *pad1[9];
        void (*setTimer1)(SAuxTimerSink *self, const SAuxTimerData &data);
        void (*setTimer2)(SAuxTimerSink *self, const SAuxTimerData &data);
        void (*setTimer3)(SAuxTimerSink *self, const SAuxTimerData &data);
    } *vt;
};

struct SAuxTimerOwner {
    int pad[4];
    SAuxTimerSink *sink;
    int pad1[8];
    int handle;
    int pad2[13];
    int timerA;
    int timerB;
    int timerC;
};

extern const CHBTraceInfo traceAuxTimerStatus __asm__("d_09cfd9cc");
extern const char sAuxTimerStatus1[] __asm__("s_096681c4");
extern const char sAuxTimerStatus2[] __asm__("s_09668228");
extern const char sAuxTimerStatus3[] __asm__("s_0966828c");
void processStatusTimer(SAuxTimerOwner *self, int error, int which) __asm__("FUN_08844ec8");

void processStatusTimer(SAuxTimerOwner *self, int error, int which)
{
    CHBTrace trace(&traceAuxTimerStatus);
    char *a = resolveMirror(self->handle);
    char *b = resolveMirror2(self->handle);
    char *c = resolveMirror3(self->handle);
    SAuxTimerData data;
    if (error == 0) {
        switch (which) {
        case 1:
            self->timerA = 1;
            if (self->sink) {
                data.hour = (unsigned char)propByte(a + 0x1c0);
                data.minute = (unsigned char)propByte(a + 0x1d8);
                data.day = (unsigned char)propByte(a + 0x208);
                data.month = (unsigned char)propByte(a + 0x220);
                data.year = auxTimerYear + (unsigned char)propByte(a + 0x238);
                self->sink->vt->setTimer1(self->sink, data);
                unsigned char bd = propByte(a + 0x250);
                self->sink->vt->setTimerBD(self->sink, bd);
                if (trace.isEnabled(64)) {
                    int status = propByte(a + 0x1a8);
                    unsigned char bd2 = propByte(a + 0x250);
                    trace.debug(sAuxTimerStatus1, data.hour, data.minute, data.day, data.month, data.year, status, bd2);
                }
            }
            break;
        case 2:
            self->timerB = 1;
            if (self->sink) {
                data.hour = (unsigned char)propByte(b + 0x1c0);
                data.minute = (unsigned char)propByte(b + 0x1d8);
                data.day = (unsigned char)propByte(b + 0x208);
                data.month = (unsigned char)propByte(b + 0x220);
                data.year = auxTimerYear + (unsigned char)propByte(b + 0x238);
                self->sink->vt->setTimer2(self->sink, data);
                unsigned char bd = propByte(b + 0x250);
                self->sink->vt->setTimerBD(self->sink, bd);
                if (trace.isEnabled(64)) {
                    int status = propByte(b + 0x1a8);
                    unsigned char bd2 = propByte(b + 0x250);
                    trace.debug(sAuxTimerStatus2, data.hour, data.minute, data.day, data.month, data.year, status, bd2);
                }
            }
            break;
        case 3:
            self->timerC = 1;
            if (self->sink) {
                data.hour = (unsigned char)propByte(c + 0x1c0);
                data.minute = (unsigned char)propByte(c + 0x1d8);
                data.day = (unsigned char)propByte(c + 0x208);
                data.month = (unsigned char)propByte(c + 0x220);
                data.year = auxTimerYear + (unsigned char)propByte(c + 0x238);
                self->sink->vt->setTimer3(self->sink, data);
                unsigned char bd = propByte(c + 0x250);
                self->sink->vt->setTimerBD(self->sink, bd);
                if (trace.isEnabled(64)) {
                    int status = propByte(c + 0x1a8);
                    unsigned char bd2 = propByte(c + 0x250);
                    trace.debug(sAuxTimerStatus3, data.hour, data.minute, data.day, data.month, data.year, status, bd2);
                }
            }
            break;
        }
        if (propByte(a + 0x1a8) == 1)
            self->sink->vt->setTimerActive(self->sink, 1);
        else if (propByte(b + 0x1a8) == 1)
            self->sink->vt->setTimerActive(self->sink, 2);
        else if (propByte(c + 0x1a8) == 1)
            self->sink->vt->setTimerActive(self->sink, 3);
        else
            self->sink->vt->setTimerActive(self->sink, 0);
    }
}
