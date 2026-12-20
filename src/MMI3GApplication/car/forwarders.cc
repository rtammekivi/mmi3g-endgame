/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN11CLazyWorkerC1EP10SLazyOwner=0x088878d8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10SPairValueC1ERKS_=0x0914467c _ZN10SPairValueD1Ev=0x09144690 _ZN9CCarAttrAC1ERKS_=0x08707990 _ZN9CCarAttrAD1Ev=0x087079a4 _ZN9CCarAttrBC1ERKS_=0x0870792c _ZN9CCarAttrBD1Ev=0x08707940 _ZN12CCarByteListC1Ev=0x08085636 _ZN12CCarByteListD1Ev=0x0808588c _ZN13CCarSubStatusC1Ev=0x0915fb94 _ZN13CCarSubStatusD1Ev=0x0915fc1e */
#include "CHBTrace.h"
void *operator new(unsigned int size) throw();

struct SLazyOwner;

class CLazyWorker {
public:
    CLazyWorker(SLazyOwner *owner);
    void handle(int v) __asm__("FUN_08888174");
    char data[84];
};

struct SLazyOwner {
    char pad[0x540];
    CLazyWorker *worker;
};

struct SRetry {
    int pad[6];
    int handle;
    int state;
    int waiting;
    int active;
};
struct SRetryOwner {
    char pad[0x198];
    int timer;
    char pad2[0x53c - 0x19c];
    SRetry retry;
};
struct SForward;
struct SKindSender;

struct SFanTarget {
    void (**vt)(SFanTarget *, int, int, int, int);
};

struct SFanOut {
    char pad[0x2f8];
    SFanTarget *first;
    SFanTarget *second;
};

struct SQueryTarget {
    void (**vt)(SQueryTarget *, int, int, int, int, const int &);
};

struct SQueryFanOut {
    char pad[0x2f8];
    SQueryTarget *first;
    SQueryTarget *second;
};

struct SCallList {
    int count;
};

struct SCallOwner {
    char pad[0x19c];
    int state;
    char pad2[0x1f4 - 0x1a0];
    SCallList calls;
    char pad3[0x22c - 0x1f8];
    int named;
    char pad4[0x37c - 0x230];
    int pending;
    char pad5[0x564 - 0x380];
    int notifier;
};

struct SMatchEntry {
    int key;
    int value[3];
};

struct SMatcher {
    void (**vt)(SMatcher *, const int *);
};
extern const CHBTraceInfo traceFanOut __asm__("d_09cfd88c");
extern int lastKindContext __asm__("d_09a3bab0");
void sendKindTo(SKindSender *self, int kind, int a, int b, int c, int d) __asm__("FUN_08845368");
void sendKindZero(SKindSender *self, int a, int b, int c, int d, const int &context) __asm__("FUN_08846a14");
void fanOut(SFanOut *self, int a, int b, int c, int d) __asm__("FUN_08841254");
void finishCalls(SCallOwner *self, int *pending) __asm__("FUN_0887e8ac");
int callAt(SCallList *calls, int i) __asm__("FUN_08788888");
void setNamed(int *named, int v) __asm__("FUN_085bd384");
void notifyNamed(int notifier, int *named) __asm__("FUN_088836f0");
void removeCall(SCallList *calls, int i, int n) __asm__("FUN_087889a4");
void nextCall(SCallOwner *self) __asm__("FUN_0887ea0c");
extern const CHBTraceInfo traceQueryFanOut __asm__("d_09cfd898");
void queryFanOut(SQueryFanOut *self, int a, int b, int c, int d) __asm__("FUN_088412dc");
extern SMatchEntry matchEntries[] __asm__("d_09cfe6e8");
extern const unsigned char matchEntryCount __asm__("d_09674970");
int keyEquals(const void *name, const void *key) __asm__("FUN_0806d7e8");
void selectMatch(SMatcher *self, const void *name) __asm__("FUN_08862884");
void forwardKind2(SForward *self, int a, int b, int c, int d, int e, int f) __asm__("FUN_0887e04c");
void forwardOther(SForward *self, int a, int b, int c, int d, int e, int f) __asm__("FUN_0887e238");
void forwardByKind(SForward *self, const int &kind, int a, int b, int c, int d, int e, int f) __asm__("FUN_0887e304");
void handleLazy(SLazyOwner *self, int v) __asm__("FUN_0887b12c");
int stopRetry(int handle) __asm__("FUN_088873d0");
void startTimer(int timer, int ms, int once) __asm__("FUN_08094afc");
void retryStep(SRetryOwner *self) __asm__("FUN_0887c91c");

void forwardByKind(SForward *self, const int &kind, int a, int b, int c, int d, int e, int f)
{
    if (kind == 2)
        forwardKind2(self, a, b, c, d, e, f);
    else
        forwardOther(self, a, b, c, d, e, f);
}

void handleLazy(SLazyOwner *self, int v)
{
    if (!self->worker)
        self->worker = new CLazyWorker(self);
    self->worker->handle(v);
}

void retryStep(SRetryOwner *self)
{
    SRetry &r = self->retry;
    if (r.active) {
        if (r.state == 2) {
            r.state = 3;
        } else if (!r.waiting) {
            stopRetry(r.handle);
            r.state = 2;
        } else {
            r.state = 1;
            startTimer(self->timer, 180000, 1);
        }
    }
}

void sendKindZero(SKindSender *self, int a, int b, int c, int d, const int &context)
{
    lastKindContext = context;
    sendKindTo(self, 0, a, b, c, d);
}

void fanOut(SFanOut *self, int a, int b, int c, int d)
{
    CHBTrace trace(&traceFanOut);
    self->first->vt[38](self->first, a, b, c, d);
    self->second->vt[38](self->second, a, b, c, d);
}

void selectMatch(SMatcher *self, const void *name)
{
    for (unsigned char i = 0; i < matchEntryCount; i++) {
        if (keyEquals(name, &matchEntries[i])) {
            self->vt[11](self, matchEntries[i].value);
            return;
        }
    }
    self->vt[11](self, matchEntries[0].value);
}

void queryFanOut(SQueryFanOut *self, int a, int b, int c, int d)
{
    CHBTrace trace(&traceQueryFanOut);
    self->first->vt[39](self->first, a, b, c, d, 0);
    self->second->vt[39](self->second, a, b, c, d, 0);
}

void nextCall(SCallOwner *self)
{
    SCallList *calls = &self->calls;
    if (!calls->count) {
        self->state = 0;
        finishCalls(self, &self->pending);
        return;
    }
    self->state = 3;
    int call = callAt(calls, 0);
    setNamed(&self->named, call);
    notifyNamed(self->notifier, &self->named);
    removeCall(calls, 0, 0);
}

struct SCodeList {
    int count;
};

struct SCodeOwner {
    char pad[0x53c];
    int peer;
    int pad2[9];
    int target;
};

const int &codeAt(const SCodeList *list, int i) __asm__("FUN_080d3950");
void onCodeDefault(int target, const SCodeList *list) __asm__("FUN_08883824");
void onCodeCancel(int target) __asm__("FUN_08883874");
void onCodeReject(int target, int peer) __asm__("FUN_088838b0");
void handleCodes(SCodeOwner *self, const SCodeList *list) __asm__("FUN_0887dc44");

void handleCodes(SCodeOwner *self, const SCodeList *list)
{
    if (list->count == 1) {
        int code = codeAt(list, 0);
        if (code != -3) {
            if (code == -2) {
                onCodeReject(self->target, self->peer);
                return;
            }
        } else {
            onCodeCancel(self->target);
            return;
        }
    }
    onCodeDefault(self->target, list);
}

class SPairValue {
public:
    SPairValue(const SPairValue &o);
    ~SPairValue();
    int d[5];
};

struct SPairSink {
    void (**vt)(SPairSink *, int, SPairValue);
};

struct SPairOwner {
    char pad[0x2f8];
    SPairSink *first;
    SPairSink *second;
};

extern const CHBTraceInfo tracePairSinks __asm__("d_09cfd790");
void sendPairBoth(SPairOwner *self, const int &key, const SPairValue &v) __asm__("FUN_08840e8c");

void sendPairBoth(SPairOwner *self, const int &key, const SPairValue &v)
{
    CHBTrace trace(&tracePairSinks);
    self->first->vt[28](self->first, key, v);
    self->second->vt[28](self->second, key, v);
}

struct SFanSink {
    void (**vt)(SFanSink *, int, int, int, int, int);
};

struct SFanOwner {
    char pad[0x2f8];
    SFanSink *first;
    SFanSink *second;
};

extern const CHBTraceInfo traceFanFlag __asm__("d_09cfd79c");
extern const char sFanFlag[] __asm__("s_09666850");
extern const CHBTraceInfo traceFanFive __asm__("d_09cfd73c");
void fanFour40(SFanOwner *self, int a, int b, int c, int d) __asm__("FUN_08841378");
void fanFour(SFanOwner *self, int a, int b, int c, int d) __asm__("FUN_088413d8");
void fanFlag(SFanOwner *self, const int &v) __asm__("FUN_08841500");
void fanFive(SFanOwner *self, int a, int b, int c, int d, int e) __asm__("FUN_088415c0");

