/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN11CLazyWorkerC1EP10SLazyOwner=0x088878d8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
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
