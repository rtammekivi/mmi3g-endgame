/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fweb -funswitch-loops */
/* asmtree-syms: _ZTV7CConfig=0x08091b04 _ZN7CConfigC1EiPKcS1_ii=0x0806908c _ZN7CConfigD1Ev=0x08069224 _ZN7CConfigD0Ev=0x08069328 _ZTV17CCommandProcessor=0x08091cf4 _ZN17CCommandProcessorC1Ei=0x080699b4 _ZN17CCommandProcessorD1Ev=0x08069a08 _ZN17CCommandProcessorD0Ev=0x08069a3c */
/* asmtree-syms: _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c _ZN10CSemaphoreC1Ev=0x08081b94 _ZN10CSemaphoreD1Ev=0x08081bf0 _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD2Ev=0x080450d0 _ZN14CParserFactoryC1Ev=0x0806b124 _ZN14CParserFactoryD1Ev=0x0806b144 _ZN6CValueC1EjPKvi=0x08048894 _ZN6CValueD1Ev=0x08046a20 */
/* asmtree-syms: _ZN10CContainerC1EiPKcS1_=0x08046460 _ZN10CDiagStateC1EiPKcS1_S1_=0x08088ce8 _ZN10COutNotifyC1EiPKcS1_=0x0805f284 _ZN11CProcessGPSC1EiPKcS1_=0x0805a06c _ZN13CSensorReplayC1EiPKcS1_=0x080521c0 _ZN13CStorageQueueC1EiPKcS1_ii=0x08056828 _ZN8CStorageC1EiPKcS1_S1_=0x08056978 _ZN6CSeActC1EiPKcS1_S1_=0x08088114 _ZN6CInCh5C1EiPKcS1_ii=0x08060b6c _ZN20CProcessGPSbyNavLibsC1EiPKcS1_=0x08058154 _ZN15CProcessGPS_hfsC1EiPKcS1_=0x08058650 _ZN15CProcessCh5_hfsC1EiPKcS1_=0x0805ace4 _ZN8CStartupC1EiPKcS1_i=0x0804b92c _ZN17CServerSocketTaskC1EiPKcS1_iii=0x08057cd4 _ZN9COperatorC1EiPKcS1_S1_=0x08088c74 _ZN8COutBaseC1EiPKcS1_=0x0805f348 _ZN11CProcessCh5C1EiPKcS1_=0x0805c56c _ZN6CInLVMC1EiPKcS1_ii=0x08055fbc _ZN6CInGpsC1EiPKcS1_ii=0x080613dc _ZN11CTimeAccessC1EiPKcS1_ii=0x08043894 _ZN17COutDeadReckoningC1EiPKcS1_ii=0x080637a4 _ZN6CValueC1Ei=0x080484b4 _ZN6CValueD1Ev=0x08046a20 */
/* asmtree-syms: _ZN6CValueC1EPKc=0x08048254 _ZN6CValueC1Ej=0x08048434 */
#define CVALUE_IMPL
#include <stdlib.h>
#include <string.h>
#include "CContainer.h"
#include "CThread.h"
#include "CSemaphore.h"
#include "CTrace.h"

extern "C" char *ltoa(long v, char *buf, int radix);
void *operator new(unsigned n) throw();
void closeLog() __asm__("FUN_0806adfc");
CContainer *rootObject() __asm__("FUN_08048abc");
void dumpIds(CContainer *root, const char *file) __asm__("FUN_08048f8c");
extern const char *buildTime __asm__("d_08099790");
extern char dumpFile[] __asm__("d_08099578");

class CConfigLogger {
public:
    static void print(const char *fmt, ...) __asm__("FUN_0806b034");
};

class CStartable : public CContainer {
public:
    CStartable();
    virtual int start();
};

extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
extern CClassInfo iosRootClass __asm__("d_0809aca8");
extern CClassInfo errorObjectClass __asm__("d_0809ac8c");
void sleepMs(int ms) __asm__("FUN_080822f8");

class CTimerService {
public:
    static CTimerService *instance() __asm__("FUN_08048b28");
    int start(int *handle, int ms, CIOSObject *owner) __asm__("FUN_08043be0");
};

