/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGHeapReferenceD2Ev=0x08cc48ec _ZN19CGdbTileSetIteratorC1EP12CGdbDatabasejP21CGdbCoordinateRectSet=0x08caa024 __sdivsi3_i4=0x08048e3c */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"
#include "CGdbDatabase.h"

class CGdbCoordinateRectSet {
public:
    void add(int xMin, int yMin, int xMax, int yMax) __asm__("FUN_08cae910");
};

extern const CGTraceInfo initInfo __asm__("d_0981c58c");
extern const CGTraceInfo tileIdInfo __asm__("d_0981c598");
extern const char levelCondition[] __asm__("s_0981c3a0");
extern const char levelText[] __asm__("s_0981c388");
extern const char clusterIndexCondition[] __asm__("s_0981c4fc");
extern const char clusterIndexText[] __asm__("s_0981c510");

inline CGdbCluster *cluster(const CGdbClusterPointer &reference)
{
    return reinterpret_cast<CGdbCluster *>(reference.get());
}

class CGdbTileSetIterator {
public:
    CGdbTileSetIterator(CGdbDatabase *database, unsigned flags, CGdbCoordinateRectSet *missing);
    int nextCluster() __asm__("FUN_08caa0ba");
    CGdbClusterPointer currentCluster(int isUnlocked, int isBoundsOnly) __asm__("FUN_08caa0ec");
    int nextClusterTile(int isRestart) __asm__("FUN_08caa41c");
    int initCluster(const CGdbClusterPointer &cluster, int isRestart) __asm__("FUN_08caa680");
    void init(int level, int xMin, int yMin, int xMax, int yMax, int isStarted) __asm__("FUN_08caa870");
    void start() __asm__("FUN_08caa838");
    int getCurrentTileId() __asm__("FUN_08caa9f4");
    void checkReplacement(const CGdbClusterPointer &cluster, int isRestart) __asm__("FUN_08caa1bc");
    int openCluster(int isRestart) __asm__("FUN_08caa79c");
    int next() __asm__("FUN_08caa7f4");

private:
    CGdbDatabase *m_database;
    CGdbLevel *m_level;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
    int m_hasBase;
    int m_hasReplacement;
    int m_hasStrings;
    int m_isStrict;
    CGdbCoordinateRectSet *m_missing;
    int m_isValid;
    int m_x;
    int m_y;
    int m_xFirst;
    int m_yFirst;
    int m_xLast;
    int m_yLast;
    int m_isExact;
    int m_isReplaced;
    int m_isPlain;
    int m_column;
    int m_row;
    int m_firstColumn;
    int m_firstRow;
    int m_lastColumn;
    int m_lastRow;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
};

CGdbTileSetIterator::CGdbTileSetIterator(CGdbDatabase *database, unsigned flags, CGdbCoordinateRectSet *missing)
{
    m_database = database;
    m_level = 0;
    m_left = m_bottom = m_right = m_top = 0;
    m_hasBase = flags & 1;
    m_hasReplacement = flags >> 1 & 1;
    m_hasStrings = flags >> 2 & 1;
    m_isStrict = flags >> 3 & 1;
    m_missing = missing;
    m_isValid = 0;
    m_x = m_y = 0;
    m_xFirst = m_yFirst = 0;
    m_xLast = m_yLast = 0;
    m_isExact = 0;
    m_isReplaced = 0;
    m_isPlain = 0;
    m_column = m_row = 0;
    m_firstColumn = m_firstRow = m_lastColumn = m_lastRow = 0;
    m_108 = m_112 = 0;
    m_116 = m_120 = m_124 = m_128 = 0;
}

int CGdbTileSetIterator::nextCluster()
{
    if (++m_x > m_xLast) {
        m_y++;
        m_x = m_xFirst;
    }
    return m_x <= m_xLast && m_y <= m_yLast;
}

CGdbClusterPointer CGdbTileSetIterator::currentCluster(int isUnlocked, int isBoundsOnly)
{
    CGdbClusterPointer cluster;
    if (m_level) {
        if ((m_hasReplacement || m_isStrict || m_hasStrings) && !isBoundsOnly) {
            int state;
            int isLocked = 0;
            if (m_hasBase) {
                if (!isUnlocked)
                    isLocked = 1;
            }
            cluster.assign(m_level->getCluster(m_x, m_y, isLocked, m_database, &state));
        }
        if (m_missing && !cluster.isUsed()) {
            int xMin;
            int yMin;
            int xMax;
            int yMax;
            m_level->getClusterBounds(m_x, m_y, m_database, xMin, yMin, xMax, yMax);
            m_missing->add(xMin, yMin, xMax, yMax);
        }
    }
    return cluster;
}

