/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CMostSequencePropertyC2EP15CMostConnection=0x08186f54 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN20CSDARSTmcSequenceF02C1Ev=0x081fa054 _ZN20CSDARSTmcSequenceF51C1Ev=0x081fa2cc _ZTV20CSDARSTmcSequenceF02=0x09418a58 _ZTV20CSDARSTmcSequenceF51=0x09418ac8 */
#pragma interface

#include "CMostSequenceProperties.h"

extern const SMostByteRange sF02Field0Range __asm__("d_09a76dd0");
extern const SMostByteRange sF02Field1Range __asm__("d_09a76dc0");
extern const SMostByteRange sF02Field2Range __asm__("d_09a76db0");
extern const SMostByteRange sF51Field0Range __asm__("d_09a76da0");
extern const SMostByteRange sF51Field1Range __asm__("d_09a76d90");
extern const SMostByteRange sF51Field2Range __asm__("d_09a76d80");
extern const SMostByteRange sF51Field3Range __asm__("d_09a76d70");
extern const SMostByteRange sF51Field4Range __asm__("d_09a76d60");
extern const SMostByteRange sF51Field5Range __asm__("d_09a76d50");
extern const SMostByteRange sF51Field6Range __asm__("d_09a76d40");

class CSDARSTmcSequenceF02 : public CMostSequenceProperty {
public:
    CSDARSTmcSequenceF02();
    virtual ~CSDARSTmcSequenceF02();

private:
    CMostByteField m_field0;
    CMostByteField m_field1;
    CMostByteField m_field2;
};

class CSDARSTmcSequenceF51 : public CMostSequenceProperty {
public:
    CSDARSTmcSequenceF51();
    virtual ~CSDARSTmcSequenceF51();

private:
    CMostByteField m_field0;
    CMostByteField m_field1;
    CMostByteField m_field2;
    CMostByteField m_field3;
    CMostByteField m_field4;
    CMostByteField m_field5;
    CMostByteField m_field6;
};

CSDARSTmcSequenceF02::CSDARSTmcSequenceF02()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sF02Field0Range)
    , m_field1(0, sF02Field1Range)
    , m_field2(0, sF02Field2Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xf02;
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

CSDARSTmcSequenceF51::CSDARSTmcSequenceF51()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sF51Field0Range)
    , m_field1(0, sF51Field1Range)
    , m_field2(0, sF51Field2Range)
    , m_field3(0, sF51Field3Range)
    , m_field4(0, sF51Field4Range)
    , m_field5(0, sF51Field5Range)
    , m_field6(0, sF51Field6Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xf51;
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
