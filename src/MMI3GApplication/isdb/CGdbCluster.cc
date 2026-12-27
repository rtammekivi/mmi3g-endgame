/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN14CBlockIteratorC1EPKvj=0x080b625e sprintf=0x0804bf58 */
#include "CBlockIterator.h"
#include "CGdbCluster.h"
#include "CGdb.h"
#include "CGnTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const CGnTraceContext traceKachel_zu_index __asm__("d_0981ee3c");
extern const CGnTraceContext traceTileIndicesRange __asm__("d_0981ee18");
extern const CGnTraceContext traceTileIndicesTile __asm__("d_0981ee24");
extern const CGnTraceContext traceTileIndicesLevel __asm__("d_0981ee30");
extern const char s_false[] __asm__("s_0981e724");
extern const char s_tileIndexIsInvalid[] __asm__("s_0981eadc");
extern const char s_indexInClusterSuchTabellenEintrag[] __asm__("s_0981eaf4");
extern const char s_calculatedDataIsObsolete[] __asm__("s_0981ec64");
extern const char s_ebeneNrTestEbeneMNummer[] __asm__("s_0981eb94");
extern const char s_invalidError[] __asm__("s_0981ec80");
extern const char s_xAC[] __asm__("s_0981ec90");
extern const char s_empty[] __asm__("s_0981ec98");
extern const char s_text[] __asm__("s_0981ec9c");
extern const char s_cluindex0CluindexMAnzKacheln[] __asm__("s_0981ed08");
extern const char s_invalidClusterIndex[] __asm__("s_0981ed34");

void CGdbCluster::getDescription(char *description)
{
    const char *prefix = m_type == 8 ? s_xAC : s_empty;
    sprintf(description, s_text, prefix, m_level, m_x, m_y);
}

void CGdbCluster::move(CHeapObject *target)
{
    CGdbCluster *cluster = (CGdbCluster *)target;
    if (target) {
        for (int tile = 0; tile < m_tileAmount; tile++) {
            CHeapObject *object = m_tiles[tile].m_tile.m_object;
            if (object)
                object->setSelfReference(&cluster->m_tiles[tile].m_tile);
        }
        int distance = (char *)target - (char *)this;
        if (m_68)
            m_68 += distance;
        if (m_72)
            m_72 += distance;
        if (m_88)
            m_88 += distance;
        if (m_tiles)
            m_tiles = (CGdbTileEntry *)(cluster + 1);
    } else {
        for (int tile = 0; tile < m_tileAmount; tile++)
            m_tiles[tile].m_tile.destroy();
    }
    CHeapObject::move(target);
}

CGdbTilePointer CGdbCluster::getTile(int index, CGdb *gdb, CGdbLevel *level, int loadAndWait, int *isAvailable)
{
    if (isAvailable)
        *isAvailable = 1;
    GN_LIGHT_ASSERT(index >= 0 && index < m_tileAmount, &traceKachel_zu_index, GnError, 692, s_cluindex0CluindexMAnzKacheln, (s_invalidClusterIndex));
    if (!(index >= 0 && index < m_tileAmount))
        return CGdbTilePointer();
    CGdbTileEntry &entry = m_tiles[index];
    if (loadAndWait) {
        CGdbTileRequest request(index, level);
        CGdbTilePointer tile(entry.m_tile, this, gdb->m_management, (int)&request);
        if (isAvailable && !tile.isValid())
            *isAvailable = 0;
        return tile;
    }
    CGdbTilePointer tile(entry.m_tile);
    if (isAvailable && !tile.isValid() && m_type != 8 && !gdb->m_loader->isAvailable(entry.m_offset, entry.m_size))
        *isAvailable = 0;
    return tile;
}

CGdbTilePointer CGdbCluster::getTile(int x, int y, CGdb *gdb, CGdbLevel *level, int loadAndWait, int isRelative)
{
    if (x < 0 || x >= 1 << level->m_clusterWidthShift)
        return CGdbTilePointer();
    if (y < 0 || y >= 1 << level->m_clusterHeightShift)
        return CGdbTilePointer();
    int index = findTile(x, y, isRelative);
    if (index < 0)
        return CGdbTilePointer();
    return getTile(index, gdb, level, loadAndWait, 0);
}

