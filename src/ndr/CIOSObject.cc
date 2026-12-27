/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops */
/* asmtree-syms: _ZTV10CIOSObject=0x0808b094 _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD0Ev=0x08045038 _ZN10CIOSObjectD1Ev=0x08045088 _ZN10CIOSObjectD2Ev=0x080450d0 _ZTV6TList2=0x0808b118 _ZN6TList2D1Ev=0x08045018 _ZN6TList2D0Ev=0x08045118 _ZN6CValueD1Ev=0x08046a20 _ZN6CValueC1EPKc=0x08048254 _ZN6CValueC1Ev=0x08048910 _ZN6TList2C1EP10CIOSObjectRKiS3_=0x08045358 */
#include <stdlib.h>
#include <string.h>
#include "CIOSObject.h"
#include "CTrace.h"

extern CClassInfo iosObjectClass __asm__("d_0809abf8");
extern CMutex globalMutex __asm__("d_0809abfc");
extern int lockCount __asm__("d_080994c4");
extern CIOSObject errorObject __asm__("d_0809ac10");
extern CValue emptyValue __asm__("d_0809ac94");
extern const char iosObjectType[] __asm__("d_0808b114");

CValue &CIOSObject::value(int id)
{
    return mValue;
}

CValue &CIOSObject::get()
{
    return mValue;
}

CValue &CIOSObject::v68()
{
    return m68;
}

