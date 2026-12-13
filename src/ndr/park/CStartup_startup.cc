/* asmtree-syms: _ZN11CTimeAccessC1EiPKcS1_ii=0x08043894 _ZN6CSeActC1EiPKcS1_S1_=0x08088114 _ZN10CContainerC1EiPKcS1_=0x08046460 _ZN13CStorageQueueC1EiPKcS1_ii=0x08056828 _ZN8CStorageC1EiPKcS1_S1_=0x08056978 _ZN6CInCh5C1EiPKcS1_ii=0x08060b6c _ZN9CDummyCh5C1EiPKcS1_ii=0x080606dc _ZN11CProcessCh5C1EiPKcS1_=0x0805c56c _ZN15CProcessCh5_hfsC1EiPKcS1_=0x0805ace4 _ZN6CInGpsC1EiPKcS1_ii=0x080613dc _ZN20CProcessGPSbyNavLibsC1EiPKcS1_=0x08058154 _ZN11CProcessGPSC1EiPKcS1_=0x0805a06c _ZN15CProcessGPS_hfsC1EiPKcS1_=0x08058650 _ZN13CSensorReplayC1EiPKcS1_=0x080521c0 _ZN10COutNotifyC1EiPKcS1_=0x0805f284 _ZN8COutBaseC1EiPKcS1_=0x0805f348 _ZN17COutDeadReckoningC1EiPKcS1_ii=0x080637a4 _ZN10CDiagnosisC1EiPKc=0x08067c7c _ZN6CInLVMC1EiPKcS1_ii=0x08055fbc _ZN17CServerSocketTaskC1EiPKcS1_iii=0x08057cd4 _ZN6CValueC1EPKc=0x08048254 _ZN6CValueC1Ej=0x08048434 */
#define CVALUE_IMPL
#include "CComponent.h"

void *operator new(unsigned n) throw();

struct Byte {
    char b;
};

extern int gDummyCh5 __asm__("d_0809955c");
extern int gDeadReckoning __asm__("d_08099560");
extern int gLvm __asm__("d_08099564");
extern char gIdFile[] __asm__("d_08099578");
extern const char *gStorageDir __asm__("d_08099780");
extern const char *gBuildDate __asm__("d_08099790");

void dumpIds(CContainer *root, const char *path) __asm__("FUN_08048f8c");

class CIOSRoot {
public:
    static CContainer *objects() __asm__("FUN_08048b0c");
};

class CTimeAccess : public CContainer {
public:
    CTimeAccess(int id, const char *name, const char *b, int prio, int policy);
    char mPad[216 - sizeof(CContainer)];
};

class CStorageQueue : public CContainer {
public:
    CStorageQueue(int id, const char *name, const char *b, int prio, int policy);
    char mPad[0x114 - sizeof(CContainer)];
};

class CStorage : public CContainer {
public:
    CStorage(int id, const char *name, const char *b, const char *dir);
    virtual int load(CIOSObject *obj);
    virtual int store(CIOSObject *obj);
    virtual int loadAll();
    virtual int loadPersistentValues();
    char mPad[0x4bc - sizeof(CContainer)];
};

class CInCh5 : public CSeAct {
public:
    CInCh5(int id, const char *name, const char *b, int prio, int policy);
    virtual int threadInit();
    char mPad[0x6c4 - sizeof(CSeAct)];
};

class CDummyCh5 : public CContainer {
public:
    CDummyCh5(int id, const char *name, const char *b, int prio, int policy);
    virtual int threadInit();
    virtual int threadRun();
    virtual void threadExit(int timeout);
    virtual CThread *thread();
    virtual void setPollMs(int ms);
    char mPad[240 - sizeof(CContainer)];
};

class CProcessCh5 : public CContainer {
public:
    CProcessCh5(int id, const char *name, const char *b);
    char mPad[0x148 - sizeof(CContainer)];
};

class CProcessCh5_hfs : public CContainer {
public:
    CProcessCh5_hfs(int id, const char *name, const char *b);
    char mPad[0x1a8 - sizeof(CContainer)];
};

class CInGps : public CSeAct {
public:
    CInGps(int id, const char *name, const char *b, int prio, int policy);
    virtual int threadInit();
    char mPad[0xfe4 - sizeof(CSeAct)];
};

class CProcessGPSbyNavLibs : public CSeAct {
public:
    CProcessGPSbyNavLibs(int id, const char *name, const char *b);
    char mPad[0xf08 - sizeof(CSeAct)];
};

class CProcessGPS : public CContainer {
public:
    CProcessGPS(int id, const char *name, const char *b);
    char mPad[0xa60 - sizeof(CContainer)];
};

class CProcessGPS_hfs : public CContainer {
public:
    CProcessGPS_hfs(int id, const char *name, const char *b);
    char mPad[0x8238 - sizeof(CContainer)];
};

class CSensorReplay : public CContainer {
public:
    CSensorReplay(int id, const char *name, const char *b);
    char mPad[0x804 - sizeof(CContainer)];
};

class COutBase : public CContainer {
public:
    COutBase(int id, const char *name, const char *b);
    char mPad[168 - sizeof(CContainer)];
};

class COutDeadReckoning : public CContainer {
public:
    COutDeadReckoning(int id, const char *name, const char *b, int prio, int policy);
    char mPad[0x15c8 - sizeof(CContainer)];
};

class CDiagnosis : public CSeAct {
public:
    CDiagnosis(int id, const char *name);
    virtual void setCh5Timeout(int ms);
    virtual void setGpsTimeout(int ms);
    int init() __asm__("FUN_08067594");
    char mPad[0x294 - sizeof(CSeAct)];
};

class CInLVM : public CContainer {
public:
    CInLVM(int id, const char *name, const char *b, int prio, int policy);
    virtual int threadInit();
    char mPad[0x18bc - sizeof(CContainer)];
};

class CServerSocketTask : public CContainer {
public:
    CServerSocketTask(int id, const char *name, const char *b, int port, int prio, int policy);
    virtual int threadInit();
    char mPad[0x4138 - sizeof(CContainer)];
};

