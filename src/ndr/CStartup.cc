/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -funswitch-loops -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN6CValueC1Ef=0x08048334 _ZN6CValueC1Ej=0x08048434 _ZN6CValueC1Et=0x08048534 _ZN6CValueC1Es=0x080485b4 _ZN6CValueC1Eh=0x08048634 _ZN6CValueC1Ea=0x080486b4 _ZN6CValueC1El=0x080483b4 _ZN6CValueC1Ei=0x080484b4 */
/* asmtree-syms: _ZN6CValueC1Ev=0x08048910 _ZN10CValueIterC1ERK6CValue=0x08046884 */
/* asmtree-syms: _ZTV10CNdrSystem=0x0808bbc8 _ZN10CNdrSystemC1Ev=0x08049e08 _ZN10CNdrSystemD1Ev=0x08049e40 _ZN10CNdrSystemD0Ev=0x08049e60 _ZN6CValueC1EjPKvi=0x08048894 _ZN6CValueD1Ev=0x08046a20 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c */
/* asmtree-syms: _ZTV8CCmdLine=0x0808c150 _ZN8CCmdLineD1Ev=0x0804afa4 _ZN8CCmdLineD0Ev=0x0804afbc */
/* asmtree-syms: _ZTV8CStartup=0x0808cce8 _ZN8CStartupC1EiPKcS1_i=0x0804b92c _ZN8CStartupD1Ev=0x0804b8e4 _ZN8CStartupD0Ev=0x0804b8ac _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD2Ev=0x080450d0 */
/* asmtree-syms: _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x0804643c _ZN5TListIP10CIOSObjectED1Ev=0x08046194 _ZN5TListIP10CIOSObjectE3addEiS1_=0x08046334 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x08045a28 */
#define CVALUE_IMPL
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
    int iosRead(int id, int type, int len, const void *data, void **out) __asm__("FUN_0804a830");
    int iosWrite(int id, int type, int len, const void *data) __asm__("FUN_08049f3c");
    void start() __asm__("FUN_0804af5c");
    void stop() __asm__("FUN_0804af84");
    int flush() __asm__("FUN_0804ae80");
    int version(unsigned n, void *buf) __asm__("FUN_0804aec4");
};

class CValueIter {
public:
    CValueIter(const CValue &v);
    void reset(int recurse) __asm__("FUN_0804681c");
    int done() __asm__("FUN_0804680a");
    CValue next(int *key) __asm__("FUN_080468b8");

    CValue mValue;
    char *mCur;
    char *mEnd;
    int mDone;
    int mRecurse;
};

extern CValue invalidValue __asm__("d_0809ac94");
extern CClassInfo errorObjectClass __asm__("d_0809ac8c");
void checkTimeDbg(int start, int max, const char *name) __asm__("FUN_08043840");

class CCmdLine {
public:
    CCmdLine() : m4(0) {}
    virtual ~CCmdLine();