class CParser {
public:
    virtual ~CParser();
    virtual int init();
    virtual int next(void *token);
};

class CParserFactory {
public:
    CParserFactory();
    virtual ~CParserFactory();
    CParser *create(const char *file, const char *bin) __asm__("FUN_0806b1c0");
    CParser *release(CParser *p) __asm__("FUN_0806b2c8");
    static void setLog(const char *name) __asm__("FUN_0806b110");

    CParser *mParser;
    int mFd;
};

class CCommandProcessor : public CIOSObject {
public:
    CCommandProcessor(int id);
    virtual ~CCommandProcessor();
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_0806aa58");

    int process(void *token) __asm__("FUN_0806ab2c");
    int processMonitorAlias(int *t) __asm__("FUN_08069a7c");
    int processStart(int *t) __asm__("FUN_08069ac4");
    int processOperation(int *t) __asm__("FUN_08069b80");
    int processListener(int *t) __asm__("FUN_08069c58");
    int processCreate(int *t) __asm__("FUN_08069d00");
    int processGroup(int *t) __asm__("FUN_0806a7f0");
    int processMonitor(int *t) __asm__("FUN_0806a95c");
    int processWait(int *t) __asm__("FUN_0806aa74");

    float mConfigVersion;
    float mSisVersion;
    float mProjectVersion;
    long mDebugLevel;
    char mAuthor[256];
    char mProject[256];
    const char *project() const { return mProject; }
    char mBuildDate[256];
    CSemaphore mSem;
};

class CConfig : public CContainer, public CThreadOwner {
public:
    CConfig(int id, const char *file, const char *bin, int prio, int policy);
    virtual ~CConfig();
    virtual void onTimer(int *t) __asm__("FUN_0806991c");
    virtual int init() __asm__("FUN_0806942c");
    virtual int threadInit() __asm__("FUN_08069968");
    virtual int threadRun() __asm__("FUN_08069864");
    virtual void threadExit(int timeout) __asm__("FUN_08069998");
    virtual CThread *thread() __asm__("FUN_08069074");

    static CConfig *create(int id, const char *file, const char *log, const char *bin, int prio, int policy)
        __asm__("FUN_080691b4");
    int convertConfig() __asm__("FUN_0806949c");
    int processConfig() __asm__("FUN_08069730");
    void postProcess() __asm__("FUN_08069544");

    CThread mThread;
    CCommandProcessor mCmd;
    CParserFactory mFactory;
    int mTokens;
    int m46c;
    CParser *mParser;
    char *mFile;
    char *mBin;
    int mTimer;
};

CConfig::CConfig(int id, const char *file, const char *bin, int prio, int policy)
    : CContainer(id, "", ""), mThread(prio, policy), mCmd(0x7c00000b)
{
    mTokens = 0;
    m46c = 0;
    mParser = 0;
    mFile = 0;
    mBin = 0;
    mTimer = -1;
    if (file != 0 && strlen(file) != 0) {
        mFile = (char *)malloc(strlen(file) + 1);
        if (mFile != 0)
            strcpy(mFile, file);
    }
    if (bin != 0 && strlen(bin) != 0) {
        mBin = (char *)malloc(strlen(bin) + 1);
        if (mBin != 0)
            strcpy(mBin, bin);
    }
}

CConfig::~CConfig()
{
    if (mFile != 0)
        free(mFile);
    if (mBin != 0)
        free(mBin);
    mThread.stop(-1);
}

CConfig *CConfig::create(int id, const char *file, const char *log, const char *bin, int prio, int policy)
{
    CParserFactory::setLog(log);
    CConfig *c = new CConfig(id, file, bin, prio, policy);
    return c;
}

int CConfig::init()
{
    debugStd("Ndr::CConfig::init()\n");
    mParser = mFactory.create(mFile, mBin);
    if (mParser == 0)
        return 0;
    if (mParser->init() == -1)
        return 0;
    return threadInit();
}

