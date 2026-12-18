/* asmtree-syms: _ZTV15CIOSErrorObject=0x0808b2b8 _ZN15CIOSErrorObjectC1Ev=0x0804574c _ZN15CIOSErrorObjectD1Ev=0x08045794 _ZN15CIOSErrorObjectD0Ev=0x080457c4 _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD2Ev=0x080450d0 _ZN6CValueC1Ei=0x080484b4 _ZN6CValueD1Ev=0x08046a20 */
#include "CIOSObject.h"
#include "CTrace.h"

extern CClassInfo iosObjectClass __asm__("d_0809abf8");
extern CClassInfo errorObjectClass __asm__("d_0809ac8c");
extern CIOSErrorObject errorObject __asm__("d_0809ac10");

const char *CIOSErrorObject::className()
{
    const char *n = errorObjectClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CIOSObject *CIOSErrorObject::cast(const CClassInfo *info)
{
    if (info == &errorObjectClass)
        return this;
    return info == &iosObjectClass ? this : 0;
}

CIOSErrorObject::CIOSErrorObject()
    : CIOSObject(-1, "Error Object", "", ""), mData(0)
{
}

CIOSErrorObject::~CIOSErrorObject()
{
}

int CIOSErrorObject::update(const CValue &v, int id)
{
    debugErr("ERROR OBJECT::set(), id = %08x\n", id);
    return 0;
}

CValue &CIOSErrorObject::value(int id)
{
    debugErr("ERROR OBJECT::get(), id = %08x\n", id);
    return mValue;
}

CValue &CIOSErrorObject::getChangedValue(int id)
{
    debugErr("ERROR OBJECT::getChangedValue(), id = %08x\n", id);
    return CIOSObject::getChangedValue(-1);
}

void CIOSErrorObject::setData(const CValue &v)
{
    mData = v;
}

CValue &CIOSErrorObject::data()
{
    return mData;
}

int CIOSErrorObject::rebuild()
{
    debugErr("ERROR OBJECT::reconstruct()\n");
    return 0;
}

void errorObjectInit(CIOSErrorObject *o) __asm__("FUN_0804574c");
void errorObjectExit(CIOSErrorObject *o) __asm__("FUN_08045794");

void staticInit(int init, int prio) __asm__("FUN_080458bc");
void globalInit() __asm__("FUN_08045950");
void globalExit() __asm__("FUN_0804596c");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&errorObjectClass, "CIOSErrorObject");
    if (int c = (prio == 0xffff) & (init == 1))
        errorObjectInit(&errorObject);
    if (int c = (prio == 0xffff) & (init == 0))
        errorObjectExit(&errorObject);
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&errorObjectClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
