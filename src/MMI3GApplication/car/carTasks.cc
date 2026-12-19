/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN12CCarIntTaskAC1EP10STaskOwneri=0x08879ff4 _ZN12CCarRefTaskAC1EP10STaskOwnerRKi=0x08879ee0 _ZN12CCarIntTaskBC1EP10STaskOwneri=0x0887a598 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN13CCarValueTaskC1EP10STaskOwnerRKi=0x0887d888 _ZN12CCarPairListC1EP10STaskOwnerPKv=0x0887d96c _ZN14CCarStringListC1EP10STaskOwnerPKv=0x0887d7d8 _ZN14CCarLinkWorkerC1EPvRKi=0x0888560c _ZN15CCarLinkWorker2C1EPvRKi=0x08886d8c _ZN11CCarKeyTaskC1EP10STaskOwnerRK6SNamed=0x08879f58 _ZN9CCarValueC1Ev=0x08328cc4 _ZN9CCarValueD1Ev=0x08305d40 _ZN11CCarArgTaskC1EP10STaskOwnerRK7SCarArg=0x0887d794 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CHBList.h"

void *operator new(unsigned int size) throw();

struct STaskQueue {
    int pad;
};

struct SNamed {
    int pad;
};

struct SPolicy {
    int pad;
};

struct SLimit {
    int value;
    int get() const { return value; }
};

struct STaskOwner {
    char pad0[20];
    SPolicy policy;
    char pad[0x198 - 24];
    int timer;
    char pad2[0x22c - 0x19c];
    SNamed named;
    char pad3[0x4fc - 0x230];
    SLimit limit;
    char pad4[0x570 - 0x500];
    STaskQueue queue;
};

class CCarTask {
public:
    char data[12];
};

class CCarIntTaskA : public CCarTask {
public:
    CCarIntTaskA(STaskOwner *owner, int v);
    char more[4];
};

class CCarIntTaskB : public CCarTask {
public:
    CCarIntTaskB(STaskOwner *owner, int v);
    char more[4];
};

class CCarRefTaskA : public CCarTask {
public:
    CCarRefTaskA(STaskOwner *owner, const int &v);
    char more[0x15c - 12];
};

class CCarValueTask : public CCarTask {
public:
    CCarValueTask(STaskOwner *owner, const int &v);
    char more[20];
};

class CCarPairList : public CCarTask {
public:
    CCarPairList(STaskOwner *owner, const void *list);
    char more[20];
};

class CCarStringList : public CCarTask {
public:
    CCarStringList(STaskOwner *owner, const void *list);
    char more[16];
};

struct SConnector {
    int (**vt)(SConnector *, void *, const CHBString &, int, int, int, int, int, int);
};

struct SConnection {
    char pad[36];
    SConnector *connector;
    int handle;
};

struct SConnectOwner {
    char pad[0x168];
    int endpoint;
    char pad2[0x17c - 0x16c];
    SConnection connection;
};

struct SIntPair {
    int a;
    int b;
};

extern const CHBTraceInfo traceIntTaskA __asm__("d_09cff3fc");
extern const char sIntTaskA[] __asm__("s_09680b5c");
extern const CHBTraceInfo traceRefTaskA __asm__("d_09cff5e8");
extern const char sRefTaskA[] __asm__("s_09680984");
extern const CHBTraceInfo traceIntTaskB __asm__("d_09cff468");
extern const char sIntTaskB[] __asm__("s_09680ee4");
extern const char sIntTaskBOn[] __asm__("s_09680edc");
extern const char sIntTaskBOff[] __asm__("s_09680ee0");

extern const CHBTraceInfo traceValueTask __asm__("d_09cff3f0");
extern const char sValueTask[] __asm__("s_096813bc");
extern const CHBTraceInfo tracePairList __asm__("d_09cff4bc");
extern const char sPairList[] __asm__("s_0968144c");
extern const CHBTraceInfo traceStringList __asm__("d_09cff4d4");
extern const char sStringList[] __asm__("s_09681470");

