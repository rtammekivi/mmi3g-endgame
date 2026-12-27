/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -funswitch-loops */
/* asmtree-syms: _ZTV9COperator=0x08097af8 _ZN9COperatorC1EiPKcS1_S1_=0x08088c74 _ZN9COperatorD1Ev=0x08088abc _ZN9COperatorD0Ev=0x08088a74 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x0804643c _ZN5TListIP10CIOSObjectED1Ev=0x08046194 _ZN5TListIP10CIOSObjectE3addEiS1_=0x08046334 _ZN5TListIP10CIOSObjectE5countEv=0x08045b0c _ZN5TListIP10CIOSObjectE5objAtEi=0x08045b1c _ZN5TListIP10CIOSObjectE5keyAtEi=0x08046754 _ZN5TListIP10CIOSObjectE5clearEv=0x08046154 _ZTV10CDiagState=0x08097bd0 _ZN10CDiagStateC1EiPKcS1_S1_=0x08088ce8 _ZN10CDiagStateD1Ev=0x08088d40 _ZN10CDiagStateD0Ev=0x08088d7c _ZN10CComponentC2EiPKcS1_S1_=0x080896d4 _ZN10CComponentD2Ev=0x08089700 _ZN6CValueD1Ev=0x08046a20 _ZN6CValueC1Ei=0x080484b4 _ZN6CValueC1El=0x080483b4 */
#include "CComponent.h"
#include "TList.h"

extern template class TList<CIOSObject *>;

class CTimerService {
public:
    static CTimerService *instance() __asm__("FUN_08048b28");
    int start(int *handle, int ms, CIOSObject *owner) __asm__("FUN_08043be0");
    int stop(int *handle) __asm__("FUN_08043d14");
};

extern CClassInfo componentClass __asm__("d_080a4118");

const char *CComponent::className()
{
    const char *n = componentClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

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
    virtual void setDelay(int ms) __asm__("FUN_08088e1c");
    virtual int state() __asm__("FUN_08088e2e");
    virtual int check(const CValue &v) __asm__("FUN_08088e94");
    virtual int startTimer(int ms) __asm__("FUN_080891c4");
    virtual void stopTimer() __asm__("FUN_0808922c");

    void enable(int on) __asm__("FUN_08088e40");

    CValue mOk;
    CValue mFail;
    int mLevel;
    int mState;
    int mNext;
    int mTimer;
    int mDelay;
};

CDiagState::CDiagState(int id, const char *name, const char *b, const char *c)
    : CComponent(id, name, b, c), mOk(0), mFail(0)
{
    mLevel = 0;
    mState = 0;
    mNext = 0;
    mTimer = -1;
    mDelay = 0;
}

CDiagState::~CDiagState()
{
}

int CDiagState::level()
{
    return mLevel;
}

void CDiagState::setLevel(unsigned level)
{
    if (level < 6)
        mLevel = level;
}

void CDiagState::setValues(const CValue &ok, const CValue &fail)
{
    mOk = ok;
    mFail = fail;
}

void CDiagState::setDelay(int ms)
{
    mDelay = ms;
}

int CDiagState::state()
{
    return mState;
}

void CDiagState::enable(int on)
{
    if (on == 1) {
        if (mState != 1) {
            stopTimer();
            startTimer(mDelay);
        }
    } else {
        stopTimer();
    }
}

int CDiagState::startTimer(int ms)
{
    if (mTimer == -1)
        mTimer = CTimerService::instance()->start(&mTimer, ms, this);
    return mTimer != -1;
}

void CDiagState::stopTimer()
{
    if (mTimer != -1) {
        CTimerService::instance()->stop(&mTimer);
        mTimer = -1;
    }
}

void CDiagState::notify(CIOSObject *src, int arg)
{
    if (!check(src->value(-1)))
        return;
    int m = mode();
    if (m == 1) {
        update(CValue((long)state()), -1);
    } else if (m == 2) {
        update2(CValue((long)state()), -1);
    }
    notifyListeners();
}

