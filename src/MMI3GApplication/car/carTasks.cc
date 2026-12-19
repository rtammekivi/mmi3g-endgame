/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN12CCarIntTaskAC1EP10STaskOwneri=0x08879ff4 _ZN12CCarRefTaskAC1EP10STaskOwnerRKi=0x08879ee0 _ZN12CCarIntTaskBC1EP10STaskOwneri=0x0887a598 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN13CCarValueTaskC1EP10STaskOwnerRKi=0x0887d888 _ZN12CCarPairListC1EP10STaskOwnerPKv=0x0887d96c _ZN14CCarStringListC1EP10STaskOwnerPKv=0x0887d7d8 _ZN14CCarLinkWorkerC1EPvRKi=0x0888560c _ZN15CCarLinkWorker2C1EPvRKi=0x08886d8c _ZN11CCarKeyTaskC1EP10STaskOwnerRK6SNamed=0x08879f58 _ZN9CCarValueC1Ev=0x08328cc4 _ZN9CCarValueD1Ev=0x08305d40 _ZN11CCarArgListC1Ei=0x0806c468 _ZN11CCarArgListD1Ev=0x0804d4b0 _ZN11CCarArgTaskC1EP10STaskOwnerRK7SCarArg=0x0887d794 _ZN10CCarKeyRecC1Ev=0x085bf8a4 _ZN10CCarKeyRecD1Ev=0x085bf930 */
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

struct SLinkSlot3 {
    int pad[5];
    union {
        CCarLinkWorker *worker;
        SLinkTarget *target;
    };
};

struct SLinkWorkerOwner3 {
    char pad[0x174];
    char base[0x53c - 0x174];
    SLinkSlot3 slot;
};

void forwardLink3(SLinkWorkerOwner3 *self, int a, int b) __asm__("FUN_0887b944");

