/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CMostRecordPropertyC2EP15CMostConnection=0x08c628a0 _ZN17CMostNumberVectorC1Ev=0x08098974 _ZN15CMostFlagVectorC1Ev=0x081a9694 _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN14CMostLongFieldC1EjRK14SMostLongRange=0x0809cf20 _ZTV14CMostRecord605=0x09547fec _ZN14CMostRecord605C1Ev=0x0850c008 _ZTV14CMostRecord254=0x09545f70 _ZN14CMostRecord254C1Ev=0x0850c728 _ZTV14CMostRecord117=0x09545b5c _ZN14CMostRecord117C1Ev=0x0850ca58 _ZTV14CMostRecord107=0x09545770 _ZN14CMostRecord107C1Ev=0x0850cdb0 _ZTV14CMostRecord558=0x09547b24 _ZN14CMostRecord558C1Ev=0x0850d108 _ZTV14CMostRecord462=0x09546cb0 _ZN14CMostRecord462C1Ev=0x0850d2e0 _ZTV19CMostEmptyRecord107=0x099859e8 _ZN19CMostEmptyRecord107C1Ev=0x0904fe90 */
#include "CMostRecordProperties.h"

extern const SMostWordRange sWordRange __asm__("d_09a6b9f8");
extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
extern const SMostLongRange sLongRange __asm__("d_09a6b9d8");

