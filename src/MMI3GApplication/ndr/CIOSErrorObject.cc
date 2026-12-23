/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV15CIOSErrorObject=0x0992f7f4 _ZN15CIOSErrorObjectC1Ev=0x08f58a24 _ZN15CIOSErrorObjectD1Ev=0x08f58a6c _ZN15CIOSErrorObjectD0Ev=0x08f58a9c _ZN10CIOSObjectC2EiPKcS1_S1_=0x08f5956c _ZN10CIOSObjectD2Ev=0x08f592c0 _ZN6CValueC1El=0x08f535d0 _ZN6CValueD1Ev=0x08f51b00 _ZdlPv=0x0807e414 */
#include "CIOSObject.h"
#include "ndrTrace.h"

extern CIOSClassName iosObjectName __asm__("d_09d768b0");
extern CIOSClassName errorObjectName __asm__("d_09d768ac");
extern const char sUnknownName[] __asm__("s_0992f880");
extern const char sEmpty[] __asm__("s_0992f888");
extern const char sErrorObject[] __asm__("s_0992f88c");
extern const char sGetError[] __asm__("s_0992f8bc");

const char *CIOSErrorObject::className()
{
    const char *name = errorObjectName.m_name;
    if (name == 0)
        name = sUnknownName;
    return name;
}

CIOSObject *CIOSErrorObject::cast(const CIOSClassName *name)
{
    if (name == &errorObjectName)
        return this;
    return name == &iosObjectName ? this : 0;
}

CIOSErrorObject::CIOSErrorObject() : CIOSObject(-1, sErrorObject, sEmpty, sEmpty), m_data(0L)
{
}

CIOSErrorObject::~CIOSErrorObject()
{
}

CValue &CIOSErrorObject::value(int id)
{
    ndrTraceError(sGetError, id);
    return m_value;
}