int CConfig::convertConfig()
{
    char token[0x411c];

    if (mParser == 0)
        return -1;
    unsigned start = getTimeMs();
    for (;;) {
        if (mParser->next(token) != 0)
            break;
        mTokens++;
    }
    mParser = mFactory.release(mParser);
    debugErr("CConfig::convertConfig: required time %ld ms for %ld read tokens\n", getTimeMs() - start, mTokens);
    closeLog();
    return -1;
}

int CConfig::processConfig()
{
    char token[0x411c];
    int r = -1;
    if (mParser == 0)
        return r;
    unsigned start = getTimeMs();
    int e;
    do {
        e = mParser->next(token);
        if (e == 0) {
            mTokens++;
            r = mCmd.process(token);
            if (r >= 0)
                m46c++;
        }
    } while (e == 0);
    if (mParser != 0)
        mParser = mFactory.release(mParser);
    debugErr("CConfig::processConfig: required time %ld ms for %ld detected tokens\n", getTimeMs() - start, m46c);
    closeLog();
    postProcess();
    char *f = dumpFile[0] ? dumpFile : 0;
    if (f != 0)
        dumpIds(rootObject(), f);
    return r;
}

void CConfig::postProcess()
{
    CContainer *root = rootObject();
    lock(id());
    CIOSObject *major = root->member(0x200fa);
    major->update(CValue(2u), -1);
    CIOSObject *minor = root->member(0x200fb);
    minor->update(CValue(4u), -1);
    CIOSObject *build = root->member(0x200fc);
    build->update(CValue(buildTime), -1);
    root->member(0x200fd)->update(CValue(1), -1);
    root->member(0x200fe)->update(CValue(4), -1);
    CIOSObject *project = root->member(0x200ff);
    project->update(CValue(mCmd.project()), -1);
    unlock();
    CTrace::instance()->point(0x578, 6);
    CTrace::log(5, "v%d.%d, build at: %s (utc)\n", major->value(-1).ushortValue(), minor->value(-1).ushortValue(), (char *)build->value(-1).payload());
}

int CConfig::threadInit()
{
    return mThread.start((IRunnable *)(CThreadOwner *)this);
}

int CConfig::threadRun()
{
    unsigned start = getTimeMs();
    if (mBin != 0) {
        convertConfig();
        exit(0);
    }
    processConfig();
    mTimer = CTimerService::instance()->start(&mTimer, 1000, this);
    unsigned t = getTimeMs() - start;
    CTrace::instance()->point(0x578, 14);
    CTrace::log(5, "IOSSystemConfiguration done after %ld ms\n", t);
    mThread.detach();
    return 0;
}

void CConfig::onTimer(int *t)
{
    if (*t == mTimer)
        delete this;
    else
        debugErr("CConfig: wrong timer handle\n");
}

CThread *CConfig::thread()
{
    return &mThread;
}

void CConfig::threadExit(int timeout)
{
    mThread.stop(timeout);
}

CCommandProcessor::CCommandProcessor(int id) : CIOSObject(id, "", "", "")
{
    memset(&mConfigVersion, 0, 0x310);
}

CCommandProcessor::~CCommandProcessor()
{
}

void CCommandProcessor::notify(CIOSObject *src, int arg)
{
    int ok = 1;
    ok &= mSem.post();
}

int CCommandProcessor::processMonitorAlias(int *t)
{
    CIOSObject *obj = rootObject()->member(t[2]);
    rootObject()->addMember(t[1], obj, 0);
    return 0;
}

int CCommandProcessor::processStart(int *t)
{
    int r = -1;
    CIOSObject *obj = rootObject()->member(t[1]);
    CThreadOwner *o = (CThreadOwner *)obj->cast(&threadOwnerClass);
    if (o != 0) {
        r = 0;
        o->threadInit();
        CConfigLogger::print("processStart, id: 0x%lx\n", t[1]);
    } else if (obj->cast(&iosRootClass) != 0) {
        r = 0;
        ((CStartable *)obj)->start();
        CConfigLogger::print("processStart, id: 0x%lx\n", t[1]);
    } else {
        CConfigLogger::print("ERROR ! processStart: id: 0x%lx not found or not startable\n", t[1]);
        debugErr("CCommandProcessor: processStart failed with unknown or not startable id (%08x)\n", t[1]);
    }
    return r;
}