void fanFour40(SFanOwner *self, int a, int b, int c, int d)
{
    ((void (*)(SFanSink *, int, int, int, int))self->first->vt[40])(self->first, a, b, c, d);
    ((void (*)(SFanSink *, int, int, int, int))self->second->vt[40])(self->second, a, b, c, d);
}

void fanFour(SFanOwner *self, int a, int b, int c, int d)
{
    ((void (*)(SFanSink *, int, int, int, int))self->first->vt[41])(self->first, a, b, c, d);
    ((void (*)(SFanSink *, int, int, int, int))self->second->vt[41])(self->second, a, b, c, d);
}

void fanFlag(SFanOwner *self, const int &v)
{
    CHBTrace trace(&traceFanFlag);
    trace.info(sFanFlag, v);
    ((void (*)(SFanSink *, int))self->first->vt[21])(self->first, v != 0);
    ((void (*)(SFanSink *, int))self->second->vt[21])(self->second, v != 0);
}

void fanFive(SFanOwner *self, int a, int b, int c, int d, int e)
{
    CHBTrace trace(&traceFanFive);
    self->first->vt[39](self->first, a, b, c, d, e);
    self->second->vt[39](self->second, a, b, c, d, e);
}

struct SClimaRouter {
    int pad[14];
    int ready;
};

struct SCarMsg {
    char pad[26];
    unsigned short id;
};

void onClimaStatus(SClimaRouter *self, int data) __asm__("FUN_0884444c");
void onClimaTemps(SClimaRouter *self, int data) __asm__("FUN_08842e4c");
void onClimaAir(SClimaRouter *self, int data) __asm__("FUN_08846134");
void onClimaZones(SClimaRouter *self, int data) __asm__("FUN_08846c8c");
void onClimaRear(SClimaRouter *self, int data) __asm__("FUN_08844a7c");
void onClimaSeat(SClimaRouter *self, int data) __asm__("FUN_08844158");
void onClimaSeatHeat(SClimaRouter *self, int data) __asm__("FUN_0884423c");
void onClimaSeatVent(SClimaRouter *self, int data) __asm__("FUN_08844d1c");
void onClimaPropsA(SClimaRouter *self, int data) __asm__("FUN_08844280");
void onClimaPropsB(SClimaRouter *self, int data) __asm__("FUN_0884434c");
void onClimaAux(SClimaRouter *self, int data) __asm__("FUN_08845250");
void onClimaProfile(SClimaRouter *self, int data, int profile) __asm__("FUN_08844ec8");
void routeClima(SClimaRouter *self, const SCarMsg *msg, int data) __asm__("FUN_08846de8");

void routeClima(SClimaRouter *self, const SCarMsg *msg, int data)
{
    if (self->ready == 1) {
        switch (msg->id) {
        case 0x405:
            onClimaStatus(self, data);
            break;
        case 0x406:
            onClimaTemps(self, data);
            break;
        case 0x407:
            onClimaAir(self, data);
            break;
        case 0x408:
            onClimaZones(self, data);
            break;
        case 0x409:
            onClimaRear(self, data);
            break;
        case 0x410:
            onClimaSeat(self, data);
            break;
        case 0x411:
            onClimaSeatHeat(self, data);
            break;
        case 0x412:
            onClimaSeatVent(self, data);
            break;
        case 0x414:
            onClimaProfile(self, data, 1);
            break;
        case 0x415:
            onClimaProfile(self, data, 2);
            break;
        case 0x416:
            onClimaProfile(self, data, 3);
            break;
        case 0x420:
            onClimaPropsA(self, data);
            break;
        case 0x421:
            onClimaPropsB(self, data);
            break;
        case 0x422:
            onClimaAux(self, data);
            break;
        }
    }
}

struct SCodeSink {
    void (**vt)(SCodeSink *, const int &);
};

struct SCodeFan {
    char pad[0x250];
    SCodeSink *first;
    SCodeSink *second;
};

extern const CHBTraceInfo traceCodeFan __asm__("d_09cfe398");
extern const char sCodeFan[] __asm__("s_09672108");
const char *codeName(int code) __asm__("FUN_08865068");
void fanCode(SCodeFan *self, const int &code) __asm__("FUN_0885d284");

void fanCode(SCodeFan *self, const int &code)
{
    CHBTrace trace(&traceCodeFan);
    trace.info(sCodeFan, codeName(code));
    self->first->vt[16](self->first, code);
    self->second->vt[16](self->second, code);
}

struct SNamedEntry {
    char name[4];
    int value[3];
};

struct SNamedTarget {
    void (**vt)(SNamedTarget *, const int *);
};

extern const unsigned char namedCount __asm__("s_09674970");
extern SNamedEntry namedTable[] __asm__("d_09cfe6e8");
int sameName(const char *a, const char *b) __asm__("FUN_0806d7e8");
void selectNamed(SNamedTarget *self, const char *name) __asm__("FUN_0885f240");

void selectNamed(SNamedTarget *self, const char *name)
{
    for (unsigned char i = 0; i < namedCount; i++) {
        if (sameName(name, namedTable[i].name)) {
            self->vt[11](self, namedTable[i].value);
            return;
        }
    }
    self->vt[11](self, namedTable[0].value);
}

struct SFlags4 {
    int a;
    int b;
    int c;
    int d;
};

struct SFlags4Sink {
    void (**vt)(SFlags4Sink *, const SFlags4 &);
};

struct SFlags4Fan {
    char pad[0x2c8];
    SFlags4Sink *first;
    SFlags4Sink *second;
};

extern const CHBTraceInfo traceFlags4Fan __asm__("d_09cfdc78");
extern const char sFlags4Fan[] __asm__("s_0966b3c4");
extern const char *sTrueName __asm__("d_09a3baec");
extern const char *sFalseName __asm__("d_09a3baf0");
void fanFlags4(SFlags4Fan *self, const SFlags4 &f) __asm__("FUN_0884e998");

void fanFlags4(SFlags4Fan *self, const SFlags4 &f)
{
    CHBTrace trace(&traceFlags4Fan);
    trace.info(sFlags4Fan, !f.a ? sFalseName : sTrueName, !f.b ? sFalseName : sTrueName, !f.c ? sFalseName : sTrueName,
               !f.d ? sFalseName : sTrueName);
    self->first->vt[19](self->first, f);
    self->second->vt[19](self->second, f);
}

struct SLightRouter {
    int pad[5];
    int ready;
};

struct SLightMsg {
    char pad[26];
    unsigned short id;
    int pad2;
    int arg;
};

extern const CHBTraceInfo traceLightRouter __asm__("d_09cfe5f4");
extern const char sLightRouterUnknown[] __asm__("s_0967405c");
void onLightA(SLightRouter *self, int arg, int data) __asm__("FUN_08864244");
void onLightB(SLightRouter *self, int data) __asm__("FUN_08862edc");
void onLightC(SLightRouter *self, int arg, int data) __asm__("FUN_08863d60");
void onLightD(SLightRouter *self, int arg, int data) __asm__("FUN_0886396c");
void onLightE(SLightRouter *self, int data) __asm__("FUN_08862f24");
void onLightF(SLightRouter *self, int arg, int data) __asm__("FUN_08863358");
void routeLight(SLightRouter *self, const SLightMsg *msg, int data) __asm__("FUN_08864698");

void routeLight(SLightRouter *self, const SLightMsg *msg, int data)
{
    CHBTrace trace(&traceLightRouter);
    if (self->ready == 1) {
        switch (msg->id) {
        case 0x425:
            onLightA(self, msg->arg, data);
            break;
        case 0x427:
            onLightB(self, data);
            break;
        case 0x42a:
            onLightC(self, msg->arg, data);
            break;
        case 0x42c:
            onLightD(self, msg->arg, data);
            break;
        case 0x42e:
            onLightE(self, data);
            break;
        case 0x42f:
            onLightF(self, msg->arg, data);
            break;
        default:
            trace.warning(sLightRouterUnknown, msg->id);
            break;
        }
    }
}

extern const CHBTraceInfo traceKeyCheck __asm__("d_09cfe1b8");
extern const char sKeyCheck[] __asm__("s_09670594");
extern const char sKeyNoMatch[] __asm__("s_096705cc");
extern const char sKeyNoSlot[] __asm__("s_096705e4");
extern const char sKeyBoth[] __asm__("s_096705f8");
extern const char sKeyOne[] __asm__("s_09670614");
int matchKey(void *self, int a, int b) __asm__("FUN_0885a508");
int hasKeySlot(void *self, const unsigned char *slot) __asm__("FUN_0885a554");
int keySlotUsed(void *self, const unsigned char *slot) __asm__("FUN_0885a5b4");
void checkKey(void *self, int a, int b, const unsigned char *slot, int *out, int both) __asm__("FUN_0885a5c8");

void checkKey(void *self, int a, int b, const unsigned char *slot, int *out, int both)
{
    CHBTrace trace(&traceKeyCheck);
    trace.info(sKeyCheck, a, *slot, both);
    int r = matchKey(self, a, b);
    if (r == 0) {
        trace.info(sKeyNoMatch);
        *out = 0;
        return;
    }
    if (hasKeySlot(self, slot) == 0) {
        trace.info(sKeyNoSlot);
        return;
    }
    if (keySlotUsed(self, slot) && both) {
        trace.info(sKeyBoth);
        *out = 2;
    } else {
        trace.info(sKeyOne);
        *out = 1;
    }
}

struct SChimeBody {
    char pad[6];
    unsigned short id;
    int pad2;
    int arg;
};