int CDiagState::check(const CValue &cv)
{
    CValue &v = (CValue &)cv;
    int old = mState;
    if (v.type() == 3) {
        if (mDelay > 0) {
            mNext = v.boolValue();
            enable(mNext);
        } else {
            mState = v.boolValue();
        }
    } else {
        switch (mLevel) {
        case 1:
            if (mDelay > 0) {
                mNext = v.equals(mOk);
                enable(mNext);
            } else {
                mState = v.equals(mOk);
            }
            break;
        case 2:
            if (mDelay > 0) {
                mNext = v.greater(mOk);
                enable(mNext);
            } else {
                mState = v.greater(mOk);
            }
            break;
        case 3:
            if (mDelay > 0) {
                if (old != 0) {
                    mNext = v.equals(mFail);
                    enable(mNext);
                } else {
                    mNext = v.equals(mOk);
                    enable(mNext);
                }
            } else if (old != 0) {
                mState = v.equals(mFail);
            } else {
                mState = v.equals(mOk);
            }
            break;
        case 4:
            if (mDelay > 0) {
                mNext = mFail.greater(v) && v.greater(mOk);
                enable(mNext);
            } else {
                mState = mFail.greater(v) && v.greater(mOk);
            }
            break;
        }
    }
    int now = mState;
    return old != now || value(-1).type() == 0;
}

void CDiagState::onTimer(int *t)
{
    if (*t != mTimer)
        return;
    mState = mNext;
    int m = mode();
    if (m == 1) {
        update(CValue((long)state()), -1);
    } else if (m == 2) {
        update2(CValue((long)state()), -1);
    }
    notifyListeners();
}

int CDiagState::update(const CValue &v, int id)
{
    if (!check(v))
        return 0;
    int m = mode();
    if (m == 1) {
        CValue s((long)state());
        return CIOSObject::update(s, -1);
    } else if (m == 2) {
        CValue s((long)state());
        return CIOSObject::update2(s, -1);
    }
    return 0;
}

typedef TList<CIOSObject *> CArgList;

CValue &opAnd(CIOSObject *self, CArgList *args) __asm__("FUN_080884a0");
CValue &opAnd(CIOSObject *self, CArgList *args)
{
    CValue &r = self->value(-1);
    r = args->objAt(0)->value(-1);
    for (int i = 1; i < args->count(); i++) {
        if (args->objAt(i)->value(-1).type() == 3 && r.type() == 3) {
            long b = 0;
            if (r.asBool() && args->objAt(i)->value(-1).asBool())
                b = 1;
            r.assign(b);
        } else {
            r.assign(0L);
        }
    }
    return r;
}

CValue &opOr(CIOSObject *self, CArgList *args) __asm__("FUN_08088594");
CValue &opOr(CIOSObject *self, CArgList *args)
{
    CValue &r = self->value(-1);
    r = args->objAt(0)->value(-1);
    for (int i = 1; i < args->count(); i++) {
        if (args->objAt(i)->value(-1).type() == 3 && r.type() == 3) {
            long b = 0;
            if (r.asBool() || args->objAt(i)->value(-1).asBool())
                b = 1;
            r.assign(b);
        } else {
            r.assign(0L);
        }
    }
    return r;
}

CValue &opNot(CIOSObject *self, CArgList *args) __asm__("FUN_08088684");
CValue &opNot(CIOSObject *self, CArgList *args)
{
    CValue &r = self->value(-1);
    if (r.isNumeric())
        r.assign((long)(args->objAt(0)->value(-1).scalar() == 0));
    else
        r.assign(0L);
    return r;
}

extern CValue invalidValue __asm__("d_0809ac94");