const char *CIOSObject::className()
{
    const char *n = iosObjectClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CIOSObject *CIOSObject::cast(const CClassInfo *info)
{
    return info == &iosObjectClass ? this : 0;
}

int CIOSObject::addListener(CIOSObject *l, int arg)
{
    int ret = 1;
    if (this != l) {
        if (l->acceptListener(this)) {
            int r = mListeners.add(l->id(), l, arg);
            if ((r < 0 && r != -5) != 0) {
                debugErr("Ndr::CIOSObject::addListener: unable to add to listener list\n");
                ret = 0;
            }
        } else {
            debugStd("Ndr::CIOSObject::addListener: object rejected attempt to add as listener\n");
            ret = 0;
        }
    } else {
        debugErr("Ndr::CIOSObject::addListener: could not add me as a listener to myself\n");
        ret = 0;
    }
    return ret;
}

int CIOSObject::acceptListener(CIOSObject *o)
{
    return 1;
}

void CIOSObject::removeListener(CIOSObject *l, int arg)
{
    mListeners.remove(l, arg);
}

int TList2::find(CIOSObject *obj)
{
    int i;
    for (i = 0; i < mCapacity; i++) {
        if (mData[i].key == -3)
            break;
        if (mData[i].obj == obj)
            return i;
    }
    return -4;
}

int TList2::removeChecked(int i)
{
    if (i < 0 || i >= mCount)
        return -1;
    removeAt(i);
    return i;
}

void CIOSObject::removeListener(CIOSObject *l)
{
    int i;
    while ((i = mListeners.find(l)) >= 0)
        mListeners.removeChecked(i);
}

int CIOSObject::id()
{
    return mId;
}

void CIOSObject::notify(CIOSObject *src, int arg)
{
    debugInfo("No notify override!\n");
}

void CIOSObject::onTimer(int *t)
{
    debugInfo("No onTimer override!\n");
}

int TList2::count()
{
    return mCount;
}

CIOSObject *TList2::objAt(int i)
{
    if (i < 0 || i >= mCount)
        return mInvalid;
    return mData[i].obj;
}

int TList2::argAt(int i)
{
    if (i < 0 || i >= mCount)
        return -3;
    return mData[i].arg;
}

void CIOSObject::notifyListeners()
{
    if (mChanged == 0)
        return;
    int i = 0;
    while (i < mListeners.count()) {
        CIOSObject *o = mListeners.objAt(i);
        o->notify(this, mListeners.argAt(i++));
    }
    mChanged = 0;
}

void CIOSObject::notifyListeners(CIOSObject *src, int arg)
{
    int i;
    if (mChanged == 0)
        return;
    for (i = 0; i < mListeners.count(); i++) {
        int a = mListeners.argAt(i);
        int m = arg == a || a == -1;
        if (m)
            mListeners.objAt(i)->notify(src, arg);
    }
    mChanged = 0;
}

CValue &CIOSObject::name()
{
    return mName;
}

CValue &CIOSObject::v52()
{
    return m52;
}

CValue &CIOSObject::getChangedValue(int id)
{
    return mChanged ? mValue : emptyValue;
}

int CIOSObject::setMode(unsigned mode)
{
    if (mode > 2)
        return 0;
    mMode = mode;
    return 1;
}

int CIOSObject::setIn(const CValue &v, int mode)
{
    if (mMode == mode) {
        if ((mChanged = reconstruct(v)) != 0)
            mValue = v;
    }
    return mChanged;
}

int CIOSObject::update2(const CValue &v, int id)
{
    return setIn(v, 2);
}

int CIOSObject::update(const CValue &v, int id)
{
    return setIn(v, 1);
}

int CIOSObject::set(const CValue &v)
{
    mValue = v;
    return 1;
}

void CIOSObject::changed()
{
    mChanged = 1;
}

int CIOSObject::isA(const void *type)
{
    return type == iosObjectType;
}

void CIOSObject::invalidate()
{
    mValue.setType(0);
    mChanged = 1;
}

void CIOSObject::unlock()
{
    globalMutex.unlock();
}

void CIOSObject::lock(int who)
{
    globalMutex.lock();
    lockCount++;
}

int TList2::freeIndex()
{
    return mCount < mCapacity ? mCount : -2;
}

void TList2::clear()
{
    if (mData != 0) {
        free(mData);
        mData = 0;
    }
    mCount = 0;
    mCapacity = 0;
}

TList2::~TList2()
{
    clear();
}

CIOSObject::~CIOSObject()
{
}

int TList2::find(int key, CIOSObject *obj, int arg)
{
    int i;
    for (i = 0; i < mCapacity; i++) {
        if (mData[i].key == -3)
            break;
        if (mData[i].key == key && mData[i].obj == obj && mData[i].arg == arg)
            return i;
    }
    return -4;
}

int TList2::grow(const int &by)
{
    int n = mCapacity + by;
    TListEntry *p = (TListEntry *)realloc(mData, n * sizeof(TListEntry));
    if (p == 0) {
        debugCrit("Ndr::TList2::grow - realloc returned NULL\n");
        return -1;
    }
    mData = p;
    for (int i = mCapacity; i < n; i++)
        mData[i].key = -3;
    int old = mCapacity;
    mCapacity = n;
    return old;
}

int TList2::add(int key, CIOSObject *obj, int arg)
{
    if (find(key, obj, arg) != -4)
        return -5;
    int i = freeIndex();
    if (i == -2) {
        i = grow(mGrowBy);
        if (i < 0)
            return -1;
    }
    TListEntry e(key, arg, obj);
    memcpy(&mData[i], &e, sizeof(e));
    mCount++;
    return i;
}

void TList2::init(const int &initial, const int &grow)
{
    mGrowBy = grow;
    mCapacity = 0;
    mCount = 0;
    mData = 0;
    this->grow(initial);
}

TList2::TList2(CIOSObject *invalid, const int &initial, const int &grow)
{
    mInvalid = invalid;
    init(initial, grow);
}

CIOSObject::CIOSObject(int id, const char *name, const char *b, const char *c)
    : mListeners(&errorObject, 10, 5), mId(id), mName(name), m52(b), m68(c)
{
    mMode = 1;
    mChanged = 0;
}

int TList2::remove(int key, CIOSObject *obj, int arg)
{
    int i = find(key, obj, arg);
    if (i == -4)
        return -4;
    removeAt(i);
    return i;
}

int TList2::replace(CIOSObject *obj, int arg)
{
    int i;
    for (i = 0; i < mCapacity; i++) {
        if (mData[i].key == -3)
            break;
        if (mData[i].obj == obj) {
            setArg(i, arg);
            return i;
        }
    }
    return -4;
}

int TList2::replace(int key, CIOSObject *obj, int arg)
{
    int i = find(key, obj, -1);
    if (i == -4)
        return -4;
    setArg(i, arg);
    return i;
}

void TList2::removeAt(int i)
{
    if (i < mCount - 1) {
        TListEntry e(mData[mCount - 1].key, mData[mCount - 1].arg, mData[mCount - 1].obj);
        memcpy(&mData[i], &e, sizeof(e));
        mData[mCount - 1].key = -3;
        mCount--;
    } else {
        mData[i].key = -3;
        mCount--;
    }
}

void TList2::setArg(int i, int arg)
{
    TListEntry e(mData[i].key, mData[i].arg, (CIOSObject *)arg);
    memcpy(&mData[i], &e, sizeof(e));
}

int TList2::keyAt(int i)
{
    if (i < 0 || i >= mCount)
        return -3;
    return mData[i].key;
}


void mutexInit(CMutex *m, const char *name) __asm__("FUN_08081f10");
void mutexExit(CMutex *m) __asm__("FUN_08081ffc");

void staticInit(int init, int prio) __asm__("FUN_0804548c");
void globalInit() __asm__("FUN_080456c4");
void globalExit() __asm__("FUN_080456e0");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        mutexInit(&globalMutex, "global");
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&iosObjectClass, "CIOSObject");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&iosObjectClass);
    if (int c = (prio == 0xffff) & (init == 0))
        mutexExit(&globalMutex);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}

int TList2::remove(CIOSObject *obj, int arg)
{
    int n = 0;
    for (int i = mCount - 1; i >= 0; i--) {
        if (arg != -1) {
            if (mData[i].obj == obj && mData[i].arg == arg) {
                removeAt(i);
                n++;
            }
        } else if (mData[i].obj == obj) {
            removeAt(i);
            n++;
        }
    }
    return n;
}

int TList2::findKey(int key)
{
    int i;
    for (i = 0; i < mCapacity; i++) {
        if (mData[i].key == -3)
            break;
        if (mData[i].key == key)
            return i;
    }
    return -4;
}

CIOSObject *TList2::objOfKey(int key)
{
    if (key < 0)
        return mInvalid;
    for (int i = 0; i < mCapacity; i++) {
        TListEntry &e = mData[i];
        if (e.key == key)
            return e.obj;
    }
    return mInvalid;
}