void startup()
{
    int zero = 0;
    CContainer *root = rootObject();
    root->addMember(root, 0);
    CTimeAccess *timeAccess = new CTimeAccess(0x70000003, "IO-Subsystem Timer Access", "", 10, 2);
    root->addMember(timeAccess, 0);
    root->addMember(CNdrSystem::instance(), 0);
    root->addMember(0x7c000007, CDebugService::instance(), 0);
    CStartup *st = new CStartup(0x201ed, "Startup", "", 0x7530);
    root->addMember(st, 0);
    if (st->run() != 1) {
        unsigned t0 = getTimeMs();
        CValue s1("1234567890");
        {
            CSeAct *p = new CSeAct(0x2067f, "", "", "");
            p->value(-1).assignFloat(zero);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20680, "", "", "");
            p->value(-1).assign(0L);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20681, "", "", "");
            p->value(-1).putInt(0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20682, "", "", "");
            p->value(-1).putInt(0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20683, "", "", "");
            p->value(-1).assignFloat(zero);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2067e, "", "", "");
            {
                unsigned char b1[9] = {10, 0, 0, 0, 1, 0, 0, 0};
                p->value(-1).setRaw(9, b1);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20679, "", "", "");
            p->value(-1).assignFloat(zero);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2067a, "", "", "");
            {
                Byte b2;
                memset(&b2, 0, sizeof b2);
                p->value(-1).setBytes(&b2, 1);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2067b, "", "", "");
            {
                Byte b3;
                memset(&b3, 0, sizeof b3);
                p->value(-1).setBytes(&b3, 1);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2067c, "", "", "");
            {
                Byte b4;
                memset(&b4, 0, sizeof b4);
                p->value(-1).setBytes(&b4, 1);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2067d, "", "", "");
            p->value(-1).putUInt(0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20672, "", "", "");
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20678, "", "", "");
            {
                Byte b5;
                memset(&b5, 0, sizeof b5);
                p->value(-1).setBytes(&b5, 1);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20673, "", "", "");
            p->value(-1).assignInt(0);
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        CSeAct *o20674 = new CSeAct(0x20674, "", "", "");
        {
            Byte b6;
            memset(&b6, 0, sizeof b6);
            o20674->value(-1).setBytes(&b6, 1);
        }
        root->addMember(o20674, 0);
        CSeAct *o2066d = new CSeAct(0x2066d, "", "", "");
        o2066d->value(-1).assign(1L);
        root->addMember(o2066d, 0);
        {
            CSeAct *p = new CSeAct(0x2066e, "", "", "");
            {
                unsigned char b7[24] = {10, 0, 0, 0, 16, 0, 0, 0};
                p->value(-1).setRaw(24, b7);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2065c, "", "", "");
            {
                Byte b8;
                memset(&b8, 0, sizeof b8);
                p->value(-1).setBytes(&b8, 1);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2032d, "", "", "");
            {
                unsigned char b9[12] = {10, 0, 0, 0, 4, 0, 0, 0, 69, 67, 69};
                p->value(-1).setRaw(12, b9);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20667, "", "", "");
            {
                unsigned char b10[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b10);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20668, "", "", "");
            {
                unsigned char b11[2316] = {9, 0, 0, 0, 4, 9, 0, 0, 0, 1, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1};
                p->value(-1).setRaw(0x90c, b11);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20669, "", "", "");
            {
                unsigned char b12[9] = {10, 0, 0, 0, 1, 0, 0, 0};
                p->value(-1).setRaw(9, b12);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2066b, "", "", "");
            p->value(-1).assignInt(0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2066c, "", "", "");
            {
                unsigned char b13[9] = {10, 0, 0, 0, 1, 0, 0, 0};
                p->value(-1).setRaw(9, b13);
            }
            root->addMember(p, 0);
        }
        CSeAct *o20393 = new CSeAct(0x20393, "", "", "");
        {
            unsigned char b14[442] = {10, 0, 0, 0, 178, 1, 0, 0, 0, 0, 0, 0};
            o20393->value(-1).setRaw(0x1ba, b14);
        }
        root->addMember(o20393, 0);
        CSeAct *o20102 = new CSeAct(0x20102, "", "", "");
        o20102->value(-1).assign(0 != 0);
        root->addMember(o20102, 0);
        {
            CSeAct *p = new CSeAct(0x2036d, "", "", "");
            p->value(-1).assignUInt(0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20124, "", "", "");
            p->value(-1).assignUInt(0);
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20273, "", "", "");
            p->value(-1).assignUInt(0);
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20425, "", "", "");
            p->value(-1).assignInt(0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20313, "", "", "");
            {
                unsigned char b15[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b15);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20315, "", "", "");
            {
                unsigned char b16[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b16);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20314, "", "", "");
            {
                unsigned char b17[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b17);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x200fc, "", "", "");
            {
                unsigned char b18[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b18);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x200fd, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x200fe, "", "", "");
            p->value(-1).assign((unsigned short)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x200fa, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x200fb, "", "", "");
            p->value(-1).assign((unsigned short)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x200ff, "", "", "");
            {
                unsigned char b19[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b19);
            }
            root->addMember(p, 0);
        }
        CSeAct *o20226 = new CSeAct(0x20226, "", "", "");
        o20226->value(-1).assignUInt(0);
        root->addMember(o20226, 0);
        {
            CSeAct *p = new CSeAct(0x20227, "", "", "");
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20228, "", "", "");
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2040d, "", "", "");
            p->value(-1).assignUInt(0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2026a, "", "", "");
            p->value(-1).assignUInt(0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2042b, "", "", "");
            p->value(-1).assignInt(0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x203b7, "", "", "");
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x203b8, "", "", "");
            {
                unsigned char b20[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b20);
            }
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2065b, "", "", "");
            {
                unsigned char b21[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b21);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x203b6, "", "", "");
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20225, "", "", "");
            root->addMember(p, 0);
        }
        CSeAct *o20224 = new CSeAct(0x20224, "", "", "");
        root->addMember(o20224, 0);
        CSeAct *o203bb = new CSeAct(0x203bb, "", "", "");
        {
            unsigned char b22[33] = {9, 0, 0, 0, 25, 0, 0, 0, 1, 0, 0, 0, 10, 0, 0, 0, 13, 0, 0, 0, 104, 100, 48, 64, 47, 109, 110, 116, 47, 110, 97, 118};
            o203bb->value(-1).setRaw(33, b22);
        }
        root->addMember(o203bb, 0);
        CSeAct *o203ba = new CSeAct(0x203ba, "", "", "");
        {
            unsigned char b23[17] = {10, 0, 0, 0, 9, 0, 0, 0, 47, 109, 110, 116, 47, 108, 118, 109};
            o203ba->value(-1).setRaw(17, b23);
        }
        root->addMember(o203ba, 0);
        CSeAct *o203b9 = new CSeAct(0x203b9, "", "", "");
        {
            unsigned char b24[18] = {10, 0, 0, 0, 10, 0, 0, 0, 47, 100, 97, 116, 97, 98, 97, 115, 101};
            o203b9->value(-1).setRaw(18, b24);
        }
        root->addMember(o203b9, 0);
        {
            CSeAct *p = new CSeAct(0x203b4, "", "", "");
            {
                unsigned char b25[102] = {9, 0, 0, 0, 94, 0, 0, 0, 10, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1};
                p->value(-1).setRaw(102, b25);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x203b5, "", "", "");
            {
                unsigned char b26[102] = {9, 0, 0, 0, 94, 0, 0, 0, 10, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1};
                p->value(-1).setRaw(102, b26);
            }
            root->addMember(p, 0);
        }
        CSeAct *o203b3 = new CSeAct(0x203b3, "", "", "");
        {
            unsigned char b27[102] = {9, 0, 0, 0, 94, 0, 0, 0, 10, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 1};
            o203b3->value(-1).setRaw(102, b27);
        }
        root->addMember(o203b3, 0);
        CSeAct *o20428 = new CSeAct(0x20428, "", "", "");
        o20428->value(-1).assign((unsigned char)0);
        root->addMember(o20428, 0);
        CSeAct *o20429 = new CSeAct(0x20429, "", "", "");
        o20429->value(-1).assign((unsigned char)0);
        root->addMember(o20429, 0);
        {
            CSeAct *p = new CSeAct(0x2026d, "", "", "");
            {
                unsigned char b28[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b28);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20268, "", "", "");
            {
                unsigned char b29[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b29);
            }
            root->addMember(p, 0);
        }
        CSeAct *o2026b = new CSeAct(0x2026b, "", "", "");
        o2026b->value(-1).assign((unsigned char)0);
        root->addMember(o2026b, 0);
        {
            CSeAct *p = new CSeAct(0x20395, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20396, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20397, "", "", "");
            p->value(-1).assignUInt(0);
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        CSeAct *o200e0 = new CSeAct(0x200e0, "", "", "");
        o200e0->value(-1).assign((unsigned short)0);
        root->addMember(o200e0, 0);
        CSeAct *o200e1 = new CSeAct(0x200e1, "", "", "");
        o200e1->value(-1).assign((unsigned short)0);
        root->addMember(o200e1, 0);
        CSeAct *o200df = new CSeAct(0x200df, "", "", "");
        o200df->value(-1).assignUInt(0);
        root->addMember(o200df, 0);
        CSeAct *o200e2 = new CSeAct(0x200e2, "", "", "");
        o200e2->value(-1).assignUInt(0);
        o200e2->setValid(CValue(0u));
        root->addMember(o200e2, 0);
        {
            CSeAct *p = new CSeAct(0x2036c, "", "", "");
            p->value(-1).assignUInt(0);
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2036b, "", "", "");
            p->value(-1).assignUInt(0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2039d, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2039e, "", "", "");
            p->value(-1).assignUInt(0);
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x200e4, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x200e3, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x200e6, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x200e5, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        CSeAct *o200db = new CSeAct(0x200db, "", "", "");
        o200db->value(-1).assignUInt(0);
        o200db->setValid(CValue(0u));
        root->addMember(o200db, 0);
        CSeAct *o200da = new CSeAct(0x200da, "", "", "");
        o200da->value(-1).assign((unsigned char)0);
        root->addMember(o200da, 0);
        {
            CSeAct *p = new CSeAct(0x20202, "", "", "");
            p->value(-1).assignUInt(0);
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20201, "", "", "");
            p->value(-1).assign((unsigned char)3);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x203cb, "", "", "");
            p->value(-1).assignInt(0);
            root->addMember(p, 0);
        }
        CSeAct *o200d3 = new CSeAct(0x200d3, "", "", "");
        o200d3->value(-1).assign((unsigned short)0);
        root->addMember(o200d3, 0);
        CSeAct *o200d2 = new CSeAct(0x200d2, "", "", "");
        o200d2->value(-1).assign((unsigned short)0);
        root->addMember(o200d2, 0);
        CSeAct *o200d5 = new CSeAct(0x200d5, "", "", "");
        o200d5->value(-1).assign((unsigned short)0);
        root->addMember(o200d5, 0);
        CSeAct *o200d4 = new CSeAct(0x200d4, "", "", "");
        o200d4->value(-1).assign((unsigned short)0);
        root->addMember(o200d4, 0);
        CSeAct *o200d9 = new CSeAct(0x200d9, "", "", "");
        o200d9->value(-1).assignUInt(0);
        o200d9->setValid(CValue(0u));
        root->addMember(o200d9, 0);
        {
            CSeAct *p = new CSeAct(0x20367, "", "", "");
            p->value(-1).assignUInt(0);
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20366, "", "", "");
            p->value(-1).assignUInt(0);
            root->addMember(p, 0);
        }
        CSeAct *o204a7 = new CSeAct(0x204a7, "", "", "");
        o204a7->value(-1).assignUInt(0);
        o204a7->setValid(CValue(0u));
        root->addMember(o204a7, 0);
        CSeAct *o204a6 = new CSeAct(0x204a6, "", "", "");
        o204a6->value(-1).assign((unsigned char)255);
        root->addMember(o204a6, 0);
        {
            CSeAct *p = new CSeAct(0x20368, "", "", "");
            p->value(-1).assignUInt(0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2036a, "", "", "");
            p->value(-1).assignUInt(0);
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20369, "", "", "");
            p->value(-1).assignUInt(0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20398, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20399, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2039a, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2039b, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2039c, "", "", "");
            p->value(-1).assignUInt(0);
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x203a1, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x203a0, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2039f, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x203a2, "", "", "");
            p->value(-1).assignUInt(0);
            p->setValid(CValue(0u));
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x203ac, "", "", "");
            p->value(-1).assignUInt(0);
            root->addMember(p, 0);
        }
        CSeAct *o200c5 = new CSeAct(0x200c5, "", "", "");
        o200c5->value(-1).assign((unsigned short)0);
        root->addMember(o200c5, 0);
        CSeAct *o200af = new CSeAct(0x200af, "", "", "");
        o200af->value(-1).assign((unsigned char)0);
        root->addMember(o200af, 0);
        CSeAct *o200b2 = new CSeAct(0x200b2, "", "", "");
        o200b2->value(-1).assignUInt(0);
        root->addMember(o200b2, 0);
        CSeAct *o200b1 = new CSeAct(0x200b1, "", "", "");
        o200b1->value(-1).assign((unsigned char)0);
        root->addMember(o200b1, 0);
        CSeAct *o200be = new CSeAct(0x200be, "", "", "");
        o200be->value(-1).assign((unsigned short)0);
        root->addMember(o200be, 0);
        CSeAct *o200ae = new CSeAct(0x200ae, "", "", "");
        o200ae->value(-1).assign((unsigned char)0);
        root->addMember(o200ae, 0);
        CSeAct *o200c1 = new CSeAct(0x200c1, "", "", "");
        o200c1->value(-1).assign(0);
        root->addMember(o200c1, 0);
        CSeAct *o200bf = new CSeAct(0x200bf, "", "", "");
        o200bf->value(-1).assignInt(0);
        root->addMember(o200bf, 0);
        CSeAct *o200c3 = new CSeAct(0x200c3, "", "", "");
        o200c3->value(-1).assignFloat(zero);
        root->addMember(o200c3, 0);
        CSeAct *o200b3 = new CSeAct(0x200b3, "", "", "");
        o200b3->value(-1).assignInt(0);
        root->addMember(o200b3, 0);
        CSeAct *o200b4 = new CSeAct(0x200b4, "", "", "");
        o200b4->value(-1).assign(0 != 0);
        root->addMember(o200b4, 0);
        CSeAct *o200b5 = new CSeAct(0x200b5, "", "", "");
        o200b5->value(-1).assign((unsigned char)0);
        root->addMember(o200b5, 0);
        CSeAct *o200b6 = new CSeAct(0x200b6, "", "", "");
        o200b6->value(-1).assign((unsigned char)0);
        root->addMember(o200b6, 0);
        CSeAct *o200b7 = new CSeAct(0x200b7, "", "", "");
        o200b7->value(-1).assignInt(0);
        root->addMember(o200b7, 0);
        CSeAct *o200b8 = new CSeAct(0x200b8, "", "", "");
        o200b8->value(-1).assign(0);
        root->addMember(o200b8, 0);
        CSeAct *o200b9 = new CSeAct(0x200b9, "", "", "");
        o200b9->value(-1).assign((unsigned char)0);
        root->addMember(o200b9, 0);
        CSeAct *o200ba = new CSeAct(0x200ba, "", "", "");
        o200ba->value(-1).assign((unsigned char)0);
        root->addMember(o200ba, 0);
        CSeAct *o2066a = new CSeAct(0x2066a, "", "", "");
        {
            unsigned char b30[12] = {10, 0, 0, 0, 4, 0, 0, 0};
            o2066a->value(-1).setRaw(12, b30);
        }
        root->addMember(o2066a, 0);
        CSeAct *o200c0 = new CSeAct(0x200c0, "", "", "");
        o200c0->value(-1).assign(0);
        root->addMember(o200c0, 0);
        CSeAct *o20223 = new CSeAct(0x20223, "", "", "");
        {
            unsigned char b31[156] = {9, 0, 0, 0, 148, 0, 0, 0, 16, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 7, 0, 0, 0, 1};
            o20223->value(-1).setRaw(156, b31);
        }
        root->addMember(o20223, 0);
        CSeAct *o2032e = new CSeAct(0x2032e, "", "", "");
        {
            unsigned char b32[12] = {10, 0, 0, 0, 4, 0, 0, 0};
            o2032e->value(-1).setRaw(12, b32);
        }
        root->addMember(o2032e, 0);
        CSeAct *o200bb = new CSeAct(0x200bb, "", "", "");
        o200bb->value(-1).assign((unsigned char)0);
        root->addMember(o200bb, 0);
        CSeAct *o200bc = new CSeAct(0x200bc, "", "", "");
        o200bc->value(-1).assign((unsigned char)0);
        root->addMember(o200bc, 0);
        CSeAct *o200e7 = new CSeAct(0x200e7, "", "", "");
        o200e7->value(-1).assign((unsigned char)0);
        root->addMember(o200e7, 0);
        CSeAct *o200bd = new CSeAct(0x200bd, "", "", "");
        o200bd->value(-1).assignInt(0);
        o200bd->setValid(CValue(0u));
        root->addMember(o200bd, 0);
        CSeAct *o200b0 = new CSeAct(0x200b0, "", "", "");
        o200b0->value(-1).assignUInt(0);
        root->addMember(o200b0, 0);
        CSeAct *o200f7 = new CSeAct(0x200f7, "", "", "");
        o200f7->value(-1).assignUInt(0);
        o200f7->setValid(CValue(0u));
        root->addMember(o200f7, 0);
        CSeAct *o200c2 = new CSeAct(0x200c2, "", "", "");
        o200c2->value(-1).assign(0);
        root->addMember(o200c2, 0);
        CSeAct *o200c4 = new CSeAct(0x200c4, "", "", "");
        o200c4->value(-1).assign((unsigned short)0);
        root->addMember(o200c4, 0);
        {
            CSeAct *p = new CSeAct(0x2028a, "", "", "");
            {
                unsigned char b33[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b33);
            }
            root->addMember(p, 0);
        }
        CSeAct *o20318 = new CSeAct(0x20318, "", "", "");
        {
            unsigned char b34[12] = {10, 0, 0, 0, 4, 0, 0, 0};
            o20318->value(-1).setRaw(12, b34);
        }
        root->addMember(o20318, 0);
        {
            CSeAct *p = new CSeAct(0x20317, "", "", "");
            {
                unsigned char b35[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b35);
            }
            root->addMember(p, 0);
        }
        CSeAct *o20319 = new CSeAct(0x20319, "", "", "");
        {
            unsigned char b36[12] = {10, 0, 0, 0, 4, 0, 0, 0};
            o20319->value(-1).setRaw(12, b36);
        }
        root->addMember(o20319, 0);
        CSeAct *o20289 = new CSeAct(0x20289, "", "", "");
        {
            unsigned char b37[12] = {10, 0, 0, 0, 4, 0, 0, 0};
            o20289->value(-1).setRaw(12, b37);
        }
        root->addMember(o20289, 0);
        {
            CSeAct *p = new CSeAct(0x205c4, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x205c5, "", "", "");
            p->value(-1).assign((unsigned char)0);
            root->addMember(p, 0);
        }
        CSeAct *o205cb = new CSeAct(0x205cb, "", "", "");
        root->addMember(o205cb, 0);
        CSeAct *o205d4 = new CSeAct(0x205d4, "", "", "");
        root->addMember(o205d4, 0);
        CSeAct *o205d6 = new CSeAct(0x205d6, "", "", "");
        root->addMember(o205d6, 0);
        CSeAct *o205cc = new CSeAct(0x205cc, "", "", "");
        root->addMember(o205cc, 0);
        CSeAct *o205dc = new CSeAct(0x205dc, "", "", "");
        root->addMember(o205dc, 0);
        CSeAct *o205da = new CSeAct(0x205da, "", "", "");
        root->addMember(o205da, 0);
        CSeAct *o205db = new CSeAct(0x205db, "", "", "");
        root->addMember(o205db, 0);
        CSeAct *o205d1 = new CSeAct(0x205d1, "", "", "");
        root->addMember(o205d1, 0);
        CSeAct *o205c6 = new CSeAct(0x205c6, "", "", "");
        root->addMember(o205c6, 0);
        CSeAct *o205d8 = new CSeAct(0x205d8, "", "", "");
        root->addMember(o205d8, 0);
        CSeAct *o205d2 = new CSeAct(0x205d2, "", "", "");
        root->addMember(o205d2, 0);
        CSeAct *o205d3 = new CSeAct(0x205d3, "", "", "");
        root->addMember(o205d3, 0);
        CSeAct *o205d9 = new CSeAct(0x205d9, "", "", "");
        root->addMember(o205d9, 0);
        CSeAct *o205d7 = new CSeAct(0x205d7, "", "", "");
        root->addMember(o205d7, 0);
        CSeAct *o205d5 = new CSeAct(0x205d5, "", "", "");
        root->addMember(o205d5, 0);
        CSeAct *o205cf = new CSeAct(0x205cf, "", "", "");
        root->addMember(o205cf, 0);
        CSeAct *o205d0 = new CSeAct(0x205d0, "", "", "");
        root->addMember(o205d0, 0);
        CSeAct *o205ca = new CSeAct(0x205ca, "", "", "");
        root->addMember(o205ca, 0);
        CSeAct *o205c7 = new CSeAct(0x205c7, "", "", "");
        root->addMember(o205c7, 0);
        CSeAct *o205c8 = new CSeAct(0x205c8, "", "", "");
        root->addMember(o205c8, 0);
        CSeAct *o205c9 = new CSeAct(0x205c9, "", "", "");
        root->addMember(o205c9, 0);
        CSeAct *o205dd = new CSeAct(0x205dd, "", "", "");
        root->addMember(o205dd, 0);
        CSeAct *o205cd = new CSeAct(0x205cd, "", "", "");
        root->addMember(o205cd, 0);
        CSeAct *o205ce = new CSeAct(0x205ce, "", "", "");
        root->addMember(o205ce, 0);
        CSeAct *o200dd = new CSeAct(0x200dd, "", "", "");
        o200dd->value(-1).assign((unsigned short)0);
        root->addMember(o200dd, 0);
        CSeAct *o2025f = new CSeAct(0x2025f, "", "", "");
        o2025f->value(-1).assign((unsigned char)0);
        root->addMember(o2025f, 0);
        CSeAct *o2021b = new CSeAct(0x2021b, "", "", "");
        o2021b->value(-1).assign((unsigned char)1);
        root->addMember(o2021b, 0);
        CSeAct *o200dc = new CSeAct(0x200dc, "", "", "");
        o200dc->value(-1).assignUInt(0);
        root->addMember(o200dc, 0);
        CSeAct *o200de = new CSeAct(0x200de, "", "", "");
        o200de->value(-1).assignUInt(0);
        o200de->setValid(CValue(0u));
        root->addMember(o200de, 0);
        CSeAct *o21100 = new CSeAct(0x21100, "", "", "");
        o21100->value(-1).assign((unsigned short)0);
        root->addMember(o21100, 0);
        {
            CSeAct *p = new CSeAct(0x20269, "", "", "");
            p->value(-1).assignUInt(0);
            root->addMember(p, 0);
        }
        CSeAct *o20307 = new CSeAct(0x20307, "", "", "");
        {
            unsigned char b38[92] = {9, 0, 0, 0, 84, 0, 0, 0, 8, 0, 0, 0, 4, 0, 0, 0, 2, 0, 0, 0, 128, 0, 4, 0, 0, 0, 2, 0, 0, 0, 128, 0, 4, 0, 0, 0, 2, 0, 0, 0, 128, 0, 4, 0, 0, 0, 2, 0, 0, 0, 128, 0, 4, 0, 0, 0, 2, 0, 0, 0, 128, 0, 4, 0, 0, 0, 2, 0, 0, 0, 128, 0, 4, 0, 0, 0, 2, 0, 0, 0, 128, 0, 4, 0, 0, 0, 2, 0, 0, 0, 128};
            o20307->value(-1).setRaw(92, b38);
        }
        root->addMember(o20307, 0);
        CSeAct *o20316 = new CSeAct(0x20316, "", "", "");
        o20316->value(-1).assignUInt(0);
        o20316->setValid(CValue(0u));
        root->addMember(o20316, 0);
        CSeAct *o205c2 = new CSeAct(0x205c2, "", "", "");
        {
            unsigned char b39[12] = {10, 0, 0, 0, 4, 0, 0, 0};
            o205c2->value(-1).setRaw(12, b39);
        }
        root->addMember(o205c2, 0);
        {
            CSeAct *p = new CSeAct(0x20649, "", "", "");
            {
                unsigned char b40[9] = {10, 0, 0, 0, 1, 0, 0, 0};
                p->value(-1).setRaw(9, b40);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x2064a, "", "", "");
            {
                unsigned char b41[32] = {10, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 228, 12, 0, 0, 10, 0, 0, 0, 244, 1};
                p->value(-1).setRaw(32, b41);
            }
            root->addMember(p, 0);
        }
        {
            CSeAct *p = new CSeAct(0x20670, "", "", "");
            {
                unsigned char b42[12] = {10, 0, 0, 0, 4, 0, 0, 0};
                p->value(-1).setRaw(12, b42);
            }
            root->addMember(p, 0);
        }
        root->member(0x200fa)->update(CValue(2u), -1);
        root->member(0x200fb)->update(CValue(4u), -1);
        root->member(0x200fc)->update(CValue(gBuildDate), -1);
        root->member(0x200fd)->update(CValue(2u), -1);
        root->member(0x200fe)->update(CValue(0u), -1);
        {
            char b43[32] = ".../Release/2008/2.0/ MMI3G_NDR";
            root->member(0x200ff)->update(CValue(32, b43, 0), -1);
        }
        CTrace::instance();
        CTrace::point(0x578, 6);
        CTrace::log(5, "v%d.%d, build at: %s (utc) for project:%s\n", root->member(0x200fa)->value(-1).ushortValue(), root->member(0x200fb)->value(-1).ushortValue(), root->member(0x200ff)->value(-1).payload());
        CContainer *rizContainer = new CContainer(0x10c0002, "RIZContainer", "RIZContainer");
        root->addMember(rizContainer, 0);
        rizContainer->addMember(root->member(0x200d2), 1);
        rizContainer->addMember(root->member(0x200d3), 1);
        rizContainer->addMember(root->member(0x200d4), 1);
        rizContainer->addMember(root->member(0x200d5), 1);
        rizContainer->addMember(root->member(0x200d9), 1);
        rizContainer->addMember(root->member(0x203cb), 1);
        CContainer *revContainer = new CContainer(0x10c0003, "REVContainer", "REVContainer");
        root->addMember(revContainer, 0);
        revContainer->addMember(root->member(0x200da), 1);
        revContainer->addMember(root->member(0x200db), 1);
        CContainer *dirContainer = new CContainer(0x10c000c, "DIRContainer", "REVContainer");
        root->addMember(dirContainer, 0);
        dirContainer->addMember(root->member(0x200e3), 1);
        dirContainer->addMember(root->member(0x200e4), 1);
        dirContainer->addMember(root->member(0x200e5), 1);
        dirContainer->addMember(root->member(0x200e6), 1);
        dirContainer->addMember(root->member(0x200d9), 1);
        CContainer *gyrContainer = new CContainer(0x10c0004, "GYRContainer", "GYRContainer");
        root->addMember(gyrContainer, 0);
        gyrContainer->addMember(root->member(0x200dc), 1);
        gyrContainer->addMember(root->member(0x200dd), 1);
        gyrContainer->addMember(root->member(0x200de), 1);
        gyrContainer->addMember(root->member(0x21100), 1);
        CContainer *extGYRContainer = new CContainer(0x10c000a, "extGYRContainer", "extGYRContainer");
        root->addMember(extGYRContainer, 0);
        extGYRContainer->addMember(root->member(0x200df), 1);
        extGYRContainer->addMember(root->member(0x200e1), 1);
        extGYRContainer->addMember(root->member(0x200e0), 1);
        extGYRContainer->addMember(root->member(0x200e2), 1);
        CContainer *temperatureContainer = new CContainer(0x10c000e, "TemperatureContainer", "TemperatureContainer");
        root->addMember(temperatureContainer, 0);
        temperatureContainer->addMember(o20316, 1);
        temperatureContainer->addMember(o20307, 1);
        temperatureContainer->addMember(o204a6, 1);
        temperatureContainer->addMember(o204a7, 1);
        CContainer *swaContainer = new CContainer(0x10c0005, "SWAContainer", "SWAContainer");
        root->addMember(swaContainer, 0);
        swaContainer->addMember(root->member(0x20366), 1);
        swaContainer->addMember(root->member(0x20367), 1);
        CContainer *timEDATEContainer = new CContainer(0x10c0006, "TIMEDATEContainer", "TIMEDATEContainer");
        root->addMember(timEDATEContainer, 0);
        timEDATEContainer->addMember(root->member(0x20368), 1);
        timEDATEContainer->addMember(root->member(0x20369), 1);
        timEDATEContainer->addMember(root->member(0x2036a), 1);
        CContainer *proTOCOLContainer = new CContainer(0x10c0007, "PROTOCOLContainer", "PROTOCOLContainer");
        root->addMember(proTOCOLContainer, 0);
        proTOCOLContainer->addMember(root->member(0x2036b), 1);
        proTOCOLContainer->addMember(root->member(0x2036c), 1);
        CStorageQueue *storageQueue = new CStorageQueue(0x7c000106, "storage queue", "storage queue", 10, 2);
        root->addMember(storageQueue, 0);
        CStorage *storage = new CStorage(0x7c000006, "storage", "storage", gStorageDir);
        root->addMember(storage, 0);
        storageQueue->addListener(storage, -1);
        storage->loadPersistentValues();
        CInCh5 *inCh5 = 0;
        CDummyCh5 *dummyCh5 = 0;
        if (gDummyCh5 == 0) {
            inCh5 = new CInCh5(0x7c000002, "seconin", "secon input", 18, 2);
            root->addMember(inCh5, 0);
            CProcessCh5 *processCh5 = new CProcessCh5(0x7c000104, "process IPC Ch5", "process IPC Ch5");
            root->addMember(processCh5, 0);
            inCh5->addListener(processCh5, -1);
            processCh5->addMember(root->member(0x200d2), 0);
            processCh5->addMember(root->member(0x200d3), 0);
            processCh5->addMember(root->member(0x200d4), 0);
            processCh5->addMember(root->member(0x200d5), 0);
            processCh5->addMember(root->member(0x200e3), 0);
            processCh5->addMember(root->member(0x200e4), 0);
            processCh5->addMember(root->member(0x200e5), 0);
            processCh5->addMember(root->member(0x200e6), 0);
            processCh5->addMember(root->member(0x200d9), 0);
            processCh5->addMember(root->member(0x200da), 0);
            processCh5->addMember(root->member(0x200db), 0);
            processCh5->addMember(root->member(0x200dc), 0);
            processCh5->addMember(root->member(0x200dd), 0);
            processCh5->addMember(root->member(0x200de), 0);
            processCh5->addMember(root->member(0x21100), 0);
            processCh5->addMember(root->member(0x200df), 0);
            processCh5->addMember(root->member(0x200e1), 0);
            processCh5->addMember(root->member(0x200e0), 0);
            processCh5->addMember(root->member(0x200e2), 0);
            processCh5->addMember(root->member(0x20366), 0);
            processCh5->addMember(root->member(0x20367), 0);
            processCh5->addMember(root->member(0x20368), 0);
            processCh5->addMember(root->member(0x20369), 0);
            processCh5->addMember(root->member(0x2036a), 0);
            processCh5->addMember(root->member(0x2036b), 0);
            processCh5->addMember(root->member(0x2036c), 0);
            processCh5->addMember(o20316, 0);
            processCh5->addMember(o20307, 0);
            processCh5->addMember(o204a6, 0);
            processCh5->addMember(o204a7, 0);
            CProcessCh5_hfs *processCh5Hfs = new CProcessCh5_hfs(0x7c000107, "process IPC Ch5 hfs", "process IPC Ch5 hfs");
            root->addMember(processCh5Hfs, 0);
            inCh5->addListener(processCh5Hfs, -1);
            root->addMember(processCh5Hfs, 0);
            root->addMember(0x21000, processCh5Hfs, 0);
            root->addMember(0x21001, processCh5Hfs, 0);
            root->addMember(0x21002, processCh5Hfs, 0);
            root->addMember(0x21003, processCh5Hfs, 0);
            root->addMember(0x21004, processCh5Hfs, 0);
            root->addMember(0x21005, processCh5Hfs, 0);
            root->addMember(0x21006, processCh5Hfs, 0);
            root->addMember(0x21007, processCh5Hfs, 0);
            root->addMember(0x21008, processCh5Hfs, 0);
            root->addMember(0x21009, processCh5Hfs, 0);
        } else {
            dummyCh5 = new CDummyCh5(0x7c000002, "seconin", "secon input", 18, 2);
            root->addMember(dummyCh5, 0);
            dummyCh5->setPollMs(160);
            dummyCh5->addMember(root->member(0x200dc), 0);
            dummyCh5->addMember(root->member(0x200dd), 0);
            dummyCh5->addMember(root->member(0x200de), 0);
        }
        CInGps *inGps = new CInGps(0x7c000001, "GPS", "nmea input", 18, 2);
        root->addMember(inGps, 0);
        root->addMember(0x20671, inGps, 0);
        CProcessGPSbyNavLibs *navLibs = new CProcessGPSbyNavLibs(0x7c000105, "process Gps by NavLibs", "process Gps by NavLibs");
        root->addMember(navLibs, 0);
        CProcessGPS *processGps = new CProcessGPS(0x7c000103, "process Gps", "process Gps");
        root->addMember(processGps, 0);
        root->addMember(0x200f8, processGps, 0);
        root->addMember(0x200ad, root->member(0x2066a), 0);
        CProcessGPS_hfs *processGpsHfs = new CProcessGPS_hfs(0x7c000108, "process Gps_hfs", "process Gps_hfs");
        root->addMember(processGpsHfs, 0);
        root->addMember(0x2100a, processGpsHfs, 0);
        root->addMember(0x2100b, processGpsHfs, 0);
        root->addMember(0x2100c, processGpsHfs, 0);
        root->addMember(0x2100d, processGpsHfs, 0);
        root->addMember(0x2100e, processGpsHfs, 0);
        root->addMember(0x2100f, processGpsHfs, 0);
        root->addMember(0x21010, processGpsHfs, 0);
        root->addMember(0x21011, processGpsHfs, 0);
        root->addMember(0x21012, processGpsHfs, 0);
        root->addMember(0x21013, processGpsHfs, 0);
        root->addMember(0x21014, processGpsHfs, 0);
        root->addMember(0x21015, processGpsHfs, 0);
        root->addMember(0x21016, processGpsHfs, 0);
        root->addMember(0x21017, processGpsHfs, 0);
        root->addMember(0x21018, processGpsHfs, 0);
        root->addMember(0x21019, processGpsHfs, 0);
        root->addMember(0x2101a, processGpsHfs, 0);
        root->addMember(0x2101b, processGpsHfs, 0);
        root->addMember(0x2101c, processGpsHfs, 0);
        root->addMember(0x2101d, processGpsHfs, 0);
        root->addMember(0x2101e, processGpsHfs, 0);
        root->addMember(0x21021, processGpsHfs, 0);
        root->addMember(0x21022, processGpsHfs, 0);
        root->addMember(0x21023, processGpsHfs, 0);
        root->addMember(0x2101f, processGpsHfs, 0);
        root->addMember(0x21020, processGpsHfs, 0);
        inGps->addListener(navLibs, -1);
        inGps->addListener(processGpsHfs, -1);
        navLibs->addListener(processGps, -1);
        navLibs->addListener(processGpsHfs, -1);
        processGps->addMember(o200c5, 0);
        processGps->addMember(o200af, 0);
        processGps->addMember(o200b2, 0);
        processGps->addMember(o200b1, 0);
        processGps->addMember(o200be, 0);
        processGps->addMember(o200ae, 0);
        processGps->addMember(o200c1, 0);
        processGps->addMember(o200bf, 0);
        processGps->addMember(o200c3, 0);
        processGps->addMember(o200b3, 0);
        processGps->addMember(o200b4, 0);
        processGps->addMember(o200b5, 0);
        processGps->addMember(o200b6, 0);
        processGps->addMember(o200b7, 0);
        processGps->addMember(o200b8, 0);
        processGps->addMember(o200b9, 0);
        processGps->addMember(o200ba, 0);
        processGps->addMember(o200c0, 0);
        processGps->addMember(o20223, 0);
        processGps->addMember(o2032e, 0);
        processGps->addMember(o200bb, 0);
        processGps->addMember(o200bc, 0);
        processGps->addMember(o200e7, 0);
        processGps->addMember(o200bd, 0);
        processGps->addMember(o200b0, 0);
        processGps->addMember(o200f7, 0);
        processGps->addMember(o200c2, 0);
        processGps->addMember(o200c4, 0);
        processGps->addMember(o20674, 0);
        {
            CContainer *c = new CContainer(0x2031a, "GPS", "");
            root->addMember(c, 0);
            c->addMember(o200c5, 1);
            c->addMember(o200af, 1);
            c->addMember(o200b2, 1);
            c->addMember(o200b1, 1);
            c->addMember(o200be, 1);
            c->addMember(o200ae, 1);
            c->addMember(o200c1, 1);
            c->addMember(o200bf, 1);
            c->addMember(o200c3, 1);
            c->addMember(o200b3, 1);
            c->addMember(o200b4, 1);
            c->addMember(o200b5, 1);
            c->addMember(o200b6, 1);
            c->addMember(o200b7, 1);
            c->addMember(o200b8, 1);
            c->addMember(o200b9, 1);
            c->addMember(o200ba, 1);
            c->addMember(o2066a, 1);
            c->addMember(o200c0, 1);
            c->addMember(o20223, 1);
            c->addMember(o2032e, 1);
            c->addMember(o200bb, 1);
            c->addMember(o200bc, 1);
            c->addMember(o200e7, 1);
            c->addMember(o200bd, 1);
            c->addMember(o200b0, 1);
            c->addMember(o200f7, 1);
            c->addMember(o200c2, 1);
            c->addMember(o200c4, 1);
            c->addMember(o20674, 1);
        }
        CSensorReplay *replay = new CSensorReplay(0x205c3, "sensorreplay", "Sensor Data Replay");
        root->addMember(replay, 0);
        replay->addMember(o205c2, 0);
        replay->addMember(o200da, 0);
        replay->addMember(o200db, 0);
        replay->addMember(o200d2, 0);
        replay->addMember(o200d3, 0);
        replay->addMember(o200d4, 0);
        replay->addMember(o200d5, 0);
        replay->addMember(o200d9, 0);
        replay->addMember(o200dc, 0);
        replay->addMember(o200dd, 0);
        replay->addMember(o200de, 0);
        replay->addMember(o21100, 0);
        replay->addMember(o200df, 0);
        replay->addMember(o200e1, 0);
        replay->addMember(o200e0, 0);
        replay->addMember(o200e2, 0);
        replay->addMember(o20316, 0);
        replay->addMember(o20307, 0);
        replay->addMember(o200c5, 0);
        replay->addMember(o200af, 0);
        replay->addMember(o200b2, 0);
        replay->addMember(o200b1, 0);
        replay->addMember(o200be, 0);
        replay->addMember(o200ae, 0);
        replay->addMember(o200c1, 0);
        replay->addMember(o200bf, 0);
        replay->addMember(o200c3, 0);
        replay->addMember(o200b3, 0);
        replay->addMember(o200b4, 0);
        replay->addMember(o200b5, 0);
        replay->addMember(o200b6, 0);
        replay->addMember(o200b7, 0);
        replay->addMember(o200b8, 0);
        replay->addMember(o200b9, 0);
        replay->addMember(o200ba, 0);
        replay->addMember(o200c0, 0);
        replay->addMember(o20223, 0);
        replay->addMember(o2032e, 0);
        replay->addMember(o200bb, 0);
        replay->addMember(o200bc, 0);
        replay->addMember(o200e7, 0);
        replay->addMember(o200bd, 0);
        replay->addMember(o200b0, 0);
        replay->addMember(o200f7, 0);
        replay->addMember(o200c2, 0);
        replay->addMember(o200c4, 0);
        replay->addMember(root->member(0x2066a), 0);
        COutNotify *notifyOut = new COutNotify(0x7c000005, "Notify", "");
        root->addMember(notifyOut, 0);
        root->addMember(CNdrSystem::instance(), 0);
        root->addMember(notifyOut, 0);
        if (gDeadReckoning != 0) {
            COutDeadReckoning *deadReckoning = new COutDeadReckoning(0x7c00000f, "OutDeadReckoning", "OutDeadReckoning", 0, 2);
            root->addMember(deadReckoning, 0);
            rizContainer->addListener(deadReckoning, -1);
            revContainer->addListener(deadReckoning, -1);
            gyrContainer->addListener(deadReckoning, -1);
            extGYRContainer->addListener(deadReckoning, -1);
            root->member(0x2066a)->addListener(deadReckoning, -1);
            temperatureContainer->addListener(deadReckoning, -1);
            o20318->addListener(deadReckoning, -1);
            o20319->addListener(deadReckoning, -1);
            o20289->addListener(deadReckoning, -1);
            o205dd->addListener(deadReckoning, -1);
            o205c2->addListener(deadReckoning, -1);
            {
                CSeAct *p = new CSeAct(0x70000003, "STATE", "", "");
                p->value(-1).assignInt(0);
                p->addListener(deadReckoning, -1);
                root->addMember(p, 0);
            }
        }
        COutBase *navCore = new COutBase(0x7c000003, "OutNavCore", "OutNavCore");
        root->addMember(navCore, 0);
        rizContainer->addListener(navCore, -1);
        revContainer->addListener(navCore, -1);
        gyrContainer->addListener(navCore, -1);
        extGYRContainer->addListener(navCore, -1);
        dirContainer->addListener(navCore, -1);
        swaContainer->addListener(navCore, -1);
        temperatureContainer->addListener(navCore, -1);
        root->member(0x2066a)->addListener(navCore, -1);
        o205c2->addListener(navCore, -1);
        CDiagnosis *diagnosis = new CDiagnosis(0x70000006, "CDiagnosis");
        root->addMember(diagnosis, 0);
        diagnosis->setCh5Timeout(0x1388);
        diagnosis->setGpsTimeout(0x2710);
        diagnosis->init();
        o20393->addListener(storageQueue, -1);
        o20102->addListener(storageQueue, -1);
        o20226->addListener(storageQueue, -1);
        o20224->addListener(storageQueue, -1);
        o203bb->addListener(storageQueue, -1);
        o203ba->addListener(storageQueue, -1);
        o203b9->addListener(storageQueue, -1);
        o203b3->addListener(storageQueue, -1);
        o20428->addListener(storageQueue, -1);
        o20429->addListener(storageQueue, -1);
        o2026b->addListener(storageQueue, -1);
        o205cb->addListener(storageQueue, -1);
        o205d4->addListener(storageQueue, -1);
        o205d6->addListener(storageQueue, -1);
        o205cc->addListener(storageQueue, -1);
        o205dc->addListener(storageQueue, -1);
        o205da->addListener(storageQueue, -1);
        o205db->addListener(storageQueue, -1);
        o205d1->addListener(storageQueue, -1);
        o205c6->addListener(storageQueue, -1);
        o205d8->addListener(storageQueue, -1);
        o205d2->addListener(storageQueue, -1);
        o205d3->addListener(storageQueue, -1);
        o205d9->addListener(storageQueue, -1);
        o205d7->addListener(storageQueue, -1);
        o205d5->addListener(storageQueue, -1);
        o205cf->addListener(storageQueue, -1);
        o205d0->addListener(storageQueue, -1);
        o205ca->addListener(storageQueue, -1);
        o205c7->addListener(storageQueue, -1);
        o205c8->addListener(storageQueue, -1);
        o205c9->addListener(storageQueue, -1);
        o205dd->addListener(storageQueue, -1);
        o205cd->addListener(storageQueue, -1);
        o205ce->addListener(storageQueue, -1);
        o2025f->addListener(storageQueue, -1);
        o2021b->addListener(storageQueue, -1);
        o2066d->addListener(storageQueue, -1);
        CIOSRoot::objects()->addMember(rizContainer, 0);
        CIOSRoot::objects()->addMember(revContainer, 0);
        CIOSRoot::objects()->addMember(gyrContainer, 0);
        CIOSRoot::objects()->addMember(extGYRContainer, 0);
        CIOSRoot::objects()->addMember(swaContainer, 0);
        CIOSRoot::objects()->addMember(timEDATEContainer, 0);
        CIOSRoot::objects()->addMember(proTOCOLContainer, 0);
        CIOSRoot::objects()->addMember(dirContainer, 0);
        CInLVM *lvm = 0;
        if (gLvm != 0) {
            lvm = new CInLVM(0x7c00000c, "LVM", "", 0, 2);
            root->addMember(lvm, 0);
            root->member(0x203b6)->addListener(lvm, -1);
            root->member(0x203b7)->addListener(lvm, -1);
            {
                CSeAct *p = new CSeAct(0x2064d, "", "", "");
                {
                    unsigned char b44[23] = {10, 0, 0, 0, 15, 0, 0, 0, 76, 73, 78, 75, 32, 82, 69, 65, 68, 32, 79, 78, 76, 89};
                    p->value(-1).setRaw(23, b44);
                }
                root->addMember(p, 0);
            }
            {
                CSeAct *p = new CSeAct(0x2066f, "", "", "");
                {
                    unsigned char b45[9] = {10, 0, 0, 0, 1, 0, 0, 0};
                    p->value(-1).setRaw(9, b45);
                }
                p->setValid(CValue(0u));
                root->addMember(p, 0);
            }
        }
        CServerSocketTask *server = new CServerSocketTask(0x7c000009, "CServerSocketTask", "", 0x24ba, 10, 2);
        root->addMember(server, 0);
        server->threadInit();
        const char *ids = gIdFile[0] != 0 ? gIdFile : 0;
        if (ids != 0) {
            dumpIds(root, ids);
        }
        inGps->threadInit();
        debugStd("InGPS started\n");
        if (gDummyCh5 == 0) {
            inCh5->threadInit();
            debugStd("InCh5 started\n");
        } else {
            dummyCh5->threadInit();
            debugStd("DummyCh5 started\n");
        }
        if (gLvm != 0 && lvm != 0) {
            lvm->threadInit();
            debugStd("InLVM started\n");
        }
        ((CRootControl *)rootObject())->start();
        unsigned v3137 = getTimeMs();
        CTrace::point(0x578, 14);
        CTrace::log(5, "IOSSystemConfiguration done after %ld ms\n", v3137 - t0);
    }
}
