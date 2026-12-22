/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CMostMethodBase501C2EP15CMostConnection=0x08c64c20 _ZN14CMostMethod254C1Ev=0x0818d214 _ZTV14CMostMethod254=0x09404744 _ZN14CMostMethod255C1Ev=0x0818d8dc _ZTV14CMostMethod255=0x094047d8 _ZN14CMostMethoddf2C1Ev=0x08196fd0 _ZTV14CMostMethoddf2=0x09406430 _ZN14CMostMethoddf3C1Ev=0x08197698 _ZTV14CMostMethoddf3=0x094064c4 _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN14CMostLongFieldC1EjRK14SMostLongRange=0x0809cf20 _ZN20CMostSignedWordFieldC1EiRK20SMostSignedWordRange=0x0809cb14 _ZN16CMostStreamFieldC1Ei=0x0809b8c0 _ZN16CMostStringFieldC1ERK9CHBStringiiiii=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 */
#include "CMostRowMethods.h"

extern const SMostLongRange sLongRange __asm__("d_09a6b9d8");
extern const SMostSignedWordRange sSignedWordRange __asm__("d_09a6b9e8");
extern const SMostWordRange sWordRange __asm__("d_09a6b9f8");
extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
extern const SMostByteRange sByteRangebec __asm__("d_09a75bec");
extern const SMostByteRange sByteRangebfc __asm__("d_09a75bfc");
extern const SMostByteRange sByteRangec7c __asm__("d_09a75c7c");

CMostMethod254::CMostMethod254()
    : CMostMethodBase501(openMostConnection(getMostDevice(), getMostSettings()->value2(), getMostSettings()->value3(), 0, 0, getMostSettings()->value11(),
                                            getMostSettings()->value12(),
                                            getMostSettings()->value13(),
                                            getMostSettings()->value14(),
                                            getMostSettings()->value15(),
                                            getMostSettings()->value16(),
                                            0, 0, 0, 0, getMostSettings()->value21(), getMostSettings()->value22(), 0, 0,
                                            getMostSettings()->value23(), getMostSettings()->value24()))
    , m_field0(-32768, sSignedWordRange)
    , m_field1(1024)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRangec7c)
    , m_field4(2048)
{
    m_10 = 1;
    m_14 = 0;
    assign(m_190, 0);
    m_functionId = 0x254;
    assign(m_174, 0);
    m_opTypes = 0xb704;
    m_startFields.setAccess(3);
    m_startFields.add(&m_field2);
    m_startFields.add(&m_field3);
    m_startFields.add(&m_field4);
    m_resultFields.setAccess(0);
    m_resultAckFields.setAccess(1);
    m_resultAckFields.add(&m_field1);
    m_errorFields.setAccess(0);
    m_startRange.set(3, 0);
    m_resultRange.set(0, 0);
    m_resultRange.set(1, 0);
    m_errorRange.set(0, 0);
}

CMostMethod255::CMostMethod255()
    : CMostMethodBase501(openMostConnection(getMostDevice(), getMostSettings()->value2(), getMostSettings()->value3(), 0, 0, getMostSettings()->value11(),
                                            getMostSettings()->value12(),
                                            getMostSettings()->value13(),
                                            getMostSettings()->value14(),
                                            getMostSettings()->value15(),
                                            getMostSettings()->value16(),
                                            0, 0, 0, 0, getMostSettings()->value21(), getMostSettings()->value22(), 0, 0,
                                            getMostSettings()->value23(), getMostSettings()->value24()))
    , m_field0(-32768, sSignedWordRange)
    , m_field1(1024)
    , m_field2(CHBString(), 255, 0, 0, 0, 63)
    , m_field3(CHBString(), 255, 0, 0, 0, 63)
    , m_field4(0)
{
    m_10 = 1;
    m_14 = 0;
    assign(m_190, 0);
    m_functionId = 0x255;
    assign(m_174, 0);
    m_opTypes = 0xb704;
    m_startFields.setAccess(3);
    m_startFields.add(&m_field2);
    m_startFields.add(&m_field3);
    m_startFields.add(&m_field4);
    m_resultFields.setAccess(0);
    m_resultAckFields.setAccess(1);
    m_resultAckFields.add(&m_field1);
    m_errorFields.setAccess(0);
    m_startRange.set(3, 0);
    m_resultRange.set(0, 0);
    m_resultRange.set(1, 0);
    m_errorRange.set(0, 0);
}

