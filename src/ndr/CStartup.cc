/* asmtree-syms: _ZTV10CNdrSystem=0x0808bbc8 _ZN10CNdrSystemC1Ev=0x08049e08 _ZN10CNdrSystemD1Ev=0x08049e40 _ZN10CNdrSystemD0Ev=0x08049e60 _ZN6CValueC1EjPKvi=0x08048894 _ZN6CValueD1Ev=0x08046a20 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c */
/* asmtree-syms: _ZTV8CCmdLine=0x0808c150 _ZN8CCmdLineD1Ev=0x0804afa4 _ZN8CCmdLineD0Ev=0x0804afbc */
/* asmtree-syms: _ZTV8CStartup=0x0808cce8 _ZN8CStartupC1EiPKcS1_i=0x0804b92c _ZN8CStartupD1Ev=0x0804b8e4 _ZN8CStartupD0Ev=0x0804b8ac _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD2Ev=0x080450d0 */
/* asmtree-syms: _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x0804643c _ZN5TListIP10CIOSObjectED1Ev=0x08046194 _ZN5TListIP10CIOSObjectE3addEiS1_=0x08046334 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x08045a28 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CContainer.h"
#include "CThread.h"
#include "CTrace.h"
#include "COutNotify.h"

extern template class TList<CIOSObject *>;

class CNdrSystem : public CContainer {
public:
    CNdrSystem();
    virtual ~CNdrSystem();

    static CNdrSystem *instance() __asm__("FUN_08049ea8");
    void setValue(CIOSObject *o, int id, const CValue &v) __asm__("FUN_08049ef8");
    void start() __asm__("FUN_0804af5c");
    void stop() __asm__("FUN_0804af84");
    int flush() __asm__("FUN_0804ae80");
    int version(unsigned n, void *buf) __asm__("FUN_0804aec4");
};

class CCmdLine {
public:
    CCmdLine() : m4(0) {}
    virtual ~CCmdLine();

    static CCmdLine *instance() __asm__("FUN_0804aff4");
    void usage() __asm__("FUN_0804b03c");

    int m4;
};

class CStartup : public CIOSObject {
public:
    CStartup(int id, const char *name, const char *b, int period);
    virtual ~CStartup();
    virtual void onTimer(int *t) __asm__("FUN_0804b82c");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0804b538");
    virtual const char *className() __asm__("FUN_0804b510");
    virtual int run() __asm__("FUN_0804b750");
    virtual int add(int key, CIOSObject *o) __asm__("FUN_0804b914");
    virtual int remove(int key, CIOSObject *o) __asm__("FUN_0804b560");

    int stage1() __asm__("FUN_0804b5cc");
    int stage2() __asm__("FUN_0804b640");
    int stage3() __asm__("FUN_0804b578");

    TList<CIOSObject *> mList;
    int mTimer;
    int mPeriod;
};

class CTimerService {
public:
    static CTimerService *instance() __asm__("FUN_08048b28");
    int start(int *handle, int ms, CIOSObject *owner) __asm__("FUN_08043be0");
};

class CRootControl : public CContainer {
public:
    CRootControl();
    virtual int start();
    virtual void shutdown();
};

class CSubsystem : public CContainer, public CThreadOwner {
public:
    CSubsystem();
    virtual int threadInit();
    virtual int threadRun();
    virtual void threadExit(int timeout);
    virtual CThread *thread();
};

class CDebugService {
public:
    static CSubsystem *instance() __asm__("FUN_080893c4");
};

inline void *operator new(unsigned, void *p) { return p; }

extern char ndrSystemGuard __asm__("d_0809aef8");
extern CNdrSystem ndrSystem __asm__("d_0809af00");
extern char cmdLineGuard __asm__("d_0809af8c");
extern CCmdLine cmdLine __asm__("d_0809af94");
extern CClassInfo startupClass __asm__("d_0809af9c");
extern CClassInfo iosObjectClass __asm__("d_0809abf8");
extern CClassInfo storageQueueClass __asm__("d_0809afa4");
extern CIOSErrorObject errorObject __asm__("d_0809ac10");
extern char gCfgPath[] __asm__("d_080996f8");
extern char gBinPath[] __asm__("d_08099678");
extern char gLogPath[] __asm__("d_080995f8");
static void ndrSystemDestroy() __asm__("FUN_08049e8c");

class CSisConfig {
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
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual int processConfig();
};

CSisConfig *sisMain(int id, const char *cfg, const char *bin, const char *log, int a, int b) __asm__("FUN_080691b4");

static inline const char *optStr(const char *s)
{
    return *s ? s : 0;
}

static void cmdLineDestroy() __asm__("FUN_0804afd8");
CContainer *rootObject() __asm__("FUN_08048abc");
void startup() __asm__("FUN_0804ba28");

CNdrSystem::CNdrSystem()
    : CContainer(0x7c000000, "NDR system entry", "")
{
}

CNdrSystem::~CNdrSystem()
{
}

static void ndrSystemDestroy()
{
    ndrSystem.~CNdrSystem();
}

CNdrSystem *CNdrSystem::instance()
{
    if (!ndrSystemGuard) {
        new (&ndrSystem) CNdrSystem;
        ndrSystemGuard = 1;
        atexit(ndrSystemDestroy);
    }
    return &ndrSystem;
}

void CNdrSystem::setValue(CIOSObject *o, int id, const CValue &v)
{
    if (o->update(v, id) != 0) {
        o->notifyListeners();
        debugInfo("iosWrite: setValue() on %08x\n", id);
    } else
        debugInfo("iosWrite: setValue() on %08x failed (the new value might be the old value ?)\n", id);
}

void CNdrSystem::start()
{
    CDebugService::instance()->threadInit();
    startup();
}

void CNdrSystem::stop()
{
    ((CRootControl *)rootObject())->shutdown();
}

int CNdrSystem::flush()
{
    CIOSObject *o = rootObject()->member(0x7c000005);
    o->changed();
    return ((COutNotify *)o)->sendData() - 1;
}

int CNdrSystem::version(unsigned n, void *buf)
{
    CValue v(n, buf, 1);
    unsigned t = v.isTrue();
    v.assignUInt(0x2000004);
    memcpy(buf, v.header(), n);
    unsigned need = 0x2000000;
    if (t < need)
        return -1;
    return 0x2000004;
}

CCmdLine::~CCmdLine()
{
}

static void cmdLineDestroy()
{
    cmdLine.~CCmdLine();
}

void CCmdLine::usage()
{
    char text[] =
        "\n"
        "usage: ndr <options>\n"
        "\n"
        "command line options:\n"
        "-s                  show sensoric values also in debug level 2, e.g. -s\n"
        "-x                  external signal handler, e.g. -x\n"
        "-b=path             output path of a binary configuration file, e.g. -b=/tmp/confBinary\n"
        "                    usage of this parameter leads to a program termination after\n"
        "                    the creation of a binary configuration\n"
        "-c=path             input path of a binary or ASCII configuration file, e.g. -c=/tmp/confACSII\n"
        "-ch5=path           input path of a real device or a file containing recorded ch5 data\n"
        "-l=path             path of configuration logfile, e.g. -l=/tmp/confLog\n"
        "-d=number           number[0-3] debug level of sismain, e.g. -d=3\n"
        "-SensorReplay       switch on sensor replay\n"
        "                    this parameter will be ignored if a configuration file is used simultaneously\n"
        "-e=modulname        enable module(s), e.g. '-e=lvm -e=DR' enable lvm and DR\n"
        "                    available modules:\n"
        "                    lvm             -> logical volume manager\n"
        "                    DR              -> Dead Reckoning\n"
        "                    dummyCh5        -> use dummy channel 5 implementation instead of real device\n"
        "                    dynGyroFreq     -> support gyro frequencies not equel 6Hz (160ms)\n"
        "                    disChina        -> disable china mode\n"
        "                    this parameter will be ignored if a configuration file is used simultaneously\n"
        "-NoMapMatchFeedback ??\n"
        "-hfs                path of 'hierarchical file system' config file e.g. -hfs=hfs.cfg\n"
        "-logToConsole       log debug messages to console instead of logfile\n"
        "-p=filepath         creates a textfile with the id configuration after startup\n"
        "-select=number      hexadecimal bitmask (32 bit) to enable individual property dump\n"
        "                       PPD_ALL                             = 0x00000001\n"
        "                       PPD_CH5_RAW                         = 0x00000002\n"
        "                       PPD_GPS_RAW                         = 0x00000004\n"
        "                       PPD_CH5_PREPROCESSED                = 0x00000008\n"
        "                       PPD_CH5_PREPROCESSED_HFS            = 0x00000010\n"
        "                       PPD_GPS_PREPROCESSED                = 0x00000020\n"
        "                       PPD_GPS_PREPROCESSED_HFS            = 0x00000040\n"
        "                       PPD_NAVLIBS_STRUCT                  = 0x00000080\n"
        "                       PPD_HFS_OUT                         = 0x00000100\n"
        "                       PPD_GPS_PREPROCESSED_HFS_LOWLEVEL   = 0x00000200\n"
        "                    output messages, e.g. -select=0xFFFF0107\n"
        "-?                  show this help message\n"
        "-h                  show this help message\n"
        "-help               show this help message\n";
    printf("%s", text);
    exit(0);
}

CCmdLine *CCmdLine::instance()
{
    if (!cmdLineGuard) {
        new (&cmdLine) CCmdLine;
        cmdLineGuard = 1;
        atexit(cmdLineDestroy);
    }
    return &cmdLine;
}

const char *CStartup::className()
{
    const char *n = startupClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CIOSObject *CStartup::cast(const CClassInfo *info)
{
    if (info == &startupClass)
        return this;
    return info == &iosObjectClass ? this : 0;
}

int CStartup::remove(int key, CIOSObject *o)
{
    return mList.remove(key, o);
}

int CStartup::stage3()
{
    unsigned t0 = getTimeMs();
    unsigned t1 = getTimeMs();
    CTrace::instance();
    CTrace::point(1400, 14);
    CTrace::log(5, "stage3 [ms] %d\n", t1 - t0);
    return 1;
}

int CStartup::stage1()
{
    unsigned t0 = getTimeMs();
    CTrace::instance();
    CTrace::point(1400, 14);
    CTrace::log(5, "stage1 entered [ms] %d\n", t0);
    unsigned t1 = getTimeMs();
    CTrace::point(1400, 14);
    CTrace::log(5, "stage1 [ms] %d\n", t1 - t0);
    return 1;
}

int CStartup::stage2()
{
    int r = 1;
    unsigned t0 = getTimeMs();
    if (optStr(gCfgPath) != 0) {
        CSisConfig *c = sisMain(0x7c00000a, optStr(gCfgPath), optStr(gBinPath), optStr(gLogPath), 10, 2);
        if (c->processConfig() == 0) {
            debugErr("sismain failed to process config file (%s)\n", optStr(gCfgPath));
            CTrace::instance();
            CTrace::point(1400, 1);
            CTrace::log(5, "failed to process sis config file (%s)", optStr(gCfgPath));
            exit(-1);
        }
        r = 0;
    }
    unsigned t1 = getTimeMs();
    CTrace::instance();
    CTrace::point(1400, 14);
    CTrace::log(5, "stage2 [ms] %d\n", t1 - t0);
    return r;
}

int CStartup::run()
{
    int ok = 1;
    int s = mValue.intValue();
    switch (s) {
    case 0:
        s = 1;
        mValue.assignInt(1);
        mTimer = CTimerService::instance()->start(&mTimer, mPeriod, this);
        if (stage1() == 0)
            break;
    case 1:
        mValue.assignInt(++s);
        if (stage2() == 0)
            break;
    case 2:
        mValue.assignInt(s + 1);
        if (stage3() == 0)
            break;
    default:
        ok = 0;
    }
    return ok;
}

void CStartup::onTimer(int *t)
{
    if (*t != mTimer) {
        debugErr("CStartup: wrong timer handle\n");
        return;
    }
    CIOSObject *o = rootObject()->member(0x7c000106);
    if (o->cast(&storageQueueClass) == 0)
        return;
    ((CSubsystem *)o)->threadInit();
    debugErr("Storage thread started\n");
}

CStartup::~CStartup()
{
}

int CStartup::add(int key, CIOSObject *o)
{
    return mList.add(key, o);
}

CStartup::CStartup(int id, const char *name, const char *b, int period)
    : CIOSObject(id, name, b, ""), mList((CIOSObject *)&errorObject, 20, 20), mTimer(-1), mPeriod(period)
{
}

void staticInit(int init, int prio) __asm__("FUN_0804b988");
void globalInit() __asm__("FUN_0804b9f0");
void globalExit() __asm__("FUN_0804ba0c");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&startupClass, "CStartup");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&startupClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
