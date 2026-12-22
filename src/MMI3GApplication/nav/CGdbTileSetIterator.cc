/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN15CGHeapReferenceD2Ev=0x08cc48ec _ZN19CGdbTileSetIteratorC1EP12CGdbDatabasejP21CGdbCoordinateRectSet=0x08caa024 */
#include "atlasHeapObjects.h"
#include "CGdbDatabase.h"

class CGdbCoordinateRectSet {
public:
    void add(int xMin, int yMin, int xMax, int yMax) __asm__("FUN_08cae910");
};

class CGdbTileSetIterator {
public:
    CGdbTileSetIterator(CGdbDatabase *database, unsigned flags, CGdbCoordinateRectSet *missing);
    int nextCluster() __asm__("FUN_08caa0ba");
    CGdbClusterPointer currentCluster(int isUnlocked, int isBoundsOnly) __asm__("FUN_08caa0ec");
    int nextClusterTile(int isRestart) __asm__("FUN_08caa41c");
    int initCluster(const CGdbClusterPointer &cluster, int isRestart) __asm__("FUN_08caa680");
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
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int m_88;
    int m_92[4];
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
    m_72 = 0;
    m_76 = 0;
    m_80 = 0;
    m_84 = m_88 = 0;
    m_92[0] = m_92[1] = m_92[2] = m_92[3] = 0;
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
