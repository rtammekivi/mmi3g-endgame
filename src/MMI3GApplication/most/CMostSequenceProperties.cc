/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CMostSequencePropertyC2EP15CMostConnection=0x08186f54 _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN16CMostStringFieldC1ERK9CHBStringiiiii=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZN16CMostSequence424C1Ev=0x08501cf4 _ZTV16CMostSequence424=0x09546850 _ZN16CMostSequence466C1Ev=0x08502f3c _ZTV16CMostSequence466=0x09546d20 _ZN16CMostSequence490C1Ev=0x08503178 _ZTV16CMostSequence490=0x09546d90 _ZN16CMostSequence491C1Ev=0x08503420 _ZTV16CMostSequence491=0x09546e00 _ZN16CMostSequence510C1Ev=0x08504e14 _ZTV16CMostSequence510=0x095472d0 _ZN16CMostSequence511C1Ev=0x085050ac _ZTV16CMostSequence511=0x09547340 _ZN16CMostSequence514C1Ev=0x085053c8 _ZTV16CMostSequence514=0x09547498 _ZN16CMostSequencec4fC1Ev=0x08508bbc _ZTV16CMostSequencec4f=0x09548344 _ZN16CMostSequencec50C1Ev=0x08508f1c _ZTV16CMostSequencec50=0x095483b4 _ZN16CMostSequencec52C1Ev=0x08509468 _ZTV16CMostSequencec52=0x095484b8 _ZN16CMostSequencec54C1Ev=0x08509724 _ZTV16CMostSequencec54=0x09548528 */
#include "CMostSequenceProperties.h"

extern const SMostWordRange sWordRange __asm__("d_09a6b9f8");
extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
extern const SMostByteRange s424Field1Range __asm__("d_09cdf2e0");
extern const SMostByteRange s490Field0Range __asm__("d_09cdf280");
extern const SMostByteRange s490Field1Range __asm__("d_09cdf270");
extern const SMostWordRange s490Field2Range __asm__("d_09cdf260");
extern const SMostByteRange s491Field0Range __asm__("d_09cdf240");
extern const SMostByteRange s491Field1Range __asm__("d_09cdf230");
extern const SMostByteRange s491Field3Range __asm__("d_09cdf220");
extern const SMostByteRange s514Field0Range __asm__("d_09cdf180");
extern const SMostByteRange s514Field1Range __asm__("d_09cdf170");
extern const SMostByteRange sC4fField0Range __asm__("d_09cdf090");
extern const SMostByteRange sC4fField2Range __asm__("d_09cdf080");
extern const SMostByteRange sC4fField4Range __asm__("d_09cdf070");
extern const SMostByteRange sC4fField5Range __asm__("d_09cdf060");
extern const SMostByteRange sC50Field0Range __asm__("d_09cdf040");
extern const SMostByteRange sC50Field1Range __asm__("d_09cdf030");
extern const SMostByteRange sC50Field2Range __asm__("d_09cdf020");
extern const SMostByteRange sC52Field0Range __asm__("d_09cdeff0");
extern const SMostByteRange sC52Field1Range __asm__("d_09cdefe0");
extern const SMostByteRange sC52Field3Range __asm__("d_09cdefd0");
extern const SMostByteRange sC54Field0Range __asm__("d_09cdefc0");
extern const SMostByteRange sC54Field1Range __asm__("d_09cdefb0");

CMostSequence424::CMostSequence424()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(CHBString(), 40, 0, 0, 0, 63)
    , m_field1(0, s424Field1Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x424;
    m_fieldCount = 2;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostSequence466::CMostSequence466()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sByteRange)
    , m_field1(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x466;
    m_fieldCount = 2;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostSequence490::CMostSequence490()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, s490Field0Range)
    , m_field1(0, s490Field1Range)
    , m_field2(1999, s490Field2Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x490;
    m_fieldCount = 3;
    m_opTypes = 0x9007;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_changeFields.setAccess(2);
    m_changeFields.add(&m_field0);
    m_changeFields.add(&m_field1);
    m_changeFields.add(&m_field2);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostSequence491::CMostSequence491()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, s491Field0Range)
    , m_field1(0, s491Field1Range)
    , m_field2(0, s491Field1Range)
    , m_field3(0, s491Field3Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x491;
    m_fieldCount = 4;
    m_opTypes = 0x9007;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_changeFields.setAccess(2);
    m_changeFields.add(&m_field0);
    m_changeFields.add(&m_field1);
    m_changeFields.add(&m_field2);
    m_changeFields.add(&m_field3);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostSequence510::CMostSequence510()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sWordRange)
    , m_field1(0, sWordRange)
    , m_field2(0, sWordRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x510;
    m_fieldCount = 3;
    m_opTypes = 0x9007;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_changeFields.setAccess(2);
    m_changeFields.add(&m_field0);
    m_changeFields.add(&m_field1);
    m_changeFields.add(&m_field2);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostSequence511::CMostSequence511()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sWordRange)
    , m_field1(0, sWordRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(CHBString(), 0, 0, 0, 0, 63)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x511;
    m_fieldCount = 5;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostSequence514::CMostSequence514()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, s514Field0Range)
    , m_field1(0, s514Field1Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x514;
    m_fieldCount = 2;
    m_opTypes = 0x9007;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_changeFields.setAccess(2);
    m_changeFields.add(&m_field0);
    m_changeFields.add(&m_field1);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostSequencec4f::CMostSequencec4f()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sC4fField0Range)
    , m_field1(CHBString(), 40, 0, 0, 0, 63)
    , m_field2(0, sC4fField2Range)
    , m_field3(0)
    , m_field4(0, sC4fField4Range)
    , m_field5(0, sC4fField5Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xc4f;
    m_fieldCount = 6;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostSequencec50::CMostSequencec50()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sC50Field0Range)
    , m_field1(0, sC50Field1Range)
    , m_field2(0, sC50Field2Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xc50;
    m_fieldCount = 3;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostSequencec52::CMostSequencec52()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sC52Field0Range)
    , m_field1(0, sC52Field1Range)
    , m_field2(0)
    , m_field3(0, sC52Field3Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xc52;
    m_fieldCount = 4;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(1);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostSequencec54::CMostSequencec54()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sC54Field0Range)
    , m_field1(0, sC54Field1Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xc54;
    m_fieldCount = 2;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(1);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}