struct SChimeMsg {
    int pad[5];
    SChimeBody body;
};

struct SChimeRouter {
    int pad[9];
    int ready;
};

extern const CHBTraceInfo traceChimeRouter __asm__("d_09cfdf78");
extern const char sChimeRouterUnknown[] __asm__("s_0966e2e4");
void onChime411(SChimeRouter *self, int arg, int data) __asm__("FUN_0885616c");
void onChime415(SChimeRouter *self, int data) __asm__("FUN_088548f4");
void onChime416(SChimeRouter *self, int data) __asm__("FUN_0885493c");
void onChime41f(SChimeRouter *self, int arg, int data) __asm__("FUN_08855dc0");
void onChime421(SChimeRouter *self, int arg, int data) __asm__("FUN_08855750");
void onChime428(SChimeRouter *self, int arg, int data) __asm__("FUN_088551e4");
void routeChime(SChimeRouter *self, const SChimeMsg *msg, int data) __asm__("FUN_08856a80");

void routeChime(SChimeRouter *self, const SChimeMsg *msg, int data)
{
    CHBTrace trace(&traceChimeRouter);
    if (self->ready == 1) {
        const SChimeBody &b = msg->body;
        switch (msg->body.id) {
        case 0x411:
            onChime411(self, b.arg, data);
            break;
        case 0x415:
            onChime415(self, data);
            break;
        case 0x416:
            onChime416(self, data);
            break;
        case 0x41f:
            onChime41f(self, b.arg, data);
            break;
        case 0x421:
            onChime421(self, b.arg, data);
            break;
        case 0x428:
            onChime428(self, b.arg, data);
            break;
        default:
            trace.warning(sChimeRouterUnknown, msg->body.id);
            break;
        }
    }
}

struct SPersistBroker {
    char pad[0x94];
    int result;
    long long key;
    int error;
    int value;
    const int &resultRef() const { return result; }
    const long long &keyRef() const { return key; }
    const int &errorRef() const { return error; }
    const int &valueRef() const { return value; }
    void detach(void *client) __asm__("FUN_08719618");
    void requestReadInt(int nameSpace, long long key) __asm__("FUN_087196d0");
};

struct SPersistMsg {
    int pad[7];
    int type;
};

struct SPersistLink {
    int pad[6];
    int owner;
    SPersistBroker *broker;
};

struct SPersistOwner {
    char pad[0x23c];
    SPersistLink link;
};

extern const CHBTraceInfo tracePersistRead __asm__("d_09cfe35c");
extern const char sPersistRequested[] __asm__("s_09671f28");
extern int persistFlags __asm__("d_09a3bb18");
extern bool persistRequested __asm__("d_09a3bb1c");
extern unsigned char persistSeen __asm__("d_09a3bb1d");
extern int persistResult __asm__("d_09a3bb30");
void applyPersistFlags(int owner) __asm__("FUN_0885f99c");
void onPersistRead(SPersistOwner *self, const SPersistMsg *msg) __asm__("FUN_0885cae4");

void onPersistRead(SPersistOwner *self, const SPersistMsg *msg)
{
    CHBTrace trace(&tracePersistRead);
    if (msg->type == (int)0x80000001) {
        SPersistBroker *b = self->link.broker;
        int result = b->resultRef();
        long long key = b->keyRef();
        int value = b->valueRef();
        int error = b->errorRef();
        if ((error == 0) & (result == 3)) {
            switch (key) {
            case 0x100002:
                persistFlags |= value != 0;
                persistSeen |= 1;
                break;
            case 0x100006:
                if (!value)
                    persistFlags |= 2;
                persistSeen |= 2;
                break;
            }
            if (persistSeen == 3) {
                SPersistLink &l = self->link;
                persistResult = persistFlags;
                applyPersistFlags(l.owner);
                l.broker->detach((char *)self + 0x240);
            }
        }
        if (!persistRequested) {
            SPersistLink &l = self->link;
            if (l.broker) {
                l.broker->requestReadInt(3, 0x100006);
                l.broker->requestReadInt(3, 0x100002);
                trace.info(sPersistRequested);
            }
            persistRequested = true;
        }
    }
}

struct SPersistTarget {
    void (**vt)(SPersistTarget *);
};

struct SPersistLinkB {
    int pad[3];
    void *state;
    SPersistTarget *target;
    SPersistBroker *broker;
};

struct SPersistOwnerB {
    char pad[0x2bc];
    SPersistLinkB link;
};

extern const CHBTraceInfo tracePersistReadB __asm__("d_09cfdc00");
extern const char sPersistRequestedB[] __asm__("s_0966b0ac");
extern unsigned char persistFlagsB __asm__("d_09a3baf4");
extern bool persistRequestedB __asm__("d_09a3baf5");
extern unsigned char persistSeenB __asm__("d_09a3baf6");
extern int persistResultB __asm__("d_09a3bb0c");
void setPersistState(void *state, const int &v) __asm__("FUN_08856b8c");
void onPersistReadB(SPersistOwnerB *self, const SPersistMsg *msg) __asm__("FUN_0884e07c");

void onPersistReadB(SPersistOwnerB *self, const SPersistMsg *msg)
{
    CHBTrace trace(&tracePersistReadB);
    if (msg->type == (int)0x80000001) {
        SPersistBroker *b = self->link.broker;
        int result = b->resultRef();
        long long key = b->keyRef();
        int value = b->valueRef();
        int error = b->errorRef();
        if ((error == 0) & (result == 3)) {
            switch (key) {
            case 0x100002: {
                persistFlagsB |= value != 0;
                persistSeenB |= 1;
                setPersistState(self->link.state, !value);
                break;
            }
            case 0x100006:
                if (!value)
                    persistFlagsB |= 2;
                persistSeenB |= 2;
                break;
            }
            if (persistSeenB == 3) {
                SPersistLinkB &l = self->link;
                persistResultB = persistFlagsB;
                l.target->vt[35](l.target);
                l.broker->detach((char *)self + 0x2b8);
            }
        }
        if (!persistRequestedB) {
            SPersistLinkB &l = self->link;
            if (l.broker) {
                l.broker->requestReadInt(3, 0x100002);
                l.broker->requestReadInt(3, 0x100006);
                trace.info(sPersistRequestedB);
            }
            persistRequestedB = true;
        }
    }
}

struct SClimaPersistLink {
    int pad;
    SPersistBroker *broker;
};

struct SClimaPersist {
    int pad[16];
    int temps;
    int pad2;
    int zones;
    int rear;
    int pad3[11];
    SClimaPersistLink link;
};

extern const CHBTraceInfo traceClimaPersist __asm__("d_09cfd930");
extern const char sClimaPersistRequested[] __asm__("s_0966876c");
extern int climaPersistValue __asm__("d_09a3bad8");
extern int climaPersistOn __asm__("d_09a3badc");
extern unsigned char climaPersistSeen __asm__("d_09a3bae0");
extern bool climaPersistRequested __asm__("d_09a3bab9");
void onClimaPersistRead(SClimaPersist *self, const SPersistMsg *msg) __asm__("FUN_08846f28");

void onClimaPersistRead(SClimaPersist *self, const SPersistMsg *msg)
{
    CHBTrace trace(&traceClimaPersist);
    if (msg->type == (int)0x80000001) {
        SPersistBroker *b = self->link.broker;
        int result = b->resultRef();
        long long key = b->keyRef();
        int value = b->valueRef();
        int error = b->errorRef();
        if ((error == 0) & (result == 3)) {
            switch (key) {
            case 0x100002:
                climaPersistOn = value != 0;
                climaPersistSeen |= 1;
                break;
            case 0x100006:
                climaPersistValue = value;
                climaPersistSeen |= 2;
                break;
            }
            if (climaPersistSeen == 3) {
                if (self->rear)
                    onClimaRear((SClimaRouter *)self, 0);
                if (self->zones)
                    onClimaZones((SClimaRouter *)self, 0);
                if (self->temps)
                    onClimaTemps((SClimaRouter *)self, 0);
                self->link.broker->detach((char *)self + 36);
            }
        }
        if (!climaPersistRequested) {
            SClimaPersistLink &l = self->link;
            if (l.broker) {
                l.broker->requestReadInt(3, 0x100006);
                l.broker->requestReadInt(3, 0x100002);
                trace.info(sClimaPersistRequested);
            }
            climaPersistRequested = true;
        }
    }
}

struct SClearOwner {
    int pad[5];
    int enabled;
    int handle;
    int pad2;
    int connected;
};