int CCommandProcessor::processListener(int *t)
{
    CContainer *root = rootObject();
    CIOSObject *obj = root->member(t[1]);
    if (obj->cast(&errorObjectClass) != 0) {
        CConfigLogger::print("ERROR ! processAddListener: id: 0x%lx not found\n", t[1]);
        debugErr("CCommandProcessor: processAddListener failed with unknown id (%08x)\n", t[1]);
        return -1;
    }
    obj->addListener(root->member(t[2]), -1);
    CConfigLogger::print("processAddListener, id: 0x%lx, listener: 0x%lx\n", t[1], t[2]);
    return -1;
}

struct CCreateToken {
    int type;
    int id;
    unsigned cls;
    int timeout;
    short flags;
    short prio;
    short sched;
    short port;
    short f24;
    short dataLen;
    char name[256];
    char data[1];
};

class CDiagState : public CIOSObject {
public:
    CDiagState(int id, const char *name, const char *b, const char *c);
    virtual int level() __asm__("FUN_08088dc0");
    virtual void setLevel(unsigned level) __asm__("FUN_08088dd2");
    virtual void setValues(const CValue &ok, const CValue &fail) __asm__("FUN_08088dec");
    virtual void setDelay(int ms) __asm__("FUN_08088e1c");
    char mRest[0xa0 - sizeof(CIOSObject)];
};

class CSeAct : public CIOSObject {
public:
    CSeAct(int id, const char *name, const char *b, const char *c);
    virtual void setValid(const CValue &v) __asm__("FUN_08088240");
    int mInvalid;
};

class CStorage : public CContainer {
public:
    CStorage(int id, const char *name, const char *b, const char *dir);
    virtual int load(CIOSObject *obj) __asm__("FUN_08056f64");
    virtual int store(CIOSObject *obj) __asm__("FUN_08056fe4");
    virtual int loadAll() __asm__("FUN_0805703c");
    virtual int loadPersistentValues() __asm__("FUN_08056cf4");
    char mRest[0x4bc - sizeof(CContainer)];
};

class COperator : public CIOSObject {
public:
    COperator(int id, const char *name, const char *b, const char *c);
    char mRest[0xa4 - sizeof(CIOSObject)];
};

class CInCh5 : public CIOSObject {
public:
    CInCh5(int id, const char *name, const char *b, int prio, int policy);
    char mRest[0x6c4 - sizeof(CIOSObject)];
};

class CInLVM : public CIOSObject {
public:
    CInLVM(int id, const char *name, const char *b, int prio, int policy);
    char mRest[0x18bc - sizeof(CIOSObject)];
};

class CStorageQueue : public CIOSObject {
public:
    CStorageQueue(int id, const char *name, const char *b, int prio, int policy);
    char mRest[0x114 - sizeof(CIOSObject)];
};

class CInGps : public CIOSObject {
public:
    CInGps(int id, const char *name, const char *b, int prio, int policy);
    char mRest[0xfe4 - sizeof(CIOSObject)];
};

class CTimeAccess : public CIOSObject {
public:
    CTimeAccess(int id, const char *name, const char *b, int prio, int policy);
    char mRest[0xd8 - sizeof(CIOSObject)];
};

class CServerSocketTask : public CIOSObject {
public:
    CServerSocketTask(int id, const char *name, const char *b, int port, int prio, int policy);
    char mRest[0x4138 - sizeof(CIOSObject)];
};

class COutDeadReckoning : public CIOSObject {
public:
    COutDeadReckoning(int id, const char *name, const char *b, int a, int c);
    char mRest[0x15c8 - sizeof(CIOSObject)];
};

class CStartup : public CIOSObject {
public:
    CStartup(int id, const char *name, const char *b, int run);
    char mRest[0x90 - sizeof(CIOSObject)];
};

class CProcessGPSbyNavLibs : public CIOSObject {
public:
    CProcessGPSbyNavLibs(int id, const char *name, const char *b);
    char mRest[0xf08 - sizeof(CIOSObject)];
};

