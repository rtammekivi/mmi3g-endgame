/* asmtree-syms: _ZTV11CProcessCh5=0x0808ef90 _ZN11CProcessCh5D1Ev=0x0805c690 _ZN11CProcessCh5D0Ev=0x0805c6c4 _ZN10CContainerD2Ev=0x0804621c _ZN6CValueD1Ev=0x08046a20 */
#include "CContainer.h"

class CProcessCh5 : public CContainer {
public:
    CProcessCh5(int id, const char *name, const char *b);
    virtual ~CProcessCh5();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0805c704");
    virtual const char *className() __asm__("FUN_0805c544");

    char m8c[0xac];
    CValue m138;
};

extern CClassInfo processCh5Class __asm__("d_0809b500");

const char *CProcessCh5::className()
{
    const char *n = processCh5Class.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CProcessCh5::~CProcessCh5()
{
}

CIOSObject *CProcessCh5::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &processCh5Class, 1))
        return this;
    return CContainer::cast(info);
}