int resolveClearObj(int handle) __asm__("FUN_091e45f6");
int clearField0(int obj, int v) __asm__("FUN_08860e68");
int clearField1(int obj, int v) __asm__("FUN_08860ec0");
int clearField2(int obj, int v) __asm__("FUN_08860f18");
int clearField3(int obj, int v) __asm__("FUN_08860f70");
int clearField4(int obj, int v) __asm__("FUN_08860fc8");
int clearField5(int obj, int v) __asm__("FUN_08861020");
int clearField6(int obj, int v) __asm__("FUN_08861078");
int clearField7(int obj, int v) __asm__("FUN_088610d0");
int clearField8(int obj, int v) __asm__("FUN_08861128");
int clearField9(int obj, int v) __asm__("FUN_08861180");
int clearField10(int obj, int v) __asm__("FUN_088611d8");
int clearField11(int obj, int v) __asm__("FUN_08861230");
int clearField12(int obj, int v) __asm__("FUN_08861288");
int clearField13(int obj, int v) __asm__("FUN_088612e0");
int clearField14(int obj, int v) __asm__("FUN_08861338");
int clearField15(int obj, int v) __asm__("FUN_08861390");
int clearField16(int obj, int v) __asm__("FUN_088613e8");
int clearField17(int obj, int v) __asm__("FUN_08861440");
int clearField18(int obj, int v) __asm__("FUN_08861498");
int clearField19(int obj, int v) __asm__("FUN_088614f0");
int clearField20(int obj, int v) __asm__("FUN_08861548");
int clearField21(int obj, int v) __asm__("FUN_088615a0");
int clearField22(int obj, int v) __asm__("FUN_088615f8");
int clearField23(int obj, int v) __asm__("FUN_08861650");
int clearField24(int obj, int v) __asm__("FUN_088616a8");
int clearField25(int obj, int v) __asm__("FUN_08861700");
int clearField26(int obj, int v) __asm__("FUN_08861758");
int clearField27(int obj, int v) __asm__("FUN_088617b0");
int clearField28(int obj, int v) __asm__("FUN_08861808");
int clearField29(int obj, int v) __asm__("FUN_08861860");
void clearDone(SClearOwner *self) __asm__("FUN_08861f10");
int clearAll(SClearOwner *self) __asm__("FUN_0886217c");

int clearAll(SClearOwner *self)
{
    if (!self->enabled || !self->connected)
        return 0;
    int obj = resolveClearObj(self->handle);
    clearField0(obj, 0);
    clearField1(obj, 0);
    clearField2(obj, 0);
    clearField3(obj, 0);
    clearField4(obj, 0);
    clearField5(obj, 0);
    clearField6(obj, 0);
    clearField7(obj, 0);
    clearField8(obj, 0);
    clearField9(obj, 0);
    clearField10(obj, 0);
    clearField11(obj, 0);
    clearField12(obj, 0);
    clearField13(obj, 0);
    clearField14(obj, 0);
    clearField15(obj, 0);
    clearField16(obj, 0);
    clearField17(obj, 0);
    clearField18(obj, 0);
    clearField19(obj, 0);
    clearField20(obj, 0);
    clearField21(obj, 0);
    clearField22(obj, 0);
    clearField23(obj, 0);
    clearField24(obj, 0);
    clearField25(obj, 0);
    clearField26(obj, 0);
    clearField27(obj, 0);
    clearField28(obj, 0);
    clearField29(obj, 0);
    clearDone(self);
    return 1;
}

struct SSubListener {
    void (**vt)(SSubListener *, int);
};

struct SSubState {
    char pad[20];
    int handle;
    char pad2[40 - 24];
    int pending;
    char pad3[52 - 44];
    int armed;
};

struct SSubOwner {
    int pad[5];
    SSubListener listener;
    char pad2[0x1fc - 24];
    SSubState state;
};

extern const CHBTraceInfo traceSubOwner __asm__("d_09cff078");
extern const char sSubOwner[] __asm__("s_0967c7fc");
int resolveSubObj(int handle) __asm__("FUN_091f7a26");
int subPropByte(char *p) __asm__("FUN_0809d03c");
void onSubState(SSubOwner *self, int v) __asm__("FUN_08872984");

void onSubState(SSubOwner *self, int v)
{
    CHBTrace trace(&traceSubOwner);
    if (v == 0) {
        trace.info(sSubOwner);
        SSubState &s = self->state;
        s.armed = 1;
        char *obj = (char *)resolveSubObj(s.handle);
        unsigned char on = subPropByte(obj + 0x1a8);
        SSubListener *l = &self->listener;
        if (on)
            l->vt[21](l, 1);
        else
            l->vt[21](l, 0);
    }
}

struct SCarKey {
    SCarKey &operator=(const SCarKey &k) __asm__("FUN_085be3e0");
    int m[4];
};

struct SKeyQueue {
    char pad[40];
    void *sink;
};

struct SKeyHolder {
    char pad[0x22c];
    SCarKey key;
    char pad2[0x53c - 0x22c - sizeof(SCarKey)];
    SKeyQueue queue;
};

long long carKeyValue(const SCarKey *k) __asm__("FUN_085bd450");
void clearCarKey(SCarKey *k) __asm__("FUN_085be108");
void postKeyState(SKeyHolder *self, const int &state, const SCarKey *k) __asm__("FUN_0887abb0");
void prepareKey(SCarKey *k) __asm__("FUN_0887d2c4");
int keyNeedsSync(SKeyHolder *self) __asm__("FUN_0887a840");
void syncKey(SKeyHolder *self, const SCarKey *k) __asm__("FUN_0887d34c");
void queueKey(void *sink, SKeyQueue *queue, const SCarKey *k) __asm__("FUN_08883740");
void setCarKey(SKeyHolder *self, const SCarKey &k) __asm__("FUN_0887d430");

void setCarKey(SKeyHolder *self, const SCarKey &k)
{
    SCarKey *key = &self->key;
    *key = k;
    if (carKeyValue(key) == 0) {
        clearCarKey(key);
        postKeyState(self, 2, key);
        return;
    }
    prepareKey(key);
    if (keyNeedsSync(self))
        syncKey(self, key);
    queueKey(self->queue.sink, &self->queue, key);
}

struct SLightRouter2 {
    int pad[5];
    int ready;
};

extern const CHBTraceInfo traceLightRouter2 __asm__("d_09cfea9c");
extern const char sLightRouter2Unknown[] __asm__("s_09676f54");
void onLight417(SLightRouter2 *self, int arg, int data) __asm__("FUN_08869f4c");
void onLight419(SLightRouter2 *self, int arg, int data) __asm__("FUN_08869ad4");
void routeLight2(SLightRouter2 *self, const SChimeMsg *msg, int data) __asm__("FUN_0886a5b4");

void routeLight2(SLightRouter2 *self, const SChimeMsg *msg, int data)
{
    CHBTrace trace(&traceLightRouter2);
    if (self->ready == 1) {
        const SChimeBody &b = msg->body;
        switch (msg->body.id) {
        case 0x417:
            onLight417(self, b.arg, data);
            break;
        case 0x419:
            onLight419(self, b.arg, data);
            break;
        default:
            trace.warning(sLightRouter2Unknown, msg->body.id);
            break;
        }
    }
}

struct SNamedService {
    int pad[25];
    unsigned value;
    int pad2;
    int state;
    const unsigned &valueRef() const { return value; }
};

struct SServiceEvent {
    int pad[6];
    int id;
    int kind;
};

struct SServiceFlagOwner {
    char pad[0x259];
    bool flag;
};

extern const CHBTraceInfo traceServiceFlag __asm__("d_09cff000");
extern const char sServiceFlagName[] __asm__("s_0967cbfc");
extern const char sServiceFlag[] __asm__("s_0967cc10");
extern const char sServiceFlagBad[] __asm__("s_0967cc48");
SNamedService *findNamedService(const char *name) __asm__("FUN_091b7230");
void onServiceFlag(SServiceFlagOwner *self, const SServiceEvent *e) __asm__("FUN_08873a44");

void onServiceFlag(SServiceFlagOwner *self, const SServiceEvent *e)
{
    CHBTrace trace(&traceServiceFlag);
    if (e->id == 0x202 && e->kind == (int)0xc0000000) {
        SNamedService *s = findNamedService(sServiceFlagName);
        int state = s->state;
        unsigned v = s->valueRef();
        if (state == 2) {
            trace.info(sServiceFlag, v);
            switch (v) {
            case 2:
            case 3:
                self->flag = 1;
                break;
            case 0:
            case 1:
                self->flag = 0;
                break;
            default:
                trace.error(sServiceFlagBad);
                break;
            }
        }
    }
}

extern const CHBTraceInfo traceSubLevel __asm__("d_09cff09c");
extern const char sSubLevel[] __asm__("s_0967c944");
int resolveSubLevel(int handle) __asm__("FUN_091f7a62");
void onSubLevel(SSubOwner *self, int v) __asm__("FUN_08872f20");

void onSubLevel(SSubOwner *self, int v)
{
    CHBTrace trace(&traceSubLevel);
    if (v == 0) {
        if (trace.isEnabled(64))
            trace.debug(sSubLevel, subPropByte((char *)resolveSubLevel(self->state.handle) + 0x1a8));
        SSubState &s = self->state;
        s.pending = 1;
        unsigned level = subPropByte((char *)resolveSubLevel(s.handle) + 0x1a8);
        SSubListener *l = &self->listener;
        if (level <= 1)
            l->vt[12](l, 0);
        else
            l->vt[12](l, 1);
    }
}

extern const CHBTraceInfo traceRetryRequest __asm__("d_09cff33c");
extern const char sRetryRequestBad[] __asm__("s_09680f20");
void postRetryState(SRetryOwner *self, const int &state) __asm__("FUN_0887be60");
void onRetryRequest(SRetryOwner *self, const int &req) __asm__("FUN_0887bedc");

