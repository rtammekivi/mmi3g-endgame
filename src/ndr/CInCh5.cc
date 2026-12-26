/* asmtree-syms: _ZTV6CInCh5=0x0808ffc4 _ZN6CInCh5C1EiPKcS1_ii=0x08060b6c _ZN6CInCh5D1Ev=0x08060c64 _ZN6CInCh5D0Ev=0x08060cec _ZN6CSeActC2EiPKcS1_S1_=0x080880e0 _ZN6CSeActC1EiPKcS1_S1_=0x08088114 _ZN6CSeActD2Ev=0x08088148 _ZN6CSeActD1Ev=0x08088168 _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c _ZN6CValueC1Ev=0x08048910 _ZN6CValueD1Ev=0x08046a20 _ZN6CValueC1Ei=0x080484b4 */
#define CVALUE_IMPL
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "CComponent.h"
#include "CContainer.h"
#include "CGpsLog.h"
#include "CThread.h"
#include "CTrace.h"

class CInCh5 : public CSeAct, public CThreadOwner {
public:
    CInCh5(int id, const char *name, const char *b, int prio, int policy);
    virtual ~CInCh5();
    virtual int isA(const void *type) __asm__("FUN_08060e14");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08060f3c");
    virtual const char *className() __asm__("FUN_08060b24");
    virtual int reconstruct(const CValue &v) __asm__("FUN_08060ee4");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08060e3c");
    virtual int threadInit() __asm__("FUN_08060d7c");
    virtual int threadRun() __asm__("FUN_080610b0");
    virtual void threadExit(int timeout) __asm__("FUN_08060f00");
    virtual CThread *thread() __asm__("FUN_08060b58");

    int fileSimu(const char *buf, int n, int len) __asm__("FUN_08060f70");

    CThread mThread;
    int mFd;
    unsigned char mBuf[0x120];
    int mPollMs;
    char m1e0[0x60];
    CValue m240;
    CSeAct mPos;
    char mPath[0x400];
    int mIsFile;
};

extern CClassInfo inCh5Class __asm__("d_0809b510");
extern int inCh5Type __asm__("d_0809b514");
extern CClassInfo inputCastClass __asm__("d_0809abac");
extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
extern char ch5Arg[] __asm__("d_080994d4") __attribute__((weak));
extern const char *ch5DefaultPath __asm__("d_080997b4");
CContainer *rootObject() __asm__("FUN_08048abc");
extern unsigned char ch5OpenRetries __asm__("d_080997ba");
extern char ch5SimGuard __asm__("d_0809b518");
extern unsigned ch5SimLast __asm__("d_0809b520");
extern unsigned short ch5SimPrev __asm__("d_080997b8");
void sleepMs(int ms) __asm__("FUN_080822f8");
void checkTimeDbg(int start, int max, const char *name) __asm__("FUN_08043840");

