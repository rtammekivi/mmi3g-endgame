/* asmtree-syms: _ZTV7CConfig=0x08091b04 _ZN7CConfigC1EiPKcS1_ii=0x0806908c _ZN7CConfigD1Ev=0x08069224 _ZN7CConfigD0Ev=0x08069328 _ZTV17CCommandProcessor=0x08091cf4 _ZN17CCommandProcessorC1Ei=0x080699b4 _ZN17CCommandProcessorD1Ev=0x08069a08 _ZN17CCommandProcessorD0Ev=0x08069a3c */
/* asmtree-syms: _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c _ZN10CSemaphoreC1Ev=0x08081b94 _ZN10CSemaphoreD1Ev=0x08081bf0 _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD2Ev=0x080450d0 _ZN14CParserFactoryC1Ev=0x0806b124 _ZN14CParserFactoryD1Ev=0x0806b144 */
#include <stdlib.h>
#include <string.h>
#include "CContainer.h"
#include "CThread.h"
#include "CSemaphore.h"
#include "CTrace.h"

void *operator new(unsigned n) throw();
void closeLog() __asm__("FUN_0806adfc");
CContainer *rootObject() __asm__("FUN_08048abc");
void dumpIds(CContainer *root, const char *file) __asm__("FUN_08048f8c");
extern char dumpFile[] __asm__("d_08099578");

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

    char mData[0x310];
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
    memset(mData, 0, sizeof(mData));
}

CCommandProcessor::~CCommandProcessor()
{
}

int CCommandProcessor::processMonitorAlias(int *t)
{
    CIOSObject *obj = rootObject()->member(t[2]);
    rootObject()->addMember(t[1], obj, 0);
    return 0;
}