void onRetryRequest(SRetryOwner *self, const int &req)
{
    CHBTrace trace(&traceRetryRequest);
    SRetry &r = self->retry;
    if (!r.active) {
        postRetryState(self, 2);
    } else if (req == 1) {
        switch (r.state) {
        case 0:
        case 1:
            self->retry.waiting = 2;
            postRetryState(self, 0);
            break;
        case 2:
        case 3:
            self->retry.waiting = 1;
            break;
        }
    } else {
        r.waiting = 0;
        postRetryState(self, 0);
        if (r.state == 1) {
            stopRetry(r.handle);
            r.state = 2;
        } else {
            trace.error(sRetryRequestBad);
        }
    }
}

struct SDimTarget {
    void (**vt)(SDimTarget *, const int &);
    char pad[0xd8 - 4];
    int state;
    int dimmed;
    const int &stateRef() const { return state; }
    const int &dimmedRef() const { return dimmed; }
};

struct SDimOwner {
    int pad[4];
    SDimTarget *target;
};

extern const CHBTraceInfo traceDimSync __asm__("d_09cfec94");
extern const char sDimSync[] __asm__("s_09678ba4");
extern int dimSyncBlocked __asm__("d_09a3bb4c");
void syncDim(SDimOwner *self) __asm__("FUN_0886c6a8");

void syncDim(SDimOwner *self)
{
    CHBTrace trace(&traceDimSync);
    if (dimSyncBlocked)
        return;
    SDimTarget *t = self->target;
    if (t->stateRef() == 3 || t->stateRef() == 2) {
        if (t->dimmedRef() == 1) {
            t->vt[19](t, 1);
            if (trace.isEnabled(64))
                trace.debug(sDimSync);
        } else {
            t->vt[19](t, 0);
        }
    } else {
        t->vt[19](t, 0);
    }
}

extern const CHBTraceInfo traceDimSync2 __asm__("d_09cfedf0");
extern const char sDimSync2[] __asm__("s_0967a714");
void syncDim2(SDimOwner *self) __asm__("FUN_0886f854");

void syncDim2(SDimOwner *self)
{
    CHBTrace trace(&traceDimSync2);
    if (dimSyncBlocked)
        return;
    SDimTarget *t = self->target;
    if (t->dimmedRef() == 1) {
        if (t->stateRef() == 3 || t->stateRef() == 2) {
            t->vt[19](t, 2);
            if (trace.isEnabled(64))
                trace.debug(sDimSync2);
        } else {
            t->vt[19](t, 0);
        }
    } else {
        t->vt[19](t, 0);
    }
}

extern const CHBTraceInfo traceKombiRouter3 __asm__("d_09cfeed4");
extern const char sKombiRouter3Unknown[] __asm__("s_0967b414");
void onKombi41b(SLightRouter2 *self, int arg, int data) __asm__("FUN_08871258");
void onKombi41d(SLightRouter2 *self, int arg, int data) __asm__("FUN_08870fa4");
void onKombi43b(SLightRouter2 *self, int data) __asm__("FUN_08870958");
void routeKombi3(SLightRouter2 *self, const SChimeMsg *msg, int data) __asm__("FUN_088718cc");

void routeKombi3(SLightRouter2 *self, const SChimeMsg *msg, int data)
{
    CHBTrace trace(&traceKombiRouter3);
    if (self->ready == 1) {
        const SChimeBody &b = msg->body;
        switch (msg->body.id) {
        case 0x41b:
            onKombi41b(self, b.arg, data);
            break;
        case 0x41d:
            onKombi41d(self, b.arg, data);
            break;
        case 0x43b:
            onKombi43b(self, data);
            break;
        default:
            trace.warning(sKombiRouter3Unknown, msg->body.id);
            break;
        }
    }
}

class CCarAttrA {
public:
    CCarAttrA(const CCarAttrA &a);
    ~CCarAttrA();
    int data[3];
};

class CCarAttrB {
public:
    CCarAttrB(const CCarAttrB &b);
    ~CCarAttrB();
    int data[2];
    int value;
};

struct SAttrService {
    char pad[100];
    CCarAttrB b;
    CCarAttrA a;
    int stateB;
    int stateA;
};

struct SAttrCountOwner {
    char pad[0x248];
    SAttrService *service;
    char pad2[0x258 - 0x24c];
    unsigned char count;
};

extern const CHBTraceInfo traceAttrCount __asm__("d_09cff00c");
void onAttrCount(SAttrCountOwner *self, const SServiceEvent *e) __asm__("FUN_08873968");

void onAttrCount(SAttrCountOwner *self, const SServiceEvent *e)
{
    CHBTrace trace(&traceAttrCount);
    if (e->id == 0x202) {
        if (e->kind == (int)0xc0000001) {
            SAttrService *s = self->service;
            int state = s->stateA;
            CCarAttrA a(s->a);
            if (state == 2)
                self->count++;
        }
        if (e->kind == (int)0xc0000000) {
            SAttrService *s = self->service;
            int state = s->stateB;
            CCarAttrB b(s->b);
            if (state == 2 && b.value == 1)
                self->count++;
        }
    }
}

struct SKombiRouter4 {
    int pad[5];
    int ready;
    int pad2;
    int handle;
};

extern const CHBTraceInfo traceKombiRouter4 __asm__("d_09cff294");
extern const char sKombiRouter4Unknown[] __asm__("s_0967fbfc");
int resolveKombi4(int handle) __asm__("FUN_091f79ec");
int kombi4PropByte(char *p) __asm__("FUN_0809d03c");
void onKombi433(SKombiRouter4 *self, int arg, int data) __asm__("FUN_0887823c");
void onKombi440(SKombiRouter4 *self, int arg, int data) __asm__("FUN_08877af0");
void onKombiC0a(SKombiRouter4 *self) __asm__("FUN_088776e4");
void routeKombi4(SKombiRouter4 *self, const SChimeMsg *msg, int data) __asm__("FUN_088790b0");

void routeKombi4(SKombiRouter4 *self, const SChimeMsg *msg, int data)
{
    CHBTrace trace(&traceKombiRouter4);
    if (self->ready == 1) {
        const SChimeBody &b = msg->body;
        switch (msg->body.id) {
        case 0x433:
            onKombi433(self, b.arg, data);
            break;
        case 0x440:
            onKombi440(self, b.arg, data);
            break;
        case 0xc0a:
            if (kombi4PropByte((char *)resolveKombi4(self->handle) + 0x1c0) == 1)
                onKombiC0a(self);
            break;
        default:
            trace.warning(sKombiRouter4Unknown, msg->body.id);
            break;
        }
    }
}

struct SModeSink {
    char pad[0xfc];
    int mode;
};

struct SSubModeOwner {
    int pad[5];
    SModeSink sink;
    char pad2[0x20c - 20 - sizeof(SModeSink)];
    int handle;
    char pad3[0x240 - 0x210];
    int armed;
};

extern const CHBTraceInfo traceSubMode __asm__("d_09cff108");
extern const char sSubMode[] __asm__("s_0967cb40");
extern const char sSubModeBad[] __asm__("s_0967cb60");
extern const char sSubModeSet[] __asm__("s_0967cb90");
int resolveSubMode(int handle) __asm__("FUN_091f39b2");
void notifyModeSink(SModeSink *sink, unsigned id) __asm__("FUN_09160c30");
void onSubMode(SSubModeOwner *self, int v) __asm__("FUN_0887351c");

void onSubMode(SSubModeOwner *self, int v)
{
    CHBTrace trace(&traceSubMode);
    if (v == 0) {
        trace.info(sSubMode);
        SModeSink *sink = &self->sink;
        int &mode = sink->mode;
        self->armed = 1;
        unsigned k = subPropByte((char *)resolveSubMode(self->handle) + 0x1a8);
        switch (k) {
        case 0: mode = 0; break;
        case 1: mode = 1; break;
        case 2: mode = 2; break;
        case 3: mode = 3; break;
        case 4: mode = 4; break;
        default:
            trace.info(sSubModeBad);
            return;
        }
        trace.info(sSubModeSet, mode);
        notifyModeSink(sink, 0xc000000e);
    }
}

struct STimerEvent {
    char pad[20];
    void *timer;
};

struct SSubTimerOwner {
    int pad[5];
    SSubListener listener;
    char pad2[0x1fc - 24];
    SSubState state;
    char pad3[0x250 - 0x1fc - sizeof(SSubState)];
    struct STimerState {
        int pad[3];
        int running;
        int isRunning() const { return running != 0; }
    } *retryTimer;
    void *applyTimer;
    unsigned char levelA;
    unsigned char levelB;
};

extern const CHBTraceInfo traceSubTimer __asm__("d_09cff048");
extern unsigned char subRetryCount __asm__("d_09a3bb72");
int timerMatches(void *a, void *b) __asm__("FUN_080949b0");
int resolveSubRetry(int handle) __asm__("FUN_091f79fe");
int resolveSubApply(int handle) __asm__("FUN_091f7a8a");
int setSubActive(int obj, int on) __asm__("FUN_08c5ae20");
void retrySub(SSubTimerOwner *self) __asm__("FUN_08872ab4");
int applySubLevelA(int obj, unsigned char v) __asm__("FUN_08872634");
int applySubLevelB(int obj, unsigned char v) __asm__("FUN_08872674");
void onSubTimer(SSubTimerOwner *self, STimerEvent *ev) __asm__("FUN_08872b0c");

