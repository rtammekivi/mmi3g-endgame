/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CMostRecordd20C1Ev=0x08374c38 _ZN14CMostRecord450C1Ev=0x08375160 _ZTV14CMostRecordd20=0x09498fc4 _ZTV14CMostRecord450=0x0949889c _ZN19CMostRecordPropertyC2EP15CMostConnection=0x08c628a0 _ZN17CMostNumberVectorC1Ev=0x08098974 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN20CMostSignedByteFieldC1EiRK20SMostSignedByteRange=0x0809c8cc */
#include "CMostRecordProperties.h"
#include "CMostSettings.h"

extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
extern const SMostSignedByteRange sLevelRange __asm__("d_09cd91f0");

static inline void assign(int &field, const int &value)
{
    field = value;
}

CMostRecordd20::CMostRecordd20()
    : CMostRecordProperty(openMostConnection(getMostDevice(), getMostSettings()->value2(),
                                             getMostSettings()->value3(),
                                             1000,
                                             getMostSettings()->value5(),
                                             getMostSettings()->value11(),
                                             getMostSettings()->value12(),
                                             1000, 2,
                                             getMostSettings()->value15(),
                                             getMostSettings()->value16(),
                                             1000, 2, 1000, 2, 1000, 2,
                                             0, 0,
                                             getMostSettings()->value23(),
                                             getMostSettings()->value24()))
    , m_field0(0, sByteRange)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
{
    m_10 = 1;
    assign(m_e8, 0);
    m_14 = 0;
    m_functionId = 0xd20;
    m_fieldCount = 7;
    m_vector.push(&m_field0);
    m_vector.push(&m_field1);
    m_vector.push(&m_field2);
    m_vector.push(&m_field3);
    m_vector.push(&m_field4);
    m_vector.push(&m_field5);
    m_vector.push(&m_field6);
    m_opTypes = 0x9007;
    m_fields.add(&m_field0);
    m_fields.add(&m_field1);
    m_fields.add(&m_field2);
    m_fields.add(&m_field3);
    m_fields.add(&m_field4);
    m_fields.add(&m_field5);
    m_fields.add(&m_field6);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_changeFields.add(&m_field0);
    m_changeFields.add(&m_field1);
    m_changeFields.add(&m_field2);
    m_changeFields.add(&m_field3);
    m_changeFields.add(&m_field4);
    m_changeFields.add(&m_field5);
    m_changeFields.add(&m_field6);
    m_fieldRange.set(m_fieldCount, 0);
    m_indexRange.set(m_fieldCount, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CMostRecord450::CMostRecord450()
    : CMostRecordProperty(openMostConnection(getMostDevice(), getMostSettings()->value2(),
                                             getMostSettings()->value3(),
                                             1000,
                                             getMostSettings()->value5(),
                                             getMostSettings()->value11(),
                                             getMostSettings()->value12(),
                                             1000, 2,
                                             getMostSettings()->value15(),
                                             getMostSettings()->value16(),
                                             1000, 2, 1000, 2, 1000, 2,
                                             0, 0,
                                             getMostSettings()->value23(),
                                             getMostSettings()->value24()))
    , m_field0(-127, sLevelRange)
    , m_field1(-127, sLevelRange)
    , m_field2(-127, sLevelRange)
    , m_field3(-127, sLevelRange)
    , m_field4(-127, sLevelRange)
    , m_field5(-127, sLevelRange)
    , m_field6(-127, sLevelRange)
{
    m_10 = 1;
    assign(m_e8, 0);
    m_14 = 0;
    m_functionId = 0x450;
    m_fieldCount = 7;
    m_vector.push(&m_field0);
    m_vector.push(&m_field1);
    m_vector.push(&m_field2);
    m_vector.push(&m_field3);
    m_vector.push(&m_field4);
    m_vector.push(&m_field5);
    m_vector.push(&m_field6);
    m_opTypes = 0x9007;
    m_fields.add(&m_field0);
    m_fields.add(&m_field1);
    m_fields.add(&m_field2);
    m_fields.add(&m_field3);
    m_fields.add(&m_field4);
    m_fields.add(&m_field5);
    m_fields.add(&m_field6);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_changeFields.add(&m_field0);
    m_changeFields.add(&m_field1);
    m_changeFields.add(&m_field2);
    m_changeFields.add(&m_field3);
    m_changeFields.add(&m_field4);
    m_changeFields.add(&m_field5);
    m_changeFields.add(&m_field6);
    m_fieldRange.set(m_fieldCount, 0);
    m_indexRange.set(m_fieldCount, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}
