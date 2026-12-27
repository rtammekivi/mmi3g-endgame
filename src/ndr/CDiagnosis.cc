/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x08067a2c _ZN5TListIP10CIOSObjectED0Ev=0x08067b94 _ZN5TListIP10CIOSObjectE3addEiS1_=0x080684f0 _ZN5TListIP10CIOSObjectE9removeObjES1_=0x08068580 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x080685de _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x08068610 _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x0806865e _ZN5TListIP10CIOSObjectE7findKeyEi=0x0806869a _ZN5TListIP10CIOSObjectE7findObjES1_=0x080686d0 _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x0806870a _ZN5TListIP10CIOSObjectE5objAtEi=0x0806874a _ZN5TListIP10CIOSObjectE5keyAtEi=0x08068778 _ZN5TListIP10CIOSObjectE5countEv=0x080687a4 _ZN5TListIP10CIOSObjectE5clearEv=0x080679ec _ZN5TListIP10CIOSObjectE4findEiS1_=0x080687b4 _ZN5TListIP10CIOSObjectE8removeAtEi=0x080687f8 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x08068874 _ZN5TListIP10CIOSObjectE4initERKiS4_=0x08067c38 _ZN5TListIP10CIOSObjectE4growERKi=0x08067bc0 _ZN5TListIP10CIOSObjectE9freeIndexEv=0x080684d8 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x08067c58 _ZTV5TListIP10CIOSObjectE=0x08091664 */
/* asmtree-syms: _ZTV10CDiagnosis=0x080915d8 _ZN10CDiagnosisD1Ev=0x08067af4 _ZN10CDiagnosisD0Ev=0x08067a4c _ZN6CSeActD2Ev=0x08088148 _ZN6CSeActC2EiPKcS1_S1_=0x080880e0 _ZN10CDiagnosisC1EiPKc=0x08067c7c _ZN10CDiagStateC1EiPKcS1_S1_=0x08088ce8 _ZN14CGyroDiagBD315C1EiPKciii=0x08068904 _ZN13CGpsDiagBD320C1EiPKci=0x08068d34 _ZN10CDiagStateD1Ev=0x08088d40 _ZN6CValueD1Ev=0x08046a20 _ZN6CValueC1Eb=0x080486b4 _ZN6CValueC1Ea=0x080486b4 _ZN6CValueC1Eh=0x08048634 _ZN6CValueC1Ei=0x080484b4 _ZN9CDiagNullC1Ei=0x08067410 _ZN6CValueC1Ev=0x08048910 */
#define CVALUE_IMPL
#include "CComponent.h"
#include "CContainer.h"
#include "CInGps.h"
#include "CTrace.h"
#include "TList.h"

void *operator new(unsigned n) throw();

class CDiagState : public CComponent {
public:
    CDiagState(int id, const char *name, const char *b, const char *c);
    virtual ~CDiagState();
    virtual int update(const CValue &v, int id) __asm__("FUN_08089270");
    virtual void onTimer(int *t) __asm__("FUN_08089110");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08089050");
    virtual int level() __asm__("FUN_08088dc0");
    virtual void setLevel(unsigned level) __asm__("FUN_08088dd2");
    virtual void setValues(const CValue &ok, const CValue &fail) __asm__("FUN_08088dec");

    CValue mOk;
    CValue mFail;
    int mState[5];
};

class CDiagnosis : public CSeAct {
public:
    CDiagnosis(int id, const char *name);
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

class CGyroDiagBD315 : public CSeAct {
public:
    CGyroDiagBD315(int id, const char *name, int speed, int heading, int drift);
    int init() __asm__("FUN_080689b4");

    int mState[7];
};

class CGpsDiagBD320 : public CSeAct {
public:
    CGpsDiagBD320(int id, const char *name, int limit);
    int init() __asm__("FUN_08068e1c");