CValue &opSub(CIOSObject *self, CArgList *args) __asm__("FUN_080886ec");
CValue &opSub(CIOSObject *self, CArgList *args)
{
    CValue &r = self->value(-1);
    r = args->objAt(0)->value(-1);
    if (!r.isNumeric()) {
        r = invalidValue;
        return r;
    }
    for (int i = 1; i < args->count(); i++) {
        CValue &v = args->objAt(i)->value(-1);
        if (v.isNumeric()) {
            if (v.type() == 8 || r.type() == 8)
                r.assignFloat(r.asFloat() - v.asFloat());
            else
                r.assignInt(r.asInt() - v.asInt());
        } else {
            r = invalidValue;
        }
    }
    return r;
}

CValue &opDiv(CIOSObject *self, CArgList *args) __asm__("FUN_08088838");
CValue &opDiv(CIOSObject *self, CArgList *args)
{
    CValue &r = self->value(-1);
    r = args->objAt(0)->value(-1);
    if (!r.isNumeric()) {
        r = invalidValue;
        return r;
    }
    for (int i = 1; i < args->count(); i++) {
        CValue &v = args->objAt(i)->value(-1);
        if (v.intValue() == 0) {
            r.assignInt(0x7fffffff);
        } else if (v.isNumeric()) {
            if (v.type() == 8 || r.type() == 8)
                r.assignFloat(r.asFloat() / v.asFloat());
            else
                r.assignInt(r.asInt() / v.asInt());
        } else {
            r = invalidValue;
        }
    }
    return r;
}

CValue &opAbs(CIOSObject *self, CArgList *args) __asm__("FUN_080889a8");
CValue &opAbs(CIOSObject *self, CArgList *args)
{
    CValue &r = self->value(-1);
    switch (r.type()) {
    case 1:
    case 4:
    case 6:
        if (r.asInt() < 0)
            r.assignInt(-r.asInt());
        break;
    case 2:
    case 3:
    case 5:
    case 7:
        break;
    case 8:
        if (r.asFloat() < 0.0f)
            r.assignFloat(-r.asFloat());
        break;
    }
    return r;
}

extern CIOSObject errorObject __asm__("d_0809ac10");

class COperator : public CComponent {
public:
    COperator(int id, const char *name, const char *b, const char *c);
    virtual ~COperator();
    virtual int reconstruct(const CValue &v) __asm__("FUN_080883e8");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08088afc");
    virtual int addOperand(CIOSObject *o) __asm__("FUN_08088c38");
    virtual void addOperator(int op) __asm__("FUN_08088c20");
    virtual CValue &evaluate(int op, CArgList *args) __asm__("FUN_080883f8");
    virtual CValue &vAnd(CArgList *args);
    virtual CValue &vOr(CArgList *args);
    virtual CValue &vNot(CArgList *args);
    virtual CValue &vSub(CArgList *args);
    virtual CValue &vDiv(CArgList *args);
    virtual CValue &vAbs(CArgList *args);

    CArgList mArgs;
    CArgList mStack;
};

COperator::COperator(int id, const char *name, const char *b, const char *c)
    : CComponent(id, name, b, c), mArgs(&errorObject, 5, 5), mStack(&errorObject, 5, 5)
{
}

COperator::~COperator()
{
}

int COperator::reconstruct(const CValue &v)
{
    return 1;
}

int COperator::addOperand(CIOSObject *o)
{
    o->addListener(this, -1);
    return mArgs.add(o->id(), o);
}

void COperator::addOperator(int op)
{
    mArgs.add(op, this);
}

CValue &COperator::evaluate(int op, CArgList *args)
{
    switch (op) {
    case 0x70090001: return vAnd(args);
    case 0x70090002: return vOr(args);
    case 0x70090003: return vNot(args);
    case 0x70090005: return vSub(args);
    case 0x70090007: return vDiv(args);
    case 0x70090008: return vAbs(args);
    default: return (*(CIOSErrorObject *)&errorObject).CIOSErrorObject::value(-1);
    }
}
