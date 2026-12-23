/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN15CGHeapReferenceD2Ev=0x08cc48ec */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"
#include "CGdbCoordinateRectSet.h"
#include "CGdbDatabase.h"

extern const CGTraceInfo replacementInfo __asm__("d_0981c574");
extern const CGTraceInfo tileInfo __asm__("d_0981c580");
extern const char levelCondition[] __asm__("s_0981c3a0");
extern const char levelText[] __asm__("s_0981c388");
extern const char headerCondition[] __asm__("s_0981c32c");
extern const char headerText[] __asm__("s_0981c340");
extern const char indexCondition[] __asm__("s_0981c360");
extern const char indexText[] __asm__("s_0981c370");
extern const char tileIndexCondition[] __asm__("s_0981c3d0");
extern const char tileIndexText[] __asm__("s_0981c3e8");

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

void CGdbTileSetIterator::checkReplacement(const CGdbClusterPointer &reference, int isRestart)
{
    CGTraceScope scope(&replacementInfo);
    if ((m_hasStrings || m_missing) && !m_isPlain && !m_isExact && m_level) {
        int index = cluster(reference)->findTile(m_column, m_row, 0);
        int isLocked = 0;
        if (m_hasBase) {
            if (!isRestart)
                isLocked = 1;
        }
        int state;
        CGHeapReference tile = cluster(reference)->getTile(index, m_database, m_level, isLocked, &state);
        if (!tile.isUsed() && !state) {
            if (m_hasStrings) {
                m_isReplaced = 1;
                const SGdbClusterTile *header = cluster(reference)->tileHeader(index);
                if (!header || !m_level) {
                    CGCHECK(2, &replacementInfo, 585, headerCondition, (headerText));
                    return;
                }
                m_108 = m_column;
                m_112 = m_row;
                m_116 = m_column;
                m_120 = m_row;
                cluster(reference)->tilePosition(m_level, index, &m_124, &m_128);
                m_124 += (1 << header->m_widthShift) - 1;
                m_128 += (1 << header->m_heightShift) - 1;
                if (m_124 > m_lastColumn)
                    m_124 = m_lastColumn;
                if (m_128 > m_lastRow)
                    m_128 = m_lastRow;
            } else if (m_missing) {
                int missing = cluster(reference)->findTile(m_column, m_row, m_isExact);
                if (missing >= 0 && m_level) {
                    int left;
                    int bottom;
                    int right;
                    int top;
                    cluster(reference)->tileBounds(m_level, missing, &left, &bottom, &right, &top);
                    m_missing->add(left, bottom, right, top);
                } else {
                    if (missing < 0)
                        CGCHECK(2, &replacementInfo, 617, indexCondition, (indexText));
                    if (!m_level)
                        CGCHECK(2, &replacementInfo, 618, levelCondition, (levelText));
                }
            }
        }
    }
}

int CGdbTileSetIterator::nextClusterTile(int isRestart)
{
    CGTraceScope scope(&tileInfo);
    if (m_isReplaced) {
        if (++m_108 > m_124) {
            m_112++;
            m_108 = m_116;
        }
        if (m_112 <= m_128)
            return 1;
        m_isReplaced = 0;
    }
    CGdbClusterPointer reference = currentCluster(0, m_isPlain);
    if (!reference.isUsed())
        return 0;
    bool isFirst;
    bool isInside = true;
    do {
        if (++m_column > m_lastColumn) {
            m_column = m_firstColumn;
            m_row++;
        }
        if (m_row > m_lastRow) {
            isInside = false;
        } else {
            int index = cluster(reference)->findTile(m_column, m_row, m_isExact);
            if (index < 0 || !m_level) {
                if (index < 0)
                    CGCHECK(2, &tileInfo, 508, tileIndexCondition, (tileIndexText, cluster(reference)->tileCount(), m_column, m_row, m_lastColumn, m_lastRow));
                if (!m_level)
                    CGCHECK(2, &tileInfo, 509, levelCondition, (levelText));
                m_isValid = 0;
                return 0;
            }
            int x;
            int y;
            cluster(reference)->tilePosition(m_level, index, &x, &y);
            isFirst = false;
            if ((m_column == m_firstColumn || m_column == x) && (m_row == m_firstRow || m_row == y))
                isFirst = true;
        }
    } while (isInside && !isFirst);
    if (isInside) {
        checkReplacement(reference, isRestart);
        return 1;
    }
    if (m_isExact) {
        m_isExact = 0;
        m_column = m_firstColumn;
        m_row = m_firstRow;
        if (m_hasReplacement) {
            int isValid = m_column <= m_lastColumn && m_row <= m_lastRow;
            if (isValid)
                checkReplacement(reference, isRestart);
            return isValid;
        }
        if (m_hasStrings) {
            m_isPlain = 1;
            return m_column <= m_lastColumn && m_row <= m_lastRow;
        }
    }
    return 0;
}
