/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CMostArrayPropertyC2EP15CMostConnection=0x08c60388 _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN14CMostLongFieldC1EjRK14SMostLongRange=0x0809cf20 _ZN16CMostStringFieldC1ERK9CHBStringiiiii=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZN14CMostDataFieldC1Ei=0x08c57ec8 _ZN17CMostNumberVectorC1Ev=0x08098974 _ZN17CMostStringVectorC1Ev=0x081b8ff4 _ZN15CMostFlagVectorC1Ev=0x081a9694 _ZN15CMostDataVectorC1Ev=0x084ecec0 _ZN18CMostTunerArrayf15C1Ev=0x084ec83c _ZTV18CMostTunerArrayf15=0x095437c4 _ZN18CMostTunerArrayf0bC1Ev=0x084ec950 _ZTV18CMostTunerArrayf0b=0x0954333c _ZN18CMostTunerArraye02C1Ev=0x084eca74 _ZTV18CMostTunerArraye02=0x09542cf4 _ZN18CMostTunerArraye01C1Ev=0x084ecb8c _ZTV18CMostTunerArraye01=0x09542c80 _ZN18CMostTunerArrayc10C1Ev=0x084ecca4 _ZTV18CMostTunerArrayc10=0x09542168 _ZN18CMostTunerArrayc03C1Ev=0x084ecda8 _ZTV18CMostTunerArrayc03=0x09541f34 _ZN18CMostTunerArrayc17C1Ev=0x084ecee0 _ZTV18CMostTunerArrayc17=0x0954224c */
#include "CMostTunerArrays.h"

extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
extern const SMostByteRange sf0bColumn2Range __asm__("d_09cdec30");
extern const SMostLongRange sLongRange __asm__("d_09a6b9d8");
extern const SMostByteRange sf0bColumn5Range __asm__("d_09cdec20");
extern const SMostByteRange sf0bColumn6Range __asm__("d_09cdec10");
extern const SMostByteRange sf0bColumn7Range __asm__("d_09cdec00");
extern const SMostByteRange se02Column2Range __asm__("d_09cdece0");
extern const SMostByteRange se02Column4Range __asm__("d_09cdecd0");
extern const SMostWordRange sWordRange __asm__("d_09a6b9f8");
extern const SMostByteRange se02Column6Range __asm__("d_09cdecc0");
extern const SMostByteRange sc10Column2Range __asm__("d_09cdee00");
extern const SMostByteRange sc03Column0Range __asm__("d_09cdee60");
extern const SMostByteRange sc03Column2Range __asm__("d_09cdee50");
extern const SMostByteRange sc03Column4Range __asm__("d_09cdee40");
extern const SMostByteRange sc17Column2Range __asm__("d_09cdede0");
extern const SMostByteRange sc17Column4Range __asm__("d_09cdedd0");
extern const SMostByteRange sc17Column7Range __asm__("d_09cdedc0");

