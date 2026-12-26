/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x08067a2c _ZN5TListIP10CIOSObjectED0Ev=0x08067b94 _ZN5TListIP10CIOSObjectE3addEiS1_=0x080684f0 _ZN5TListIP10CIOSObjectE9removeObjES1_=0x08068580 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x080685de _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x08068610 _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x0806865e _ZN5TListIP10CIOSObjectE7findKeyEi=0x0806869a _ZN5TListIP10CIOSObjectE7findObjES1_=0x080686d0 _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x0806870a _ZN5TListIP10CIOSObjectE5objAtEi=0x0806874a _ZN5TListIP10CIOSObjectE5keyAtEi=0x08068778 _ZN5TListIP10CIOSObjectE5countEv=0x080687a4 _ZN5TListIP10CIOSObjectE5clearEv=0x080679ec _ZN5TListIP10CIOSObjectE4findEiS1_=0x080687b4 _ZN5TListIP10CIOSObjectE8removeAtEi=0x080687f8 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x08068874 _ZN5TListIP10CIOSObjectE4initERKiS4_=0x08067c38 _ZN5TListIP10CIOSObjectE4growERKi=0x08067bc0 _ZN5TListIP10CIOSObjectE9freeIndexEv=0x080684d8 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x08067c58 _ZTV5TListIP10CIOSObjectE=0x08091664 */
/* asmtree-syms: _ZTV10CDiagnosis=0x080915d8 _ZN10CDiagnosisD1Ev=0x08067af4 _ZN10CDiagnosisD0Ev=0x08067a4c _ZN6CSeActD2Ev=0x08088148 _ZN10CDiagStateD1Ev=0x08088d40 _ZN6CValueD1Ev=0x08046a20 _ZN6CValueC1Eb=0x080486b4 _ZN6CValueC1Ei=0x080484b4 _ZN9CDiagNullC1Ei=0x08067410 _ZN6CValueC1Ev=0x08048910 */
#include "CComponent.h"
#include "CContainer.h"
#include "CInGps.h"
#include "CTrace.h"
#include "TList.h"

class CDiagState : public CComponent {
public:
    CDiagState(int id, const char *name, const char *b, const char *c);
    virtual ~CDiagState();
    virtual int update(const CValue &v, int id) __asm__("FUN_08089270");
    void setLevel(unsigned level) __asm__("FUN_08088dd2");
    void setValues(const CValue &ok, const CValue &fail) __asm__("FUN_08088dec");

    CValue mOk;
    CValue mFail;
    int mState[5];
};

class CDiagnosis : public CSeAct {
public:
    CDiagnosis(int id, const char *name, const char *b, const char *c);
    virtual ~CDiagnosis();
    virtual void onTimer(int *handle) __asm__("FUN_08067740");
    virtual int isA(const void *type) __asm__("FUN_08067478");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0806752c");
    virtual const char *className() __asm__("FUN_08067428");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_080674a0");
    virtual void setCh5Timeout(int ms) __asm__("FUN_08067450");
    virtual void setGpsTimeout(int ms) __asm__("FUN_08067464");

    int startTimer(int *handle, int ms) __asm__("FUN_08067554");
    int init() __asm__("FUN_08067594");

    TList<CIOSObject *> mList;
    CDiagState mRiz;
    CDiagState mGyro;
    CDiagState mReverse;
    int mCh5Timer;
    int mCh5Ms;
    int mGpsTimer;
    int mGpsMs;
    int mRizCount;
    int mRizLast;
    int mGyroCount;
    int mGyroLast;
    int mReverseCount;
    int mReverseLast;
};

class CTimerService {
public:
    static CTimerService *instance() __asm__("FUN_08048b28");
    int start(int *handle, int ms, CIOSObject *owner) __asm__("FUN_08043be0");
};

class CDiagNull {
public:
    CDiagNull(int id);
    int mId;
    int mArg;
    CValue mValue;
};

CDiagNull::CDiagNull(int id) : mId(id)
{
}

extern CClassInfo diagnosisClass __asm__("d_0809bd38");
extern CClassInfo inputCastClass __asm__("d_0809abac");
extern int diagnosisType __asm__("d_0809bd3c");
CContainer *rootObject() __asm__("FUN_08048abc");

