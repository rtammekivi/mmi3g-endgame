/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantC1ERK13CHBVariantMap=0x08328f70 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListC1Ev=0x08328944 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN13CHBVariantMapC1Ev=0x083274e4 _ZN13CHBVariantMapD1Ev=0x08327464 _ZN7CHBListIiEC1Ei=0x08069378 _ZN7CHBListIiEC1ERKS0_=0x080bbb08 _ZN7CHBListIiED1Ev=0x0804d504 _ZN9CHBDmsRowC1EPK16CHBDmsColumnInfoRK14CHBVariantList=0x08f5b534 _ZN9CHBDmsRowD1Ev=0x08f5b550 _ZN15CHBDmsRowValuesC1ERK14CHBVariantList=0x08f5f158 _ZN15CHBDmsRowValuesD1Ev=0x08f5f16c _ZThn16_N16CHBDmsViewClient5valueEjiR10CHBVariant=0x08f5ef08 _ZThn16_N16CHBDmsViewClient5valueEji=0x08f5ee90 _ZThn16_N16CHBDmsViewClient8fetchRowEjR9CHBDmsRow=0x08f5edec _ZThn16_N16CHBDmsViewClient8fetchRowEjR15CHBDmsRowValues=0x08f5ed58 _ZThn16_N16CHBDmsViewClient4rowsER13CHBVariantMap=0x08f5dcb0 _ZThn16_N16CHBDmsViewClient8rowCountEv=0x08f5d7d8 */
#include "CHBDmsSqlClientView.h"

int CHBDmsViewClient::readValues(unsigned row, CHBVariantList &values)
{
    if (m_rows.isEmpty()) {
        if (m_currentRow >= 0 && (int)row == m_currentRow) {
            values = m_current;
            return 1;
        }
        if (m_offsets.count() >= 0 && row < (unsigned)m_offsets.count()) {
            m_current = readRow(m_data, m_offsets, row, m_columns->count());
            values = m_current;
            m_currentRow = row;
            return 1;
        }
    } else {
        CHBVariantMap map;
        CHBDmsStatus status = rows(map);
        if (status.isOk() && map.count() && map.get(row, values))
            return 1;
    }
    return 0;
}

CHBDmsStatus CHBDmsViewClient::value(unsigned row, int column, CHBVariant &value)
{
    CHBVariantList values;
    if (readValues(row, values)) {
        values.get(column, value);
        return CHBDmsStatus(0);
    }
    return CHBDmsStatus(1);
}

CHBVariant CHBDmsViewClient::value(unsigned row, int column)
{
    CHBVariant value;
    CHBVariantList values;
    if (readValues(row, values))
        values.get(column, value);
    return value;
}

CHBDmsStatus CHBDmsViewClient::fetchRow(unsigned index, CHBDmsRow &row)
{
    CHBVariantList values;
    if (readValues(index, values)) {
        row = CHBDmsRow(columns(), values);
        return CHBDmsStatus(0);
    }
    return CHBDmsStatus(1);
}

CHBDmsStatus CHBDmsViewClient::fetchRow(unsigned index, CHBDmsRowValues &row)
{
    CHBVariantList values;
    if (readValues(index, values)) {
        row = CHBDmsRowValues(values);
        return CHBDmsStatus(0);
    }
    return CHBDmsStatus(1);
}

CHBDmsStatus CHBDmsViewClient::rows(CHBVariantMap &rows)
{
    if (m_offsets.count()) {
        if (m_rows.isEmpty()) {
            CHBVariantMap map = readRows(m_data, m_offsets, m_columns->count());
            m_rows = CHBVariant(map);
        }
        m_rows.toMap(rows);
        return CHBDmsStatus(0);
    }
    return CHBDmsStatus(1);
}

int CHBDmsViewClient::rowCount()
{
    if (m_notify)
        return m_rowCount;
    return m_offsets.count();
}
