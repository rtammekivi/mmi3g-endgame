/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CMostArrayPropertyC2EP15CMostConnection=0x08c60388 _ZN17CMostNumberVectorC1Ev=0x08098974 _ZN17CMostStringVectorC1Ev=0x081b8ff4 _ZN15CMostFlagVectorC1Ev=0x081a9694 _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN16CMostStringFieldC1ERK9CHBStringiiiii=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZTV13CMostArray513=0x09547424 _ZN13CMostArray513C1Ev=0x0850ac14 _ZTV13CMostArray512=0x095473b0 _ZN13CMostArray512C1Ev=0x0850acf4 _ZTV13CMostArray505=0x09547134 _ZN13CMostArray505C1Ev=0x0850ade0 _ZTV13CMostArray253=0x09545efc _ZN13CMostArray253C1Ev=0x0850aeb8 _ZTV13CMostArray425=0x095468c0 _ZN13CMostArray425C1Ev=0x0850af90 _ZTV13CMostArray550=0x095476a4 _ZN13CMostArray550C1Ev=0x0850b070 _ZTV13CMostArray520=0x09547508 _ZN13CMostArray520C1Ev=0x0850b160 _ZTV13CMostArray500=0x09546e70 _ZN13CMostArray500C1Ev=0x0850b250 _ZTV13CMostArray421=0x095466fc _ZN13CMostArray421C1Ev=0x0850b34c _ZTV13CMostArray25a=0x09546074 _ZN13CMostArray25aC1Ev=0x0850b43c */
#include "CMostArrayProperties.h"

extern const SMostWordRange sWordRange1 __asm__("d_09a6b9f8");
extern const SMostByteRange sByteRange1 __asm__("d_09a6ba18");
extern const SMostByteRange sByteRange2 __asm__("d_09cdef90");
extern const SMostByteRange sByteRange3 __asm__("d_09cdefa0");
extern const SMostByteRange sByteRange4 __asm__("d_09cdf150");
extern const SMostByteRange sByteRange5 __asm__("d_09cdf160");
extern const SMostByteRange sByteRange6 __asm__("d_09cdf1a0");
extern const SMostByteRange sByteRange7 __asm__("d_09cdf1d0");
extern const SMostByteRange sByteRange8 __asm__("d_09cdf210");
extern const SMostByteRange sByteRange9 __asm__("d_09cdf2d0");
extern const SMostByteRange sByteRange10 __asm__("d_09cdf310");
extern const SMostByteRange sByteRange11 __asm__("d_09cdf320");
extern const SMostByteRange sByteRange12 __asm__("d_09cdf400");
extern const SMostByteRange sByteRange13 __asm__("d_09cdf410");

void CMostArrayc5d::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostByteField(0, sByteRange1));
        m_column1.push(new CMostByteField(0, sByteRange3));
        m_column2.push(new CMostByteField(0, sByteRange2));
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

CMostArray513::CMostArray513()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x513;
    m_size[MAX_ROWS] = 4;
    m_size[COLUMNS] = 3;
    m_1ac = 1;
    m_opTypes = 0x9002;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CMostArray513::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostByteField(0, sByteRange6));
        m_column1.push(new CMostWordField(0, sWordRange1));
        m_column2.push(new CMostWordField(0, sWordRange1));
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

CMostArray512::CMostArray512()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x512;
    m_size[MAX_ROWS] = 10;
    m_size[COLUMNS] = 4;
    m_1ac = 1;
    m_opTypes = 0x9003;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CMostArray512::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostWordField(0, sWordRange1));
        m_column1.push(new CMostWordField(0, sWordRange1));
        m_column2.push(new CMostWordField(0, sWordRange1));
        m_column3.push(new CMostByteField(0, sByteRange1));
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
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

CMostArray505::CMostArray505()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x505;
    m_size[MAX_ROWS] = 10;
    m_size[COLUMNS] = 2;
    m_1ac = 1;
    m_opTypes = 0x9002;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CMostArray505::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostWordField(0, sWordRange1));
        m_column1.push(new CMostByteField(0, sByteRange7));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

