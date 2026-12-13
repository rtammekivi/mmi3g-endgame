/* asmtree-syms: _ZTV15CProcessCh5_hfs=0x0808eb48 _ZN15CProcessCh5_hfsD1Ev=0x0805aeac _ZN15CProcessCh5_hfsD0Ev=0x0805aee0 _ZN10CContainerD2Ev=0x0804621c _ZN6CValueD1Ev=0x08046a20 */
#include "CContainer.h"

struct Ch5Rec {
    int time;
    char valid;
    char b5;
    char b6;
    char b7;
};

class CProcessCh5_hfs : public CContainer {
public:
    CProcessCh5_hfs(int id, const char *name, const char *b);
    virtual ~CProcessCh5_hfs();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0805acbc");
    virtual const char *className() __asm__("FUN_0805ac94");


    char m8c[0x50];
    int mTime;
    char me0[4];
    CValue me4;
    char mf4[0xa4];
    Ch5Rec m198;
    Ch5Rec m1a0;
};

extern CClassInfo processCh5HfsClass __asm__("d_0809b4f8");

const char *CProcessCh5_hfs::className()
{
    const char *n = processCh5HfsClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CIOSObject *CProcessCh5_hfs::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &processCh5HfsClass, 1))
        return this;
    return CContainer::cast(info);
}

CProcessCh5_hfs::~CProcessCh5_hfs()
{
}