void onSubTimer(SSubTimerOwner *self, STimerEvent *ev)
{
    CHBTrace trace(&traceSubTimer);
    if (timerMatches(ev->timer, self->retryTimer)) {
        if (subRetryCount <= 4) {
            setSubActive(resolveSubRetry(self->state.handle), 1);
        } else {
            retrySub(self);
            subRetryCount = 0;
        }
    }
    if (timerMatches(ev->timer, self->applyTimer)) {
        SSubState &s = self->state;
        applySubLevelA(resolveSubApply(s.handle), self->levelA);
        applySubLevelB(resolveSubApply(s.handle), self->levelB);
        setSubActive(resolveSubApply(s.handle), 0);
        self->levelA = 0;
    }
}

struct SStageOwner;

extern const CHBTraceInfo traceStage __asm__("d_09cfeff4");
extern const char sStage[] __asm__("s_0967cd38");
void applyStage(SStageOwner *self, const int &on) __asm__("FUN_08873b10");
void onStage(SStageOwner *self, const int &stage) __asm__("FUN_08873c18");

void onStage(SStageOwner *self, const int &stage)
{
    CHBTrace trace(&traceStage);
    trace.info(sStage, stage);
    switch (stage) {
    case 0: applyStage(self, 0); break;
    case 1: applyStage(self, 0); break;
    case 2: applyStage(self, 0); break;
    case 3: applyStage(self, 1); break;
    case 4: applyStage(self, 1); break;
    case 5: applyStage(self, 0); break;
    default: applyStage(self, 0); break;
    }
}

struct SLightRouter3 {
    int pad[13];
    int seen;
};

extern const CHBTraceInfo traceLightRouter3 __asm__("d_09cfed6c");
extern const char sLightRouter3Seen[] __asm__("s_09679a4c");
extern const char sLightRouter3Unknown[] __asm__("s_09679ab4");
void onLight480(SLightRouter3 *self, int data) __asm__("FUN_0886d478");
void onLight481(SLightRouter3 *self, int data) __asm__("FUN_0886d7b8");
void onLight482(SLightRouter3 *self, int data) __asm__("FUN_0886d708");
void onLight483(SLightRouter3 *self, int data) __asm__("FUN_0886d658");
void onLight484(SLightRouter3 *self, int data) __asm__("FUN_0886db40");
void routeLight3(SLightRouter3 *self, const SChimeMsg *msg, int data) __asm__("FUN_0886ddbc");

void routeLight3(SLightRouter3 *self, const SChimeMsg *msg, int data)
{
    CHBTrace trace(&traceLightRouter3);
    switch (msg->body.id) {
    case 0x480:
        onLight480(self, data);
        break;
    case 0x481:
        onLight481(self, data);
        break;
    case 0x482:
        onLight482(self, data);
        break;
    case 0x483:
        onLight483(self, data);
        break;
    case 0x484:
        onLight484(self, data);
        break;
    case 0x43b:
        if (!data) {
            trace.info(sLightRouter3Seen, self->seen);
            self->seen = 1;
        }
        break;
    default:
        trace.warning(sLightRouter3Unknown, msg->body.id);
        break;
    }
}

struct SLightEventBody {
    int kind;
    short pad;
    unsigned short id;
};

struct SLightEvent {
    int pad[5];
    SLightEventBody body;
};

class CLightEventSink {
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
    virtual void onEvent(const SLightEvent *e, int on);
};

extern const CHBTraceInfo traceLightEvent __asm__("d_09cfefdc");
extern const char sLightEvent14[] __asm__("s_0967c384");
extern const char sLightEvent10[] __asm__("s_0967c3ac");
extern const char sLightEvent8[] __asm__("s_0967c3d4");
extern const char sLightEvent9[] __asm__("s_0967c3fc");
void onLightEvent11(CLightEventSink *self) __asm__("FUN_0887222c");
void onLightEvent12(CLightEventSink *self) __asm__("FUN_088720c8");
void routeLightEvent(CLightEventSink *self, const SLightEvent &e) __asm__("FUN_0887227c");

void routeLightEvent(CLightEventSink *self, const SLightEvent &e)
{
    CHBTrace trace(&traceLightEvent);
    switch (e.body.kind) {
    case 11:
        onLightEvent11(self);
        break;
    case 12:
        onLightEvent12(self);
        break;
    case 1:
        self->onEvent(&e, 0);
        break;
    case 4:
        self->onEvent(&e, 1);
        break;
    case 14:
        trace.warning(sLightEvent14, e.body.id);
        break;
    case 10:
        trace.warning(sLightEvent10, e.body.id);
        break;
    case 8:
        trace.warning(sLightEvent8, e.body.id);
        break;
    case 9:
        trace.warning(sLightEvent9, e.body.id);
        break;
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 13:
        break;
    }
}

struct SRangeOwner;

extern const CHBTraceInfo traceRangeCheck __asm__("d_09cff27c");
extern const char sRangeCheck[] __asm__("s_0967ece8");
extern const char sRangeCheckOff[] __asm__("s_0967ed20");
extern const char sRangeCheckNarrow[] __asm__("s_0967ed38");
extern const char sRangeCheckBoth[] __asm__("s_0967ed4c");
extern const char sRangeCheckOne[] __asm__("s_0967ed68");
int rangeAllowed(SRangeOwner *self, int a, int b) __asm__("FUN_0887794c");
int rangeWide(SRangeOwner *self, const unsigned char *v) __asm__("FUN_08877998");
int rangeFull(SRangeOwner *self, const unsigned char *v) __asm__("FUN_088779e8");
void checkRange(SRangeOwner *self, int a, int b, const unsigned char *v, int *result, int full, int enabled)
    __asm__("FUN_088779fc");

void checkRange(SRangeOwner *self, int a, int b, const unsigned char *v, int *result, int full, int enabled)
{
    CHBTrace trace(&traceRangeCheck);
    trace.info(sRangeCheck, a, *v, full);
    if (!rangeAllowed(self, a, b) || !enabled) {
        trace.info(sRangeCheckOff);
        *result = 0;
        return;
    }
    if (!rangeWide(self, v)) {
        trace.info(sRangeCheckNarrow);
        return;
    }
    if (rangeFull(self, v) && full) {
        trace.info(sRangeCheckBoth);
        *result = 2;
    } else {
        trace.info(sRangeCheckOne);
        *result = 1;
    }
}

class CTaskEventSink {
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
    virtual void onEvent(const SLightEvent *e, int on);
};

extern const CHBTraceInfo traceTaskEvent __asm__("d_09cff30c");
extern const char sTaskEvent14[] __asm__("s_096800c4");
extern const char sTaskEvent10[] __asm__("s_096800e4");
extern const char sTaskEvent8[] __asm__("s_09680104");
extern const char sTaskEvent9[] __asm__("s_09680124");
void onTaskEvent11(CTaskEventSink *self) __asm__("FUN_088796c0");
void onTaskEvent12(CTaskEventSink *self) __asm__("FUN_08879700");
void routeTaskEvent(CTaskEventSink *self, const SLightEvent &e) __asm__("FUN_0887974c");

void routeTaskEvent(CTaskEventSink *self, const SLightEvent &e)
{
    CHBTrace trace(&traceTaskEvent);
    switch (e.body.kind) {
    case 11:
        onTaskEvent11(self);
        break;
    case 12:
        onTaskEvent12(self);
        break;
    case 1:
        self->onEvent(&e, 0);
        break;
    case 4:
        self->onEvent(&e, 1);
        break;
    case 14:
        trace.warning(sTaskEvent14, e.body.id);
        break;
    case 10:
        trace.warning(sTaskEvent10, e.body.id);
        break;
    case 8:
        trace.warning(sTaskEvent8, e.body.id);
        break;
    case 9:
        trace.warning(sTaskEvent9, e.body.id);
        break;
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 13:
        break;
    }
}

extern const CHBTraceInfo traceTempToF __asm__("d_09cfdd50");
int tempToFahrenheit(void *self, int raw) __asm__("FUN_08852830");

int tempToFahrenheit(void *self, int raw)
{
    CHBTrace trace(&traceTempToF);
    int c = raw - 60;
    int f = (int)(c * 1.8) + 32;
    int sign = f >= 0 ? 1 : -1;
    f *= sign;
    int frac = (int)((c * 1.8 + 32.0) * 100.0 * sign) - f * 100;
    int r = frac > 50;
    r += f;
    f = r * sign;
    return f;
}

struct SLight2EventBody {
    int kind;
    unsigned short group;
    unsigned short id;
};

struct SLight2Event {
    int pad[5];
    SLight2EventBody body;
};

class CLight2EventSink {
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
    virtual void onEvent(const SLight2Event *e, int on);
};

extern const CHBTraceInfo traceLight2Event __asm__("d_09cfeb98");
extern const char sLight2Event14[] __asm__("s_09677670");
extern const char sLight2Event10[] __asm__("s_0967769c");
extern const char sLight2Event8[] __asm__("s_096776c8");
extern const char sLight2Event9[] __asm__("s_096776f4");
void onLight2Event11(CLight2EventSink *self) __asm__("FUN_0886aa3c");
void onLight2Event12(CLight2EventSink *self) __asm__("FUN_0886aa7c");
void routeLight2Event(CLight2EventSink *self, const SLight2Event &e) __asm__("FUN_0886aac8");

