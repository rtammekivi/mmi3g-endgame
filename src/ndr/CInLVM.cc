/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fweb -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x08054f70 _ZN5TListIP10CIOSObjectED0Ev=0x080551e8 _ZN5TListIP10CIOSObjectE3addEiS1_=0x080552e8 _ZN5TListIP10CIOSObjectE9removeObjES1_=0x08056198 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x080561f6 _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x08056228 _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x08056276 _ZN5TListIP10CIOSObjectE7findKeyEi=0x080562b2 _ZN5TListIP10CIOSObjectE7findObjES1_=0x080562e8 _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x08056322 _ZN5TListIP10CIOSObjectE5objAtEi=0x08054448 _ZN5TListIP10CIOSObjectE5keyAtEi=0x08056362 _ZN5TListIP10CIOSObjectE5countEv=0x08054438 _ZN5TListIP10CIOSObjectE5clearEv=0x08054bfc _ZN5TListIP10CIOSObjectE4findEiS1_=0x0805522c _ZN5TListIP10CIOSObjectE8removeAtEi=0x08056390 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x0805640c _ZN5TListIP10CIOSObjectE4initERKiS4_=0x08055f78 _ZN5TListIP10CIOSObjectE4growERKi=0x08055270 _ZN5TListIP10CIOSObjectE9freeIndexEv=0x08055214 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x08055f98 _ZTV5TListIP10CIOSObjectE=0x0808ddb8 */
/* asmtree-syms: _ZTV6CInLVM=0x0808d2b8 _ZN6CInLVMC1EiPKcS1_ii=0x08055fbc _ZN6CInLVMD1Ev=0x080550d0 _ZN6CInLVMD0Ev=0x08054fa0 _ZN6CValueC1Ejj=0x080487c0 _ZN6CValueC1EPKc=0x08048254 _ZN6CValueC1ERKS_=0x08047778 _ZN6CValueD1Ev=0x08046a20 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c */
#define CVALUE_IMPL
#include <errno.h>
#include <semaphore.h>
#include <sys/neutrino.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "CContainer.h"
#include "CThread.h"
#include "TList.h"
#include "CTrace.h"
#include "CValue.h"

class CInLVM : public CContainer, public CThreadOwner {
public:
    CInLVM(int id, const char *name, const char *b, int prio, int policy);
    virtual ~CInLVM();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08053d00");
    virtual const char *className() __asm__("FUN_08053cb0");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08054034");
    virtual int threadInit() __asm__("FUN_08053d48");
    virtual int threadRun() __asm__("FUN_08055d40");
    virtual void threadExit(int timeout) __asm__("FUN_08053e70");
    virtual CThread *thread() __asm__("FUN_08053ce8");

    int split(char *s, char **tok, int max, const char *sep) __asm__("FUN_08053e8c");
    void clearQueues() __asm__("FUN_08054c3c");
    int sendCommand(const char *cmd) __asm__("FUN_08054d0c");
    int requestPackage() __asm__("FUN_08054e18");
    void publishQueues() __asm__("FUN_08054478");
    int checkVersion(const char *name, const char *version) __asm__("FUN_080545d0");
    void addResources() __asm__("FUN_08055378");
    void addFiledefs() __asm__("FUN_080547e8");
    void processInput() __asm__("FUN_080555c8");
    int initializeLVM() __asm__("FUN_08055ac8");
    int queueCommand(const char *cmd) __asm__("FUN_08053f20");

    CThread mThread;
    FILE *mFile;
    int mFd;
    char mdc[0x80];
    char m15c[0x400];
    char m55c[20][0x80];
    int mWrite;
    int mRead;
    int mf64;
    TList<CIOSObject *> mQueue;
    TList<CIOSObject *> mPending;
    int mfa0;
    int mState;
    int mfa8;
    char mLine[0x80];
    char m102c_pad[0x102c - 0x102c];
    char mVersion[0x400];
    char mVariant[0x400];
    char m182c[0x80];
    int mIdle;
    int m18b0;
    sem_t mSem;
};