    static CCmdLine *instance() __asm__("FUN_0804aff4");
    void parse(int argc, char **argv) __asm__("FUN_0804b078");
    static void usage() __asm__("FUN_0804b03c");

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

extern const int startupReady __asm__("d_0808cd74");

int CNdrSystem::iosWrite(int id, int type, int len, const void *data)
{
    debugErr("iosWrite: id(0x%08X), requestType(0x%04X), paramLength (%d), pData(0x%08X)\n", id, type, len, data);
    unsigned start = getTimeMs();
    if (data == 0)
        return 0;
    if (len != 0 && traceLevel() == 3) {
        char line[256] = "input data: 0x";
        char hb[4] = { 0 };
        const unsigned char *p = (const unsigned char *)data;
        unsigned i;
        for (i = 0; i < ((unsigned)len > 24 ? 24 : (unsigned)len); i++) {
            sprintf(hb, "%02X ", *p++);
            strcat(line, hb);
        }
        debugInfo("%s\n", line);
    }
    signed char b;
    unsigned char uc;
    short s;
    unsigned short us;
    long l;
    int n;
    unsigned u;
    float f;
    int key1;
    int key2;
    lock(this->id());
    CIOSObject *obj = rootObject()->member(id);
    if (obj->cast(&errorObjectClass) != 0) {
        debugErr("WARNING: iosWrite: unknown object id, setValue() on 0x%08X failed\n", id);
        switch (type) {
        case 0x2000: {
            CStartup *st = (CStartup *)rootObject()->member(0x201ed);
            if (st->cast(&startupClass) != 0 && st->value(-1).intValue() < startupReady)
                st->add(id, rootObject()->member(0x7c000005));
            break;
        }
        case 0x2001: {
            CStartup *st = (CStartup *)rootObject()->member(0x201ed);
            if (st->cast(&startupClass) != 0 && st->value(-1).intValue() < startupReady)
                st->remove(id, rootObject()->member(0x7c000005));
            break;
        }
        }
        type = -1;
    }
    int ret = len;
    switch (type) {
    case 0x40: {
        if (obj->setMode(CValue(len, data, 1).intValue()) != 0)
            debugInfo("iosWrite: setMode(%ul) on %08x\n", *(const unsigned char *)data, id);
        else
            debugInfo("Info: iosWrite: setMode(%ul) on %08x failed\n", *(const unsigned char *)data, id);
        break;
    }
    case 0:
    {
        CValue &cv = value(-1);
        cv.setRaw(len, data);
        setValue(obj, id, cv);
        break;
    }
    case 1:
        memcpy(&b, data, 1);
        setValue(obj, id, CValue(b));
        break;
    case 2:
        memcpy(&uc, data, 1);
        setValue(obj, id, CValue(uc));
        break;
    case 3:
        memcpy(&l, data, 4);
        setValue(obj, id, CValue(l));
        break;
    case 4:
        memcpy(&s, data, 2);
        setValue(obj, id, CValue(s));
        break;
    case 5:
        memcpy(&us, data, 2);
        setValue(obj, id, CValue(us));
        break;
    case 6:
        memcpy(&n, data, 4);
        setValue(obj, id, CValue(n));
        break;
    case 7:
        memcpy(&u, data, 4);
        setValue(obj, id, CValue(u));
        break;
    case 8:
        memcpy(&f, data, 4);
        setValue(obj, id, CValue(f));
        break;
    case 11:
        setValue(obj, id, CValue(len, data, 0));
        break;
    case 0x30:
        obj->invalidate();
        obj->notifyListeners();
        ret = 0;
        debugInfo("iosWrite: clearValue() on %08x\n", id);
        break;
    case 0x70:
        if (obj->cast(&startupClass) != 0 && (ret = ((CStartup *)obj)->run()) >= 0) {
            obj->changed();
            obj->notifyListeners();
        }
        break;
    case 0x71:
    case 0x72:
        ret = len;
        break;
    case 0x2000: {
        int r = obj->addListener(rootObject()->member(0x7c000005), -1);
        ret = 0;
        if (r == 1) {
            debugInfo("iosWrite: setNotification() on %08x\n", id);
        } else {
            ret = -1;
            debugInfo("Info: iosWrite: setNotification() on %08x failed\n", id);
        }
        break;
    }
    case 0x2001:
        obj->removeListener(rootObject()->member(0x7c000005), -1);
        ret = 0;
        debugInfo("iosWrite: removeNotification() on %08x\n", id);
        break;
    case 0x4000: {
        unsigned idx = 0;
        CValue req;
        req.setRaw(len, data);
        if (req.type() == 11) {
            CValueIter it(req);
            it.reset(1);
            if (!it.done()) {
                key1 = -1;
                idx = it.next(&key1).isTrue();
            }
            if (obj->value(id).add(1, idx) == 1) {
                obj->changed();
                obj->notifyListeners();
            } else
                ret = -1;
        } else
            ret = -1;
        break;
    }
    case 0x4001: {
        unsigned idx = 0;
        CValue req;
        req.setRaw(len, data);
        if (req.type() == 11) {
            CValueIter it(req);
            it.reset(1);
            key2 = -1;
            CValue val;
            if (!it.done())
                idx = it.next(&key2).isTrue();
            if (!it.done())
                val = it.next(&key2);
            if (obj->value(id).setElement(&val, idx) == 1) {
                obj->changed();
                obj->notifyListeners();
            } else
                ret = -1;
        } else
            ret = -1;
        break;
    }
    default:
        break;
    }
    unlock();
    checkTimeDbg(start, 1, "Ndr::CIOSubsystem write");
    return ret;
}

int CNdrSystem::iosRead(int id, int type, int len, const void *data, void **out)
{
    unsigned start = getTimeMs();
    if ((data == 0 || out == 0) != 0)
        return 0;
    lock(this->id());
    CIOSObject *obj = rootObject()->member(id);
    CValue &v = value(-1);
    v = invalidValue;
    int ret = 0;
    debugErr("iosRead: id(0x%08X), requestType(0x%04X), paramLength (%d)\n", id, type, len);
    if (len != 0 && traceLevel() == 3) {
        char line[256] = "input data: 0x";
        char hb[4] = { 0 };
        const unsigned char *p = (const unsigned char *)data;
        unsigned i;
        for (i = 0; i < ((unsigned)len > 24 ? 24 : (unsigned)len); i++) {
            sprintf(hb, "%02X ", *p++);
            strcat(line, hb);
        }
        debugInfo("%s\n", line);
    }
    if (obj->cast(&errorObjectClass) != 0) {
        debugErr("ERROR: iosRead: unknown object id, getValue() on 0x%08X failed\n", id);
        v = invalidValue;
        *out = v.header();
        ret = v.totalSize();
    } else {
        switch (type) {
        case 0:
            v = obj->value(id);
            *out = v.header();
            ret = v.totalSize();
            break;
        case 1:
            v.assignChar(obj->value(id).charValue());
            *out = v.header();
            ret = v.totalSize();
            break;
        case 2:
            v.assign(obj->value(id).ucharValue());
            *out = v.header();
            ret = v.totalSize();
            break;
        case 3:
            v.assign((long)obj->value(id).boolValue());
            *out = v.header();
            ret = v.totalSize();
            break;
        case 4:
            v.assign(obj->value(id).shortValue());
            *out = v.header();
            ret = v.totalSize();
            break;
        case 5:
            v.assign(obj->value(id).ushortValue());
            *out = v.header();
            ret = v.totalSize();
            break;
        case 6:
            v.assignInt(obj->value(id).intValue());
            *out = v.header();
            ret = v.totalSize();
            break;
        case 7:
            v.assignUInt(obj->value(id).isTrue());
            *out = v.header();
            ret = v.totalSize();
            break;
        case 8:
            v.assignFloat(obj->value(id).floatValue());
            goto put;
        case 11:
            v = obj->value(id);
            *out = v.header();
            ret = v.totalSize();
            break;
        case 0x1000:
            v = obj->name();
            *out = v.header();
            ret = v.totalSize();
            break;
        case 0x1001:
            v = obj->v52();
            *out = v.header();
            ret = v.totalSize();
            break;
        case 0x1002:
            v = obj->v68();
            *out = v.header();
            ret = v.totalSize();
            break;
        case 0x40:
            v.assignInt(obj->mode());
            *out = v.header();
            ret = v.totalSize();
            break;
        case 0x4002: {
            unsigned idx = 0;
            CValue req;
            req.setRaw(len, data);
            if (req.type() == 11) {
                CValueIter it(req);
                it.reset(1);
                int key = -1;
                if (!it.done())
                    idx = it.next(&key).isTrue();
                v = obj->value(id).at(idx);
                *out = v.header();
                ret = v.totalSize();
            } else
                debugErr("iosRead: GET_AT_INDEX failed!\n");
            break;
        }
        default:
            v = invalidValue;
        put:
            *out = v.header();
            ret = v.totalSize();
            break;
        }
    }
    if (ret != 0 && traceLevel() == 3) {
        char line[256] = "iosRead returned data: 0x";
        char hb[4] = { 0 };
        const unsigned char *p = (const unsigned char *)*out;
        unsigned i;
        for (i = 0; i < ((unsigned)ret > 24 ? 24 : (unsigned)ret); i++) {
            sprintf(hb, "%02X ", *p++);
            strcat(line, hb);
        }
        debugInfo("%s\n", line);
    }
    unlock();
    checkTimeDbg(start, 1, "Ndr::CIOSubsystem read");
    return ret;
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

int strnicmp(const char *a, const char *b, unsigned n);
int setTraceLevel(int module, int level) __asm__("FUN_0806d82c");

extern int gLogToConsole __asm__("d_080994cc");
extern int gPropertyDumpSelection __asm__("d_080994d0");
extern char gCh5Device[] __asm__("d_080994d4");
extern int gChina __asm__("d_08099554");
extern int gDynGyroFreq __asm__("d_08099558");
extern int gDummyCh5 __asm__("d_0809955c");
extern int gDeadReckoning __asm__("d_08099560");
extern int gLvm __asm__("d_08099564");
extern long gDebugLevel __asm__("d_08099568");
extern const char *gHfsConfig __asm__("d_0809956c");
extern int gNoMapMatchFeedback __asm__("d_08099570");
extern int gSensorReplay __asm__("d_08099574");
extern char gIdFile[] __asm__("d_08099578");
extern char gBinaryConfig[] __asm__("d_080995f8");
extern char gConfigLog[] __asm__("d_08099678");
extern char gConfig[] __asm__("d_080996f8");
extern int gExtSignal __asm__("d_08099778");
extern int gShowSensors __asm__("d_0809977c");

void CCmdLine::parse(int argc, char **argv)
{
    char *end = 0;
    const char sensorReplay[] = "-SensorReplay";
    const char noMapMatchFeedback[] = "-NoMapMatchFeedback";
    const char hfs[] = "-hfs=";
    const char logToConsole[] = "-logToConsole";
    const char select[] = "-select=";
    const char lvm[] = "lvm";
    const char dr[] = "DR";
    const char dummyCh5[] = "dummyCh5";
    const char dynGyroFreq[] = "dynGyroFreq";
    const char disChina[] = "disChina";
    const char help1[] = "-?";
    const char help2[] = "-h";
    const char help3[] = "-help";
    for (int i = 1; i < argc; i++) {
        if (strncmp(argv[i], select, 8) == 0)
            gPropertyDumpSelection = strtoul(argv[i] + 8, &end, 0);
        else if (strncmp(argv[i], "-s", 2) == 0)
            gShowSensors = 1;
        else if (strncmp(argv[i], "-x", 2) == 0)
            gExtSignal = 1;
        else if (strncmp(argv[i], "-b=", 3) == 0)
            strncpy(gBinaryConfig, argv[i] + 3, 0x80);
        else if (strncmp(argv[i], "-c=", 3) == 0)
            strncpy(gConfig, argv[i] + 3, 0x80);
        else if (strncmp(argv[i], "-l=", 3) == 0)
            strncpy(gConfigLog, argv[i] + 3, 0x80);
        else if (strncmp(argv[i], "-d=", 3) == 0) {
            gDebugLevel = strtol(argv[i] + 3, &end, 10);
            setTraceLevel(0x72, gDebugLevel);
        } else if (strncmp(argv[i], "-ch5=", 5) == 0)
            strncpy(gCh5Device, argv[i] + 5, 0x80);
        else if (strncmp(argv[i], "-e=", 3) == 0) {
            if (strnicmp(argv[i] + 3, lvm, 3) == 0)
                gLvm = 1;
            else if (strnicmp(argv[i] + 3, dr, 2) == 0)
                gDeadReckoning = 1;
            else if (strnicmp(argv[i] + 3, dummyCh5, 8) == 0)
                gDummyCh5 = 1;
            else if (strnicmp(argv[i] + 3, dynGyroFreq, 11) == 0)
                gDynGyroFreq = 1;
            else if (strnicmp(argv[i] + 3, disChina, 8) == 0)
                gChina = 0;
            else
                debugErr("Ndr command line argument error, unknown option %s\n", argv[i]);
        } else if (strncmp(argv[i], sensorReplay, 13) == 0)
            gSensorReplay = 1;
        else if (strncmp(argv[i], noMapMatchFeedback, 19) == 0)
            gNoMapMatchFeedback = 1;
        else if (strncmp(argv[i], hfs, 5) == 0)
            gHfsConfig = argv[i] + 5;
        else if (strncmp(argv[i], logToConsole, 13) == 0)
            gLogToConsole = 1;
        else if (strncmp(argv[i], "-p=", 3) == 0)
            strncpy(gIdFile, argv[i] + 3, 0x80);
        else if (strncmp(argv[i], help1, 2) == 0 || strncmp(argv[i], help2, 2) == 0 || strncmp(argv[i], help3, 5) == 0)
            usage();
        else if (argv[i][0] == '-' && i + 1 != argc)
            m4++;
    }
    if (m4 != 0)
        debugErr("Ndr command line argument error %lu\n", m4);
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
