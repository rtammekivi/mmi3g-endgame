/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CRBDiagTable.h"

int CRBDiagTable::getCell(int *value, int index, int page) const
{
    int position;
    if (!m_cells || (position = page * (m_columnCount * m_rowCount) + index) >= m_cellCount) {
        *value = 0;
        return 0;
    }
    *value = m_cells[position];
    return 1;
}

int CRBDiagTable::getCell(int *value, int row, int column, unsigned short page) const
{
    if (row > m_rowCount - 1 || column > m_columnCount - 1)
        return 0;
    return getCell(value, (unsigned short)(row * m_columnCount + column), page);
}

int CRBDiagTable::mapFirst(CRBDiagExecInfo *execInfo, CRBDiagValues **values)
{
    m_page = 0;
    m_position = 0;
    return map(execInfo, values, 1);
}