void *operator new(unsigned n) throw();
extern const char *lvmPath __asm__("d_08099788");
extern unsigned char lvmRetries __asm__("d_0809978c");
extern CClassInfo inLVMClass __asm__("d_0809afa0");
extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
CContainer *rootObject() __asm__("FUN_08048abc");

const char *CInLVM::className()
{
    const char *n = inLVMClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CThread *CInLVM::thread()
{
    return &mThread;
}

CIOSObject *CInLVM::cast(const CClassInfo *info)
{
    if (info == &inLVMClass)
        return this;
    if (__builtin_expect(info == &threadOwnerClass, 1))
        return (CIOSObject *)(CThreadOwner *)this;
    return CContainer::cast(info);
}

int CInLVM::threadInit()
{
    debugStd("Ndr::CInLVM::init()\n");
    rootObject()->member(0x203ba)->value(-1).get(0x400, mVariant);
    rootObject()->member(0x203b9)->value(-1).get(0x400, mVersion);
    rootObject()->member(0x203b6)->addListener(this, -1);
    rootObject()->member(0x203b7)->addListener(this, -1);
    rootObject()->member(0x2066f)->addListener(this, -1);
    return mThread.start((IRunnable *)(CThreadOwner *)this);
}

void CInLVM::threadExit(int timeout)
{
    mThread.stop(-1);
}

int CInLVM::split(char *s, char **tok, int max, const char *sep)
{
    int n = 0;
    char *save = 0;

    if ((tok != 0 && max > 0) != 0) {
        tok[0] = strtok_r(s, sep, &save);
        while ((tok[n] != 0 && n < max) != 0) {
            n++;
            tok[n] = strtok_r(0, sep, &save);
        }
    }
    return n;
}

void CInLVM::clearQueues()
{
    for (int i = 0; i < mQueue.count(); i++) {
        CIOSObject *o = mQueue.objAt(i);
        if (o != 0)
            delete o;
    }
    mQueue.clear();
    for (int i = 0; i < mPending.count(); i++) {
        CIOSObject *o = mPending.objAt(i);
        if (o != 0)
            delete o;
    }
    mPending.clear();
    memset(mLine, 0, sizeof(mLine));
    mState = 0;
    mIdle = 1;
}

CInLVM::~CInLVM()
{
    if (mFile != 0)
        fclose(mFile);
    mFile = 0;
    mFd = -1;
    int r = sem_destroy(&mSem);
    if (r != 0)
        debugErr("CInLVM::sem_destroy() error (%s)\n", strerror(r));
}


template class TList<CIOSObject *>;

extern CIOSObject inLVMInvalid __asm__("d_0809ac94");

CInLVM::CInLVM(int id, const char *name, const char *b, int prio, int policy)
    : CContainer(id, name, b), mThread(prio, policy), mFile(0), mFd(-1), mWrite(0), mRead(0), mf64(1),
      mQueue(&inLVMInvalid, 10, 5), mPending(&inLVMInvalid, 10, 5), mfa0(0), mState(0), mfa8(0), mIdle(1), m18b0(0)
{
    memset(mdc, 0, sizeof(mdc));
    memset(m15c, 0, sizeof(m15c));
    memset(mLine, 0, sizeof(mLine));
    memset(m182c, 0, sizeof(m182c));
    int r = sem_init(&mSem, 0, 0);
    if (r != 0)
        debugErr("CInLVM::sem_init() error (%s)\n", strerror(r));
    else
        __asm__ volatile ("");
    for (int i = 0; i < 20; i++)
        memset(m55c[i], 0, sizeof(m55c[i]));
}

int CInLVM::requestPackage()
{
    int ret = -1;
    if (mQueue.count() > mState) {
        char *tok[32];
        char buf[0x400];
        mIdle = 1;
        memset(tok, 0, sizeof(tok));
        memset(buf, 0, sizeof(buf));
        strncpy(buf, (const char *)((CValue *)mQueue.objAt(mState))->payload(), 0x3ff);
        int n = split(buf, tok, 32, "=,:@# ");
        if (n == 4) {
            snprintf(mdc, 127, "DISPLAY PACKAGE %s ON STORAGE DEVICE %s\n", tok[0], tok[2]);
            strncpy(mLine, tok[0], 127);
            debugStd("CInLVM %s\n", mdc);
            if (sendCommand(mdc) == 0)
                ret = 0;
        } else {
            debugErr("CInLVM::requestLVMPackage wrong number of tokens (%ld)\n", n);
        }
        mState++;
    }
    return ret;
}

void CInLVM::addResources()
{
    char *tok[32];
    char *ext[32];
    char buf[0x400];
    memset(tok, 0, sizeof(tok));
    memset(ext, 0, sizeof(ext));
    int n = split(m15c, ext, 32, "\"");
    if (n > 2) {
        debugErr("CInLVM::addLVMResources: extended userflags found (%s)", ext[1]);
        int k = split(ext[0], tok, 32, ",=");
        tok[k] = ext[1];
        int m = k + 1;
        m += split(ext[2], tok + m, 32, ",=");
        n = m;
    } else {
        n = split(m15c, tok, 32, ",=");
    }
    if (strnicmp(tok[2], "LVM_TPE_PACKAGE", 16) == 0) {
        if (n > 5) {
            memset(buf, 0, sizeof(buf));
            snprintf(buf, 0x3ff, "%s=%s@%s#1", tok[1], tok[5], tok[3]);
            CValue *v = new CValue(buf);
            if (v != 0)
                mQueue.add(mQueue.count(), (CIOSObject *)v);
            else
                debugErr("initializeLVM error not enough memory!\n");
        } else {
            debugErr("CInLVM addLVMResources: wrong number of parameters (%ld) for LVM_TPE_PACKAGE\n", n);
        }
    }
    if (strnicmp(tok[2], "LVM_TPE_FILEDEF", 16) == 0) {
        if (n > 10) {
            memset(buf, 0, sizeof(buf));
            snprintf(buf, 0x3ff, "%s=%s#%s@%s:%s:%s", tok[10], tok[5], "**UNKNOWN**", tok[3], tok[6], tok[7]);
            CValue *v = new CValue(buf);
            if (v == 0)
                debugErr("initializeLVM error not enough memory!\n");
            else
                mPending.add(mPending.count(), (CIOSObject *)v);
        } else {
            debugErr("CInLVM addLVMResources: wrong number of parameters (%ld) for LVM_TPE_FILEDEF\n", n);
        }
    }
}

void staticInit(int init, int prio) __asm__("FUN_08056130");
void globalInit() __asm__("FUN_0805643c");
void globalExit() __asm__("FUN_08056458");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&inLVMClass, "CInLVM");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&inLVMClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}

