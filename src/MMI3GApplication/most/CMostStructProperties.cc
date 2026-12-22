/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CMostStructPropertyC2EP15CMostConnection=0x08186ecc _ZN21CMostSequencePropertyC2EP15CMostConnection=0x08186f54 _ZN16CMostSequence43fC1Ev=0x08189254 _ZTV16CMostSequence43f=0x09403ed8 _ZN16CMostSequence440C1Ev=0x08189de0 _ZTV16CMostSequence440=0x0940404c _ZN16CMostSequencedf4C1Ev=0x081932b4 _ZTV16CMostSequencedf4=0x09405760 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN20CMostSignedLongFieldC1EiRK20SMostSignedLongRange=0x0809cdf4 _ZN20CMostSignedWordFieldC1EiRK20SMostSignedWordRange=0x0809cb14 _ZN20CMostSignedByteFieldC1EiRK20SMostSignedByteRange=0x0809c8cc */
#include "CMostStructProperties.h"

extern const SMostSignedLongRange sSignedLongRange __asm__("d_09a6b9c8");
extern const SMostSignedWordRange sSignedWordRange __asm__("d_09a6b9e8");
extern const SMostWordRange sWordRange __asm__("d_09a6b9f8");
extern const SMostSignedByteRange sSignedByteRange __asm__("d_09a6ba08");
extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
extern const SMostByteRange sByteRangec8c __asm__("d_09a75c8c");
extern const SMostByteRange sByteRangec9c __asm__("d_09a75c9c");
extern const SMostByteRange sByteRangecac __asm__("d_09a75cac");
extern const SMostByteRange sByteRangecbc __asm__("d_09a75cbc");
extern const SMostByteRange sByteRangeccc __asm__("d_09a75ccc");
extern const SMostSignedByteRange sSignedByteRangecdc __asm__("d_09a75cdc");
extern const SMostSignedByteRange sSignedByteRangecec __asm__("d_09a75cec");
extern const SMostByteRange sByteRangecfc __asm__("d_09a75cfc");
extern const SMostByteRange sByteRanged0c __asm__("d_09a75d0c");
extern const SMostByteRange sByteRanged1c __asm__("d_09a75d1c");
extern const SMostByteRange sByteRanged2c __asm__("d_09a75d2c");

CMostSequence43f::CMostSequence43f()
    : CMostStructProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sWordRange)
    , m_field1(0, sWordRange)
    , m_field2(1, sByteRanged2c)
    , m_field3(1, sByteRanged1c)
    , m_field4(0, sByteRanged0c)
    , m_field5(0, sByteRangecfc)
    , m_field6(0, sByteRangecfc)
    , m_field7(-12, sSignedByteRangecec)
    , m_field8(-59, sSignedByteRangecdc)
    , m_field9(-12, sSignedByteRangecec)
    , m_field10(-59, sSignedByteRangecdc)
    , m_field11(-12, sSignedByteRangecec)
    , m_field12(-59, sSignedByteRangecdc)
    , m_field13(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x43f;
    m_opTypes = 0x9003;
    m_statusFields.setAccess(14);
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
    m_setFields.setAccess(14);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_setFields.add(&m_field8);
    m_setFields.add(&m_field9);
    m_setFields.add(&m_field10);
    m_setFields.add(&m_field11);
    m_setFields.add(&m_field12);
    m_setFields.add(&m_field13);
    m_changeFields.setAccess(0);
    m_13c.setAccess(1);
    m_changeRange.set(14, 0);
    m_fieldRange.set(15, 0);
    m_getRange.set(0, 0);
    m_setRange.set(0, 0);
}

CMostSequence440::CMostSequence440()
    : CMostStructProperty(getMostConnection(getMostDevice()))
    , m_field0((int)0x80000000, sSignedLongRange)
    , m_field1((int)0x80000000, sSignedLongRange)
    , m_field2(0, sByteRange)
    , m_field3(10, sByteRangeccc)
    , m_field4(10, sByteRangeccc)
    , m_field5(-32768, sSignedWordRange)
    , m_field6(0, sByteRange)
    , m_field7(-128, sSignedByteRange)
    , m_field8(0, sWordRange)
    , m_field9(1, sByteRangecbc)
    , m_field10(1, sByteRangecac)
    , m_field11(0, sByteRangec9c)
    , m_field12(0, sByteRangec8c)
    , m_field13(0, sByteRangec8c)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x440;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(14);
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
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_13c.setAccess(1);
    m_changeRange.set(14, 0);
    m_fieldRange.set(1, 0);
    m_getRange.set(0, 0);
    m_setRange.set(0, 0);
}

CMostSequencedf4::CMostSequencedf4()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sByteRange)
    , m_field1((int)0x80000000, sSignedLongRange)
    , m_field2(0, sByteRange)
    , m_field3((int)0x80000000, sSignedLongRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xdf4;
    m_fieldCount = 4;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(2);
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
