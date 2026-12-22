/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CMostMethodBase501C2EP15CMostConnection=0x08c64c20 _ZN14CMostMethod501C1Ev=0x08503700 _ZTV14CMostMethod501=0x09546ee4 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN16CMostStringFieldC1ERK9CHBStringiiiii=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 */
#include "CMostSequenceProperties.h"
#include "CMostSettings.h"

extern const SMostWordRange sWordRange __asm__("d_09a6b9f8");
extern const SMostByteRange sEntryTypeRange __asm__("d_09cdf200");

static inline void assign(int &field, const int &value)
{
    field = value;
}

class CMostMethodBase501 {
public:
    CMostMethodBase501(CMostConnection *connection);
    virtual ~CMostMethodBase501();

    int m_4[3];
    int m_10;
    int m_14;
    unsigned short m_functionId;
    int m_opTypes;
    int m_20[50];
    CMostParameterList m_resultFields;
    CMostParameterList m_resultAckFields;
    CMostParameterList m_startFields;
    CMostParameterList m_124;
    CMostParameterList m_errorFields;
    CMostIndexRange m_resultRange;
    CMostIndexRange m_startRange;
    CMostIndexRange m_errorRange;
    int m_170;
    int m_174;
    int m_178[6];
    int m_190;
    int m_194[7];
};

class CMostMethod501 : public CMostMethodBase501 {
public:
    CMostMethod501();
    virtual ~CMostMethod501();

private:
    CMostByteField m_field0;
    CMostStringField m_field1;
    CMostStringField m_field2;
    CMostStringField m_field3;
    CMostStringField m_field4;
    CMostStringField m_field5;
    CMostStringField m_field6;
    CMostWordField m_field7;
};

CMostMethod501::CMostMethod501()
    : CMostMethodBase501(openMostConnection(getMostDevice(), getMostSettings()->value2(), getMostSettings()->value3(), 0, 30000, getMostSettings()->value11(),
                                            getMostSettings()->value12(),
                                            getMostSettings()->value13(),
                                            getMostSettings()->value14(),
                                            getMostSettings()->value15(),
                                            getMostSettings()->value16(),
                                            0, 0, 0, 0, getMostSettings()->value21(), getMostSettings()->value22(), 0, 0,
                                            getMostSettings()->value23(), getMostSettings()->value24()))
    , m_field0(0, sEntryTypeRange)
    , m_field1(CHBString(), 8, 0, 0, 0, 63)
    , m_field2(CHBString(), 10, 0, 0, 0, 63)
    , m_field3(CHBString(), 160, 0, 0, 0, 63)
    , m_field4(CHBString(), 40, 0, 0, 0, 63)
    , m_field5(CHBString(), 50, 0, 0, 0, 63)
    , m_field6(CHBString(), 40, 0, 0, 0, 63)
    , m_field7(0, sWordRange)
{
    m_10 = 1;
    m_14 = 0;
    assign(m_190, 0);
    m_functionId = 0x501;
    assign(m_174, 0);
    m_opTypes = 0x9805;
    m_startFields.setAccess(8);
    m_startFields.add(&m_field7);
    m_startFields.add(&m_field6);
    m_startFields.add(&m_field5);
    m_startFields.add(&m_field4);
    m_startFields.add(&m_field3);
    m_startFields.add(&m_field2);
    m_startFields.add(&m_field1);
    m_startFields.add(&m_field0);
    m_resultFields.setAccess(1);
    m_resultFields.add(&m_field7);
    m_resultAckFields.setAccess(1);
    m_resultAckFields.add(&m_field7);
    m_errorFields.setAccess(0);
    m_startRange.set(8, 0);
    m_resultRange.set(1, 0);
    m_resultRange.set(1, 0);
    m_errorRange.set(0, 0);
}
