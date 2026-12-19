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
