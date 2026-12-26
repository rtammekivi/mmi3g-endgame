/* asmtree-syms: _ZTV7CConfig=0x08091b04 _ZN7CConfigC1EiPKcS1_ii=0x0806908c _ZN7CConfigD1Ev=0x08069224 _ZN7CConfigD0Ev=0x08069328 _ZTV17CCommandProcessor=0x08091cf4 _ZN17CCommandProcessorC1Ei=0x080699b4 _ZN17CCommandProcessorD1Ev=0x08069a08 _ZN17CCommandProcessorD0Ev=0x08069a3c */
/* asmtree-syms: _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c _ZN10CSemaphoreC1Ev=0x08081b94 _ZN10CSemaphoreD1Ev=0x08081bf0 _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD2Ev=0x080450d0 _ZN14CParserFactoryC1Ev=0x0806b124 _ZN14CParserFactoryD1Ev=0x0806b144 _ZN6CValueC1EjPKvi=0x08048894 _ZN6CValueD1Ev=0x08046a20 */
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

class CDiagState : public CIOSObject {
public:
    CDiagState(int id, const char *name, const char *b, const char *c);
    virtual int level() __asm__("FUN_08088dc0");
    virtual void setLevel(unsigned level) __asm__("FUN_08088dd2");
    virtual void setValues(const CValue &ok, const CValue &fail) __asm__("FUN_08088dec");
    virtual void setDelay(int ms) __asm__("FUN_08088e1c");
};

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

class COperator : public CIOSObject {
public:
    COperator(int id, const char *name, const char *b, const char *c);
    virtual int addOperand(CIOSObject *o) __asm__("FUN_08088c38");
    virtual void addOperator(int op) __asm__("FUN_08088c20");
};

int CCommandProcessor::processOperation(int *t)
{
    CContainer *root = rootObject();
    COperator *op = (COperator *)root->member(t[1]);
    if (op->cast(&errorObjectClass) != 0) {
        CConfigLogger::print("ERROR ! processAddOperation: id: 0x%lx not found\n", t[1]);
        debugErr("CCommandProcessor: processAddOperation failed with unknown id (%08x)\n", t[1]);
        return -1;
    }
    for (int i = 0; i < t[3]; i++)
        op->addOperand(root->member(t[4 + i]));
    op->addOperator(t[2]);
    CConfigLogger::print("processAddOperation, operator: 0x%lx, Op-Type: 0x%lx, NumOperands: %d\n", t[1], t[2], t[3]);
    return -1;
}
