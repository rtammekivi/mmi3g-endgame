int CConfig::convertConfig()
{
    char token[0x411c];
    if (mParser == 0)
        return -1;
    unsigned start = getTimeMs();
    while (mParser->next(token) == 0)
        mTokens++;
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
        return -1;
    unsigned start = getTimeMs();
    while (mParser->next(token) == 0) {
        mTokens++;
        r = mCmd.process(token);
        if (r >= 0)
            m46c++;
    }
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

/* asmtree-syms: _ZN10CContainerC1EiPKcS1_=0x08046460 _ZN10CDiagStateC1EiPKcS1_S1_=0x08088ce8 _ZN10COutNotifyC1EiPKcS1_=0x0805f284 _ZN11CProcessGPSC1EiPKcS1_=0x0805a06c _ZN13CSensorReplayC1EiPKcS1_=0x080521c0 _ZN13CStorageQueueC1EiPKcS1_ii=0x08056828 _ZN8CStorageC1EiPKcS1_S1_=0x08056978 _ZN6CSeActC1EiPKcS1_S1_=0x08088114 _ZN6CInCh5C1EiPKcS1_ii=0x08060b6c _ZN20CProcessGPSbyNavLibsC1EiPKcS1_=0x08058154 _ZN15CProcessGPS_hfsC1EiPKcS1_=0x08058650 _ZN15CProcessCh5_hfsC1EiPKcS1_=0x0805ace4 _ZN8CStartupC1EiPKcS1_i=0x0804b92c _ZN17CServerSocketTaskC1EiPKcS1_iii=0x08057cd4 _ZN9COperatorC1EiPKcS1_S1_=0x08088c74 _ZN8COutBaseC1EiPKcS1_=0x0805f348 _ZN11CProcessCh5C1EiPKcS1_=0x0805c56c _ZN6CInLVMC1EiPKcS1_ii=0x08055fbc _ZN6CInGpsC1EiPKcS1_ii=0x080613dc _ZN11CTimeAccessC1EiPKcS1_ii=0x08043894 _ZN17COutDeadReckoningC1EiPKcS1_ii=0x080637a4 _ZN6CValueC1Ei=0x080484b4 _ZN6CValueD1Ev=0x08046a20 */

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

class CDiagState : public CIOSObject {
public:
    CDiagState(int id, const char *name, const char *b, const char *c);
    char mRest[0xa0 - sizeof(CIOSObject)];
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
    case 0xdd41c448:
        if (rootObject() != 0)
            CConfigLogger::print("processCreate CIOSRoot, id: 0x%lx\n", t->id);
        else {
            debugErr("CCommandProcessor: creation of (static) IOSRoot failed\n");
            CConfigLogger::print("ERROR ! processCreate CIOSRoot, id: 0x%lx failed.\n", t->id);
        }
        break;
    case 0x4718f262:
        if (CNdrSystem::instance() != 0)
            CConfigLogger::print("processCreate CIOSubsystem, id: 0x%lx\n", t->id);
        else {
            debugErr("CCommandProcessor: creation of CIOSubsystem failed\n");
            CConfigLogger::print("ERROR ! processCreate CIOSubsystem, id: 0x%lx failed.\n", t->id);
        }
        break;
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
    default:
        debugErr("CCommandProcessor: create id (%08x) failed with unknown class type\n", t->id);
        CConfigLogger::print("ERROR ! processCreate with unknown class type, id: 0x%lx failed.\n", t->id);
        break;
    }
    return r;
}

/* asmtree-syms: _ZN6CValueC1EjPKvi=0x08048894 _ZN6CValueD1Ev=0x08046a20 _ZN6CValueC1EPKc=0x08048254 _ZN6CValueC1Ei=0x080484b4 _ZN6CValueC1Ej=0x08048434 */
#define CVALUE_IMPL
extern "C" char *ltoa(long v, char *buf, int radix);
extern const char *buildTime __asm__("d_08099790");

class COperator : public CIOSObject {
public:
    COperator(int id, const char *name, const char *b, const char *c);
    virtual void addOperand(CIOSObject *o) __asm__("FUN_08088c38");
    virtual void addOperator(int op) __asm__("FUN_08088c20");
};

class CDiagState : public CIOSObject {
public:
    CDiagState(int id, const char *name, const char *b, const char *c);
    virtual int level() __asm__("FUN_08088dc0");
    virtual void setLevel(unsigned level) __asm__("FUN_08088dd2");
    virtual void setValues(const CValue &ok, const CValue &fail) __asm__("FUN_08088dec");
    virtual void setDelay(int ms) __asm__("FUN_08088e1c");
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
    }
    return count;
}

int CCommandProcessor::processMonitor(int *t)
{
    CDiagState *mon = (CDiagState *)rootObject()->member(t[1]);
    if (mon->cast(&errorObjectClass) != 0) {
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
    root->member(0x200ff)->update(CValue(mCmd.mProject), -1);
    unlock();
    CTrace::instance()->point(0x578, 6);
    CTrace::log(5, "v%d.%d, build at: %s (utc)\n", major->value(-1).ushortValue(), minor->value(-1).ushortValue(),
                (char *)build->value(-1).payload());
}

