/* asmtree-syms: _ZTV13CStorageQueue=0x0808de28 _ZN13CStorageQueueC1EiPKcS1_ii=0x08056828 _ZN13CStorageQueueD1Ev=0x08056720 _ZN13CStorageQueueD0Ev=0x08056684 _ZTV8CStorage=0x0808df64 _ZN8CStorageD1Ev=0x08056a14 _ZN8CStorageD0Ev=0x08056a34 _ZN8CStorageC1EiPKcS1_S1_=0x08056978 */
/* asmtree-syms: _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c _ZN10CSemaphoreC1Ev=0x08081b94 _ZN10CSemaphoreD1Ev=0x08081bf0 _ZN6CMutexC1EPKc=0x08081f10 _ZN6CMutexD1Ev=0x08081ffc */
/* asmtree-syms: _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x0804643c _ZN5TListIP10CIOSObjectED1Ev=0x08046194 _ZN5TListIP10CIOSObjectE3addEiS1_=0x08046334 _ZN5TListIP10CIOSObjectE5countEv=0x08045b0c _ZN5TListIP10CIOSObjectE5objAtEi=0x08045b1c _ZN5TListIP10CIOSObjectE9removeObjES1_=0x080465fc */
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/stat.h>
#include "CContainer.h"
#include "CThread.h"
#include "CSemaphore.h"
#include "CTrace.h"

extern template class TList<CIOSObject *>;

class CStorageQueue : public CContainer, public CThreadOwner {
public:
    CStorageQueue(int id, const char *name, const char *b, int prio, int policy);
    virtual ~CStorageQueue();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_080564c4");
    virtual const char *className() __asm__("FUN_08056474");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_080567a4");
    virtual int threadInit() __asm__("FUN_0805650c");
    virtual int threadRun() __asm__("FUN_0805653c");
    virtual void threadExit(int timeout) __asm__("FUN_08056618");
    virtual CThread *thread() __asm__("FUN_080564ac");

    CThread mThread;
    TList<CIOSObject *> mQueue;
    CSemaphore mSem;
    int mStopped;
    CMutex mMutex;
};

class CStorage : public CContainer {
public:
    CStorage(int id, const char *name, const char *b, const char *dir);
    virtual ~CStorage();
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08056a60");
    virtual int load(CIOSObject *obj) __asm__("FUN_08056f64");
    virtual int store(CIOSObject *obj) __asm__("FUN_08056fe4");
    virtual int loadAll() __asm__("FUN_0805703c");
    virtual int loadPersistentValues() __asm__("FUN_08056cf4");

    const char *pathName(int id) __asm__("FUN_08056e50");

    const char *mParts[10];
    char mDir[1024];
    int mDirMade;
    int mDisabled;
};

int storeValue(const char *name, CValue &v) __asm__("FUN_08056abc");
CContainer *rootObject() __asm__("FUN_08048abc");
extern char storagePath[1024] __asm__("d_0809afa8");
int loadValue(const char *name, CValue &v) __asm__("FUN_08056bb0");

extern CClassInfo storageQueueClass __asm__("d_0809afa4");
extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
extern CIOSErrorObject errorObject __asm__("d_0809ac10");

const char *CStorageQueue::className()
{
    const char *n = storageQueueClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CThread *CStorageQueue::thread()
{
    return &mThread;
}

CIOSObject *CStorageQueue::cast(const CClassInfo *info)
{
    if (info == &storageQueueClass)
        return this;
    if (__builtin_expect(info == &threadOwnerClass, 1))
        return (CIOSObject *)(CThreadOwner *)this;
    return CContainer::cast(info);
}

int CStorageQueue::threadInit()
{
    return mThread.start((IRunnable *)(CThreadOwner *)this);
}

int CStorageQueue::threadRun()
{
    if (mSem.wait(id()) != 0)
        return 1;
    while (mQueue.count() > 0) {
        mMutex.lock(-1);
        CIOSObject *o = mQueue.objAt(0);
        mQueue.removeObj(o);
        mMutex.unlock();
        lock(id());
        changed();
        notifyListeners(o, -1);
        unlock();
    }
    return 1;
}

void CStorageQueue::threadExit(int timeout)
{
    if (mStopped != 0)
        return;
    mSem.post();
    mStopped = 1;
    mThread.stop(timeout);
}

CStorageQueue::~CStorageQueue()
{
}

void CStorageQueue::notify(CIOSObject *src, int arg)
{
    mMutex.lock(-1);
    mQueue.add(src->id(), src);
    mMutex.unlock();
    debugInfo("CStorageQueue::onNotify() id=%x\n", src->id());
    mSem.post();
}

CStorageQueue::CStorageQueue(int id, const char *name, const char *b, int prio, int policy)
    : CContainer(id, name, b), mThread(prio, policy), mQueue(&errorObject, 10, 5), mStopped(0),
      mMutex(name)
{
}

CStorage::~CStorage()
{
}

void CStorage::notify(CIOSObject *src, int arg)
{
    unlock();
    store(src);
    changed();
    lock(id());
    notifyListeners(src, -1);
}

int CStorage::load(CIOSObject *obj)
{
    int r = 0;
    const char *name = pathName(obj->id());
    if (name != 0) {
        CValue &v = value(-1);
        r = loadValue(name, v);
        if (r == 1)
            r = obj->set(v);
    }
    return r;
}

int CStorage::store(CIOSObject *obj)
{
    int r = 0;
    const char *name = pathName(obj->id());
    if (name != 0)
        r = storeValue(name, obj->get());
    return r;
}

int CStorage::loadAll()
{
    if (mDisabled != 0)
        return 0;
    return loadPersistentValues();
}

int storeValue(const char *name, CValue &v)
{
    CTrace::instance();
    CTrace::point(0x578, 4);
    CTrace::log(5, "CStorage::storeValue: replace old file: %s", name);
    int fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fd == -1) {
        debugErr("Ndr::CStorage::storeValue: Could not open: %s, %s\n", name, strerror(errno));
        return 0;
    }
    int total = v.totalSize();
    int n = write(fd, v.header(), v.totalSize());
    if (total != n)
        debugErr("Ndr::CStorage::storeValue: Could not write: %s, %s\n", name, strerror(errno));
    close(fd);
    return 1;
}