void routeLight2Event(CLight2EventSink *self, const SLight2Event &e)
{
    CHBTrace trace(&traceLight2Event);
    switch (e.body.kind) {
    case 11:
        onLight2Event11(self);
        break;
    case 12:
        onLight2Event12(self);
        break;
    case 1:
        self->onEvent(&e, 0);
        break;
    case 4:
        self->onEvent(&e, 1);
        break;
    case 14:
        trace.warning(sLight2Event14, e.body.group, e.body.id);
        break;
    case 10:
        trace.warning(sLight2Event10, e.body.group, e.body.id);
        break;
    case 8:
        trace.warning(sLight2Event8, e.body.group, e.body.id);
        break;
    case 9:
        trace.warning(sLight2Event9, e.body.group, e.body.id);
        break;
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 13:
        break;
    }
}

struct SKombiEvent {
    int pad[5];
    int kind;
};

struct SKombiEventOwner;

extern const CHBTraceInfo traceKombiEvent __asm__("d_09cff0f0");
extern const char sKombiEvent7[] __asm__("s_0967d090");
extern const char sKombiEvent6[] __asm__("s_0967d0a8");
extern const char sKombiEvent15[] __asm__("s_0967d0c4");
extern const char sKombiEvent16[] __asm__("s_0967d0e4");
extern const char sKombiEvent14[] __asm__("s_0967d104");
extern const char sKombiEvent10[] __asm__("s_0967d124");
extern const char sKombiEvent8[] __asm__("s_0967d144");
extern const char sKombiEvent9[] __asm__("s_0967d164");
void onKombiEvent11(SKombiEventOwner *self) __asm__("FUN_088726e4");
void onKombiEvent12(SKombiEventOwner *self) __asm__("FUN_088727b8");
void onKombiEvent7(SKombiEventOwner *self, const SKombiEvent &e) __asm__("FUN_088736f4");
void onKombiEvent1(SKombiEventOwner *self, const SKombiEvent &e) __asm__("FUN_08874a58");
void onKombiEventFail(SKombiEventOwner *self, const SKombiEvent &e) __asm__("FUN_08873640");
void onKombiEvent4(SKombiEventOwner *self, const SKombiEvent &e) __asm__("FUN_08874888");
void routeKombiEvent(SKombiEventOwner *self, const SKombiEvent &e) __asm__("FUN_08874c38");

void routeKombiEvent(SKombiEventOwner *self, const SKombiEvent &e)
{
    CHBTrace trace(&traceKombiEvent);
    switch (e.kind) {
    case 11:
        onKombiEvent11(self);
        break;
    case 12:
        onKombiEvent12(self);
        break;
    case 7:
        trace.error(sKombiEvent7);
        onKombiEvent7(self, e);
        break;
    case 1:
        onKombiEvent1(self, e);
        break;
    case 6:
        trace.error(sKombiEvent6);
        onKombiEventFail(self, e);
        break;
    case 4:
        onKombiEvent4(self, e);
        break;
    case 15:
        trace.error(sKombiEvent15);
        break;
    case 16:
        trace.error(sKombiEvent16);
        break;
    case 14:
        trace.error(sKombiEvent14);
        break;
    case 10:
        trace.error(sKombiEvent10);
        break;
    case 8:
        trace.error(sKombiEvent8);
        onKombiEventFail(self, e);
        break;
    case 9:
        trace.error(sKombiEvent9);
        break;
    case 2:
    case 3:
    case 5:
    case 13:
        break;
    }
}

struct SSubModeListener {
    struct VT {
        void *pad[8];
        void (*setMode)(SSubModeListener *self, const int &mode);
        void (*setBusy)(SSubModeListener *self, int busy);
    } *vt;
};

struct SSubModeState {
    char pad[16];
    int handle;
    char pad2[60 - 20];
    int armed;
};

struct SSubModeOwner2 {
    int pad[5];
    SSubModeListener listener;
    char pad2[0x1fc - 24];
    SSubModeState state;
};

extern const CHBTraceInfo traceSubMode2 __asm__("d_09cff060");
extern const char sSubMode2[] __asm__("s_0967c828");
int resolveSubMode2(int handle) __asm__("FUN_091f399e");
void onSubMode2(SSubModeOwner2 *self, int v) __asm__("FUN_08872bf8");

void onSubMode2(SSubModeOwner2 *self, int v)
{
    CHBTrace trace(&traceSubMode2);
    if (v == 0) {
        if (trace.isEnabled(64))
            trace.debug(sSubMode2, subPropByte((char *)resolveSubMode2(self->state.handle) + 0x1a8));
        SSubModeState &s = self->state;
        s.armed = 1;
        SSubModeListener *l = &self->listener;
        l->vt->setBusy(l, 0);
        int mode;
        switch (subPropByte((char *)resolveSubMode2(s.handle) + 0x1a8)) {
        case 0: mode = 0; break;
        case 1: mode = 1; break;
        case 2: mode = 2; break;
        case 3: mode = 3; break;
        case 4: mode = 4; break;
        case 5: mode = 5; break;
        case 6: mode = 6; break;
        case 7: mode = 7; break;
        case 8: mode = 8; break;
        case 9: mode = 9; break;
        case 10: mode = 10; break;
        case 11: mode = 11; break;
        case 12: mode = 12; break;
        default: mode = 13; break;
        }
        self->listener.vt->setMode(l, mode);
    }
}

class CCarByteList {
public:
    CCarByteList();
    ~CCarByteList();
    void append(const unsigned char &b) __asm__("FUN_08066ae0");
    int m[4];
};

class CCarByteSource {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int read(unsigned char *buf, int n);
};

struct SByteListener {
    void (**vt)(SByteListener *, const CCarByteList &);
};

