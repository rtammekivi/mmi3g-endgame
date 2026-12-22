/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN11CGdbClusterD0Ev=0x08caee04 _ZN11CGdbClusterD1Ev=0x08caeda0 _ZN12CGHeapHandleD1Ev=0x080b8bec _ZN12CGHeapObjectC2Eii=0x080b6a3c _ZN12CGHeapObjectD2Ev=0x080b6b00 _ZN15CGHeapReferenceC1ERKS_=0x08cc4888 _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN17CAtlasSurfaceTileC1Ei=0x08ca7a5c _ZN17CAtlasSurfaceTileD0Ev=0x08ca7b20 _ZN17CAtlasSurfaceTileD1Ev=0x08ca7b04 _ZN18CAtlasSurfaceLevelD0Ev=0x08ca732c _ZN18CAtlasSurfaceLevelD1Ev=0x08ca7390 _ZN18CGdbTileElementBagD0Ev=0x08caac70 _ZN18CGdbTileElementBagD1Ev=0x08caac54 _ZN19CAtlasSurfaceModuleC1EiRK15CGHeapReference=0x08ca708c _ZN23CAtlasSoarTerrainModuleC1EiRK15CGHeapReferencei=0x08ca6930 _ZN23CAtlasSoarTerrainModuleD0Ev=0x08ca5be4 _ZN23CAtlasSoarTerrainModuleD1Ev=0x08ca5c1c _ZN9CGdbLevelD0Ev=0x08cae87c _ZN9CGdbLevelD1Ev=0x08cae828 _ZTV11CGdbCluster=0x0981e42c _ZTV17CAtlasSurfaceTile=0x098163d4 _ZTV18CAtlasSurfaceLevel=0x0981615c _ZTV18CGdbTileElementBag=0x0981c5a4 _ZTV19CAtlasSurfaceModule=0x09815c28 _ZTV23CAtlasSoarTerrainModule=0x09815908 _ZTV9CGdbLevel=0x0981e06c */
#pragma interface
#include "CGHeapObject.h"

class CAtlasSurfaceTile : public CGHeapObject {
public:
    CAtlasSurfaceTile(int size);
    virtual ~CAtlasSurfaceTile();
};

struct SSoarSpan {
    void clear()
    {
        m_first = 0;
        m_last = 0;
    }

    int m_first;
    int m_last;
};

class CAtlasSoarTerrainModule : public CGHeapObject {
public:
    CAtlasSoarTerrainModule(int owner, const CGHeapReference &source, int size);
    virtual ~CAtlasSoarTerrainModule();

private:
    int m_owner;
    CGHeapReference m_source;
    char m_isLoaded;
    float m_height;
    int m_44;
    int m_48;
    int m_52;
    SSoarSpan m_rows;
    SSoarSpan m_columns;
    int m_72;
};

struct SAtlasSurfaceEntry {
    int m_0[2];
    CGHeapHandle m_handle;
    int m_16;
};

class CAtlasSurfaceLevel : public CGHeapObject, public CGHeapListener {
public:
    virtual ~CAtlasSurfaceLevel();
    CGHeapObject *getTile(unsigned long long key, int level) __asm__("FUN_08ca7478");
    virtual void table11();
    virtual void table12();

private:
    enum { ENTRIES = 36 };

    int m_32;
    CGHeapReference m_source;
    int m_40;
    SAtlasSurfaceEntry m_entries[ENTRIES];
};

class CAtlasLevelSlot {
public:
    CAtlasLevelSlot() : m_level(0) {}
    int isUsed() const { return m_level != 0; }

    CAtlasSurfaceLevel *m_level;
};

class CAtlasSurfaceModule : public CGHeapObject {
public:
    CAtlasSurfaceModule(int owner, const CGHeapReference &source);
    CGHeapObject *getTile(unsigned long long key, int level) __asm__("FUN_08ca6b0c");

private:
    enum { SLOTS = 32 };

    int m_owner;
    CGHeapReference m_source;
    int m_count;
    char m_capacity;
    int m_44;
    int m_limit;
    CAtlasLevelSlot m_slots[SLOTS];
};

struct SGdbLevelEntry {
    int m_0[3];
    CGHeapHandle m_handle;
};

class CGdbLevel : public CGHeapObject, public CGHeapListener {
public:
    virtual ~CGdbLevel();
    virtual void table11();
    virtual void table12();

private:
    int m_32[244];
    SGdbLevelEntry m_entries[1];
};

struct SGdbClusterTile {
    int m_0[4];
    CGHeapHandle m_handle;
};

class CGdbCluster : public CGHeapObject, public CGHeapListener {
public:
    virtual ~CGdbCluster();
    virtual void table11();
    virtual void table12();

private:
    int m_32[7];
    SGdbClusterTile *m_tiles;
    short m_64[9];
    unsigned short m_count;
};

class CGdbTileElementBag : public CGHeapObject {
public:
    virtual ~CGdbTileElementBag();
};

CAtlasSurfaceTile::CAtlasSurfaceTile(int size)
    : CGHeapObject(43, size)
{
    CGHydraScope scope;
}

CAtlasSurfaceTile::~CAtlasSurfaceTile()
{
    CGHydraScope scope;
}

CAtlasSoarTerrainModule::CAtlasSoarTerrainModule(int owner, const CGHeapReference &source, int size)
    : CGHeapObject(44, 0), m_owner(owner), m_source(source)
{
    CGHydraScope scope;
    m_isLoaded = 0;
    m_height = 0;
    m_44 = 0;
    m_48 = 0;
    m_52 = 0;
    m_72 = 0;
    m_rows.clear();
    m_columns.clear();
}

CAtlasSoarTerrainModule::~CAtlasSoarTerrainModule()
{
    CGHydraScope scope;
}

CGHeapObject *CAtlasSurfaceModule::getTile(unsigned long long key, int level)
{
    CGHydraScope scope;
    unsigned index = key >> 54 & 31;
    if (index < SLOTS && m_slots[index].isUsed())
        return m_slots[index].m_level->getTile(key, level);
    return 0;
}

CAtlasSurfaceModule::CAtlasSurfaceModule(int owner, const CGHeapReference &source)
    : CGHeapObject(41, 0), m_owner(owner), m_source(source), m_count(0), m_capacity(32), m_44(0), m_limit(255)
{
    CGHydraScope scope;
}

CAtlasSurfaceLevel::~CAtlasSurfaceLevel()
{
}

CGdbLevel::~CGdbLevel()
{
}

CGdbCluster::~CGdbCluster()
{
    if (m_tiles) {
        for (int i = 0; i < m_count; i++)
            m_tiles[i].m_handle.clear();
    }
}

CGdbTileElementBag::~CGdbTileElementBag()
{
    CGHydraScope scope;
    CGHydraScope streamScope;
}