int CInLVM::sendCommand(const char *cmd)
{
    int ret = -1;
    int fd = mFd;
    if (fd != -1) {
        if (write(fd, cmd, strlen(cmd)) == -1) {
            debugErr("CInLVM sendLVMCommand error %s %s\n", strerror(errno), cmd);
        } else {
            ret = 0;
            mf64 = ret;
            debugStd("CInLVM sendLVMCommand %s", cmd);
            if (strncmp(mdc, "DISPLAY RESOURCES\n", 19) == 0) {
                mfa0 = 2;
                lock(id());
                clearQueues();
                unlock();
            }
        }
    } else {
        debugErr("CInLVM sendLVMCommand filehandle invalid!\n");
    }
    return ret;
}

void CInLVM::notify(CIOSObject *src, int arg)
{
    char cmd[0x80];
    char *tok[32];
    memset(cmd, 0, sizeof(cmd));
    int r = sem_post(&mSem);
    if (r != 0)
        debugErr("CInLVM::onNotify() error (%s)\n", strerror(r));
    int key = arg;
    if (key == -1)
        key = src->id();
    switch (key) {
    case 0x2066f: {
        if (src->value(-1).type() != 10)
            return;
        const char *s = (const char *)src->value(-1).payload();
        strncpy(cmd, s, 127);
        cmd[127] = 0;
        break;
    }
    case 0x203b6: {
        if (src->value(-1).type() != 10)
            return;
        char *s = (char *)src->value(-1).payload();
        memset(tok, 0, sizeof(tok));
        int n = split(s, tok, 32, "=,:@# ");
        if (n == 1)
            strnicmp(tok[0], "connect", 8);
        if (n == 2 && strnicmp(tok[0], "init", 5) == 0)
            snprintf(cmd, 127, "INITIALISE STORAGE DEVICE %s\n", tok[1]);
        if (n == 4) {
            if (strnicmp(tok[0], "activate", 9) == 0)
                snprintf(cmd, 127, "ACTIVATE PACKAGE %s ON STORAGE DEVICE %s AT %s\n", tok[1], tok[3], mVersion);
            else if (strnicmp(tok[0], "deactivate", 11) == 0)
                snprintf(cmd, 127, "DEACTIVATE PACKAGE %s ON STORAGE DEVICE %s AT %s\n", tok[1], tok[3], mVersion);
            else if (strnicmp(tok[0], "remove", 7) == 0)
                snprintf(cmd, 127, "REMOVE PACKAGE %s FROM STORAGE DEVICE %s\n", tok[1], tok[3]);
            else if (strnicmp(tok[0], "quickcheck", 11) == 0) {
                snprintf(cmd, 127, "EXECUTE QUICK CHECK OF PACKAGE %s ON STORAGE DEVICE %s\n", tok[1], tok[3]);
            } else {
                debugErr("CInLVM unsupported action %s!\n", tok[0]);
                return;
            }
        }
        if (n == 5) {
            if (strnicmp(tok[0], "install", 8) == 0) {
                snprintf(cmd, 127, "INSTALL PACKAGE %s FROM STORAGE DEVICE %s TO STORAGE DEVICE %s\n", tok[1], tok[3],
                         tok[4]);
            } else {
                debugErr("CInLVM unsupported action %s!\n", tok[0]);
                return;
            }
        }
        int replace = n == 7;
        if (replace) {
            if (strnicmp(tok[0], "replace", 8) == 0) {
                snprintf(cmd, 127, "REPLACE PACKAGE %s ON STORAGE DEVICE %s WITH PACKAGE %s ON STORAGE DEVICE %s\n",
                         tok[4], tok[6], tok[1], tok[3]);
            } else {
                debugErr("CInLVM unsupported action %s!\n", tok[0]);
                return;
            }
        }
        break;
    }
    case 0x203b7: {
        if (src->value(-1).type() != 10)
            return;
        char *s = (char *)src->value(-1).payload();
        memset(tok, 0, sizeof(tok));
        if (split(s, tok, 32, "=,:@# ") != 3)
            return;
        if (strnicmp(tok[0], "mount", 6) == 0) {
            snprintf(cmd, 127, "MOUNT STORAGE DEVICE AS %s FROM %s TO %s/%s LINK READ ONLY\n", tok[1], tok[2],
                     mVariant, tok[1]);
        } else if (strnicmp(tok[0], "unmount", 8) == 0) {
            snprintf(cmd, 127, "DISMOUNT STORAGE DEVICE %s\n", tok[1]);
        } else {
            debugErr("CInLVM unsupported action %s!\n", tok[0]);
            return;
        }
        break;
    }
    default:
        return;
    }
    queueCommand(cmd);
}

