/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CMostArrayPropertyC2EP15CMostConnection=0x08c60388 _ZN18CMostArrayPropertyD2Ev=0x08c603d4 _ZN17CMostNumberVectorC1Ev=0x08098974 _ZN16CMostFieldVectorD2Ev=0x0805f374 _ZN15CMostFlagVectorC1Ev=0x081a9694 _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZdlPv=0x0807e414 _ZN13CMostArray473C1Ev=0x081a96b4 _ZN13CMostArray473D1Ev=0x081a9b94 _ZN13CMostArray473D0Ev=0x081a9a70 _ZTV13CMostArray473=0x094056ec _ZN13CMostArray264C1Ev=0x081a979c _ZN13CMostArray264D1Ev=0x081a9dd4 _ZN13CMostArray264D0Ev=0x081a9cb0 _ZTV13CMostArray264=0x09404d58 */
#include "CMostFlagArrayProperties.h"

extern const SMostWordRange sWordRange __asm__("d_09a6b9f8");
extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
void resetProperty(CMostArrayProperty *property) __asm__("FUN_08c6d80c");

CMostArray473::CMostArray473()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x473;
    m_size[MAX_ROWS] = 8;
    m_size[COLUMNS] = 3;
    m_1ac = 1;
    m_opTypes = 0x9002;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostArray473::~CMostArray473()
{
    int i;
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column0.at(i);
        m_column0.remove(i, i);
        delete field;
    }
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column1.at(i);
        m_column1.remove(i, i);
        delete field;
    }
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column2.at(i);
        m_column2.remove(i, i);
        delete field;
    }
    releaseMostConnection(getMostDevice(), m_20[26]);
}

void CMostArray473::reset()
{
    int i;
    resetProperty(this);
    for (i = 0; i < m_rows; i++)
        m_column0.at(i)->initialize();
    for (i = 0; i < m_rows; i++)
        m_column1.at(i)->initialize();
    for (i = 0; i < m_rows; i++)
        m_column2.at(i)->initialize();
}

void CMostArray473::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostFlagField(0));
        m_column1.push(new CMostWordField(0, sWordRange));
        m_column2.push(new CMostByteField(0, sByteRange));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

CMostArray264::CMostArray264()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x264;
    m_size[MAX_ROWS] = 8;
    m_size[COLUMNS] = 3;
    m_1ac = 1;
    m_opTypes = 0x9002;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostArray264::~CMostArray264()
{
    int i;
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column0.at(i);
        m_column0.remove(i, i);
        delete field;
    }
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column1.at(i);
        m_column1.remove(i, i);
        delete field;
    }
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column2.at(i);
        m_column2.remove(i, i);
        delete field;
    }
    releaseMostConnection(getMostDevice(), m_20[26]);
}

void CMostArray264::reset()
{
    int i;
    resetProperty(this);
    for (i = 0; i < m_rows; i++)
        m_column0.at(i)->initialize();
    for (i = 0; i < m_rows; i++)
        m_column1.at(i)->initialize();
    for (i = 0; i < m_rows; i++)
        m_column2.at(i)->initialize();
}

void CMostArray264::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostFlagField(0));
        m_column1.push(new CMostWordField(0, sWordRange));
        m_column2.push(new CMostWordField(0, sWordRange));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}