CGdbTilePointer CGdbCluster::getTileAtPosition(int x, int y, CGdb *gdb, CGdbLevel *level, int loadAndWait)
{
    return getTile((x - m_left) / level->m_tileWidth, (y - m_bottom) / level->m_tileHeight, gdb, level, loadAndWait,
                   0);
}

void CGdbCluster::freeAll()
{
    for (int index = 0; index < m_tileAmount; index++) {
        CGdbTilePointer tile(m_tiles[index].m_tile);
        if (tile.isValid()) {
            tile->freeAll();
            tile = CGdbTilePointer();
            m_tiles[index].m_tile.reset();
        }
    }
}

inline const void *CGdbExtraBlocks::find(char type, const CGdb *gdb, int *size) const
{
    if (!m_data)
        return 0;
    if (gdb->m_904 > 22) {
        CBlockIterator iterator(m_data, 0);
        const unsigned char *data = iterator.m_data + 510;
        unsigned index = (unsigned char)type;
        if (index > 1) {
            iterator += index * 2 - 4;
            unsigned start = iterator.readUInt16();
            unsigned end = iterator.readUInt16();
            if (end <= start)
                return 0;
            *size = end - start;
            return data + start;
        }
        if (type != 1)
            return 0;
        int amount = iterator.readUInt16();
        if (!amount)
            return 0;
        *size = amount;
        return data;
    }
    CBlockIterator iterator(m_data, 0);
    for (int amount = iterator.readUInt8(); amount > 0; amount--) {
        unsigned char blockType = iterator.readUInt8();
        int blockSize = iterator.readUInt8();
        if ((char)blockType == type) {
            *size = blockSize;
            return iterator.m_data;
        }
        iterator += blockSize;
    }
    return 0;
}

const void *CGdbCluster::getExtraBlock(char type, const CGdb *gdb, int *size) const
{
    *size = 0;
    return m_extraBlocks.find(type, gdb, size);
}

void CGdbCluster::getTileIndices(const CGdbLevel &level, int index, int &indexX, int &indexY)
{
    if (index < 0 || index >= m_tileAmount) {
        GN_LIGHT_ASSERT(0, &traceTileIndicesRange, GnError, 890, s_false, (s_tileIndexIsInvalid));
        return;
    }
    int levelNumber;
    const CGdbTileEntry &entry = m_tiles[index];
    splitTileId(entry.m_id, indexX, indexY, levelNumber);
    indexX &= (1 << level.m_clusterWidthShift) - 1;
    indexY &= (1 << level.m_clusterHeightShift) - 1;
    GN_LIGHT_ASSERT(index == findTile(indexX, indexY, 0) || index == findTile(indexX, indexY, 1), &traceTileIndicesTile,
                    GnError, 903, s_indexInClusterSuchTabellenEintrag, (s_calculatedDataIsObsolete));
    GN_LIGHT_ASSERT(levelNumber == level.m_number, &traceTileIndicesLevel, GnError, 904, s_ebeneNrTestEbeneMNummer, (s_invalidError));
}

int CGdbCluster::isFree()
{
    int isUnreferenced = 0;
    if (m_references == 0 && m_time != -1)
        isUnreferenced = 1;
    int isFree = isUnreferenced;
    if (isFree) {
        while (m_firstLoaded < m_tileAmount && !m_tiles[m_firstLoaded].m_tile.getObject() && !m_tiles[m_firstLoaded].m_tile.isLoading())
            m_firstLoaded++;
        if (m_firstLoaded < m_tileAmount)
            isFree = 0;
    }
    return isFree;
}

int CGdbCluster::findTileAtPosition(int x, int y, const CGdbLevel *level, int isRelative) const
{
    CGdbCluster *cluster = (CGdbCluster *)this;
    int index = cluster->findTile((x - m_left) / level->m_tileWidth, (y - m_bottom) / level->m_tileHeight, isRelative);
    int id = -1;
    if (index >= 0) {
        const CGdbTileEntry &entry = m_tiles[index];
        id = entry.m_id;
    }
    return id;
}
