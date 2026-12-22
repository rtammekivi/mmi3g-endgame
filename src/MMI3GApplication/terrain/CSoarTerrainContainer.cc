/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/terrain */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZTV21CSoarTerrainContainer=0x0982ba8c _ZN21CSoarTerrainContainerC1EP22CHeapObjectBasePointeryy=0x08cf0b58 _ZN21CSoarTerrainContainerD1Ev=0x08cf0ba8 _ZN21CSoarTerrainContainerD0Ev=0x08cf0bd4 _ZN10CFileRangeC1Ejyy=0x09255b8c _ZN10CFileRangeD1Ev=0x09255ba0 _ZN22CHeapObjectPointerBaseC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerI21CSoarTerrainContainerEC1ERKS1_=0x08cf0c4c */
#include "CSoarTerrain.h"

CSoarTerrainContainer::CSoarTerrainContainer(CHeapObjectBasePointer *basePointer, UInt64 offset, UInt64 size)
    : CHeapObject(Type, basePointer), m_range(RangeType, offset, size)
{
    CGnTraceNull trace;
}

CSoarTerrainContainer::~CSoarTerrainContainer()
{
    CGnTraceNull trace;
}

template CHeapObjectPointer<CSoarTerrainContainer>::CHeapObjectPointer(const CHeapObjectPointer &);
