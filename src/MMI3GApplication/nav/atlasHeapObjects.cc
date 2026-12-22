/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN12CAtlasStreamD0Ev=0x08caac70 _ZN12CAtlasStreamD1Ev=0x08caac54 _ZN12CGHeapHandleD1Ev=0x080b8bec _ZN12CGHeapObjectC2Eii=0x080b6a3c _ZN12CGHeapObjectD2Ev=0x080b6b00 _ZN15CAtlasItemTableD0Ev=0x08caee04 _ZN15CAtlasItemTableD1Ev=0x08caeda0 _ZN15CAtlasTileTableD0Ev=0x08ca732c _ZN15CAtlasTileTableD1Ev=0x08ca7390 _ZN15CGHeapReferenceC1ERKS_=0x08cc4888 _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN16CAtlasBlockTableD0Ev=0x08cae87c _ZN16CAtlasBlockTableD1Ev=0x08cae828 _ZN16CSoarTerrainTileC1EiRK15CGHeapReferencei=0x08ca6930 _ZN16CSoarTerrainTileD0Ev=0x08ca5be4 _ZN16CSoarTerrainTileD1Ev=0x08ca5c1c _ZN17CAtlasSurfaceTileC1Ei=0x08ca7a5c _ZN17CAtlasSurfaceTileD0Ev=0x08ca7b20 _ZN17CAtlasSurfaceTileD1Ev=0x08ca7b04 _ZN19CAtlasTileDirectoryC1EiRK15CGHeapReference=0x08ca708c _ZTV12CAtlasStream=0x0981c5a4 _ZTV15CAtlasItemTable=0x0981e42c _ZTV15CAtlasTileTable=0x0981615c _ZTV16CAtlasBlockTable=0x0981e06c _ZTV16CSoarTerrainTile=0x09815908 _ZTV17CAtlasSurfaceTile=0x098163d4 _ZTV19CAtlasTileDirectory=0x09815c28 */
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

class CSoarTerrainTile : public CGHeapObject {
public:
    CSoarTerrainTile(int owner, const CGHeapReference &source, int size);
    virtual ~CSoarTerrainTile();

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

class CAtlasBlock {
public:
    CGHeapObject *find(unsigned long long key, int level) __asm__("FUN_08ca7478");
};

class CAtlasBlockSlot {
public:
    CAtlasBlockSlot() : m_block(0) {}
    int isUsed() const { return m_block != 0; }

    CAtlasBlock *m_block;
};

class CAtlasTileDirectory : public CGHeapObject {
public:
    CAtlasTileDirectory(int owner, const CGHeapReference &source);
    CGHeapObject *find(unsigned long long key, int level) __asm__("FUN_08ca6b0c");

private:
    enum { SLOTS = 32 };

    int m_owner;
    CGHeapReference m_source;
    int m_count;
    char m_capacity;
    int m_44;
    int m_limit;
    CAtlasBlockSlot m_slots[SLOTS];
};

struct SAtlasTileEntry {
    int m_0[2];
    CGHeapHandle m_handle;
    int m_16;
};

class CAtlasTileTable : public CGHeapObject, public CGHeapListener {
public:
    virtual ~CAtlasTileTable();
    virtual void table11();
    virtual void table12();

private:
    enum { ENTRIES = 36 };

    int m_32;
    CGHeapReference m_source;
    int m_40;
    SAtlasTileEntry m_entries[ENTRIES];
};

struct SAtlasBlockEntry {
    int m_0[3];
    CGHeapHandle m_handle;
};

class CAtlasBlockTable : public CGHeapObject, public CGHeapListener {
public:
    virtual ~CAtlasBlockTable();
    virtual void table11();
    virtual void table12();

private:
    int m_32[244];
    SAtlasBlockEntry m_entries[1];
};

struct SAtlasItem {
    int m_0[4];
    CGHeapHandle m_handle;
};

class CAtlasItemTable : public CGHeapObject, public CGHeapListener {
public:
    virtual ~CAtlasItemTable();
    virtual void table11();
    virtual void table12();

private:
    int m_32[7];
    SAtlasItem *m_items;
    short m_64[9];
    unsigned short m_count;
};

class CAtlasStream : public CGHeapObject {
public:
    virtual ~CAtlasStream();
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

CSoarTerrainTile::CSoarTerrainTile(int owner, const CGHeapReference &source, int size)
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

CSoarTerrainTile::~CSoarTerrainTile()
{
    CGHydraScope scope;
}

CGHeapObject *CAtlasTileDirectory::find(unsigned long long key, int level)
{
    CGHydraScope scope;
    unsigned index = key >> 54 & 31;
    if (index < SLOTS && m_slots[index].isUsed())
        return m_slots[index].m_block->find(key, level);
    return 0;
}

CAtlasTileDirectory::CAtlasTileDirectory(int owner, const CGHeapReference &source)
    : CGHeapObject(41, 0), m_owner(owner), m_source(source), m_count(0), m_capacity(32), m_44(0), m_limit(255)
{
    CGHydraScope scope;
}

CAtlasTileTable::~CAtlasTileTable()
{
}

CAtlasBlockTable::~CAtlasBlockTable()
{
}

CAtlasItemTable::~CAtlasItemTable()
{
    if (m_items) {
        for (int i = 0; i < m_count; i++)
            m_items[i].m_handle.clear();
    }
}

CAtlasStream::~CAtlasStream()
{
    CGHydraScope scope;
    CGHydraScope streamScope;
}