class CProcessGPS : public CIOSObject {
public:
    CProcessGPS(int id, const char *name, const char *b);
    char mRest[0xa60 - sizeof(CIOSObject)];
};

class CProcessGPS_hfs : public CIOSObject {
public:
    CProcessGPS_hfs(int id, const char *name, const char *b);
    char mRest[0x8238 - sizeof(CIOSObject)];
};

class CProcessCh5 : public CIOSObject {
public:
    CProcessCh5(int id, const char *name, const char *b);
    char mRest[0x148 - sizeof(CIOSObject)];
};

class CProcessCh5_hfs : public CIOSObject {
public:
    CProcessCh5_hfs(int id, const char *name, const char *b);
    char mRest[0x1a8 - sizeof(CIOSObject)];
};

class COutNotify : public CIOSObject {
public:
    COutNotify(int id, const char *name, const char *b);
    char mRest[0xa8 - sizeof(CIOSObject)];
};

class COutBase : public CIOSObject {
public:
    COutBase(int id, const char *name, const char *b);
    char mRest[0xa8 - sizeof(CIOSObject)];
};

class CSensorReplay : public CIOSObject {
public:
    CSensorReplay(int id, const char *name, const char *b);
    char mRest[0x804 - sizeof(CIOSObject)];
};

class CDebug : public CIOSObject {
public:
    CDebug();
    static CDebug *instance() __asm__("FUN_080893c4");
};

class CNdrSystem {
public:
    static CNdrSystem *instance() __asm__("FUN_08049ea8");
};