CMostArray253::CMostArray253()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x253;
    m_size[MAX_ROWS] = 8;
    m_size[COLUMNS] = 2;
    m_1ac = 1;
    m_opTypes = 0x9002;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CMostArray253::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostByteField(0, sByteRange13));
        m_column1.push(new CMostByteField(0, sByteRange12));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

CMostArray425::CMostArray425()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x425;
    m_size[MAX_ROWS] = 4;
    m_size[COLUMNS] = 2;
    m_1ac = 1;
    m_opTypes = 0x9003;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CMostArray425::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostFlagField(0));
        m_column1.push(new CMostByteField(0, sByteRange9));
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
    }
    m_setFields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_setFields.add(m_column0[i]);
        m_setFields.add(m_column1[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

CMostArray550::CMostArray550()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x550;
    m_size[MAX_ROWS] = 8;
    m_size[COLUMNS] = 3;
    m_1ac = 1;
    m_opTypes = 0x9002;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CMostArray550::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostFlagField(0));
        CMostStringField *field1 = new CMostStringField(CHBString(), 40, 0, 0, 0, 63);
        m_column1.push(field1);
        m_column2.push(new CMostByteField(0, sByteRange4));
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

CMostArray520::CMostArray520()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x520;
    m_size[MAX_ROWS] = 255;
    m_size[COLUMNS] = 4;
    m_1ac = 1;
    m_opTypes = 0x9002;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CMostArray520::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostWordField(0, sWordRange1));
        m_column1.push(new CMostByteField(0, sByteRange5));
        CMostStringField *field2 = new CMostStringField(CHBString(), 10, 0, 0, 0, 63);
        m_column2.push(field2);
        CMostStringField *field3 = new CMostStringField(CHBString(), 7, 0, 0, 0, 63);
        m_column3.push(field3);
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

CMostArray500::CMostArray500()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x500;
    m_size[MAX_ROWS] = 255;
    m_size[COLUMNS] = 5;
    m_1ac = 1;
    m_opTypes = 0x9003;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CMostArray500::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostWordField(0, sWordRange1));
        m_column1.push(new CMostByteField(0, sByteRange8));
        CMostStringField *field2 = new CMostStringField(CHBString(), 10, 0, 0, 0, 63);
        m_column2.push(field2);
        CMostStringField *field3 = new CMostStringField(CHBString(), 7, 0, 0, 0, 63);
        m_column3.push(field3);
        CMostStringField *field4 = new CMostStringField(CHBString(), 40, 0, 0, 0, 63);
        m_column4.push(field4);
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
        m_fields.add(m_column4[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}

CMostArray421::CMostArray421()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x421;
    m_size[MAX_ROWS] = 10;
    m_size[COLUMNS] = 4;
    m_1ac = 1;
    m_opTypes = 0x9007;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CMostArray421::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostByteField(0, sByteRange11));
        CMostStringField *field1 = new CMostStringField(CHBString(), 7, 0, 0, 0, 63);
        m_column1.push(field1);
        CMostStringField *field2 = new CMostStringField(CHBString(), 50, 0, 0, 0, 63);
        m_column2.push(field2);
        m_column3.push(new CMostByteField(0, sByteRange10));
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

CMostArray25a::CMostArray25a()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x25a;
    m_size[MAX_ROWS] = 8;
    m_size[COLUMNS] = 2;
    m_1ac = 1;
    m_opTypes = 0x9002;
    m_fieldRange.set(m_size[MAX_ROWS], 0);
    m_indexRange.set(m_size[MAX_ROWS], 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CMostArray25a::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_size[MAX_ROWS])
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        CMostStringField *field0 = new CMostStringField(CHBString(), 40, 0, 0, 0, 63);
        m_column0.push(field0);
        CMostStringField *field1 = new CMostStringField(CHBString(), 50, 0, 0, 0, 63);
        m_column1.push(field1);
    }
    m_fields.reserve(rows * m_size[COLUMNS]);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_size[COLUMNS], 0);
    m_fieldRange.set(rows * m_size[COLUMNS], 0);
}
