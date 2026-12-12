/* asmtree-syms: _ZTV10CComponent=0x08097d70 _ZN10CComponentC2EiPKcS1_S1_=0x080896d4 _ZN10CComponentD2Ev=0x08089700 _ZN10CComponentD1Ev=0x08089720 _ZN10CComponentD0Ev=0x08089740 _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD2Ev=0x080450d0 */
#include "CComponent.h"

extern int componentType __asm__("d_080a411c");

CComponent::CComponent(int id, const char *name, const char *b, const char *c)
    : CIOSObject(id, name, b, c)
{
}

CComponent::~CComponent()
{
}

void CComponent::notify(CIOSObject *src, int arg)
{
    int m = mode();
    if (m == 1)
        update(src->value(-1), -1);
    else if (m == 2)
        update2(src->value(-1), -1);
    notifyListeners();
}

int CComponent::isA(const void *type)
{
    if (type == &componentType)
        return 1;
    return CIOSObject::isA(type);
}
