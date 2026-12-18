/* asmtree-syms: _ZTV10CComponent=0x08097d70 _ZN10CComponentC2EiPKcS1_S1_=0x080896d4 _ZN10CComponentD2Ev=0x08089700 _ZN10CComponentD1Ev=0x08089720 _ZN10CComponentD0Ev=0x08089740 _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD2Ev=0x080450d0 */
#include "CComponent.h"

extern CClassInfo componentClass __asm__("d_080a4118");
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

void staticInit(int init, int prio) __asm__("FUN_08089814");
void globalInit() __asm__("FUN_08089890");
void globalExit() __asm__("FUN_080898ac");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        componentType = newType();
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&componentClass, "CComponent");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&componentClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
