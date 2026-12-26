/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV10CContainer=0x0808b3fc _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerC1EiPKcS1_=0x08046460 _ZN10CContainerD0Ev=0x080461b4 _ZN10CContainerD1Ev=0x080461ec _ZN10CContainerD2Ev=0x0804621c _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD2Ev=0x080450d0 _ZN10CClassInfoC1EPKc=0x080467e8 _ZN10CClassInfoD1Ev=0x080467f8 */
/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x08046194 _ZN5TListIP10CIOSObjectED0Ev=0x0804624c _ZN5TListIP10CIOSObjectE3addEiS1_=0x08046334 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x08045a28 _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x0804665a _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x080466a8 _ZN5TListIP10CIOSObjectE7findObjES1_=0x0804671a _ZN5TListIP10CIOSObjectE9removeObjES1_=0x080465fc _ZN5TListIP10CIOSObjectE7findKeyEi=0x080466e4 _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x08045ab4 _ZN5TListIP10CIOSObjectE8removeAtEi=0x08046518 _ZN5TListIP10CIOSObjectE5objAtEi=0x08045b1c _ZN5TListIP10CIOSObjectE5keyAtEi=0x08046754 _ZN5TListIP10CIOSObjectE5countEv=0x08045b0c _ZN5TListIP10CIOSObjectE5clearEv=0x08046154 _ZN5TListIP10CIOSObjectE4findEiS1_=0x08046278 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x08046780 _ZN5TListIP10CIOSObjectE4initERKiS4_=0x0804641c _ZN5TListIP10CIOSObjectE4growERKi=0x080462bc _ZN5TListIP10CIOSObjectE9freeIndexEv=0x0804613a _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x0804643c _ZTV5TListIP10CIOSObjectE=0x0808b498 */
#include "CContainer.h"

template <> int TList<CIOSObject *>::removeObj(CIOSObject *obj);

extern CClassInfo containerClass __asm__("d_0809ac90");
extern CIOSObject errorObject __asm__("d_0809ac10");
extern int lockCount __asm__("d_080994c4");

const char *CContainer::className()
{
    const char *n = containerClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

void CContainer::addMember(CIOSObject *obj, int listen)
{
    addMember(obj->id(), obj, listen);
}

void CContainer::removeMember(CIOSObject *obj, int listen)
{
    removeMember(obj->id(), obj, listen);
}

void CContainer::removeMember(int id, CIOSObject *obj, int listen)
{
    if (listen)
        obj->removeListener(this, -1);
    mMembers.remove(id, obj);
}

CIOSObject *CContainer::member(int id)
{
    return mMembers.objOfKey(id);
}

CValue &CContainer::collect()
{
    CValue &v = val();
    v.setType(11);
    int n = mMembers.count();
    for (int i = 0; i < n; i++) {
        CIOSObject *m = mMembers.objAt(i);
        if (m == this) {
            debugInfo("Container may not contain itself as member\n");
            v.setType(11);
            return v;
        }
        v.append(m->id(), m->value(-1));
    }
    return v;
}

CValue &CContainer::changedValues(int key)
{
    CValue &v = val();
    v.setType(11);
    int n = mMembers.count();
    for (int i = 0; i < n; i++) {
        CIOSObject *m = mMembers.objAt(i);
        if (m->getChangedValue(key).type() != 0)
            v.append(m->id(), m->value(-1));
    }
    return v;
}

CValue &CContainer::value(int id)
{
    if (this->id() == id || id == -1)
        return collect();
    return member(id)->value(-1);
}

CValue &CContainer::getChangedValue(int id)
{
    if (this->id() == id || id == -1)
        return changedValues(-1);
    return member(id)->value(-1);
}

CValue &CContainer::name()
{
    CValue &v = val();
    v.setType(11);
    v.append(id(), CIOSObject::name());
    int n = mMembers.count();
    for (int i = 0; i < n; i++) {
        CIOSObject *m = mMembers.objAt(i);
        v.append(m->id(), m->name());
    }
    return v;
}

static inline CValue &iosV68(CIOSObject *o)
{
    return o->m68;
}

CValue &CContainer::v68()
{
    CValue &v = val();
    v.setType(11);
    v.append(id(), iosV68(this));
    int n = mMembers.count();
    for (int i = 0; i < n; i++) {
        CIOSObject *m = mMembers.objAt(i);
        v.append(m->id(), m->v68());
    }
    return v;
}

CValue &CContainer::v52()
{
    CValue &v = val();
    v.setType(11);
    v.append(id(), CIOSObject::v52());
    int n = mMembers.count();
    for (int i = 0; i < n; i++) {
        CIOSObject *m = mMembers.objAt(i);
        v.append(m->id(), m->v52());
    }
    return v;
}

int CContainer::setModeAll(unsigned mode)
{
    int n = mMembers.count();
    for (int i = 0; i < n; i++)
        mMembers.objAt(i)->setMode(mode);
    return CIOSObject::setMode(mode);
}

void CContainer::notify(CIOSObject *src, int arg)
{
    if (mStamp != lockCount) {
        mStamp = lockCount;
        changed();
        notifyListeners();
    }
}

CValue &CContainer::get()
{
    return value(-1);
}

CContainer::~CContainer()
{
}

void CContainer::addMember(int id, CIOSObject *obj, int listen)
{
    if (listen)
        obj->addListener(this, -1);
    mMembers.add(id, obj);
}

CContainer::CContainer(int id, const char *name, const char *b)
    : CIOSObject(id, name, b, "CContainer"), mMembers(&errorObject, 20, 10), mStamp(0)
{
}

TList<CIOSObject *> *CContainer::members()
{
    return &mMembers;
}

void CContainer::notifyMembers()
{
    TList<CIOSObject *> *l = &mMembers;
    int n = l->count();
    for (int i = 0; i < n;)
        l->objAt(i++)->notifyListeners();
}

CClassInfo::CClassInfo(const char *name)
{
    mName = name;
}

CClassInfo::~CClassInfo()
{
    mName = 0;
}

void staticInit(int init, int prio) __asm__("FUN_08046594");
void globalInit() __asm__("FUN_080467b0");
void globalExit() __asm__("FUN_080467cc");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&containerClass, "CContainer");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&containerClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