void postTask(STaskQueue *queue, CCarTask *task) __asm__("FUN_08883278");
extern const CHBTraceInfo tracePolicy __asm__("d_09cff4b0");
extern const char sPolicy[] __asm__("s_09680b28");
extern const char sPolicyOff[] __asm__("s_096809a8");
extern const char sPolicyOn[] __asm__("s_096809ac");
void updatePolicy(SPolicy *policy, const unsigned int &on, SLimit *limit) __asm__("FUN_09124fec");
void flushQueue(STaskQueue *queue) __asm__("FUN_08883070");
void applyPolicy(STaskOwner *self, const int &on) __asm__("FUN_0887aebc");
extern const char sConnectName[] __asm__("s_09680ea4");
void connectOnce(SConnectOwner *self) __asm__("FUN_0887bcb4");
void joinPairs(const CHBList<SIntPair> &list, CHBString &out) __asm__("FUN_0887dcf4");
void joinStrings(const CHBList<CHBString> &list, CHBString &out) __asm__("FUN_0887de30");
void postValueTask(STaskOwner *self, const int &v) __asm__("FUN_0887d8d8");
void postPairList(STaskOwner *self, const CHBList<SIntPair> &list) __asm__("FUN_0887dd74");
void postStringList(STaskOwner *self, const CHBList<CHBString> &list) __asm__("FUN_0887de98");
const CHBString &namedText(const SNamed *named) __asm__("FUN_085bd3c4");
void stopTimer(int timer) __asm__("FUN_08094a38");
void postIntTaskA(STaskOwner *self, const int &v) __asm__("FUN_0887af68");
void postRefTaskA(STaskOwner *self, const int &v) __asm__("FUN_0887a798");
void postIntTaskB(STaskOwner *self, const int &v) __asm__("FUN_0887bdb8");

void postIntTaskA(STaskOwner *self, const int &v)
{
    CHBTrace trace(&traceIntTaskA);
    trace.info(sIntTaskA, v);
    postTask(&self->queue, new CCarIntTaskA(self, v));
}

void postRefTaskA(STaskOwner *self, const int &v)
{
    CHBTrace trace(&traceRefTaskA);
    if (trace.isEnabled(64))
        trace.debug(sRefTaskA, namedText(&self->named).c_str());
    postTask(&self->queue, new CCarRefTaskA(self, v));
}

void postIntTaskB(STaskOwner *self, const int &v)
{
    CHBTrace trace(&traceIntTaskB);
    trace.info(sIntTaskB, v ? sIntTaskBOn : sIntTaskBOff);
    if (!v)
        stopTimer(self->timer);
    postTask(&self->queue, new CCarIntTaskB(self, v));
}

void postValueTask(STaskOwner *self, const int &v)
{
    CHBTrace trace(&traceValueTask);
    if (trace.isEnabled(64))
        trace.debug(sValueTask, v);
    postTask(&self->queue, new CCarValueTask(self, v));
}

void postPairList(STaskOwner *self, const CHBList<SIntPair> &list)
{
    CHBTrace trace(&tracePairList);
    CHBString text;
    joinPairs(list, text);
    if (trace.isEnabled(64))
        trace.debug(sPairList, text.c_str());
    postTask(&self->queue, new CCarPairList(self, &list));
}

void postStringList(STaskOwner *self, const CHBList<CHBString> &list)
{
    CHBTrace trace(&traceStringList);
    CHBString text;
    joinStrings(list, text);
    if (trace.isEnabled(64))
        trace.debug(sStringList, text.c_str());
    postTask(&self->queue, new CCarStringList(self, &list));
}

void connectOnce(SConnectOwner *self)
{
    SConnection &c = self->connection;
    int handle = c.handle;
    if (!handle) {
        SConnector *conn = c.connector;
        if (conn)
            c.handle = conn->vt[2](conn, &self->endpoint, CHBString(sConnectName), 0, -1, 0, 0, 0, -1);
    }
}

void applyPolicy(STaskOwner *self, const int &on)
{
    CHBTrace trace(&tracePolicy);
    updatePolicy(&self->policy, on, &self->limit);
    if (trace.isEnabled(64))
        trace.debug(sPolicy, self->limit.get(), !on ? sPolicyOff : sPolicyOn);
    flushQueue(&self->queue);
}

struct SClient {
    void (**vt)(SClient *);
};

struct SClientSet {
    int pad[2];
    SClient *first;
    SClient *second;
};

struct SClientOwner {
    char pad0[20];
    SPolicy policy;
    char pad[0x53c - 24];
    SClientSet clients;
};

