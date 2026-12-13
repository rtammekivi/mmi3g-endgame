/* asmtree-syms: _ZTV13CGpsDiagBD320=0x08091a64 _ZN13CGpsDiagBD320C1EiPKci=0x08068d34 _ZN13CGpsDiagBD320D1Ev=0x08068d74 _ZN13CGpsDiagBD320D0Ev=0x08068dc4 _ZN6CSeActC2EiPKcS1_S1_=0x080880e0 _ZN6CSeActD2Ev=0x08088148 */
#include "CComponent.h"
#include "CContainer.h"

class CGpsDiagBD320 : public CSeAct {
public:
    CGpsDiagBD320(int id, const char *name, int limit);
    virtual ~CGpsDiagBD320();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08068f9c");
    virtual const char *className() __asm__("FUN_08068d0c");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08068e7c");

    int init() __asm__("FUN_08068e1c");

    int mLimit;
    int mStart;
    int mActive;
};

extern CClassInfo gpsDiagClass __asm__("d_0809bd44");
CContainer *rootObject() __asm__("FUN_08048abc");

const char *CGpsDiagBD320::className()
{
    const char *n = gpsDiagClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CGpsDiagBD320::CGpsDiagBD320(int id, const char *name, int limit)
    : CSeAct(id, name, "", "")
{
    mLimit = limit * 10;
}

CGpsDiagBD320::~CGpsDiagBD320()
{
    rootObject()->member(0x200ae)->removeListener(this, -1);
}

int CGpsDiagBD320::init()
{
    CContainer *root = rootObject();
    root->member(0x200ae)->addListener(this, -1);
    root->member(0x20425)->addListener(this, -1);
    return 0;
}

CIOSObject *CGpsDiagBD320::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &gpsDiagClass, 1))
        return this;
    return CSeAct::cast(info);
}