const char *CDiagnosis::className()
{
    const char *n = diagnosisClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

void CDiagnosis::setCh5Timeout(int ms)
{
    mCh5Ms = ms;
}

void CDiagnosis::setGpsTimeout(int ms)
{
    mGpsMs = ms;
}

int CDiagnosis::isA(const void *type)
{
    if (type == &diagnosisType)
        return 1;
    return CSeAct::isA(type);
}

void CDiagnosis::notify(CIOSObject *src, int arg)
{
    if (arg == -1)
        arg = src->id();
    switch (arg) {
    case 0x10c0002:
        mRizCount++;
        break;
    case 0x10c0004:
        mGyroCount++;
        break;
    case 0x10c0003:
        mReverseCount++;
        break;
    }
}

CIOSObject *CDiagnosis::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &inputCastClass, 1))
        return this;
    return CSeAct::cast(info);
}

int CDiagnosis::startTimer(int *handle, int ms)
{
    *handle = CTimerService::instance()->start(handle, ms, this);
    return *handle != -1;
}

int CDiagnosis::init()
{
    CContainer *root = rootObject();
    mRiz.setLevel(4);
    mRiz.setValues(CValue(true), CValue(true));
    mGyro.setLevel(4);
    mGyro.setValues(CValue(true), CValue(true));
    mReverse.setLevel(4);
    mReverse.setValues(CValue(true), CValue(true));
    root->member(0x10c0002)->addListener(this, -1);
    root->member(0x10c0004)->addListener(this, -1);
    root->member(0x10c0003)->addListener(this, -1);
    if (mCh5Ms != 0)
        startTimer(&mCh5Timer, mCh5Ms);
    else
        debugErr("CDiagnosis::init() could not start Ch5 diagnosis, because of invalid timer value\n");
    if (mCh5Ms != 0)
        startTimer(&mGpsTimer, mGpsMs);
    else
        debugErr("CDiagnosis::init() could not start Gps diagnosis, because of invalid timer value\n");
    return -1;
}

void CDiagnosis::onTimer(int *handle)
{
    if (*handle == mCh5Timer) {
        startTimer(&mCh5Timer, mCh5Ms);
        if (mRizCount == mRizLast) {
            mRiz.update(CValue(1), -1);
        } else {
            mRizLast = mRizCount;
            mRiz.update(CValue(0), -1);
        }
        if (mGyroCount == mGyroLast) {
            mGyro.update(CValue(1), -1);
        } else {
            mGyroLast = mGyroCount;
            mGyro.update(CValue(0), -1);
        }
        if (mReverseCount == mReverseLast) {
            mReverse.update(CValue(1), -1);
        } else {
            mReverseLast = mReverseCount;
            mReverse.update(CValue(0), -1);
        }
    } else if (*handle == mGpsTimer) {
        startTimer(&mGpsTimer, mGpsMs);
        CInGps *gps = (CInGps *)rootObject()->member(0x7c000001);
        int st = gps->getDrvState(gps->mFd);
        if (st == 0)
            return;
        switch (st) {
        case 1:
            rootObject()->member(0xbd312)->update(CValue(1), -1);
            break;
        case 2:
            rootObject()->member(0xbd310)->update(CValue(1), -1);
            break;
        case 3:
            rootObject()->member(0xbd311)->update(CValue(1), -1);
            break;
        default:
            rootObject()->member(0xbd312)->update(CValue(0), -1);
            rootObject()->member(0xbd310)->update(CValue(0), -1);
            rootObject()->member(0xbd311)->update(CValue(0), -1);
            break;
        }
    }
}

CDiagnosis::~CDiagnosis()
{
    CContainer *root = rootObject();
    root->removeMember(&mRiz, 0);
    root->removeMember(&mGyro, 0);
    root->removeMember(&mReverse, 0);
}


template <> int TList<CIOSObject *>::removeObj(CIOSObject *obj);
template class TList<CIOSObject *>;

extern CDiagNull diagNull __asm__("d_0809bd20");
void diagNullInit(CDiagNull *n, int id) __asm__("FUN_08067410");

void staticInit(int init, int prio) __asm__("FUN_08068428");
void globalInit() __asm__("FUN_080688a4");
void globalExit() __asm__("FUN_080688c0");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        diagnosisType = newType();
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&diagnosisClass, "CDiagnosis");
    if (int c = (prio == 0xffff) & (init == 1))
        diagNullInit(&diagNull, -1);
    if (int c = (prio == 0xffff) & (init == 0))
        diagNull.~CDiagNull();
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&diagnosisClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