int CGdbTileSetIterator::openCluster(int isRestart)
{
    CGdbClusterPointer cluster = currentCluster(0, 0);
    if (!cluster.isUsed())
        return 0;
    return initCluster(cluster, isRestart);
}

int CGdbTileSetIterator::next()
{
    if (m_isValid && !nextClusterTile(0)) {
        do {
            m_isValid = nextCluster();
        } while (m_isValid && !openCluster(0));
    }
    return m_isValid;
}

inline int larger(int first, int second)
{
    if (first > second)
        return first;
    return second;
}

inline int smaller(int first, int second)
{
    if (first < second)
        return first;
    return second;
}

int CGdbTileSetIterator::initCluster(const CGdbClusterPointer &cluster, int isRestart)
{
    if (!m_level)
        return 0;
    int left;
    int bottom;
    int right;
    int top;
    m_level->getClusterBounds(m_x, m_y, m_database, left, bottom, right, top);
    int xMin = larger(m_left, left);
    int yMin = larger(m_bottom, bottom);
    int xMax = smaller(m_right, right - 1);
    int yMax = smaller(m_top, top - 1);
    int width = m_level->clusterWidth();
    int height = m_level->clusterHeight();
    m_firstColumn = (xMin - left) / width;
    m_firstRow = (yMin - bottom) / height;
    m_lastColumn = (xMax - left) / width;
    m_lastRow = (yMax - bottom) / height;
    m_column = m_firstColumn;
    m_row = m_firstRow;
    m_isExact = m_isStrict && reinterpret_cast<const char *>(cluster.get())[15] != 8;
    int kind = reinterpret_cast<const char *>(cluster.get())[15];
    m_isReplaced = 0;
    m_isPlain = kind == 8;
    checkReplacement(cluster, isRestart);
    return m_column <= m_lastColumn && m_row <= m_lastRow;
}

int CGdbTileSetIterator::getCurrentTileId()
{
    CGTraceScope scope(&tileIdInfo);
    int id = -1;
    if (m_isValid && m_level) {
        CGdbClusterPointer reference = currentCluster(0, m_isReplaced || m_isPlain);
        if (reference.isUsed()) {
            int index;
            if (m_isReplaced)
                index = cluster(reference)->findTile(m_108, m_112, 0);
            else
                index = cluster(reference)->findTile(m_column, m_row, m_isExact);
            if (index >= 0) {
                int y;
                int x;
                cluster(reference)->tilePosition(m_level, index, &x, &y);
                id = cluster(reference)->tileId(x, y, m_database, m_level);
            } else {
                CGCHECK(2, &tileIdInfo, 744, clusterIndexCondition, (clusterIndexText, cluster(reference)->tileCount(), m_column, m_row));
                m_isValid = 0;
            }
        }
    }
    return id;
}

void CGdbTileSetIterator::init(int level, int xMin, int yMin, int xMax, int yMax, int isStarted)
{
    CGTraceScope scope(&initInfo);
    m_level = m_database->level(level);
    if (!m_level)
        CGCHECK(2, &initInfo, 72, levelCondition, (levelText));
    if (!m_level)
        return;
    m_left = xMin;
    m_bottom = yMin;
    m_right = xMax;
    m_top = yMax;
    m_isExact = 0;
    m_isPlain = 0;
    m_isReplaced = 0;
    if (!m_level->hasLayers())
        m_isStrict = 0;
    int width = m_level->width();
    int height = m_level->height();
    m_xFirst = (xMin - m_database->left()) / width;
    m_yFirst = (yMin - m_database->bottom()) / height;
    m_xLast = (xMax - m_database->left()) / width;
    m_yLast = (yMax - m_database->bottom()) / height;
    if (m_xFirst < 0)
        m_xFirst = 0;
    if (m_yFirst < 0)
        m_yFirst = 0;
    int last = m_xLast;
    if (last >= m_level->columns())
        m_xLast = m_level->columns() - 1;
    if (m_yLast >= m_level->rows())
        m_yLast = m_level->rows() - 1;
    m_isValid = m_xFirst <= m_xLast && m_yFirst <= m_yLast;
    if (isStarted)
        start();
}