CMostMethoddf2::CMostMethoddf2()
    : CMostMethodBase501(openMostConnection(getMostDevice(), getMostSettings()->value2(), getMostSettings()->value3(), 0, 0, getMostSettings()->value11(),
                                            getMostSettings()->value12(),
                                            getMostSettings()->value13(),
                                            getMostSettings()->value14(),
                                            getMostSettings()->value15(),
                                            getMostSettings()->value16(),
                                            0, 0, 0, 0, getMostSettings()->value21(), getMostSettings()->value22(), 0, 0,
                                            getMostSettings()->value23(), getMostSettings()->value24()))
    , m_field0(-32768, sSignedWordRange)
    , m_field1(0, sByteRange)
    , m_field2(1024)
    , m_field3(1024)
    , m_field4(0, sByteRangebfc)
{
    m_10 = 1;
    m_14 = 0;
    assign(m_190, 0);
    m_functionId = 0xdf2;
    assign(m_174, 0);
    m_opTypes = 0xbf04;
    m_startFields.setAccess(2);
    m_startFields.add(&m_field1);
    m_startFields.add(&m_field3);
    m_resultFields.setAccess(0);
    m_resultAckFields.setAccess(2);
    m_resultAckFields.add(&m_field1);
    m_resultAckFields.add(&m_field2);
    m_errorFields.setAccess(0);
    m_startRange.set(2, 0);
    m_resultRange.set(0, 0);
    m_resultRange.set(2, 0);
    m_errorRange.set(0, 0);
}

CMostMethoddf3::CMostMethoddf3()
    : CMostMethodBase501(openMostConnection(getMostDevice(), getMostSettings()->value2(), getMostSettings()->value3(), 0, 0, getMostSettings()->value11(),
                                            getMostSettings()->value12(),
                                            getMostSettings()->value13(),
                                            getMostSettings()->value14(),
                                            getMostSettings()->value15(),
                                            getMostSettings()->value16(),
                                            0, 0, 0, 0, getMostSettings()->value21(), getMostSettings()->value22(), 0, 0,
                                            getMostSettings()->value23(), getMostSettings()->value24()))
    , m_field0(0, sWordRange)
    , m_field1(0, sLongRange)
    , m_field2(0, sLongRange)
    , m_field3(0, sLongRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRangebec)
    , m_field6(0, sLongRange)
    , m_field7(4005)
    , m_field8(0, sLongRange)
    , m_field9(0, sLongRange)
    , m_field10(0, sByteRange)
    , m_field11(4005)
{
    m_10 = 1;
    m_14 = 0;
    assign(m_190, 0);
    m_functionId = 0xdf3;
    assign(m_174, 0);
    m_opTypes = 0xbf04;
    m_startFields.setAccess(6);
    m_startFields.add(&m_field1);
    m_startFields.add(&m_field2);
    m_startFields.add(&m_field8);
    m_startFields.add(&m_field9);
    m_startFields.add(&m_field10);
    m_startFields.add(&m_field11);
    m_resultFields.setAccess(0);
    m_resultAckFields.setAccess(7);
    m_resultAckFields.add(&m_field1);
    m_resultAckFields.add(&m_field2);
    m_resultAckFields.add(&m_field3);
    m_resultAckFields.add(&m_field4);
    m_resultAckFields.add(&m_field5);
    m_resultAckFields.add(&m_field6);
    m_resultAckFields.add(&m_field7);
    m_errorFields.setAccess(0);
    m_startRange.set(6, 0);
    m_resultRange.set(0, 0);
    m_resultRange.set(7, 0);
    m_errorRange.set(0, 0);
}