static inline int pending(int read, int write)
{
    if (read > write)
        return write - read + 20;
    return write - read;
}

int CInLVM::threadRun()
{
    if (mFd == -1) {
        mFd = open(lvmPath, O_RDWR);
        if (mFd == -1) {
            _Uint64t timeout = 60;
            debugCrit("Ndr::CInLVM could not open %s, next sleep %i sec\n", lvmPath, timeout);
            timeout *= 1000000000;
            int r = TimerTimeout_r(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEM, 0, &timeout, 0);
            if (r != 0)
                r = -r;
            else
                r = SyncSemWait_r(&mSem, 0);
            if (r == 0) {
                lvmRetries++;
            } else {
                debugErr("CInLVM::sem_timedwait() error (%s)\n", strerror(r));
                lvmRetries++;
            }
        } else {
            lvmRetries = 0;
            debugStd("Ndr::CInLVM open/reopen %s\n", lvmPath);
            mFile = fdopen(mFd, "r+");
            if (initializeLVM() != 0) {
                fclose(mFile);
                mFile = 0;
                mFd = -1;
                mf64 = 1;
            }
        }
    } else {
        if (mf64 == 1) {
            lock(id());
            int n = pending(mRead, mWrite);
            if (n > 0) {
                strncpy(mdc, m55c[mRead], 127);
                memset(m55c[mRead], 0, 0x80);
                debugStd("CInLVM processCommand [%d] %s\n", pending(mRead, mWrite), mdc);
                if (++mRead > 19)
                    mRead = 0;
            }
            unlock();
            if (n > 0)
                sendCommand(mdc);
        }
        processInput();
    }
    return 1;
}