int loadValue(const char *name, CValue &v)
{
    int fd = open(name, O_RDONLY);
    if (fd == -1) {
        CTrace::instance();
        CTrace::point(0x578, 4);
        CTrace::log(5, "CStorage::loadValue: Could not open: %s, %s", name, strerror(errno));
        debugErr("Ndr::CStorage::loadValue: Could not open: %s, %s\n", name, strerror(errno));
        return 0;
    }
    int ok = 0;
    struct stat st;
    if (fstat(fd, &st) != -1 && st.st_size > 0) {
        char *buf = (char *)calloc(st.st_size, 1);
        if (buf == 0) {
            CTrace::instance();
            CTrace::point(0x578, 5);
            CTrace::log(1, "CStorage::loadValue: calloc failed! Need %d bytes.\n", st.st_size);
            debugErr("Ndr::CStorage::loadValue: Buffer calloc failed: %s\n", strerror(errno));
        } else {
            if (read(fd, buf, st.st_size) > 0) {
                v.setRaw(st.st_size, buf);
                ok = 1;
            }
            free(buf);
        }
    }
    close(fd);
    return ok;
}

CStorage::CStorage(int id, const char *name, const char *b, const char *dir)
    : CContainer(id, name, b)
{
    mDirMade = 0;
    mDisabled = 0;
    memset(mParts, 0, sizeof(mParts));
    mDir[0] = 0;
    if (dir != 0) {
        strncpy(mDir, dir, sizeof(mDir) - 1);
        mDir[sizeof(mDir) - 1] = 0;
    }
    mParts[0] = mDir;
    mParts[1] = "/";
    mParts[2] = "CVALUE";
    mParts[3] = "%08lx";
    mParts[4] = ".CVA";
}

int CStorage::loadPersistentValues()
{
    int ret = 1;
    DIR *d = opendir(mDir);
    if (d == 0) {
        debugErr("Ndr::CStorage::loadPersistentValues: Could not open root dir\n");
        return 0;
    }
    int loaded = 0;
    int failed = 0;
    int id = 0;
    struct dirent *e;
    for (;;) {
        e = readdir(d);
        if (e == 0)
            break;
        if (strlen(e->d_name) != 18)
            continue;
        if (strncmp(e->d_name, "CVALUE", strlen("CVALUE")) != 0)
            continue;
        if (strncmp(e->d_name + strlen("CVALUE") + 8, ".CVA", strlen(".CVA")) != 0)
            continue;
        id = 0;
        sscanf(e->d_name + 6, "%08lx", &id);
        CIOSObject *o = rootObject()->member(id);
        if (load(o))
            loaded++;
        else {
            failed++;
            ret = 0;
        }
    }
    closedir(d);
    debugInfo("CStorage::loadPersistentValues(): %d files loaded\n", loaded);
    if (failed > 0)
        debugErr("CStorage::loadPersistentValues(): loading of %d files failed!\n", failed);
    mDisabled = 1;
    return ret;
}

const char *CStorage::pathName(int id)
{
    char buf[1024];
    if (mDirMade == 0) {
        int n = strlen(mParts[0]) + strlen(mParts[1]) + strlen(mParts[2]) + strlen(mParts[3]) + strlen(mParts[4]);
        if (n > 1024) {
            debugErr("Ndr::CStorage::generatePathName: path length exceeds system path size.\n");
            return "$!@#";
        }
        mDirMade = 1;
        mkdir(mParts[0], 0777);
    }
    storagePath[0] = 0;
    for (int i = 0; mParts[i] != 0; i++) {
        if (mParts[i][0] != '%') {
            strncat(storagePath, mParts[i], 1024);
        } else {
            sprintf(buf, mParts[i], id);
            strncat(storagePath, buf, 1024);
        }
    }
    return storagePath;
}

void staticInit(int init, int prio) __asm__("FUN_080568d8");
void globalInit() __asm__("FUN_08056940");
void globalExit() __asm__("FUN_0805695c");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&storageQueueClass, "CStorageQueue");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&storageQueueClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
