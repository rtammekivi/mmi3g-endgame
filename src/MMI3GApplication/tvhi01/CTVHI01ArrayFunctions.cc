/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CMostArrayPropertyC2EP15CMostConnection=0x08c60388 _ZN18CMostArrayPropertyD2Ev=0x08c603d4 _ZdlPv=0x0807e414 _ZN17CMostNumberVectorC1Ev=0x08098974 _ZN17CMostStringVectorC1Ev=0x081b8ff4 _ZN15CMostFlagVectorC1Ev=0x081a9694 _ZN16CMostFieldVectorD2Ev=0x0805f374 _ZN16CMostFieldVectorD1Ev=0x0805f374 _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN14CMostLongFieldC1EjRK14SMostLongRange=0x0809cf20 _ZN16CMostStringFieldC1ERK9CHBStringiiiii=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZTV18CTVEpgListFunction=0x0997be00 _ZN18CTVEpgListFunctionC1Ev=0x090245c4 _ZN18CTVEpgListFunctionD1Ev=0x090251e8 _ZN18CTVEpgListFunctionD0Ev=0x09024e20 _ZN22CTVProgramListFunctionC1Ev=0x09024710 _ZN22CTVProgramListFunctionD1Ev=0x0902570c _ZN22CTVProgramListFunctionD0Ev=0x090255a8 _ZTV11CTVArray207=0x0997b61c _ZN11CTVArray207C1Ev=0x09024810 _ZN11CTVArray207D1Ev=0x09025b30 _ZN11CTVArray207D0Ev=0x09025868 _ZTV22CTVProgramListFunction=0x0997b954 */
#include "CTVHI01Functions.h"

extern const SMostWordRange sWordRange __asm__("d_09a6b9f8");
extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
extern const SMostLongRange sLongRange __asm__("d_09a6b9d8");
extern const SMostLongRange programIdRange __asm__("d_09d7d678");
extern const SMostByteRange programAreaRange __asm__("d_09d7d668");

CTVEpgListFunction::CTVEpgListFunction()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0xc0c;
    m_maxRows = 200;
    m_columns = 13;
    m_1ac = 1;
    m_opTypes = 0x9002;
    m_fieldRange.set(m_maxRows, 0);
    m_indexRange.set(m_maxRows, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CTVEpgListFunction::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_maxRows)
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostLongField(0, sLongRange));
        m_column1.push(new CMostByteField(0, sByteRange));
        CMostStringField *field2 = new CMostStringField(CHBString(), 16, 0, 0, 0, 63);
        m_column2.push(field2);
        CMostStringField *field3 = new CMostStringField(CHBString(), 32, 0, 0, 0, 63);
        m_column3.push(field3);
        m_column4.push(new CMostByteField(0, sByteRange));
        m_column5.push(new CMostByteField(0, sByteRange));
        m_column6.push(new CMostByteField(0, sByteRange));
        m_column7.push(new CMostByteField(0, sByteRange));
        CMostStringField *field8 = new CMostStringField(CHBString(), 32, 0, 0, 0, 63);
        m_column8.push(field8);
        m_column9.push(new CMostByteField(0, sByteRange));
        m_column10.push(new CMostByteField(0, sByteRange));
        m_column11.push(new CMostByteField(0, sByteRange));
        m_column12.push(new CMostByteField(0, sByteRange));
    }
    m_fields.reserve(rows * m_columns);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
        m_fields.add(m_column4[i]);
        m_fields.add(m_column5[i]);
        m_fields.add(m_column6[i]);
        m_fields.add(m_column7[i]);
        m_fields.add(m_column8[i]);
        m_fields.add(m_column9[i]);
        m_fields.add(m_column10[i]);
        m_fields.add(m_column11[i]);
        m_fields.add(m_column12[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_columns, 0);
    m_fieldRange.set(rows * m_columns, 0);
}

CTVProgramListFunction::CTVProgramListFunction()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0xc04;
    m_maxRows = 200;
    setPartial(1);
    m_columns = 4;
    m_1ac = 1;
    m_opTypes = 0x9002;
    m_fieldRange.set(m_maxRows, 0);
    m_indexRange.set(m_maxRows, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CTVProgramListFunction::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_maxRows)
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostLongField(0, programIdRange));
        CMostStringField *field1 = new CMostStringField(CHBString(), 16, 0, 0, 0, 63);
        m_column1.push(field1);
        m_column2.push(new CMostByteField(0, sByteRange));
        m_column3.push(new CMostByteField(1, programAreaRange));
    }
    m_fields.reserve(rows * m_columns);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_columns, 0);
    m_fieldRange.set(rows * m_columns, 0);
}

CTVArray207::CTVArray207()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x207;
    m_maxRows = 200;
    m_columns = 9;
    m_1ac = 1;
    m_opTypes = 0x9002;
    m_fieldRange.set(m_maxRows, 0);
    m_indexRange.set(m_maxRows, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

void CTVArray207::resize(unsigned rows)
{
    if (rows <= m_rows || rows > m_maxRows)
        return;
    int i;
    for (i = m_rows; i < (int)rows; i++) {
        m_column0.push(new CMostWordField(0, sWordRange));
        CMostStringField *field1 = new CMostStringField(CHBString(), 10, 0, 0, 0, 63);
        m_column1.push(field1);
        m_column2.push(new CMostByteField(0, sByteRange));
        m_column3.push(new CMostByteField(0, sByteRange));
        CMostStringField *field4 = new CMostStringField(CHBString(), 2, 0, 0, 0, 63);
        m_column4.push(field4);
        m_column5.push(new CMostFlagField(0));
        m_column6.push(new CMostByteField(0, sByteRange));
        m_column7.push(new CMostByteField(0, sByteRange));
        m_column8.push(new CMostByteField(0, sByteRange));
    }
    m_fields.reserve(rows * m_columns);
    for (i = m_rows; i < (int)rows; i++) {
        m_fields.add(m_column0[i]);
        m_fields.add(m_column1[i]);
        m_fields.add(m_column2[i]);
        m_fields.add(m_column3[i]);
        m_fields.add(m_column4[i]);
        m_fields.add(m_column5[i]);
        m_fields.add(m_column6[i]);
        m_fields.add(m_column7[i]);
        m_fields.add(m_column8[i]);
    }
    m_rows = rows;
    m_indexRange.set(rows * m_columns, 0);
    m_fieldRange.set(rows * m_columns, 0);
}
