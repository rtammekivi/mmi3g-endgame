/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN18CHeapObjectPointerD2Ev=0x08cc48ec */
#include "CGdb.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceClusterForTile __asm__("d_0981fb6c");
extern const CGnTraceContext traceTileAtPosition __asm__("d_0981fb78");
extern const CGnTraceContext traceTileIdLevel __asm__("d_0981fb84");
extern const CGnTraceContext traceTileIdCluster __asm__("d_0981fb90");
extern const CGnTraceContext traceTileForId __asm__("d_0981fb9c");
extern const char s_ebeneNr0EbeneNrM[] __asm__("s_0981f7dc");
extern const char s_empty[] __asm__("s_0981f3fc");
extern const char s_clXEbMAnzCluster[] __asm__("s_0981f83c");
extern const char s_ebeneNr0EbeneNrM2[] __asm__("s_0981f88c");
extern const char s_ebeneNr0EbeneNrM3[] __asm__("s_0981f8fc");

static inline void splitTileId(int id, int &x, int &y, int &level)
{
    level = 0;
    x = (unsigned short)id;
    y = (unsigned)id >> 16;
    if (id < 0) {
        if ((unsigned)id >> 30 & 1) {
            level = x >> 8;
            x = (unsigned char)x;
            y = (unsigned char)y;
        } else {
            level = x >> 12;
            x &= 0xfff;
            y &= 0xfff;
        }
    } else if ((unsigned)id >> 15 & 1) {
        level = 1;
        x &= 0x7fff;
    }
}

static inline int isOutside(int x, int columns, int y)
{
    return (x >= columns) | (y < 0);
}

static inline int isInside(int x, int y, int columns, int rows)
{
    return x >= 0 && x < columns && y >= 0 && y < rows;
}

CGdbClusterPointer CGdb::getClusterForTileId(int id, int loadAndWait)
{
    CGnTraceScope trace(&traceClusterForTile);
    int x;
    int y;
    int levelNumber;
    splitTileId(id, x, y, levelNumber);
    CGdbLevel *level = levelNumber >= 0 && levelNumber < m_levelAmount ? m_levels[levelNumber] : 0;
    if (!level) {
        if (!(levelNumber >= 0 && levelNumber < m_levelAmount && m_levels[levelNumber]))
            GN_ASSERT(&traceClusterForTile, GnError, 1200, s_ebeneNr0EbeneNrM, (s_empty));
        return CGdbClusterPointer();
    }
    int clusterX = x >> level->m_clusterWidthShift;
    int clusterY = y >> level->m_clusterHeightShift;
    if (!(clusterX < level->m_clusterColumns && clusterY < level->m_clusterRows))
        GN_ASSERT(&traceClusterForTile, GnError, 1209, s_clXEbMAnzCluster, (s_empty));
    if (clusterX < 0 || isOutside(clusterX, level->m_clusterColumns, clusterY) || clusterY >= level->m_clusterRows)
        return CGdbClusterPointer();
    return level->getCluster(clusterX, clusterY, loadAndWait, this, 0);
}

CGdbTilePointer CGdb::getTileAtPosition(int levelNumber, int x, int y, int loadAndWait)
{
    CGnTraceScope trace(&traceTileAtPosition);
    if (x < m_left || y < m_bottom || x >= m_right || y >= m_top)
        return CGdbTilePointer();
    if (!(levelNumber >= 0 && m_levelAmount > levelNumber))
        GN_ASSERT(&traceTileAtPosition, GnError, 1296, s_ebeneNr0EbeneNrM2, (s_empty));
    if (levelNumber < 0 || m_levelAmount <= levelNumber)
        return CGdbTilePointer();
    CGdbLevel *level = m_levels[levelNumber];
    if (!level)
        return CGdbTilePointer();
    int clusterX = (x - m_left) / (level->m_tileWidth << level->m_clusterWidthShift);
    int clusterY = (y - m_bottom) / (level->m_tileHeight << level->m_clusterHeightShift);
    if (!(clusterX < level->m_clusterColumns && clusterY < level->m_clusterRows))
        GN_ASSERT(&traceTileAtPosition, GnError, 1308, s_clXEbMAnzCluster, (s_empty));
    CGdbClusterPointer cluster = level->getCluster(clusterX, clusterY, loadAndWait, this, 0);
    if (!cluster.isValid())
        return CGdbTilePointer();
    return cluster->getTileAtPosition(x, y, this, level, loadAndWait);
}

int CGdb::getTileIdAtPosition(int levelNumber, int x, int y, int loadAndWait, int *bounds)
{
    if (x < m_left || y < m_bottom || x >= m_right || y >= m_top)
        return -1;
    if (!(levelNumber >= 0 && m_levelAmount > levelNumber)) {
        GN_LIGHT_ASSERT(false, &traceTileIdLevel, GnError, 1336, s_ebeneNr0EbeneNrM3, (s_empty));
        return -1;
    }
    CGdbLevel *level = m_levels[levelNumber];
    int clusterX = (x - m_left) / (level->m_tileWidth << level->m_clusterWidthShift);
    int clusterY = (y - m_bottom) / (level->m_tileHeight << level->m_clusterHeightShift);
    GN_LIGHT_ASSERT(clusterX < level->m_clusterColumns && clusterY < level->m_clusterRows, &traceTileIdCluster, GnError, 1347, s_clXEbMAnzCluster, (s_empty));
    CGdbClusterPointer cluster = level->getCluster(clusterX, clusterY, loadAndWait, this, 0);
    if (!cluster.isValid())
        return -1;
    int tile = cluster->findTileAtPosition(x, y, level, 0);
    if (bounds) {
        int index = cluster->findTileIndex(tile, 0, this);
        if (index >= 0) {
            int left;
            int bottom;
            int right;
            int top;
            cluster->getTileBounds(level, index, &left, &bottom, &right, &top);
            bounds[0] = left;
            bounds[1] = bottom;
            bounds[2] = right;
            bounds[3] = top;
        }
    }
    return tile;
}

CGdbTilePointer CGdb::getTileForId(int id, int loadAndWait, int isRelative)
{
    CGnTraceScope trace(&traceTileForId);
    int x;
    int y;
    int levelNumber;
    splitTileId(id, x, y, levelNumber);
    if (levelNumber >= m_levelAmount)
        return CGdbTilePointer();
    CGdbLevel *level = m_levels[levelNumber];
    int clusterX = x >> level->m_clusterWidthShift;
    int clusterY = y >> level->m_clusterHeightShift;
    if (clusterX >= level->m_clusterColumns || clusterY >= level->m_clusterRows)
        return CGdbTilePointer();
    CGnTraceNull unused;
    CGdbClusterPointer cluster;
    cluster = level->getCluster(clusterX, clusterY, loadAndWait, this, 0);
    if (!cluster.isValid())
        return CGdbTilePointer();
    return cluster->getTile(x - (clusterX << level->m_clusterWidthShift), y - (clusterY << level->m_clusterHeightShift),
                            this, level, loadAndWait, isRelative == 1);
}

