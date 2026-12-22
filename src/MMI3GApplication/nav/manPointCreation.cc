/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-regmove -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN9CManPointC1ERK9SNavPointii=0x08295be4 _ZN12CRouteOptionC1Ev=0x0829b108 _ZN12CRouteOptionD1Ev=0x0829b0ec */
#include "CRGRouteList.h"

class CManPoint {
public:
    CManPoint(const SNavPoint &point, int kind, int index);

    SNavPoint m_point;
    int m_index;
    int m_kind;
};

class CRouteOption {
public:
    CRouteOption();
    ~CRouteOption();

    int m_0[7];
};

int createManPoint(int index, const CRouteOption *option, int kind, int distance, int length) __asm__("FUN_08293f24");

int createDefaultManPoint(int index, int unused, int kind, int distance, int length) __asm__("FUN_082942bc");
int isHighwayType(SRouteAttributes attributes) __asm__("FUN_08297274");

int createDefaultManPoint(int index, int unused, int kind, int distance, int length)
{
    CRouteOption option;
    return createManPoint(index, &option, kind, distance, length);
}

CManPoint::CManPoint(const SNavPoint &point, int kind, int index) : m_point(point), m_index(index), m_kind(kind)
{
}

int isHighwayType(SRouteAttributes attributes)
{
    return attributes.m_type == 4 || attributes.m_type == 5;
}