extern const CHBTraceInfo traceStopClients __asm__("d_09cff444");
extern const char sStopClients[] __asm__("s_096812d8");
const char *reasonName(int reason) __asm__("FUN_0887c7f0");
void policyStop(SPolicy *policy, int reason) __asm__("FUN_09124758");
void clientsStopped(SClientOwner *self) __asm__("FUN_0887c91c");
void stopClients(SClientOwner *self, int reason) __asm__("FUN_0887c980");

void stopClients(SClientOwner *self, int reason)
{
    CHBTrace trace(&traceStopClients);
    SClientSet &c = self->clients;
    if (c.first)
        c.first->vt[16](c.first);
    if (c.second)
        c.second->vt[16](c.second);
    if (trace.isEnabled(64))
        trace.debug(sStopClients, reasonName(reason));
    policyStop(&self->policy, reason);
    clientsStopped(self);
}

class CCarLinkWorker {
public:
    CCarLinkWorker(void *owner, const int &mode);
    char data[0x140];
};

struct SLinkTarget {
    void (**vt)(SLinkTarget *, int, int);
};

struct SLinkSlot {
    int pad[4];
    union {
        CCarLinkWorker *worker;
        SLinkTarget *target;
    };
};

struct SLinkWorkerOwner {
    char pad[0x174];
    char base[0x53c - 0x174];
    SLinkSlot slot;
};

void forwardLink(SLinkWorkerOwner *self, int a, int b) __asm__("FUN_0887b81c");

void forwardLink(SLinkWorkerOwner *self, int a, int b)
{
    SLinkSlot &s = self->slot;
    if (!s.worker)
        s.worker = new CCarLinkWorker(self->base, 1);
    self->slot.target->vt[15](self->slot.target, a, b);
}

class CCarLinkWorker2 {
public:
    CCarLinkWorker2(void *owner, const int &mode);
    char data[0xe0];
};

struct SLinkSlot2 {
    int pad[2];
    union {
        CCarLinkWorker2 *worker;
        SLinkTarget *target;
    };
};

struct SLinkWorkerOwner2 {
    char pad[0x130];
    char queue[0x170 - 0x130];
    char base[0x53c - 0x170];
    SLinkSlot2 slot;
};

int linkReady(SLinkWorkerOwner2 *self) __asm__("FUN_0887b294");
void startLinkQueue(void *queue) __asm__("FUN_08879c10");
void forwardLink2(SLinkWorkerOwner2 *self, int a, int b) __asm__("FUN_0887b2c0");

void forwardLink2(SLinkWorkerOwner2 *self, int a, int b)
{
    if (!linkReady(self))
        startLinkQueue(self->queue);
    SLinkSlot2 &s = self->slot;
    if (!s.worker)
        s.worker = new CCarLinkWorker2(self->base, 1);
    self->slot.target->vt[14](self->slot.target, a, b);
}

extern const CHBTraceInfo traceKeyPolicyA __asm__("d_09cff5dc");
extern const char sKeyPolicyA[] __asm__("s_096809b4");
extern const CHBTraceInfo traceKeyPolicyB __asm__("d_09cff5ac");
extern const char sKeyPolicyB[] __asm__("s_09680a78");
long long namedKey(const SNamed *named) __asm__("FUN_085bd450");
void updateKeyPolicyA(SPolicy *policy, const unsigned int &on, const SNamed *key) __asm__("FUN_09124a78");
void updateKeyPolicyB(SPolicy *policy, const unsigned int &on, const SNamed *key) __asm__("FUN_09124920");
void applyKeyPolicyA(STaskOwner *self, const int &on) __asm__("FUN_0887a85c");
void applyKeyPolicyB(STaskOwner *self, const int &on) __asm__("FUN_0887abb0");

void applyKeyPolicyA(STaskOwner *self, const int &on)
{
    CHBTrace trace(&traceKeyPolicyA);
    updateKeyPolicyA(&self->policy, on, &self->named);
    if (trace.isEnabled(64))
        trace.debug(sKeyPolicyA, !on ? sPolicyOff : sPolicyOn, namedKey(&self->named));
    flushQueue(&self->queue);
}