CMostRecord605::CMostRecord605()
    : CMostRecordProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sLongRange)
    , m_field1(0, sLongRange)
    , m_field2(0, sLongRange)
    , m_field3(0, sLongRange)
    , m_field4(0, sLongRange)
    , m_field5(0, sLongRange)
    , m_field6(0, sLongRange)
    , m_field7(0, sLongRange)
    , m_field8(0, sLongRange)
    , m_field9(0, sLongRange)
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x605;
    m_fieldCount = 10;
    m_vector.push(&m_field0);
    m_vector.push(&m_field1);
    m_vector.push(&m_field2);
    m_vector.push(&m_field3);
    m_vector.push(&m_field4);
    m_vector.push(&m_field5);
    m_vector.push(&m_field6);
    m_vector.push(&m_field7);
    m_vector.push(&m_field8);
    m_vector.push(&m_field9);
    m_opTypes = 0x9002;
    m_fields.add(&m_field0);
    m_fields.add(&m_field1);
    m_fields.add(&m_field2);
    m_fields.add(&m_field3);
    m_fields.add(&m_field4);
    m_fields.add(&m_field5);
    m_fields.add(&m_field6);
    m_fields.add(&m_field7);
    m_fields.add(&m_field8);
    m_fields.add(&m_field9);
    m_fieldRange.set(m_fieldCount, 0);
    m_indexRange.set(m_fieldCount, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostRecord254::CMostRecord254()
    : CMostRecordProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sWordRange)
    , m_field1(0, sWordRange)
    , m_field2(0, sWordRange)
    , m_field3(0, sWordRange)
    , m_field4(0, sWordRange)
    , m_field5(0, sWordRange)
    , m_field6(0, sWordRange)
    , m_field7(0, sWordRange)
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x254;
    m_fieldCount = 8;
    m_vector.push(&m_field0);
    m_vector.push(&m_field1);
    m_vector.push(&m_field2);
    m_vector.push(&m_field3);
    m_vector.push(&m_field4);
    m_vector.push(&m_field5);
    m_vector.push(&m_field6);
    m_vector.push(&m_field7);
    m_opTypes = 0x9002;
    m_fields.add(&m_field0);
    m_fields.add(&m_field1);
    m_fields.add(&m_field2);
    m_fields.add(&m_field3);
    m_fields.add(&m_field4);
    m_fields.add(&m_field5);
    m_fields.add(&m_field6);
    m_fields.add(&m_field7);
    m_fieldRange.set(m_fieldCount, 0);
    m_indexRange.set(m_fieldCount, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostRecord117::CMostRecord117()
    : CMostRecordProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sByteRange)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
    , m_field8(0, sByteRange)
    , m_field9(0, sByteRange)
    , m_field10(0, sByteRange)
    , m_field11(0, sByteRange)
    , m_field12(0, sByteRange)
    , m_field13(0, sByteRange)
    , m_field14(0, sByteRange)
    , m_field15(0, sByteRange)
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x117;
    m_fieldCount = 16;
    m_vector.push(&m_field0);
    m_vector.push(&m_field1);
    m_vector.push(&m_field2);
    m_vector.push(&m_field3);
    m_vector.push(&m_field4);
    m_vector.push(&m_field5);
    m_vector.push(&m_field6);
    m_vector.push(&m_field7);
    m_vector.push(&m_field8);
    m_vector.push(&m_field9);
    m_vector.push(&m_field10);
    m_vector.push(&m_field11);
    m_vector.push(&m_field12);
    m_vector.push(&m_field13);
    m_vector.push(&m_field14);
    m_vector.push(&m_field15);
    m_opTypes = 0x9002;
    m_fields.add(&m_field0);
    m_fields.add(&m_field1);
    m_fields.add(&m_field2);
    m_fields.add(&m_field3);
    m_fields.add(&m_field4);
    m_fields.add(&m_field5);
    m_fields.add(&m_field6);
    m_fields.add(&m_field7);
    m_fields.add(&m_field8);
    m_fields.add(&m_field9);
    m_fields.add(&m_field10);
    m_fields.add(&m_field11);
    m_fields.add(&m_field12);
    m_fields.add(&m_field13);
    m_fields.add(&m_field14);
    m_fields.add(&m_field15);
    m_fieldRange.set(m_fieldCount, 0);
    m_indexRange.set(m_fieldCount, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostRecord107::CMostRecord107()
    : CMostRecordProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sByteRange)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
    , m_field8(0, sByteRange)
    , m_field9(0, sByteRange)
    , m_field10(0, sByteRange)
    , m_field11(0, sByteRange)
    , m_field12(0, sByteRange)
    , m_field13(0, sByteRange)
    , m_field14(0, sByteRange)
    , m_field15(0, sByteRange)
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x107;
    m_fieldCount = 16;
    m_vector.push(&m_field0);
    m_vector.push(&m_field1);
    m_vector.push(&m_field2);
    m_vector.push(&m_field3);
    m_vector.push(&m_field4);
    m_vector.push(&m_field5);
    m_vector.push(&m_field6);
    m_vector.push(&m_field7);
    m_vector.push(&m_field8);
    m_vector.push(&m_field9);
    m_vector.push(&m_field10);
    m_vector.push(&m_field11);
    m_vector.push(&m_field12);
    m_vector.push(&m_field13);
    m_vector.push(&m_field14);
    m_vector.push(&m_field15);
    m_opTypes = 0x9002;
    m_fields.add(&m_field0);
    m_fields.add(&m_field1);
    m_fields.add(&m_field2);
    m_fields.add(&m_field3);
    m_fields.add(&m_field4);
    m_fields.add(&m_field5);
    m_fields.add(&m_field6);
    m_fields.add(&m_field7);
    m_fields.add(&m_field8);
    m_fields.add(&m_field9);
    m_fields.add(&m_field10);
    m_fields.add(&m_field11);
    m_fields.add(&m_field12);
    m_fields.add(&m_field13);
    m_fields.add(&m_field14);
    m_fields.add(&m_field15);
    m_fieldRange.set(m_fieldCount, 0);
    m_indexRange.set(m_fieldCount, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostRecord558::CMostRecord558()
    : CMostRecordProperty(getMostConnection(getMostDevice()))
    , m_field0(0)
    , m_field1(0)
    , m_field2(0)
    , m_field3(0)
    , m_field4(0)
    , m_field5(0)
    , m_field6(0)
    , m_field7(0)
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x558;
    m_fieldCount = 8;
    m_vector.push(&m_field0);
    m_vector.push(&m_field1);
    m_vector.push(&m_field2);
    m_vector.push(&m_field3);
    m_vector.push(&m_field4);
    m_vector.push(&m_field5);
    m_vector.push(&m_field6);
    m_vector.push(&m_field7);
    m_opTypes = 0x9002;
    m_fields.add(&m_field0);
    m_fields.add(&m_field1);
    m_fields.add(&m_field2);
    m_fields.add(&m_field3);
    m_fields.add(&m_field4);
    m_fields.add(&m_field5);
    m_fields.add(&m_field6);
    m_fields.add(&m_field7);
    m_fieldRange.set(m_fieldCount, 0);
    m_indexRange.set(m_fieldCount, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostRecord462::CMostRecord462()
    : CMostRecordProperty(getMostConnection(getMostDevice()))
    , m_field0(0)
    , m_field1(0)
    , m_field2(0)
    , m_field3(0)
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x462;
    m_fieldCount = 4;
    m_vector.push(&m_field0);
    m_vector.push(&m_field1);
    m_vector.push(&m_field2);
    m_vector.push(&m_field3);
    m_opTypes = 0x9002;
    m_fields.add(&m_field0);
    m_fields.add(&m_field1);
    m_fields.add(&m_field2);
    m_fields.add(&m_field3);
    m_fieldRange.set(m_fieldCount, 0);
    m_indexRange.set(m_fieldCount, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostEmptyRecord107::CMostEmptyRecord107()
    : CMostRecordProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x107;
    m_fieldCount = 0;
    m_opTypes = 0x9002;
    m_fieldRange.set(const_cast<volatile int &>(m_fieldCount), 0);
    m_indexRange.set(m_fieldCount, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}