extern const CHBTraceInfo traceSubCode __asm__("d_09cff138");
extern const char sSubCode[] __asm__("s_0967cdac");
extern const char sSubCodeByte[] __asm__("s_0967cdb8");
void *fillBytes(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");
int compareBytes(const void *a, const void *b, unsigned n) __asm__("FUN_0804b44c");
CCarByteSource *subCodeSource(char *p) __asm__("FUN_0809baa4");
void startSubRetry(SSubTimerOwner *self, int ms) __asm__("FUN_08872a64");
void readSubCode(SSubTimerOwner *self, int v) __asm__("FUN_08874724");

void readSubCode(SSubTimerOwner *self, int v)
{
    CHBTrace trace(&traceSubCode);
    if (v == 0) {
        unsigned char buf[17];
        unsigned char zero[17];
        fillBytes(zero, 0, 17);
        CCarByteList list;
        subCodeSource((char *)resolveSubRetry(self->state.handle) + 0x1a8)->read(buf, 17);
        trace.info(sSubCode);
        if (compareBytes(zero, buf, 17)) {
            for (unsigned char i = 0; i < 17; i++) {
                trace.info(sSubCodeByte, buf[i]);
                list.append(buf[i]);
            }
            SByteListener *l = (SByteListener *)&self->listener;
            l->vt[6](l, list);
            if (self->retryTimer->isRunning())
                retrySub(self);
        } else {
            for (unsigned char i = 0; i < 17; i++)
                trace.info(sSubCodeByte, buf[i]);
            if (!self->retryTimer->isRunning())
                startSubRetry(self, 1000);
            subRetryCount++;
        }
    }
}

class CCarSubStatus {
public:
    CCarSubStatus();
    ~CCarSubStatus();
    unsigned char state;
    unsigned char percent;
    int values[13];
};

struct SSubStatusListener {
    void (**vt)(SSubStatusListener *, int);
};

struct SSubStatusState {
    int pad[5];
    int handle;
    int pad2[8];
    int armed;
};

struct SSubStatusOwner {
    int pad[5];
    SSubStatusListener listener;
    char pad2[0x1fc - 24];
    SSubStatusState state;
};

extern const CHBTraceInfo traceSubStatus __asm__("d_09cff06c");
extern const char sSubStatus[] __asm__("s_0967cb0c");
extern const unsigned char subStatusPercent[9] __asm__("s_0967cb37");
void *copyBytes(void *dst, const void *src, unsigned n) __asm__("FUN_08049910");
int resolveSubStatus(int handle) __asm__("FUN_091f7a76");
int subPropValue(char *p) __asm__("FUN_0809e6ec");
void onSubStatus(SSubStatusOwner *self, int v) __asm__("FUN_088733a0");

void onSubStatus(SSubStatusOwner *self, int v)
{
    CHBTrace trace(&traceSubStatus);
    if (v == 0) {
        trace.info(sSubStatus);
        SSubStatusListener *l = &self->listener;
        SSubStatusState &s = self->state;
        s.armed = 1;
        self->listener.vt[9](l, 1);
        CCarSubStatus st;
        char *obj = (char *)resolveSubStatus(s.handle);
        st.state = subPropByte(obj + 0x260);
        unsigned char percent[9];
        copyBytes(percent, subStatusPercent, 9);
        st.percent = percent[(unsigned char)subPropByte(obj + 0x1a8)];
        st.values[0] = subPropValue(obj + 0x1c0);
        st.values[1] = subPropValue(obj + 0x1d4);
        st.values[2] = subPropValue(obj + 0x1e8);
        st.values[3] = subPropValue(obj + 0x2a0);
        st.values[4] = subPropValue(obj + 0x224);
        st.values[5] = subPropValue(obj + 0x238);
        st.values[6] = subPropValue(obj + 0x24c);
        st.values[7] = subPropValue(obj + 0x278);
        st.values[8] = subPropValue(obj + 0x28c);
        st.values[9] = subPropValue(obj + 0x210);
        st.values[10] = subPropValue(obj + 0x1fc);
        st.values[11] = subPropValue(obj + 0x2b4);
        st.values[12] = subPropValue(obj + 0x2b4);
        ((void (*)(SSubStatusListener *, CCarSubStatus *))self->listener.vt[7])(l, &st);
    }
}

struct SKombiUnits {
    int speed;
    int distance;
    int consumption;
    int clock;
    int temperature;
};

struct SKombiUnitSink {
    char pad[0xe8];
    SKombiUnits units;
};

struct SKombiPersistOwner {
    int pad[5];
    SKombiUnitSink sink;
    char pad2[0x244 - 20 - sizeof(SKombiUnitSink)];
    SPersistBroker *broker;
};

extern unsigned char kombiPersistFlags __asm__("d_09a3bb71");
extern unsigned char kombiPersistSeen __asm__("d_09a3bb70");
void notifyKombiUnitSink(SKombiUnitSink *sink, unsigned id) __asm__("FUN_09160c30");
void onKombiPersistRead(SKombiPersistOwner *self, const SPersistMsg *msg) __asm__("FUN_088737ec");

void onKombiPersistRead(SKombiPersistOwner *self, const SPersistMsg *msg)
{
    if (msg->type != (int)0x80000001)
        return;
    SPersistBroker *b = self->broker;
    int result = b->resultRef();
    long long key = b->keyRef();
    int value = b->valueRef();
    int error = b->errorRef();
    if ((error == 0) & (result == 3)) {
        switch (key) {
        case 0x100032:
            kombiPersistFlags |= value != 0;
            kombiPersistSeen |= 1;
            break;
        case 0x100033:
            kombiPersistFlags |= value ? 2 : 0;
            kombiPersistSeen |= 2;
            break;
        case 0x100031:
            kombiPersistFlags |= value ? 4 : 0;
            kombiPersistSeen |= 4;
            break;
        case 0x100006:
            kombiPersistSeen |= 8;
            break;
        }
        if (kombiPersistSeen == 15) {
            SKombiUnitSink *s = &self->sink;
            SKombiUnits &u = s->units;
            u.clock = 2;
            u.consumption = (kombiPersistFlags & 1) ? 2 : 1;
            u.temperature = (kombiPersistFlags & 8) ? 2 : 0;
            u.distance = (kombiPersistFlags & 2) ? 2 : 1;
            u.speed = (kombiPersistFlags & 4) ? 2 : 1;
            notifyKombiUnitSink(s, 0xc000000d);
            self->broker->detach((char *)self + 0x1bc);
        }
    }
}


struct SCarSignalMsg {
    char pad[24];
    unsigned short group;
    unsigned short signal;
};

struct SCarSignalOwner;

extern const CHBTraceInfo traceCarSignalError __asm__("d_09cff0cc");
extern const char sClampEnergyError[] __asm__("s_0967cdc8");
extern const char sExteriorLightsError[] __asm__("s_0967cde8");
extern const char sInteriorLightsError[] __asm__("s_0967ce08");
extern const char sSoundInfoError[] __asm__("s_0967ce28");
extern const char sDrivingStateError[] __asm__("s_0967ce44");
extern const char sDrivingInfoError[] __asm__("s_0967ce60");
extern const char sCarVinError[] __asm__("s_0967ce7c");
extern const char sGatewayError[] __asm__("s_0967cea0");
extern const char sOilLevelError[] __asm__("s_0967cec4");
extern const char sInfotainmentStatusError[] __asm__("s_0967cedc");
void onClampEnergy(SCarSignalOwner *self, int error) __asm__("FUN_08873164");
void onExteriorLights(SCarSignalOwner *self, int error) __asm__("FUN_08872930");
void onInteriorLights(SCarSignalOwner *self, int error) __asm__("FUN_08872984");
void onSoundInfo(SCarSignalOwner *self, int error) __asm__("FUN_08872d24");
void onDrivingState(SCarSignalOwner *self, int error) __asm__("FUN_08872fd4");
void onDrivingInfo(SCarSignalOwner *self, int error) __asm__("FUN_08872f20");
void onCarVin(SCarSignalOwner *self, int error) __asm__("FUN_08874724");
void onGateway(SCarSignalOwner *self, int error) __asm__("FUN_088733a0");
void onOilLevel(SCarSignalOwner *self, int error) __asm__("FUN_08872bf8");
void onInfotainmentStatus(SCarSignalOwner *self, int error) __asm__("FUN_0887351c");
struct SCarSignalOwner {
    void onSignalError(const SCarSignalMsg &msg) __asm__("FUN_08874888");
    void onSignalReceived(const SCarSignalMsg &msg) __asm__("FUN_08874a58");
};

void SCarSignalOwner::onSignalError(const SCarSignalMsg &msg)
{
    SCarSignalOwner *self = this;
    CHBTrace trace(&traceCarSignalError);
    switch (msg.group) {
    case 0xda01:
        switch (msg.signal) {
        case 0xc0a:
            onClampEnergy(self, 1);
            trace.info(sClampEnergyError);
            break;
        case 0xc0c:
            onExteriorLights(self, 1);
            trace.info(sExteriorLightsError);
            break;
        case 0xc0d:
            onInteriorLights(self, 1);
            trace.info(sInteriorLightsError);
            break;
        case 0xc0e:
            onSoundInfo(self, 1);
            trace.info(sSoundInfoError);
            break;
        case 0xc10:
            onDrivingState(self, 1);
            trace.info(sDrivingStateError);
            break;
        case 0xc11:
            onDrivingInfo(self, 1);
            trace.info(sDrivingInfoError);
            break;
        case 0xc1d:
            onCarVin(self, 1);
            trace.info(sCarVinError);
            break;
        case 0xc12:
            onGateway(self, 1);
            trace.info(sGatewayError);
            break;
        }
        break;
    case 0xd901:
        switch (msg.signal) {
        case 0x531:
            onOilLevel(self, 1);
            trace.info(sOilLevelError);
            break;
        case 0x540:
            onInfotainmentStatus(self, 1);
            trace.info(sInfotainmentStatusError);
            break;
        }
        break;
    }
}

extern const CHBTraceInfo traceCarSignalReceived __asm__("d_09cff0d8");
extern const char sClampEnergyReceived[] __asm__("s_0967cf08");
extern const char sExteriorLightsReceived[] __asm__("s_0967cf30");
extern const char sInteriorLightsReceived[] __asm__("s_0967cf54");
extern const char sSoundInfoReceived[] __asm__("s_0967cf78");
extern const char sDrivingStateReceived[] __asm__("s_0967cf9c");
extern const char sDrivingInfoReceived[] __asm__("s_0967cfc0");
extern const char sCarVinReceived[] __asm__("s_0967cfe4");
extern const char sGatewayReceived[] __asm__("s_0967d00c");
extern const char sOilLevelReceived[] __asm__("s_0967d030");
extern const char sInfotainmentStatusReceived[] __asm__("s_0967d060");

void SCarSignalOwner::onSignalReceived(const SCarSignalMsg &msg)
{
    SCarSignalOwner *self = this;
    CHBTrace trace(&traceCarSignalReceived);
    switch (msg.group) {
    case 0xda01:
        switch (msg.signal) {
        case 0xc0a:
            onClampEnergy(self, 0);
            trace.info(sClampEnergyReceived);
            break;
        case 0xc0c:
            onExteriorLights(self, 0);
            trace.info(sExteriorLightsReceived);
            break;
        case 0xc0d:
            onInteriorLights(self, 0);
            trace.info(sInteriorLightsReceived);
            break;
        case 0xc0e:
            onSoundInfo(self, 0);
            trace.info(sSoundInfoReceived);
            break;
        case 0xc10:
            onDrivingState(self, 0);
            trace.info(sDrivingStateReceived);
            break;
        case 0xc11:
            onDrivingInfo(self, 0);
            trace.info(sDrivingInfoReceived);
            break;
        case 0xc1d:
            onCarVin(self, 0);
            trace.info(sCarVinReceived);
            break;
        case 0xc12:
            onGateway(self, 0);
            trace.info(sGatewayReceived);
            break;
        }
        break;
    case 0xd901:
        switch (msg.signal) {
        case 0x531:
            onOilLevel(self, 0);
            trace.info(sOilLevelReceived);
            break;
        case 0x540:
            onInfotainmentStatus(self, 0);
            trace.info(sInfotainmentStatusReceived);
            break;
        }
        break;
    }
}

extern const CHBTraceInfo traceSideViewRouter __asm__("d_09cfecf4");
extern const char sSideViewUnknown[] __asm__("s_09678b48");
void onSideView443(SLightRouter2 *self, int arg, int data) __asm__("FUN_0886c3d8");
void routeSideView(SLightRouter2 *self, const SChimeMsg &msg, int data) __asm__("FUN_0886c62c");

void routeSideView(SLightRouter2 *self, const SChimeMsg &msg, int data)
{
    CHBTrace trace(&traceSideViewRouter);
    if (self->ready == 1) {
        const SChimeBody &b = msg.body;
        switch (msg.body.id) {
        case 0x443:
            onSideView443(self, b.arg, data);
            break;
        default:
            trace.warning(sSideViewUnknown, msg.body.id);
            break;
        }
    }
}