int CCommandProcessor::processCreate(int *tok)
{
    int r = 0;
    CCreateToken *t = (CCreateToken *)tok;
    switch (t->cls) {
    case 0x507b0d99: {
        CSeAct *o = new CSeAct(t->id, "", "", "");
        if (o != 0) {
            if (t->dataLen > 0)
                o->value(-1).setRaw(t->dataLen, t->data);
            if (t->flags != 0)
                o->setValid(CValue(0));
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CSeAct, id: 0x%lx, flags: %ld, datasize:%d bytes\n", t->id, t->flags,
                                 t->dataLen);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory", t->id);
            CConfigLogger::print("ERROR ! processCreate CSeAct, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0xa5bcc818: {
        CTimeAccess *o = new CTimeAccess(t->id, "", "", t->prio, t->sched);
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CTimeAccess, id: 0x%lx, prio: %ld, sched:%d\n", t->id, t->prio, t->sched);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory", t->id);
            CConfigLogger::print("ERROR ! processCreate CTimeAccess, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x1b769bda: {
        CContainer *o = new CContainer(t->id, "", "");
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CContainer, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory", t->id);
            CConfigLogger::print("ERROR ! processCreate CContainer, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x55fab9f3: {
        CDiagState *o = new CDiagState(t->id, "", "", "");
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CMonitor, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory", t->id);
            CConfigLogger::print("ERROR ! processCreate CMonitor, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x903b8b83: {
        COperator *o = new COperator(t->id, "", "", "");
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CRule, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CRule, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0xa720c454: {
        CStorage *o = new CStorage(t->id, "", "", t->name);
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CStorage, id: 0x%lx\n", t->id);
            o->loadPersistentValues();
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CStorage, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x757cd65d: {
        CStorageQueue *o = new CStorageQueue(t->id, "", "", t->prio, t->sched);
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CStorageQueue, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CStorageQueu, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x50090b5b: {
        COutBase *o = new COutBase(t->id, "", "");
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate COutNavCore, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate COutNavCore, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x41c3b310: {
        COutNotify *o = new COutNotify(t->id, "", "");
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate COutNotify, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate COutNotify, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x60c240bd: {
        COutDeadReckoning *o = new COutDeadReckoning(t->id, "", "", 0, 2);
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate COutDeadReckoning, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate COutDeadReckoning, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x4ede067e: {
        CInGps *o = new CInGps(t->id, "", "", t->prio, t->sched);
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CInGPS, id: 0x%lx, prio: %ld, sched: %ld\n", t->id, t->prio, t->sched);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CInGPS, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x4cfdce44: {
        CInCh5 *o = new CInCh5(t->id, "", "", t->prio, t->sched);
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CInCh5, id: 0x%lx, prio: %ld, sched: %ld\n", t->id, t->prio, t->sched);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CInCh5, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x515a5577: {
        CInLVM *o = new CInLVM(t->id, "", "", t->prio, t->sched);
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CInLVM, id: 0x%lx, prio: %ld, sched: %ld\n", t->id, t->prio, t->sched);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CInLVM, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0xdd41c448:
        if (rootObject() != 0)
            CConfigLogger::print("processCreate CIOSRoot, id: 0x%lx\n", t->id);
        else {
            debugErr("CCommandProcessor: creation of (static) IOSRoot failed\n");
            CConfigLogger::print("ERROR ! processCreate CIOSRoot, id: 0x%lx failed.\n", t->id);
        }
        break;
    case 0x07e6e6c2: {
        CServerSocketTask *o = new CServerSocketTask(t->id, "", "", t->port, t->prio, t->sched);
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CServerSocketTask, id: 0x%lx, port: %d, prio: %ld, sched: %ld\n", t->id, t->port, t->prio, t->sched);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CServerSocketTask, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x4718f262:
        if (CNdrSystem::instance() != 0)
            CConfigLogger::print("processCreate CIOSubsystem, id: 0x%lx\n", t->id);
        else {
            debugErr("CCommandProcessor: creation of CIOSubsystem failed\n");
            CConfigLogger::print("ERROR ! processCreate CIOSubsystem, id: 0x%lx failed.\n", t->id);
        }
        break;
    case 0x770447e8: {
        CSensorReplay *o = new CSensorReplay(t->id, "", "");
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CSensorReplay, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CSensorReplay, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0xf99cbc56: {
        CStartup *o = new CStartup(t->id, "", "", 0);
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CStartup, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CStartup, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x65f3808c: {
        CDebug *o = CDebug::instance();
        if (o != 0) {
            rootObject()->addMember(0x7c000007, o, 0);
            CConfigLogger::print("processCreate CDebug, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CDebug, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x1c9ec2a2: {
        CProcessGPS *o = new CProcessGPS(t->id, "", "");
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CProcessGPS, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CProcessGPS, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x51d4bd78: {
        CProcessGPS_hfs *o = new CProcessGPS_hfs(t->id, "", "");
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CProcessGPS_hfs, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CProcessGPS_hfs, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x179eff3e: {
        CProcessCh5_hfs *o = new CProcessCh5_hfs(t->id, "", "");
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CProcessCh5_hfs, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CProcessCh5_hfs, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x1abe8a68: {
        CProcessCh5 *o = new CProcessCh5(t->id, "", "");
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CProcessCh5, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CProcessCh5, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    case 0x9d2a2558: {
        CProcessGPSbyNavLibs *o = new CProcessGPSbyNavLibs(t->id, "", "");
        if (o != 0) {
            rootObject()->addMember(o, 0);
            CConfigLogger::print("processCreate CProcessGPSbyNavLibs, id: 0x%lx\n", t->id);
        } else {
            debugErr("CCommandProcessor: create id (%08x) failed with no memory\n", t->id);
            CConfigLogger::print("ERROR ! processCreate CProcessGPSbyNavLibs, id: 0x%lx failed.\n", t->id);
        }
        break;
    }
    default:
        debugErr("CCommandProcessor: create id (%08x) failed with unknown class type\n", t->id);
        CConfigLogger::print("ERROR ! processCreate with unknown class type, id: 0x%lx failed.\n", t->id);
        break;
    }
    return r;
}

int CCommandProcessor::processGroup(int *t)
{
    char missing[0x4000];
    int count = -1;
    memset(missing, 0, 0x4000);
    CContainer *root = rootObject();
    CContainer *group = (CContainer *)root->member(t[1]);
    if (group->cast(&errorObjectClass) != 0) {
        CConfigLogger::print("ERROR ! processGroup: id: 0x%lx not found\n", t[1]);
        debugErr("CCommandProcessor: processGroup failed with unknown id (%08x)\n", t[1]);
    } else {
        int i = 0;
        count = 0;
        for (; i < t[2]; i++) {
            CIOSObject *m = root->member(t[4 + i]);
            if (m->cast(&errorObjectClass) != 0) {
                strcat(missing, " 0x");
                ltoa(t[4 + i], missing + strlen(missing), 16);
            } else {
                if (t[3] == 1)
                    group->addMember(m, 1);
                else
                    group->addMember(m, 0);
                count++;
            }
        }
        CConfigLogger::print("processGroup, id: 0x%lx, %d elements\n", t[1], count);
        if (t[2] != count)
            CConfigLogger::print("ERROR: processGroup, id: 0x%lx, unknown ids: %s\n", t[1], missing);
        __asm__("" : : "r"(i));
    }
    return count;
}

int CCommandProcessor::processMonitor(int *t)
{
    CIOSObject *obj = rootObject()->member(t[1]);
    CDiagState *mon = (CDiagState *)obj;
    register CIOSObject *o4 __asm__("r4") = obj;
    if (o4->cast(&errorObjectClass) != 0) {
        CConfigLogger::print("ERROR ! processMonitorConfig: id: 0x%lx not found\n", t[1]);
        debugErr("CCommandProcessor: processMonitorConfig failed with unknown id (%08x)\n", t[1]);
        return -1;
    }
    mon->setLevel(t[2]);
    mon->setValues(CValue(t[3], &t[4], 1), CValue(t[68], &t[69], 1));
    mon->setDelay(t[133]);
    CConfigLogger::print("processMonitorConfig, id: 0x%lx, Type: %d \n", t[1], t[2]);
    return -1;
}

int CCommandProcessor::processWait(int *t)
{
    CIOSObject *obj = rootObject()->member(t[1]);
    if (obj->cast(&errorObjectClass) != 0) {
        CConfigLogger::print("INFO ! processWaitForId with error-id and timeout value (%ld ms) \n", t[2]);
        debugErr("CCommandProcessor: processWaitForId with error-id and timeout value (%ld ms) \n", t[2]);
        if (t[2] != -1)
            sleepMs(t[2]);
        return -1;
    }
    obj->addListener(this, -1);
    mSem.wait(0);
    obj->removeListener(this, -1);
    return -1;
}

int CCommandProcessor::process(void *token)
{
    int *t = (int *)token;
    int r = 0;
    switch (t[0]) {
    case 0x52:
        return processWait(t);
    case 0x34:
        return processMonitor(t);
    case 0x30:
        return processCreate(t);
    case 0x16:
        strcpy(mAuthor, (char *)&t[1]);
        CConfigLogger::print("Author (%s)\n", (char *)&t[1]);
        break;
    case 0x10:
        mConfigVersion = *(float *)&t[1];
        CConfigLogger::print("ConfigVersion (%f)\n", (double)*(float *)&t[1]);
        break;
    case 0x11:
        mSisVersion = *(float *)&t[1];
        CConfigLogger::print("RequiredSisVersion (%f)\n", (double)*(float *)&t[1]);
        break;
    case 0x1d:
        mProjectVersion = *(float *)&t[1];
        CConfigLogger::print("ProjectVersion (%f)\n", (double)*(float *)&t[1]);
        break;
    case 0x53:
        mDebugLevel = t[1];
        CConfigLogger::print("DebugLevel (%ld)\n", t[1]);
        break;
    case 0x31:
        return processListener(t);
    case 0x33:
        return processMonitorAlias(t);
    case 0x1c:
        strcpy(mProject, (char *)&t[1]);
        CConfigLogger::print("Project (%s)\n", (char *)&t[1]);
        break;
    case 0x32:
        return processGroup(t);
    case 0x17:
        strcpy(mBuildDate, (char *)&t[1]);
        CConfigLogger::print("BuildDate (%s)\n", (char *)&t[1]);
        break;
    case 0x35:
        return processOperation(t);
    case 0x50:
        return processStart(t);
    default:
        CConfigLogger::print("processToken , unknown token 0x%02X\n", t[0]);
        r = -1;
        break;
    }
    return r;
}