int CInLVM::checkVersion(const char *name, const char *version)
{
    int force = 0;
    int ok = 1;
    lock(id());
    CValue list(rootObject()->member(0x203b3)->value(-1));
    unlock();
    if (list.type() == 9) {
        for (unsigned i = 0; i < (unsigned)list.toInt(); i++) {
            CValue e = list.at(i);
            if (e.type() == 10) {
                char *s = (char *)e.payload();
                if (strstr(s, name) != 0) {
                    int len = strlen(s);
                    char *eq = strchr(s, '=');
                    if (eq != 0) {
                        if (eq[-1] == '[' && s[len] == ']') {
                            s[len] = 0;
                            force = 1;
                        }
                        bool neg = eq[-1] == '!';
                        long a = 0;
                        unsigned long b = 0;
                        unsigned long c = 0;
                        if (sscanf(eq + 1, "%ld.%ld.%ld", &a, &b, &c) == 3) {
                            long x = 0;
                            unsigned long y = 0;
                            unsigned long z = 0;
                            if (sscanf(version, "%ld.%ld.%ld", &x, &y, &z) == 3) {
                                ok = 0;
                                if ((x == a && y >= b && z >= c && neg == 0) || force != 0)
                                    ok = 1;
                            }
                        }
                    } else {
                        debugErr("CInLVM::checkVersion(): required list element is not a valid entry %s!\n", s);
                    }
                }
            } else {
                debugErr("CInLVM::checkVersion(): required list element is not a buffer!\n");
            }
        }
    } else {
        debugErr("CInLVM::checkVersion(): required list is not an array!\n");
    }
    return ok;
}

