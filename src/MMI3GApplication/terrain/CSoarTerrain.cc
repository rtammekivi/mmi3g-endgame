/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/terrain */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 memcpy=0x08049910 _ZTV12CSoarTerrain=0x0982b6fc _ZN12CSoarTerrainC1ER15CHeapManagementR21IHeapSingleFileLoaderRK18CSoarTerrainHeader=0x08cf048c _ZN12CSoarTerrainD1Ev=0x08cf0504 _ZN12CSoarTerrainD0Ev=0x08cf0568 _ZN17CSoarEntryPointerC1Ev=0x080b8be0 _ZN17CSoarEntryPointerD1Ev=0x080b8bec */
#include "CSoarTerrain.h"

extern const CGnTraceContext traceCreate __asm__("d_0982ba68");
extern const char s_soarTerrain[] __asm__("s_0982b878");
extern const char s_canNotInstantiate[] __asm__("s_0982b88c");

CSoarTerrain::CSoarTerrain(CHeapManagement &heap, IHeapSingleFileLoader &loader, const CSoarTerrainHeader &header)
    : CHeapObject(Type, 0), m_heap(&heap), m_loader(&loader), m_sampleAmount(0), m_header(header)
{
    CGnTraceNull trace;
}

CSoarTerrain::~CSoarTerrain()
{
    CGnTraceNull trace;
    m_sampleAmount = 0;
    for (UInt32 i = 0; i < EntryAmount; i++) {
    }
}

Bool CSoarTerrain::create(CHeapManagement &heap, IHeapSingleFileLoader &loader, const CSoarTerrainHeader &header,
                          CSoarTerrainPointer &pointer)
{
    CGnTraceScope trace(&traceCreate);
    CSoarTerrain *terrain = new (&heap, 0) CSoarTerrain(heap, loader, header);
    if (!terrain) {
        GN_ASSERT(&traceCreate, GnError, 78, s_soarTerrain, (s_canNotInstantiate));
        return false;
    }
    for (UInt32 i = 0; i < EntryAmount; i++)
        terrain->m_entries[i].m_index = static_cast<UInt64>(-1);
    pointer.assign(terrain);
    return true;
}
