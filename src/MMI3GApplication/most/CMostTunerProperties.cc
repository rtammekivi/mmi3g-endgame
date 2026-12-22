/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CMostScalarPropertyC2EP15CMostConnection=0x08186f10 _ZN25CMostUnclassifiedPropertyC2EP15CMostConnection=0x08186ecc _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostLongFieldC1EjRK14SMostLongRange=0x0809cf20 _ZN21CMostTunerProperty450C1Ev=0x084e1d74 _ZTV21CMostTunerProperty450=0x09541a8c _ZN21CMostTunerProperty451C1Ev=0x084e1f24 _ZTV21CMostTunerProperty451=0x09541afc _ZN21CMostTunerProperty456C1Ev=0x084e2744 _ZTV21CMostTunerProperty456=0x09541d74 _ZN21CMostTunerPropertyc09C1Ev=0x084e3864 _ZTV21CMostTunerPropertyc09=0x095420f8 _ZN21CMostTunerPropertyc35C1Ev=0x084e45e4 _ZTV21CMostTunerPropertyc35=0x09542410 _ZN21CMostTunerPropertycb4C1Ev=0x084e6bf4 _ZTV21CMostTunerPropertycb4=0x09542b30 _ZN21CMostTunerPropertyf01C1Ev=0x084e83bc _ZTV21CMostTunerPropertyf01=0x09542fbc _ZN21CMostTunerPropertyf0eC1Ev=0x084ea088 _ZTV21CMostTunerPropertyf0e=0x09543490 _ZN21CMostTunerPropertyf11C1Ev=0x084eaa20 _ZTV21CMostTunerPropertyf11=0x095435e0 _ZN21CMostTunerPropertyfa1C1Ev=0x084eb9d0 _ZTV21CMostTunerPropertyfa1=0x09543918 _ZN21CMostTunerPropertyf1cC1Ev=0x084ebb80 _ZTV21CMostTunerPropertyf1c=0x09543988 */
#include "CMostTunerProperties.h"

extern const SMostByteRange sc09Field0Range __asm__("d_09cdee10");
extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
extern const SMostLongRange sLongRange __asm__("d_09a6b9d8");

CMostTunerProperty450::CMostTunerProperty450()
    : CMostScalarProperty(getMostConnection(getMostDevice()))
    , m_field0(0)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x450;
    m_opTypes = 0x9007;
    m_statusFields.add(&m_field0);
    m_setFields.add(&m_field0);
    m_changeFields.add(&m_field0);
    m_changeRange.set(1, 0);
    m_fieldRange.set(1, 0);
    m_getRange.set(1, 0);
    m_setRange.set(1, 0);
}

CMostTunerProperty451::CMostTunerProperty451()
    : CMostScalarProperty(getMostConnection(getMostDevice()))
    , m_field0(0)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x451;
    m_opTypes = 0x9007;
    m_statusFields.add(&m_field0);
    m_setFields.add(&m_field0);
    m_changeFields.add(&m_field0);
    m_changeRange.set(1, 0);
    m_fieldRange.set(1, 0);
    m_getRange.set(1, 0);
    m_setRange.set(1, 0);
}

CMostTunerProperty456::CMostTunerProperty456()
    : CMostScalarProperty(getMostConnection(getMostDevice()))
    , m_field0(0)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x456;
    m_opTypes = 0x9002;
    m_statusFields.add(&m_field0);
    m_changeRange.set(1, 0);
    m_fieldRange.set(1, 0);
    m_getRange.set(1, 0);
    m_setRange.set(1, 0);
}

CMostTunerPropertyc09::CMostTunerPropertyc09()
    : CMostScalarProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sc09Field0Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xc09;
    m_opTypes = 0x9002;
    m_statusFields.add(&m_field0);
    m_changeRange.set(1, 0);
    m_fieldRange.set(1, 0);
    m_getRange.set(1, 0);
    m_setRange.set(1, 0);
}

CMostTunerPropertyc35::CMostTunerPropertyc35()
    : CMostScalarProperty(getMostConnection(getMostDevice()))
    , m_field0(0)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xc35;
    m_opTypes = 0x9007;
    m_statusFields.add(&m_field0);
    m_setFields.add(&m_field0);
    m_changeFields.add(&m_field0);
    m_changeRange.set(1, 0);
    m_fieldRange.set(1, 0);
    m_getRange.set(1, 0);
    m_setRange.set(1, 0);
}

CMostTunerPropertycb4::CMostTunerPropertycb4()
    : CMostScalarProperty(getMostConnection(getMostDevice()))
    , m_field0(0)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xcb4;
    m_opTypes = 0x9007;
    m_statusFields.add(&m_field0);
    m_setFields.add(&m_field0);
    m_changeFields.add(&m_field0);
    m_changeRange.set(1, 0);
    m_fieldRange.set(1, 0);
    m_getRange.set(1, 0);
    m_setRange.set(1, 0);
}

CMostTunerPropertyf01::CMostTunerPropertyf01()
    : CMostScalarProperty(getMostConnection(getMostDevice()))
    , m_field0(0)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xf01;
    m_opTypes = 0x9007;
    m_statusFields.add(&m_field0);
    m_setFields.add(&m_field0);
    m_changeFields.add(&m_field0);
    m_changeRange.set(1, 0);
    m_fieldRange.set(1, 0);
    m_getRange.set(1, 0);
    m_setRange.set(1, 0);
}

CMostTunerPropertyf0e::CMostTunerPropertyf0e()
    : CMostUnclassifiedProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sByteRange)
    , m_field1(0, sByteRange)
    , m_field2(0, sLongRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sLongRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
    , m_field8(0, sLongRange)
    , m_field9(0, sByteRange)
    , m_field10(0, sByteRange)
    , m_field11(0, sLongRange)
    , m_field12(0, sByteRange)
    , m_field13(0, sByteRange)
    , m_field14(0, sLongRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xf0e;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(15);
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
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_13c.setAccess(1);
    m_changeRange.set(15, 0);
    m_fieldRange.set(1, 0);
    m_getRange.set(0, 0);
    m_setRange.set(0, 0);
}

CMostTunerPropertyf11::CMostTunerPropertyf11()
    : CMostScalarProperty(getMostConnection(getMostDevice()))
    , m_field0(0)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xf11;
    m_opTypes = 0x9007;
    m_statusFields.add(&m_field0);
    m_setFields.add(&m_field0);
    m_changeFields.add(&m_field0);
    m_changeRange.set(1, 0);
    m_fieldRange.set(1, 0);
    m_getRange.set(1, 0);
    m_setRange.set(1, 0);
}

CMostTunerPropertyfa1::CMostTunerPropertyfa1()
    : CMostScalarProperty(getMostConnection(getMostDevice()))
    , m_field0(0)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xfa1;
    m_opTypes = 0x9007;
    m_statusFields.add(&m_field0);
    m_setFields.add(&m_field0);
    m_changeFields.add(&m_field0);
    m_changeRange.set(1, 0);
    m_fieldRange.set(1, 0);
    m_getRange.set(1, 0);
    m_setRange.set(1, 0);
}

CMostTunerPropertyf1c::CMostTunerPropertyf1c()
    : CMostScalarProperty(getMostConnection(getMostDevice()))
    , m_field0(0)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xf1c;
    m_opTypes = 0x9007;
    m_statusFields.add(&m_field0);
    m_setFields.add(&m_field0);
    m_changeFields.add(&m_field0);
    m_changeRange.set(1, 0);
    m_fieldRange.set(1, 0);
    m_getRange.set(1, 0);
    m_setRange.set(1, 0);
}