    int mState[3];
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

extern CDiagNull diagNull __asm__("d_0809bd20");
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

CDiagnosis::CDiagnosis(int id, const char *name)
    : CSeAct(id, name, "", ""), mList((CIOSObject *)&diagNull, 20, 10),
      mRiz(0xbd314, "No Riz data during the last n seconds", "", ""),
      mGyro(0xbd316, "No Gyro data during the last n seconds", "", ""),
      mReverse(0xbd321, "No ReverseGear data during the last n seconds", "", ""),
      mCh5Timer(-1), mCh5Ms(0), mGpsTimer(-1), mGpsMs(0), mRizCount(0), mRizLast(0), mGyroCount(0), mGyroLast(0),
      mReverseCount(0), mReverseLast(0)
{
    CContainer *root = rootObject();
    root->addMember(&mRiz, 0);
    mRiz.setLevel(4);
    mRiz.setValues(CValue((signed char)1), CValue((signed char)1));
    root->addMember(&mGyro, 0);
    mGyro.setLevel(4);
    mGyro.setValues(CValue((signed char)1), CValue((signed char)1));
    root->addMember(&mReverse, 0);
    mReverse.setLevel(4);
    mReverse.setValues(CValue((signed char)1), CValue((signed char)1));
    CDiagState *antennaShort = new CDiagState(0xbd302, "GPS_ANTENNA_SHORT", "", "");
    root->addMember(antennaShort, 0);
    antennaShort->setLevel(4);
    antennaShort->setValues(CValue((unsigned char)3), CValue((unsigned char)3));
    root->member(0x200af)->addListener(antennaShort, -1);
    CDiagState *antennaSupply = new CDiagState(0xbd313, "GPS: ANTENNA_SHORTCUT_TO_SUPPLY", "", "");
    root->addMember(antennaSupply, 0);
    antennaSupply->setLevel(4);
    antennaSupply->setValues(CValue((unsigned char)3), CValue((unsigned char)3));
    CDiagState *antennaOpen = new CDiagState(0xbd303, "GPS_ANTENNA_OPEN", "", "");
    root->addMember(antennaOpen, 0);
    antennaOpen->setLevel(4);
    antennaOpen->setValues(CValue((unsigned char)2), CValue((unsigned char)2));
    root->member(0x200af)->addListener(antennaOpen, -1);
    CDiagState *fix = new CDiagState(0xbd304, "GPS 3D-Fix Monitor", "", "");
    root->addMember(fix, 0);
    fix->setLevel(4);
    fix->setValues(CValue((signed char)3), CValue((signed char)3));
    root->member(0x200ae)->addListener(fix, -1);
    CDiagState *noReceiver = new CDiagState(0xbd310, "GPS: NO_RECEIVER_DETECTED", "", "");
    root->addMember(noReceiver, 0);
    noReceiver->setLevel(2);
    noReceiver->setValues(CValue((signed char)1), CValue((signed char)1));
    CDiagState *firmware = new CDiagState(0xbd311, "GPS: INCORRECT_FIRMWARE", "", "");
    root->addMember(firmware, 0);
    firmware->setLevel(2);
    firmware->setValues(CValue((signed char)1), CValue((signed char)1));
    CDiagState *communication = new CDiagState(0xbd312, "GPS: RECEIVER_COMMUNICATION_ERROR", "", "");
    root->addMember(communication, 0);
    communication->setLevel(2);
    communication->setValues(CValue((signed char)1), CValue((signed char)1));
    CDiagState *riz = new CDiagState(0xbd322, "RIZ: implausible data", "", "");
    root->addMember(riz, 0);
    riz->setLevel(2);
    riz->setValues(CValue((signed char)1), CValue((signed char)1));
    CDiagState *speed = new CDiagState(0xbd306, "SPEED_DIFFERENCE", "", "");
    root->addMember(speed, 0);
    speed->setLevel(2);
    speed->setValues(CValue(1), CValue(1));
    CDiagState *flash = new CDiagState(0xbd317, "FLASH_ERROR", "", "");
    root->addMember(flash, 0);
    flash->setLevel(2);
    flash->setValues(CValue((signed char)1), CValue((signed char)1));
    CDiagState *scout = new CDiagState(0xbd323, "SCOUT_ERROR", "", "");
    root->addMember(scout, 0);
    scout->setLevel(2);
    scout->setValues(CValue((signed char)1), CValue((signed char)1));
    CGyroDiagBD315 *gyro = new CGyroDiagBD315(0xbd315, "GYRO: CONSTANT_VALUE_DURING_MOVEMENT", 10, 60, 100);
    root->addMember(gyro, 0);
    gyro->init();
    CGpsDiagBD320 *gps = new CGpsDiagBD320(0xbd320, "GPS: NO_RECEPTION_FOR_A_LONG_DISTANCE", 40);
    root->addMember(gps, 0);
    gps->init();
}

CDiagnosis::~CDiagnosis()
{
    CContainer *root = rootObject();
    root->removeMember(&mRiz, 0);
    root->removeMember(&mGyro, 0);
    root->removeMember(&mReverse, 0);
}


template class TList<CIOSObject *>;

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