void forwardLink3(SLinkWorkerOwner3 *self, int a, int b)
{
    SLinkSlot3 &s = self->slot;
    if (!s.worker)
        s.worker = new CCarLinkWorker(self->base, 2);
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

struct SNameCheckOwner2 {
    char pad[0x14c];
    char sink[0x56c - 0x14c];
    CHBString name;
};

extern const CHBTraceInfo traceNameCheck2 __asm__("d_09cff414");
extern const char sNameCheck2Busy[] __asm__("s_096811bc");
extern const char sNameCheck2Pattern[] __asm__("s_09681178");
extern const char sNameCheck2Found[] __asm__("s_09681190");
void reportName2(SNameCheckOwner2 *self, const CHBString &name, const int &found) __asm__("FUN_0887c5bc");
int postNameFound(void *sink, const int &status) __asm__("FUN_08879c80");
void checkName2(SNameCheckOwner2 *self, const int &busy) __asm__("FUN_0887c664");

void checkName2(SNameCheckOwner2 *self, const int &busy)
{
    CHBTrace trace(&traceNameCheck2);
    if (!busy) {
        unsigned found = findNamed(self->name.c_str(), sNameCheck2Pattern);
        if (found) {
            trace.info(sNameCheck2Found, self->name.c_str());
            postNameFound(self->sink, 0);
        } else {
            trace.error(sNameCheckMissing, self->name.c_str());
            reportName2(self, carEmptyString, found);
        }
    } else {
        trace.error(sNameCheck2Busy);
        reportName2(self, carEmptyString, 0);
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

struct SPendingList {
    int m_count;
    int m_capacity;
    long long *m_data;
    int m_default[2];
    int count() const { return m_count; }
};

class CCarArgList {
public:
    CCarArgList(int capacity);
    ~CCarArgList();
    void append(const CHBString &s) __asm__("FUN_08064d54");
    int m[3];
    CHBString m_default;
};

class CCarQueryService {
public:
    virtual void v0();
    virtual void v1();
    virtual int query(const void *name, const CHBString &what, int a, int b, CCarArgList *args, int kind,
                      CCarValue *value, int c);
};

struct SQueryLink {
    int pad[9];
    CCarQueryService *service;
};

class SAdbStateSink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void setAdbState(const int &state);
};

class SQueryOwnerBase {
public:
    virtual void b0();
    char pad[16];
};

struct SQueryOwner : SQueryOwnerBase, SAdbStateSink {
    char pad[0x168 - 24];
    char name[0x17c - 0x168];
    SQueryLink link;
    char pad2[0x208 - 0x17c - sizeof(SQueryLink)];
    SPendingList pending;
    int busy;
    int countQuery;
    char pad4[0x4fc - 0x224];
    SLimit limit;
    char pad5[0x560 - 0x500];
    int verbose;
    char pad6[0x570 - 0x564];
    char queue[4];

    void runQuery() __asm__("FUN_0887ea98");
    void onAdbState(const int &state, const int &kind) __asm__("FUN_0887f888");
};

extern const char sQueryWhat[] __asm__("s_096815f4");
void applyQueryPolicy(SQueryOwner *self, const int &on, SLimit *limit) __asm__("FUN_0887aebc");
long long *pendingAt(SPendingList *list, int i) __asm__("FUN_08788888");
void pendingRemove(SPendingList *list, int first, int last) __asm__("FUN_087889a4");
void setCarValue(CCarValue *v, long long x) __asm__("FUN_08329510");

void SQueryOwner::runQuery()
{
    SPendingList &list = pending;
    if (!list.count()) {
        applyQueryPolicy(this, 0, &limit);
    } else if (!busy && link.service) {
        CCarValue value;
        setCarValue(&value, *pendingAt(&list, 0));
        pendingRemove(&list, 0, 0);
        CCarArgList args(1);
        busy = link.service->query(name, CHBString(sQueryWhat), 0, -1, &args, 4, &value, -1);
    } else {
        applyQueryPolicy(this, 1, &limit);
    }
}

class CCarKeyRec {
public:
    CCarKeyRec();
    ~CCarKeyRec();

private:
    int m_vt;
    CHBString m_s[6];
};

class CCarKeySrc;
class CCarKeyDir;

void loadKeyRec(const CCarKeySrc *src, CCarKeyRec *rec) __asm__("FUN_085bd434");
void storeKeyRec(CCarKeySrc *src, const CCarKeyRec *rec) __asm__("FUN_085bd41c");
CCarKeyDir *carKeyDir() __asm__("FUN_0889021c");
void lookupKey(CCarKeyDir *dir, const CHBString *name, CHBString *value, CHBString *a, CHBString *b) __asm__("FUN_08890248");
const CHBString *keyRecNameA(CCarKeyRec *rec) __asm__("FUN_085bfb4c");
void setKeyRecValueA(CCarKeyRec *rec, const CHBString &v) __asm__("FUN_085bfb34");
const CHBString *keyRecNameB(CCarKeyRec *rec) __asm__("FUN_085bfba0");
void setKeyRecValueB(CCarKeyRec *rec, const CHBString &v) __asm__("FUN_085bfb88");
void syncKey(void *self, CCarKeySrc *src) __asm__("FUN_0887d34c");

void syncKey(void *self, CCarKeySrc *src)
{
    CCarKeyRec rec;
    CHBString value;
    CHBString a;
    CHBString b;
    loadKeyRec(src, &rec);
    lookupKey(carKeyDir(), keyRecNameA(&rec), &value, &a, &b);
    setKeyRecValueA(&rec, value);
    lookupKey(carKeyDir(), keyRecNameB(&rec), &value, &a, &b);
    setKeyRecValueB(&rec, value);
    storeKeyRec(src, &rec);
}

extern const CHBTraceInfo traceAdbState __asm__("d_09cff450");
extern const char sAdbStateDebug[] __asm__("s_09681600");
extern const char sAdbTable[] __asm__("s_09681620");
extern const char sAdbCount[] __asm__("s_0968162c");
extern const char sAdbStateHmi[] __asm__("s_09681644");
const char *adbKindName(int kind) __asm__("FUN_0887c770");
const char *adbStateName(int state) __asm__("FUN_0887c7b0");
void prepareAdb(SQueryOwner *self) __asm__("FUN_0887c91c");
void flushAdbQueue(void *queue) __asm__("FUN_08883070");

void SQueryOwner::onAdbState(const int &state, const int &kind)
{
    CHBTrace trace(&traceAdbState);
    if (verbose && trace.isEnabled(64))
        trace.debug(sAdbStateDebug, adbKindName(kind), adbStateName(state));
    if (kind == 2) {
        int v = state;
        switch (v) {
        case 0:
            setAdbState((int)v);
            break;
        case 1: {
            prepareAdb(this);
            setAdbState((int)v);
            flushAdbQueue(queue);
            CCarArgList args(1);
            args.append(CHBString(sAdbTable));
            countQuery = link.service->query(name, CHBString(sAdbCount), 0, -1, &args, 0, 0, -1);
            break;
        }
        case 2:
            setAdbState((int)v);
            break;
        default:
            setAdbState(0);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sAdbStateHmi, adbStateName(state));
    }
}