void CInLVM::addFiledefs()
{
    char *tok[32];
    char *ext[32];
    char buf[0x400];
    char *p[32];
    char line[0x400];
    memset(tok, 0, sizeof(tok));
    memset(ext, 0, sizeof(ext));
    int n = split(m15c, ext, 32, "\"");
    if (n > 2) {
        debugErr("CInLVM::addLVMFiledefs: extended userflags found (%s)", ext[1]);
        int k = split(ext[0], tok, 32, ",=");
        tok[k] = ext[1];
        int m = k + 1;
        n = m;
        n += split(ext[2], tok + m, 32, ",=");
    } else {
        n = split(m15c, tok, 32, ",=");
    }
    if (strnicmp(tok[1], "FILEDEF", 8) == 0) {
        if (n == 7) {
            memset(buf, 0, sizeof(buf));
            memset(p, 0, sizeof(p));
            for (int i = 0; i < mPending.count(); i++) {
                ((CValue *)mPending.objAt(i))->get(0x400, buf);
                int k = split(buf, p, 32, "=,:@# ");
                debugStd("CInLVM %s %s %s %s %s\n", p[2], p[0], p[1], p[3], mLine);
                debugStd("CInLVM %s %s %s\n", tok[6], tok[5], tok[4]);
                if (k > 5) {
                    if (strnicmp(p[2], "**UNKNOWN**", 12) == 0 && strnicmp(p[0], tok[6], 0x400) == 0 &&
                        strnicmp(p[1], tok[5], 0x400) == 0 && strnicmp(p[3], tok[4], 0x400) == 0) {
                        memset(line, 0, sizeof(line));
                        snprintf(line, 0x400, "%s=%s#%s@%s:%s:%s", p[0], p[1], mLine, p[3], p[4], p[5]);
                        ((CValue *)mPending.objAt(i))->setBytes(line, strlen(line));
                    }
                } else {
                    debugErr("CInLVM addLVMFiledefs: wrong number of filetokens (%ld)\n", k);
                }
            }
            if (mIdle == 1) {
                mIdle = checkVersion(tok[6], tok[5]);
                if (mIdle == 0) {
                    char *h = strchr((char *)((CValue *)mQueue.objAt(mState - 1))->payload(), '#');
                    if (h != 0)
                        h[1] = '0';
                }
            }
        } else {
            debugErr("CInLVM addLVMFiledefs: wrong number of parameters (%ld)\n", n);
        }
    } else {
        memset(buf, 0, sizeof(buf));
        if (n > 2)
            snprintf(buf, 0x3ff, "%s:%s=%s", (const char *)((CValue *)mQueue.objAt(mState - 1))->payload(), tok[1],
                     tok[2]);
        else
            snprintf(buf, 0x3ff, "%s:%s=", (const char *)((CValue *)mQueue.objAt(mState - 1))->payload(), tok[1]);
        for (int i = 3; i < n; i++) {
            strncat(buf, ",", 1);
            strncat(buf, tok[i], 0x400);
        }
        *(CValue *)mQueue.objAt(mState - 1) = buf;
    }
}

int CInLVM::initializeLVM()
{
    int ret = -1;
    lock(id());
    CValue list(rootObject()->member(0x203bb)->value(-1));
    char user[0x40];
    memset(user, 0, sizeof(user));
    rootObject()->member(0x2064d)->value(-1).get(0x40, user);
    unlock();
    if (list.type() == 9) {
        char *tok[32];
        memset(tok, 0, sizeof(tok));
        for (unsigned i = 0; i < (unsigned)list.toInt(); i++) {
            m18b0 = 1;
            CValue e = list.at(i);
            if (e.type() == 10) {
                char *s = (char *)e.payload();
                if (split(s, tok, 32, "=,:@# ") == 2) {
                    snprintf(mdc, 0x7f, "MOUNT STORAGE DEVICE AS %s FROM %s TO %s/%s %s\n", tok[0], tok[1], mVariant, tok[0],
                             user);
                    if (sendCommand(mdc) == 0)
                        ret = 0;
                } else {
                    debugErr("initializeLVM wrong format %s\n", s);
                    ret = 0;
                    break;
                }
            } else {
                debugErr("initializeLVM is not a buffer\n");
                ret = 0;
                break;
            }
            debugStd("initializeLVM %s@%s\n", tok[0], tok[1]);
            while (mf64 != 1)
                processInput();
        }
    } else {
        debugErr("initializeLVM is not an array\n");
    }
    m18b0 = 0;
    return ret;
}