void applyKeyPolicyB(STaskOwner *self, const int &on)
{
    CHBTrace trace(&traceKeyPolicyB);
    updateKeyPolicyB(&self->policy, on, &self->named);
    if (trace.isEnabled(64))
        trace.debug(sKeyPolicyB, !on ? sPolicyOff : sPolicyOn, namedKey(&self->named));
    flushQueue(&self->queue);
}

class CCarKeyTask : public CCarTask {
public:
    CCarKeyTask(STaskOwner *owner, const SNamed &key);
    char more[0x15c - 12];
};

extern const CHBTraceInfo traceKeyTask __asm__("d_09cff5b8");
extern const char sKeyTask[] __asm__("s_09680a44");
extern const char sKeyTaskOn[] __asm__("s_09680a34");
extern const char sKeyTaskOff[] __asm__("s_09680a3c");
void postKeyTask(STaskOwner *self, const SNamed &key, const int &on) __asm__("FUN_0887aaf4");

void postKeyTask(STaskOwner *self, const SNamed &key, const int &on)
{
    CHBTrace trace(&traceKeyTask);
    if (trace.isEnabled(64))
        trace.debug(sKeyTask, namedKey(&key), on ? sKeyTaskOn : sKeyTaskOff);
    postTask(&self->queue, new CCarKeyTask(self, key));
}

extern const CHBTraceInfo traceKeyPolicyC __asm__("d_09cff5c4");
extern const char sKeyPolicyC[] __asm__("s_09680a00");
void updateKeyPolicyC(SPolicy *policy, const unsigned int &on, const SNamed *key) __asm__("FUN_091249cc");
void applyKeyPolicyC(STaskOwner *self, const int &on) __asm__("FUN_0887a9a8");

void applyKeyPolicyC(STaskOwner *self, const int &on)
{
    CHBTrace trace(&traceKeyPolicyC);
    updateKeyPolicyC(&self->policy, on, &self->named);
    if (trace.isEnabled(64))
        trace.debug(sKeyPolicyC, !on ? sPolicyOff : sPolicyOn, namedText(&self->named).c_str(), namedKey(&self->named));
    flushQueue(&self->queue);
}

struct SNameCheckOwner {
    char pad[0x568];
    CHBString name;
};

extern const CHBTraceInfo traceNameCheck __asm__("d_09cff420");
extern const char sNameCheckBusy[] __asm__("s_096810bc");
extern const char sNameCheckPath[] __asm__("s_096810d0");
extern const char sNameCheckMissing[] __asm__("s_096810f0");
extern const CHBString carEmptyString __asm__("d_09a6b4c0");
int findNamed(const char *path, const char *name) __asm__("FUN_085d0b34");
void reportName(SNameCheckOwner *self, const CHBString &name, const int &found) __asm__("FUN_0887c350");
void checkName(SNameCheckOwner *self, const int &busy) __asm__("FUN_0887c3e4");

void checkName(SNameCheckOwner *self, const int &busy)
{
    CHBTrace trace(&traceNameCheck);
    if (busy) {
        trace.error(sNameCheckBusy);
        reportName(self, carEmptyString, 0);
    } else {
        unsigned found = findNamed(sNameCheckPath, self->name.c_str());
        if (found) {
            reportName(self, carEmptyString, 1);
        } else {
            trace.error(sNameCheckMissing, self->name.c_str());
            reportName(self, carEmptyString, found);
        }
    }
}

class CCarValue {
public:
    CCarValue();
    ~CCarValue();
    int data[2];
};

struct SCarArg {
    int pad;
};

class CCarArgTask : public CCarTask {
public:
    CCarArgTask(STaskOwner *owner, const SCarArg &arg);
    char more[28 - 12];
};

extern const CHBTraceInfo traceArgTask __asm__("d_09cff474");
extern const char sArgTask[] __asm__("s_096813f8");
void argText(const SCarArg &arg, CHBString &out) __asm__("FUN_0887da50");
void postArgTask(STaskOwner *self, const SCarArg &arg) __asm__("FUN_0887dac4");

void postArgTask(STaskOwner *self, const SCarArg &arg)
{
    CHBTrace trace(&traceArgTask);
    CCarValue value;
    CHBString text;
    argText(arg, text);
    if (trace.isEnabled(64))
        trace.debug(sArgTask, text.c_str());
    postTask(&self->queue, new CCarArgTask(self, arg));
}
