/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CMostSequencePropertyC2EP15CMostConnection=0x08186f54 _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN15CMostShortFieldC1EiRK15SMostShortRange=0x0809cb14 _ZN14CMostLongFieldC1EjRK14SMostLongRange=0x0809cf20 _ZN16CMostStringFieldC1ERK9CHBStringiiiii=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZN14CMostDataFieldC1Ei=0x08c57ec8 _ZN14CMostTextFieldC1Ei=0x0809b8c0 _ZN21CMostTunerSequence200C1Ev=0x084e0f98 _ZTV21CMostTunerSequence200=0x0954185c _ZN21CMostTunerSequence201C1Ev=0x084e1238 _ZTV21CMostTunerSequence201=0x095418cc _ZN21CMostTunerSequencec06C1Ev=0x084e30cc _ZTV21CMostTunerSequencec06=0x09542018 _ZN21CMostTunerSequencec31C1Ev=0x084e40b0 _ZTV21CMostTunerSequencec31=0x095423a0 _ZN21CMostTunerSequenceca5C1Ev=0x084e5c28 _ZTV21CMostTunerSequenceca5=0x095428b8 _ZN21CMostTunerSequencee03C1Ev=0x084e7264 _ZTV21CMostTunerSequencee03=0x09542d68 _ZN21CMostTunerSequencee04C1Ev=0x084e7524 _ZTV21CMostTunerSequencee04=0x09542dd8 _ZN21CMostTunerSequencef0cC1Ev=0x084e9678 _ZTV21CMostTunerSequencef0c=0x095433b0 */
#include "CMostTunerSequences.h"

extern const SMostByteRange s200Field0Range __asm__("d_09cdeee0");
extern const SMostByteRange s200Field1Range __asm__("d_09cdeed0");
extern const SMostByteRange s200Field2Range __asm__("d_09cdeec0");
extern const SMostByteRange s201Field1Range __asm__("d_09cdeea0");
extern const SMostLongRange sLongRange __asm__("d_09a6b9d8");
extern const SMostByteRange s201Field3Range __asm__("d_09cdee90");
extern const SMostWordRange sWordRange __asm__("d_09a6b9f8");
extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
extern const SMostByteRange sc06Field0Range __asm__("d_09cdee20");
extern const SMostByteRange sc31Field7Range __asm__("d_09cded50");
extern const SMostByteRange sca5Field0Range __asm__("d_09cded00");
extern const SMostByteRange se03Field0Range __asm__("d_09cdecb0");
extern const SMostShortRange sShortRange __asm__("d_09a6b9e8");
extern const SMostByteRange sf0cField1Range __asm__("d_09cdebe0");
extern const SMostByteRange sf0cField8Range __asm__("d_09cdebd0");

CMostTunerSequence200::CMostTunerSequence200()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, s200Field0Range)
    , m_field1(0, s200Field1Range)
    , m_field2(0, s200Field2Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x200;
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

CMostTunerSequence201::CMostTunerSequence201()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(CHBString(), 8, 0, 0, 0, 63)
    , m_field1(0, s201Field1Range)
    , m_field2(0, sLongRange)
    , m_field3(0, s201Field3Range)
    , m_field4(0, sWordRange)
    , m_field5(8)
    , m_field6(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x201;
    m_fieldCount = 7;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostTunerSequencec06::CMostTunerSequencec06()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sc06Field0Range)
    , m_field1(0, sLongRange)
    , m_field2(0, sLongRange)
    , m_field3(0, sLongRange)
    , m_field4(0, sLongRange)
    , m_field5(0, sLongRange)
    , m_field6(0, sLongRange)
    , m_field7(0, sLongRange)
    , m_field8(0, sLongRange)
    , m_field9(0, sLongRange)
    , m_field10(0, sLongRange)
    , m_field11(0, sLongRange)
    , m_field12(0, sLongRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xc06;
    m_fieldCount = 13;
    m_opTypes = 0x9003;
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
    m_setFields.setAccess(2);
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
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostTunerSequencec31::CMostTunerSequencec31()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(CHBString(), 1024, 0, 0, 0, 63)
    , m_field1(0, sLongRange)
    , m_field2(CHBString(), 1024, 0, 0, 0, 63)
    , m_field3(CHBString(), 1024, 0, 0, 0, 63)
    , m_field4(CHBString(), 1024, 0, 0, 0, 63)
    , m_field5(CHBString(), 8, 0, 0, 0, 63)
    , m_field6(CHBString(), 1024, 0, 0, 0, 63)
    , m_field7(0, sc31Field7Range)
    , m_field8(CHBString(), 1024, 0, 0, 0, 63)
    , m_field9(CHBString(), 1024, 0, 0, 0, 63)
    , m_field10(CHBString(), 1024, 0, 0, 0, 63)
    , m_field11(1024)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xc31;
    m_fieldCount = 12;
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
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostTunerSequenceca5::CMostTunerSequenceca5()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sca5Field0Range)
    , m_field1(0, sWordRange)
    , m_field2(0, sWordRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xca5;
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

CMostTunerSequencee03::CMostTunerSequencee03()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, se03Field0Range)
    , m_field1(0)
    , m_field2(0)
    , m_field3(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xe03;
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

CMostTunerSequencee04::CMostTunerSequencee04()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0)
    , m_field1(CHBString(), 8, 0, 0, 0, 63)
    , m_field2(0, sWordRange)
    , m_field3(CHBString(), 50, 0, 0, 0, 63)
    , m_field4(CHBString(), 50, 0, 0, 0, 63)
    , m_field5(CHBString(), 50, 0, 0, 0, 63)
    , m_field6(-32768, sShortRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xe04;
    m_fieldCount = 7;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CMostTunerSequencef0c::CMostTunerSequencef0c()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(CHBString(), 8, 0, 0, 0, 63)
    , m_field1(0, sf0cField1Range)
    , m_field2(0, sLongRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sWordRange)
    , m_field5(7)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
    , m_field8(0, sf0cField8Range)
    , m_field9(0)
    , m_field10(0)
    , m_field11(0, sByteRange)
    , m_field12(0, sByteRange)
    , m_field13(0, sByteRange)
    , m_field14(CHBString(), 36, 0, 0, 0, 63)
    , m_field15(CHBString(), 36, 0, 0, 0, 63)
    , m_field16(CHBString(), 36, 0, 0, 0, 63)
    , m_field17(CHBString(), 36, 0, 0, 0, 63)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xf0c;
    m_fieldCount = 18;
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
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}
