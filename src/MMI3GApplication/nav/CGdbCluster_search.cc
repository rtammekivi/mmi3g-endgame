/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"
#include "gdbCheck.h"

extern const CGTraceInfo positionInfo __asm__("d_0981edac");
extern const CGTraceInfo tableInfo __asm__("d_0981edb8");
extern const CGTraceInfo indexInfo __asm__("d_0981edc4");
extern const CGTraceInfo kindInfo __asm__("d_0981edd0");
extern const CGTraceInfo resultInfo __asm__("d_0981eddc");
extern const CGTraceInfo tileInfo __asm__("d_0981ede8");
extern const CGTraceInfo searchInfo __asm__("d_0981edf4");
extern const CGTraceInfo numberInfo __asm__("d_0981ee00");
extern const char positionCondition[] __asm__("s_0981e814");
extern const char positionText[] __asm__("s_0981e858");
extern const char tableCondition[] __asm__("s_0981e874");
extern const char tableText[] __asm__("s_0981e888");
extern const char indexCondition[] __asm__("s_0981e8a0");
extern const char indexText[] __asm__("s_0981e8e8");
extern const char falseCondition[] __asm__("s_0981e724");
extern const char kindText[] __asm__("s_0981e72c");
extern const char resultCondition[] __asm__("s_0981e914");
extern const char resultText[] __asm__("s_0981e938");
extern const char tileText[] __asm__("s_0981eadc");
extern const char searchCondition[] __asm__("s_0981eaf4");
extern const char searchText[] __asm__("s_0981eb7c");
extern const char numberCondition[] __asm__("s_0981eb94");
extern const char numberText[] __asm__("s_0981ebb4");

inline int isBeside(int x, int width, int y)
{
    return (x >= width) | (y < 0);
}

int CGdbCluster::findTile(int x, int y, int isExact)
{
    if (!(x >= 0 && !isBeside(x, 1 << m_xShift, y) && y < 1 << m_yShift)) {
        GDB_CHECK(x >= 0 && !isBeside(x, 1 << m_xShift, y) && y < 1 << m_yShift, &positionInfo, 444, positionCondition, (positionText, x, y));
        return 0;
    }
    const char *table = isExact ? m_layers : m_index;
    if (!table) {
        GDB_CHECK(0, &tableInfo, 452, tableCondition, (tableText));
        return -1;
    }
    int index = (y << m_xShift) + x;
    if (index < 0 || index >= 1 << (m_xShift + m_yShift))
        GDB_CHECK(index >= 0 && index < 1 << (m_xShift + m_yShift), &indexInfo, 461, indexCondition, (indexText, x, y));
    int result = 0;
    switch (m_indexKind) {
    case 0:
        result = reinterpret_cast<const unsigned char *>(table)[index];
        break;
    case 1:
        result = reinterpret_cast<const unsigned short *>(table)[index];
        break;
    case 2:
        result = reinterpret_cast<const int *>(table)[index];
        break;
    default:
        GDB_CHECK_LEVEL(4, 0, &kindInfo, 479, falseCondition, (kindText));
        break;
    }
    if (result < 0 || result >= m_count)
        GDB_CHECK(result >= 0 && result < m_count, &resultInfo, 484, resultCondition, (resultText, result));
    return result;
}

void CGdbCluster::tileBounds(const CGdbLevel *level, int index, int *const left, int *const bottom, int *const right, int *const top)
{
    if (index < 0 || index >= m_count) {
        GDB_CHECK(0, &tileInfo, 857, falseCondition, (tileText));
        return;
    }
    const SGdbClusterTile *tile = &m_tiles[index];
    int id = tile->m_id;
    int number = 0;
    int x = static_cast<unsigned short>(id);
    int upper = static_cast<unsigned>(id) >> 16;
    int y = upper;
    if (id < 0) {
        if (static_cast<unsigned>(id) >> 30 & 1) {
            number = x >> 8;
            x &= 255;
            y = upper & 255;
        } else {
            number = x >> 12;
            x &= 4095;
            y = upper & 4095;
        }
    } else if (static_cast<unsigned>(id) >> 15 & 1) {
        number = 1;
        x &= 32767;
    }
    int column = x & ((1 << level->m_xShift) - 1);
    int row = y & ((1 << level->m_yShift) - 1);
    GDB_CHECK(index == findTile(column, row, 0) || index == findTile(column, row, 1), &searchInfo, 872, searchCondition, (searchText));
    GDB_CHECK(number == level->m_number, &numberInfo, 873, numberCondition, (numberText));
    *left = m_left + column * level->m_clusterWidth;
    *bottom = m_bottom + row * level->m_clusterHeight;
    *right = *left + (level->m_clusterWidth << tile->m_widthShift);
    *top = *bottom + (level->m_clusterHeight << tile->m_heightShift);
}

int CGdbCluster::tileId(int x, int y, CGdbDatabase *database, const CGdbLevel *const level)
{
    if (x < 0 || x >= 1 << level->m_xShift)
        return -1;
    if (y < 0 || y >= 1 << level->m_yShift)
        return -1;
    int kind = m_level;
    int id = ((this->m_column << level->m_xShift) + x) | (((m_row << level->m_yShift) + y) << 16);
    if (kind != 0) {
        if (kind == 1)
            id |= 0x8000;
        else if (kind <= 15)
            id |= kind << 12 | 0x80000000;
        else
            id |= kind << 8 | 0xc0000000;
    }
    return id;
}
