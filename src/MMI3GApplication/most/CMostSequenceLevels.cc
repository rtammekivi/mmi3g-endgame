/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CMostSequenced19C1Ev=0x08372220 _ZTV16CMostSequenced19=0x09498bd4 _ZN21CMostSequencePropertyC2EP15CMostConnection=0x08186f54 _ZN20CMostSignedWordFieldC1EiRK20SMostSignedWordRange=0x0809cb14 _ZN20CMostSignedByteFieldC1EiRK20SMostSignedByteRange=0x0809c8cc */
#include "CMostSequenceProperties.h"
#include "CMostSettings.h"

extern const SMostSignedWordRange sLevelRange __asm__("d_09a6b9e8");
extern const SMostSignedByteRange sSignedByteRange __asm__("d_09a6ba08");

static inline void assign(int &field, const int &value)
{
    field = value;
}

CMostSequenced19::CMostSequenced19()
    : CMostSequenceProperty(openMostConnection(getMostDevice(), getMostSettings()->value2(),
                                               getMostSettings()->value3(),
                                               5000,
                                               getMostSettings()->value5(),
                                               getMostSettings()->value11(),
                                               getMostSettings()->value12(),
                                               1000, 0,
                                               getMostSettings()->value15(),
                                               getMostSettings()->value16(),
                                               1000, 0, 1000, 0, 1000,
                                               0, 0, 0,
                                               getMostSettings()->value23(),
                                               getMostSettings()->value24()))
    , m_field0(-32768, sLevelRange)
    , m_field1(-32768, sLevelRange)
    , m_field2(-32768, sLevelRange)
    , m_field3(-128, sSignedByteRange)
    , m_field4(-128, sSignedByteRange)
    , m_field5(-128, sSignedByteRange)
    , m_field6(-128, sSignedByteRange)
    , m_field7(-128, sSignedByteRange)
    , m_field8(-128, sSignedByteRange)
    , m_field9(-128, sSignedByteRange)
    , m_field10(-128, sSignedByteRange)
    , m_field11(-128, sSignedByteRange)
    , m_field12(-128, sSignedByteRange)
    , m_field13(-128, sSignedByteRange)
    , m_field14(-128, sSignedByteRange)
    , m_field15(-128, sSignedByteRange)
    , m_field16(-128, sSignedByteRange)
    , m_field17(-128, sSignedByteRange)
    , m_field18(-128, sSignedByteRange)
    , m_field19(-128, sSignedByteRange)
    , m_field20(-128, sSignedByteRange)
    , m_field21(-128, sSignedByteRange)
    , m_field22(-128, sSignedByteRange)
    , m_field23(-128, sSignedByteRange)
    , m_field24(-128, sSignedByteRange)
    , m_field25(-128, sSignedByteRange)
    , m_field26(-128, sSignedByteRange)
{
    m_10 = 1;
    m_14 = 0;
    assign(m_e8, 0);
    m_functionId = 0xd19;
    m_fieldCount = 27;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_statusFields.add(&m_field11);
    m_statusFields.add(&m_field12);
    m_statusFields.add(&m_field13);
    m_statusFields.add(&m_field14);
    m_statusFields.add(&m_field15);
    m_statusFields.add(&m_field16);
    m_statusFields.add(&m_field17);
    m_statusFields.add(&m_field18);
    m_statusFields.add(&m_field19);
    m_statusFields.add(&m_field20);
    m_statusFields.add(&m_field21);
    m_statusFields.add(&m_field22);
    m_statusFields.add(&m_field23);
    m_statusFields.add(&m_field24);
    m_statusFields.add(&m_field25);
    m_statusFields.add(&m_field26);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}