CMostTunerArrayf15::CMostTunerArrayf15()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0xf15;
    m_size[MAX_ROWS] = 3;
    m_size[COLUMNS] = 8;
    m_1ac = 1;
    m_opTypes = 0x9007;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostTunerArrayf0b::CMostTunerArrayf0b()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0xf0b;
    m_size[MAX_ROWS] = 60;
    m_size[COLUMNS] = 8;
    m_1ac = 1;
    m_opTypes = 0x9003;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostTunerArraye02::CMostTunerArraye02()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0xe02;
    m_size[MAX_ROWS] = 51;
    m_size[COLUMNS] = 7;
    m_1ac = 1;
    m_opTypes = 0x9007;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostTunerArraye01::CMostTunerArraye01()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0xe01;
    m_size[MAX_ROWS] = 3;
    m_size[COLUMNS] = 7;
    m_1ac = 1;
    m_opTypes = 0x9002;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostTunerArrayc10::CMostTunerArrayc10()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0xc10;
    m_size[MAX_ROWS] = 10;
    m_size[COLUMNS] = 5;
    m_1ac = 1;
    m_opTypes = 0x9007;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostTunerArrayc03::CMostTunerArrayc03()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0xc03;
    m_size[MAX_ROWS] = 10;
    m_size[COLUMNS] = 7;
    m_1ac = 1;
    m_opTypes = 0x9007;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostTunerArrayc17::CMostTunerArrayc17()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0xc17;
    m_size[MAX_ROWS] = 51;
    m_size[COLUMNS] = 8;
    m_1ac = 1;
    m_opTypes = 0x9007;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CMostTunerArrayf15::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostByteField(0, sByteRange));
        m_column1.push(new CMostByteField(0, sByteRange));
        m_column2.push(new CMostByteField(0, sByteRange));
        m_column3.push(new CMostByteField(0, sByteRange));
        m_column4.push(new CMostByteField(0, sByteRange));
        m_column5.push(new CMostByteField(0, sByteRange));
        m_column6.push(new CMostByteField(0, sByteRange));
        m_column7.push(new CMostByteField(0, sByteRange));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
        m_fields.add(m_column4[i]);
        m_fields.add(m_column5[i]);
        m_fields.add(m_column6[i]);
        m_fields.add(m_column7[i]);
    }
    m_setFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_setFields.add(m_column0[i]);
        m_setFields.add(m_column1[i]);
        m_setFields.add(m_column2[i]);
        m_setFields.add(m_column3[i]);
        m_setFields.add(m_column4[i]);
        m_setFields.add(m_column5[i]);
        m_setFields.add(m_column6[i]);
        m_setFields.add(m_column7[i]);
    }
    m_changeFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_changeFields.add(m_column0[i]);
        m_changeFields.add(m_column1[i]);
        m_changeFields.add(m_column2[i]);
        m_changeFields.add(m_column3[i]);
        m_changeFields.add(m_column4[i]);
        m_changeFields.add(m_column5[i]);
        m_changeFields.add(m_column6[i]);
        m_changeFields.add(m_column7[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

void CMostTunerArrayf0b::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostFlagField(0));
        CMostStringField *field1 = new CMostStringField(CHBString(), 8, 0, 0, 0, 63);
        m_column1.push(field1);
        m_column2.push(new CMostByteField(0, sf0bColumn2Range));
        m_column3.push(new CMostLongField(0, sLongRange));
        m_column4.push(new CMostByteField(0, sByteRange));
        m_column5.push(new CMostByteField(0, sf0bColumn5Range));
        m_column6.push(new CMostByteField(0, sf0bColumn6Range));
        m_column7.push(new CMostByteField(0, sf0bColumn7Range));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
        m_fields.add(m_column4[i]);
        m_fields.add(m_column5[i]);
        m_fields.add(m_column6[i]);
        m_fields.add(m_column7[i]);
    }
    m_setFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_setFields.add(m_column0[i]);
        m_setFields.add(m_column1[i]);
        m_setFields.add(m_column2[i]);
        m_setFields.add(m_column3[i]);
        m_setFields.add(m_column4[i]);
        m_setFields.add(m_column5[i]);
        m_setFields.add(m_column6[i]);
        m_setFields.add(m_column7[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

void CMostTunerArraye02::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostFlagField(0));
        CMostStringField *field1 = new CMostStringField(CHBString(), 8, 0, 0, 0, 63);
        m_column1.push(field1);
        m_column2.push(new CMostByteField(0, se02Column2Range));
        m_column3.push(new CMostLongField(0, sLongRange));
        m_column4.push(new CMostByteField(0, se02Column4Range));
        m_column5.push(new CMostWordField(0, sWordRange));
        m_column6.push(new CMostByteField(0, se02Column6Range));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
        m_fields.add(m_column4[i]);
        m_fields.add(m_column5[i]);
        m_fields.add(m_column6[i]);
    }
    m_setFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_setFields.add(m_column0[i]);
        m_setFields.add(m_column1[i]);
        m_setFields.add(m_column2[i]);
        m_setFields.add(m_column3[i]);
        m_setFields.add(m_column4[i]);
        m_setFields.add(m_column5[i]);
        m_setFields.add(m_column6[i]);
    }
    m_changeFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_changeFields.add(m_column0[i]);
        m_changeFields.add(m_column1[i]);
        m_changeFields.add(m_column2[i]);
        m_changeFields.add(m_column3[i]);
        m_changeFields.add(m_column4[i]);
        m_changeFields.add(m_column5[i]);
        m_changeFields.add(m_column6[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

void CMostTunerArraye02::clear(int maxRows)
{
    if (m_size[MAX_ROWS] == maxRows)
        return;
    m_fields.clear();
    m_setFields.clear();
    m_changeFields.clear();
    int i;
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column0.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column1.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column2.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column3.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column4.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column5.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column6.take(i);
    }
    m_size[MAX_ROWS] = maxRows;
    m_rows = 0;
}

void CMostTunerArraye01::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostLongField(0, sLongRange));
        m_column1.push(new CMostByteField(0, sByteRange));
        m_column2.push(new CMostWordField(0, sWordRange));
        CMostStringField *field3 = new CMostStringField(CHBString(), 8, 0, 0, 0, 63);
        m_column3.push(field3);
        m_column4.push(new CMostByteField(0, sByteRange));
        m_column5.push(new CMostFlagField(0));
        m_column6.push(new CMostByteField(0, sByteRange));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
        m_fields.add(m_column4[i]);
        m_fields.add(m_column5[i]);
        m_fields.add(m_column6[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

void CMostTunerArrayc10::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostFlagField(0));
        CMostStringField *field1 = new CMostStringField(CHBString(), 10, 0, 0, 0, 63);
        m_column1.push(field1);
        m_column2.push(new CMostByteField(0, sc10Column2Range));
        m_column3.push(new CMostLongField(0, sLongRange));
        m_column4.push(new CMostWordField(0, sWordRange));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
        m_fields.add(m_column4[i]);
    }
    m_setFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_setFields.add(m_column0[i]);
        m_setFields.add(m_column1[i]);
        m_setFields.add(m_column2[i]);
        m_setFields.add(m_column3[i]);
        m_setFields.add(m_column4[i]);
    }
    m_changeFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_changeFields.add(m_column0[i]);
        m_changeFields.add(m_column1[i]);
        m_changeFields.add(m_column2[i]);
        m_changeFields.add(m_column3[i]);
        m_changeFields.add(m_column4[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

void CMostTunerArrayc10::clear(int maxRows)
{
    if (m_size[MAX_ROWS] == maxRows)
        return;
    m_fields.clear();
    m_setFields.clear();
    m_changeFields.clear();
    int i;
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column0.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column1.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column2.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column3.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column4.take(i);
    }
    m_size[MAX_ROWS] = maxRows;
    m_rows = 0;
}

void CMostTunerArrayc03::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostByteField(0, sc03Column0Range));
        CMostStringField *field1 = new CMostStringField(CHBString(), 8, 0, 0, 0, 63);
        m_column1.push(field1);
        m_column2.push(new CMostByteField(0, sc03Column2Range));
        m_column3.push(new CMostLongField(0, sLongRange));
        m_column4.push(new CMostByteField(0, sc03Column4Range));
        m_column5.push(new CMostWordField(0, sWordRange));
        m_column6.push(new CMostFlagField(0));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
        m_fields.add(m_column4[i]);
        m_fields.add(m_column5[i]);
        m_fields.add(m_column6[i]);
    }
    m_setFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_setFields.add(m_column0[i]);
        m_setFields.add(m_column1[i]);
        m_setFields.add(m_column2[i]);
        m_setFields.add(m_column3[i]);
        m_setFields.add(m_column4[i]);
        m_setFields.add(m_column5[i]);
        m_setFields.add(m_column6[i]);
    }
    m_changeFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_changeFields.add(m_column0[i]);
        m_changeFields.add(m_column1[i]);
        m_changeFields.add(m_column2[i]);
        m_changeFields.add(m_column3[i]);
        m_changeFields.add(m_column4[i]);
        m_changeFields.add(m_column5[i]);
        m_changeFields.add(m_column6[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

void CMostTunerArrayc03::clear(int maxRows)
{
    if (m_size[MAX_ROWS] == maxRows)
        return;
    m_fields.clear();
    m_setFields.clear();
    m_changeFields.clear();
    int i;
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column0.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column1.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column2.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column3.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column4.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column5.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column6.take(i);
    }
    m_size[MAX_ROWS] = maxRows;
    m_rows = 0;
}

void CMostTunerArrayc17::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostFlagField(0));
        CMostStringField *field1 = new CMostStringField(CHBString(), 8, 0, 0, 0, 63);
        m_column1.push(field1);
        m_column2.push(new CMostByteField(0, sc17Column2Range));
        m_column3.push(new CMostLongField(0, sLongRange));
        m_column4.push(new CMostByteField(0, sc17Column4Range));
        m_column5.push(new CMostWordField(0, sWordRange));
        m_column6.push(new CMostDataField(8));
        m_column7.push(new CMostByteField(0, sc17Column7Range));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
        m_fields.add(m_column4[i]);
        m_fields.add(m_column5[i]);
        m_fields.add(m_column6[i]);
        m_fields.add(m_column7[i]);
    }
    m_setFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_setFields.add(m_column0[i]);
        m_setFields.add(m_column1[i]);
        m_setFields.add(m_column2[i]);
        m_setFields.add(m_column3[i]);
        m_setFields.add(m_column4[i]);
        m_setFields.add(m_column5[i]);
        m_setFields.add(m_column6[i]);
        m_setFields.add(m_column7[i]);
    }
    m_changeFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_changeFields.add(m_column0[i]);
        m_changeFields.add(m_column1[i]);
        m_changeFields.add(m_column2[i]);
        m_changeFields.add(m_column3[i]);
        m_changeFields.add(m_column4[i]);
        m_changeFields.add(m_column5[i]);
        m_changeFields.add(m_column6[i]);
        m_changeFields.add(m_column7[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

void CMostTunerArrayc17::clear(int maxRows)
{
    if (m_size[MAX_ROWS] == maxRows)
        return;
    m_fields.clear();
    m_setFields.clear();
    m_changeFields.clear();
    int i;
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column0.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column1.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column2.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column3.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column4.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column5.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column6.take(i);
    }
    for (i = m_rows - 1; i >= 0; i--) {
        delete m_column7.take(i);
    }
    m_size[MAX_ROWS] = maxRows;
    m_rows = 0;
}
