/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN16CMostStringFieldC1ERK9CHBStringiiiii=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZN16CMostStreamFieldC1Ei=0x0809b8c0 */
#include "CTMCTunerArrayProperties.h"

extern const SMostWordRange wordRange __asm__("d_09a6b9f8");
extern const SMostByteRange serviceRange __asm__("d_09a75e7c");
extern const SMostByteRange qualityRange __asm__("d_09a75e6c");
extern const SMostByteRange stateRange __asm__("d_09a75e8c");

void CTMCStationListProperty::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostFlagField(0));
        m_column1.push(new CMostWordField(0, wordRange));
        CMostStringField *name = new CMostStringField(CHBString(), 8, 0, 0, 0, 63);
        m_column2.push(name);
        m_column3.push(new CMostByteField(0, serviceRange));
        m_column4.push(new CMostStreamField(14));
        m_column5.push(new CMostByteField(0, qualityRange));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
        m_fields.add(m_column4[i]);
        m_fields.add(m_column5[i]);
    }
    m_setFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_setFields.add(m_column0[i]);
        m_setFields.add(m_column1[i]);
        m_setFields.add(m_column2[i]);
        m_setFields.add(m_column3[i]);
        m_setFields.add(m_column4[i]);
        m_setFields.add(m_column5[i]);
    }
    m_changeFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_changeFields.add(m_column0[i]);
        m_changeFields.add(m_column1[i]);
        m_changeFields.add(m_column2[i]);
        m_changeFields.add(m_column3[i]);
        m_changeFields.add(m_column4[i]);
        m_changeFields.add(m_column5[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

void CTMCServiceListProperty::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostWordField(0, wordRange));
        m_column1.push(new CMostWordField(0, wordRange));
        m_column2.push(new CMostStreamField(13));
        m_column3.push(new CMostByteField(0, stateRange));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
    }
    m_setFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_setFields.add(m_column0[i]);
        m_setFields.add(m_column1[i]);
        m_setFields.add(m_column2[i]);
        m_setFields.add(m_column3[i]);
    }
    m_changeFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_changeFields.add(m_column0[i]);
        m_changeFields.add(m_column1[i]);
        m_changeFields.add(m_column2[i]);
        m_changeFields.add(m_column3[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}
