/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN11CLazyWorkerC1EP10SLazyOwner=0x088878d8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10SPairValueC1ERKS_=0x0914467c _ZN10SPairValueD1Ev=0x09144690 */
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
void fanFour(SFanOwner *self, int a, int b, int c, int d) __asm__("FUN_088413d8");
void fanFlag(SFanOwner *self, const int &v) __asm__("FUN_08841500");
void fanFive(SFanOwner *self, int a, int b, int c, int d, int e) __asm__("FUN_088415c0");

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