const char *CInCh5::className()
{
    const char *n = inCh5Class.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CThread *CInCh5::thread()
{
    return &mThread;
}

CInCh5::CInCh5(int id, const char *name, const char *b, int prio, int policy)
    : CSeAct(id, name, b, ""), mThread(prio, policy), mFd(-1), mPollMs(100), mPos(0x7c000102, "", "", ""),
      mIsFile(0)
{
    memset(mBuf, 0, sizeof mBuf);
    mPath[0] = 0;
    rootObject()->addMember(&mPos, 0);
    mPos.addListener(this, -1);
}

CInCh5::~CInCh5()
{
    close(mFd);
}

int CInCh5::threadInit()
{
    debugStd("Ndr::CInCh5::startThread()\n");
    if (ch5Arg != 0 && ch5Arg[0] != 0) {
        strncpy(mPath, ch5Arg, sizeof mPath - 1);
        mPath[sizeof mPath - 1] = 0;
    }
    if (mPath[0] == 0) {
        strncpy(mPath, ch5DefaultPath, sizeof mPath - 1);
        mPath[sizeof mPath - 1] = 0;
    }
    return mThread.start((IRunnable *)(CThreadOwner *)this);
}

int CInCh5::isA(const void *type)
{
    if (type == &inCh5Type)
        return 1;
    return CSeAct::isA(type);
}

void CInCh5::notify(CIOSObject *src, int arg)
{
    if (arg == -1)
        arg = src->id();
    if (arg == 0x7c000102) {
        int on = src->value(-1).intValue();
        mPos.update(CValue(on), -1);
        if (on) {
            close(mFd);
            mFd = -1;
        }
    }
}

int CInCh5::reconstruct(const CValue &v)
{
    return 1;
}

void CInCh5::threadExit(int timeout)
{
    close(mFd);
    mFd = -1;
    mThread.stop(timeout);
}

CIOSObject *CInCh5::cast(const CClassInfo *info)
{
    if (info == &inputCastClass)
        return this;
    if (__builtin_expect(info == &threadOwnerClass, 1))
        return (CIOSObject *)(CThreadOwner *)this;
    return CSeAct::cast(info);
}

int CInCh5::threadRun()
{
    if (mPos.mValue.intValue() != 0) {
        sleepMs(mPollMs);
        return 1;
    }
    if (mFd <= 0) {
        mFd = open(mPath, O_RDONLY);
        if (mFd < 0) {
            debugCrit("Ndr::CInCh5 could not open %s, next sleep %i sec\n", mPath, ch5OpenRetries + 1);
            sleepMs(ch5OpenRetries * 1000 + 1000);
            ch5OpenRetries++;
            return 1;
        }
        ch5OpenRetries = 0;
        debugInfo("Ndr::CInCh5 open/reopen %s\n", mPath);
        struct stat st;
        if (fstat(mFd, &st) == 0 && S_ISREG(st.st_mode))
            mIsFile = 1;
        return 1;
    }
    int t = getTimeMs();
    int n = read(mFd, mBuf, sizeof mBuf);
    checkTimeDbg(t, 170, "Ndr::CInCh5 read");
    if (n <= 6) {
        debugCrit("Ndr::CInCh5 read failed\n");
        close(mFd);
        mFd = -1;
        sleepMs(100);
        return 1;
    }
    int len = (mBuf[3] << 8) + mBuf[2] + 6;
    if (len > (int)sizeof mBuf) {
        debugErr("Ndr::CInCh5 length oversize! %ld/%d\n", len, sizeof mBuf);
        return 1;
    }
    if (mIsFile == 1)
        fileSimu((const char *)mBuf, n, len);
    int now = getTimeMs();
    CGpsLog::instance()->write(0, mBuf[0], now, mBuf, len);
    m240.setBytes(mBuf, len);
    lock(id());
    update(m240, -1);
    notifyListeners();
    unlock();
    return 1;
}

void staticInit(int init, int prio) __asm__("FUN_080612e0");
void globalInit() __asm__("FUN_0806135c");
void globalExit() __asm__("FUN_08061378");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        inCh5Type = newType();
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&inCh5Class, "CInCh5");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&inCh5Class);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}

int CInCh5::fileSimu(const char *buf, int n, int len)
{
    if (!ch5SimGuard) {
        ch5SimLast = getTimeMs();
        ch5SimGuard = 1;
    }
    unsigned now = getTimeMs();
    int rem = n % 2;
    lseek(mFd, len - (n - rem), SEEK_CUR);
    unsigned short cur = *(const unsigned short *)(buf + len - rem - 2);
    unsigned short diff;
    if (ch5SimPrev <= cur)
        diff = cur - ch5SimPrev;
    else
        diff = (unsigned short)(0x10000 + cur - ch5SimPrev);
    if (diff > 1000) {
        debugCrit("CInCh5::ch5FileSimu (1000 < diffIOCTime) -> %i\n", diff);
        diff = 0;
    }
    ch5SimLast += diff;
    int delay = ch5SimLast - now;
    if (delay < 0) {
        debugInfo("CInCh5::ch5FileSimu ch5Delay is shorter than expected! = %i\n", delay);
        delay = 0;
    }
    if (delay > 1100) {
        debugCrit("Error: CInCh5::ch5FileSimu mCh5SimDelay = %i, set to 1100\n", delay);
        delay = 1100;
    }
    sleepMs(delay);
    ch5SimPrev = cur;
    return 1;
}
