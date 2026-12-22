/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CMostFieldVectorD1Ev=0x0805f374 _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN14CMostLongFieldC1EjRK14SMostLongRange=0x0809cf20 _ZN16CMostStringFieldC1ERK9CHBStringiiiii=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZN23CTVUnclassifiedPropertyC2EP15CMostConnection=0x08186ecc _ZN21CMostSequencePropertyC2EP15CMostConnection=0x08186f54 _ZTV21CTVEpgDetailsFunction=0x0997be74 _ZN21CTVEpgDetailsFunctionC1Ev=0x090230c8 _ZTV23CTVTunedProgramFunction=0x0997ba5c _ZN23CTVTunedProgramFunctionC1Ev=0x09021a50 */
#include "CTVHI01Functions.h"

extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
extern const SMostLongRange sLongRange __asm__("d_09a6b9d8");
extern const SMostByteRange flagRange __asm__("d_09d7d598");
extern const SMostLongRange tunedIdRange __asm__("d_09d7d648");
extern const SMostByteRange muteRange __asm__("d_09d7d638");
extern const SMostByteRange normAreaRange __asm__("d_09d7d628");
extern const SMostByteRange videoFormatRange __asm__("d_09d7d618");
extern const SMostByteRange genreRange __asm__("d_09d7d608");
extern const SMostByteRange formatRange __asm__("d_09d7d5f8");

CTVTunedProgramFunction::CTVTunedProgramFunction()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(0, tunedIdRange)
    , m_field1(CHBString(), 16, 0, 0, 0, 63)
    , m_field2(CHBString(), 16, 0, 0, 0, 63)
    , m_field3(0, sByteRange)
    , m_field4(0, muteRange)
    , m_field5(1, normAreaRange)
    , m_field6(0, videoFormatRange)
    , m_field7(0, sByteRange)
    , m_field8(0, sByteRange)
    , m_field9(0)
    , m_field10(0)
    , m_field11(0)
    , m_field12(0)
    , m_field13(0)
    , m_field14(0, genreRange)
    , m_field15(0, videoFormatRange)
    , m_field16(0, genreRange)
    , m_field17(0, formatRange)
    , m_field18(0, sByteRange)
    , m_field19(0, sByteRange)
    , m_field20(0, sByteRange)
    , m_field21(0, sByteRange)
    , m_field22(CHBString(), 32, 0, 0, 0, 63)
    , m_field23(0, muteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xc06;
    m_fieldCount = 24;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(1);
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
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CTVEpgDetailsFunction::CTVEpgDetailsFunction()
    : CTVUnclassifiedProperty(getMostConnection(getMostDevice()))
    , m_field0(0, sLongRange)
    , m_field1(0, sByteRange)
    , m_field2(CHBString(), 32, 0, 0, 0, 63)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
    , m_field8(0, sByteRange)
    , m_field9(0, flagRange)
    , m_field10(CHBString(), 256, 0, 0, 0, 63)
    , m_field11(CHBString(), 256, 0, 0, 0, 63)
    , m_field12(CHBString(), 256, 0, 0, 0, 63)
    , m_field13(CHBString(), 256, 0, 0, 0, 63)
    , m_field14(CHBString(), 32, 0, 0, 0, 63)
    , m_field15(0, sByteRange)
    , m_field16(0, sByteRange)
    , m_field17(0, sByteRange)
    , m_field18(0, sByteRange)
    , m_field19(0, sByteRange)
    , m_field20(0, sByteRange)
    , m_field21(0, flagRange)
    , m_field22(CHBString(), 256, 0, 0, 0, 63)
    , m_field23(CHBString(), 256, 0, 0, 0, 63)
    , m_field24(CHBString(), 256, 0, 0, 0, 63)
    , m_field25(CHBString(), 256, 0, 0, 0, 63)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0xc0d;
    m_opTypes = 0x9002;
    m_statusFields.setAccess(26);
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
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_requestFields.setAccess(2);
    m_requestFields.add(&m_field0);
    m_requestFields.add(&m_field1);
    m_statusRange.set(26, 0);
    m_requestRange.set(2, 0);
    m_getRange.set(0, 0);
    m_setRange.set(0, 0);
}
