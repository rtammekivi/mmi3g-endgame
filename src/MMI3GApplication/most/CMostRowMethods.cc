/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN14CMostLongFieldC1EjRK14SMostLongRange=0x0809cf20 _ZN20CMostSignedLongFieldC1EiRK20SMostSignedLongRange=0x0809cdf4 _ZN16CMostStreamFieldC1Ei=0x0809b8c0 _ZN16CMostStringFieldC1ERK9CHBStringiiiii=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 */
#include "CMostRowMethods.h"

extern const SMostSignedLongRange sSignedLongRange __asm__("d_09a6b9c8");
extern const SMostLongRange sLongRange __asm__("d_09a6b9d8");
extern const SMostWordRange sWordRange __asm__("d_09a6b9f8");
extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
extern const SMostByteRange sByteRangebec __asm__("d_09a75bec");
extern const SMostByteRange sByteRangec7c __asm__("d_09a75c7c");

void CMostMethod450::createFields(CMostRow *row)
{
    if (row) {
        CMostWordField *field0 = new CMostWordField(0, sWordRange);
        row->m_fields.add(field0);
        CMostStringField *field1 = new CMostStringField(CHBString(), 255, 0, 0, 0, 63);
        row->m_fields.add(field1);
        row->m_startFields.setAccess(2);
        row->m_startFields.add(field1);
        row->m_resultFields.setAccess(2);
        row->m_resultFields.add(field0);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(2, 0);
        row->m_resultRange.set(2, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethod450::resetFields(CMostRow *row)
{
    if (row) {
        selectRow(row->m_key);
        row->m_fields.at(0)->initialize();
        row->m_fields.at(1)->initialize();
    }
}

void CMostMethod251::createFields(CMostRow *row)
{
    if (row) {
        CMostStreamField *field0 = new CMostStreamField(1023);
        row->m_fields.add(field0);
        CMostStreamField *field1 = new CMostStreamField(1023);
        row->m_fields.add(field1);
        row->m_startFields.setAccess(2);
        row->m_startFields.add(field1);
        row->m_resultFields.setAccess(2);
        row->m_resultFields.add(field0);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(2, 0);
        row->m_resultRange.set(2, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethod251::resetFields(CMostRow *row)
{
    if (row) {
        selectRow(row->m_key);
        row->m_fields.at(0)->initialize();
        row->m_fields.at(1)->initialize();
    }
}

void CMostMethod452::createFields(CMostRow *row)
{
    if (row) {
        CMostStreamField *field0 = new CMostStreamField(1024);
        row->m_fields.add(field0);
        row->m_startFields.setAccess(2);
        row->m_startFields.add(field0);
        row->m_resultFields.setAccess(2);
        row->m_resultFields.add(field0);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(2, 0);
        row->m_resultRange.set(2, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethod253::createFields(CMostRow *row)
{
    if (row) {
        CMostStreamField *field0 = new CMostStreamField(1024);
        row->m_fields.add(field0);
        CMostLongField *field1 = new CMostLongField(0, sLongRange);
        row->m_fields.add(field1);
        CMostFlagField *field2 = new CMostFlagField(0);
        row->m_fields.add(field2);
        row->m_startFields.setAccess(3);
        row->m_startFields.add(field1);
        row->m_startFields.add(field2);
        row->m_resultFields.setAccess(2);
        row->m_resultFields.add(field0);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(3, 0);
        row->m_resultRange.set(2, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethod253::resetFields(CMostRow *row)
{
    if (row) {
        selectRow(row->m_key);
        row->m_fields.at(0)->initialize();
        row->m_fields.at(1)->initialize();
        row->m_fields.at(2)->initialize();
    }
}

void CMostMethod254::createFields(CMostRow *row)
{
    if (row) {
        CMostStreamField *field0 = new CMostStreamField(1024);
        row->m_fields.add(field0);
        CMostByteField *field1 = new CMostByteField(0, sByteRange);
        row->m_fields.add(field1);
        CMostByteField *field2 = new CMostByteField(0, sByteRangec7c);
        row->m_fields.add(field2);
        CMostStreamField *field3 = new CMostStreamField(2048);
        row->m_fields.add(field3);
        row->m_startFields.setAccess(4);
        row->m_startFields.add(field1);
        row->m_startFields.add(field2);
        row->m_startFields.add(field3);
        row->m_resultFields.setAccess(2);
        row->m_resultFields.add(field0);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(4, 0);
        row->m_resultRange.set(2, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethod254::resetFields(CMostRow *row)
{
    if (row) {
        selectRow(row->m_key);
        row->m_fields.at(0)->initialize();
        row->m_fields.at(1)->initialize();
        row->m_fields.at(2)->initialize();
        row->m_fields.at(3)->initialize();
    }
}

void CMostMethod255::createFields(CMostRow *row)
{
    if (row) {
        CMostStreamField *field0 = new CMostStreamField(1024);
        row->m_fields.add(field0);
        CMostStringField *field1 = new CMostStringField(CHBString(), 255, 0, 0, 0, 63);
        row->m_fields.add(field1);
        CMostStringField *field2 = new CMostStringField(CHBString(), 255, 0, 0, 0, 63);
        row->m_fields.add(field2);
        CMostFlagField *field3 = new CMostFlagField(0);
        row->m_fields.add(field3);
        row->m_startFields.setAccess(4);
        row->m_startFields.add(field1);
        row->m_startFields.add(field2);
        row->m_startFields.add(field3);
        row->m_resultFields.setAccess(2);
        row->m_resultFields.add(field0);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(4, 0);
        row->m_resultRange.set(2, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethod255::resetFields(CMostRow *row)
{
    if (row) {
        selectRow(row->m_key);
        row->m_fields.at(0)->initialize();
        row->m_fields.at(1)->initialize();
        row->m_fields.at(2)->initialize();
        row->m_fields.at(3)->initialize();
    }
}

void CMostMethod456::createFields(CMostRow *row)
{
    if (row) {
        CMostStreamField *field0 = new CMostStreamField(1024);
        row->m_fields.add(field0);
        CMostStreamField *field1 = new CMostStreamField(1024);
        row->m_fields.add(field1);
        row->m_startFields.setAccess(2);
        row->m_startFields.add(field1);
        row->m_resultFields.setAccess(2);
        row->m_resultFields.add(field0);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(2, 0);
        row->m_resultRange.set(2, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethod456::resetFields(CMostRow *row)
{
    if (row) {
        selectRow(row->m_key);
        row->m_fields.at(0)->initialize();
        row->m_fields.at(1)->initialize();
    }
}

void CMostMethod260::createFields(CMostRow *row)
{
    if (row) {
        CMostStreamField *field0 = new CMostStreamField(4024);
        row->m_fields.add(field0);
        CMostWordField *field1 = new CMostWordField(0, sWordRange);
        row->m_fields.add(field1);
        row->m_startFields.setAccess(2);
        row->m_startFields.add(field1);
        row->m_resultFields.setAccess(2);
        row->m_resultFields.add(field0);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(2, 0);
        row->m_resultRange.set(2, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethod260::resetFields(CMostRow *row)
{
    if (row) {
        selectRow(row->m_key);
        row->m_fields.at(0)->initialize();
        row->m_fields.at(1)->initialize();
    }
}

void CMostMethodf60::createFields(CMostRow *row)
{
    if (row) {
        CMostWordField *field0 = new CMostWordField(0, sWordRange);
        row->m_fields.add(field0);
        CMostByteField *field1 = new CMostByteField(0, sByteRange);
        row->m_fields.add(field1);
        CMostStringField *field2 = new CMostStringField(CHBString(), 512, 0, 0, 0, 63);
        row->m_fields.add(field2);
        CMostStreamField *field3 = new CMostStreamField(4024);
        row->m_fields.add(field3);
        CMostWordField *field4 = new CMostWordField(0, sWordRange);
        row->m_fields.add(field4);
        row->m_startFields.setAccess(2);
        row->m_startFields.add(field4);
        row->m_resultFields.setAccess(5);
        row->m_resultFields.add(field0);
        row->m_resultFields.add(field1);
        row->m_resultFields.add(field2);
        row->m_resultFields.add(field3);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(2, 0);
        row->m_resultRange.set(5, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethodf60::resetFields(CMostRow *row)
{
    if (row) {
        selectRow(row->m_key);
        row->m_fields.at(0)->initialize();
        row->m_fields.at(1)->initialize();
        row->m_fields.at(2)->initialize();
        row->m_fields.at(3)->initialize();
        row->m_fields.at(4)->initialize();
    }
}

void CMostMethod274::createFields(CMostRow *row)
{
    if (row) {
        CMostWordField *field0 = new CMostWordField(0, sWordRange);
        row->m_fields.add(field0);
        row->m_startFields.setAccess(2);
        row->m_startFields.add(field0);
        row->m_resultFields.setAccess(2);
        row->m_resultFields.add(field0);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(2, 0);
        row->m_resultRange.set(2, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethoddf2::createFields(CMostRow *row)
{
    if (row) {
        CMostByteField *field0 = new CMostByteField(0, sByteRange);
        row->m_fields.add(field0);
        CMostStreamField *field1 = new CMostStreamField(1024);
        row->m_fields.add(field1);
        CMostStreamField *field2 = new CMostStreamField(1024);
        row->m_fields.add(field2);
        row->m_startFields.setAccess(3);
        row->m_startFields.add(field0);
        row->m_startFields.add(field2);
        row->m_resultFields.setAccess(3);
        row->m_resultFields.add(field0);
        row->m_resultFields.add(field1);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(3, 0);
        row->m_resultRange.set(3, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethoddf2::resetFields(CMostRow *row)
{
    if (row) {
        selectRow(row->m_key);
        row->m_fields.at(0)->initialize();
        row->m_fields.at(1)->initialize();
        row->m_fields.at(2)->initialize();
    }
}

void CMostMethoddf3::createFields(CMostRow *row)
{
    if (row) {
        CMostLongField *field0 = new CMostLongField(0, sLongRange);
        row->m_fields.add(field0);
        CMostLongField *field1 = new CMostLongField(0, sLongRange);
        row->m_fields.add(field1);
        CMostLongField *field2 = new CMostLongField(0, sLongRange);
        row->m_fields.add(field2);
        CMostByteField *field3 = new CMostByteField(0, sByteRange);
        row->m_fields.add(field3);
        CMostByteField *field4 = new CMostByteField(0, sByteRangebec);
        row->m_fields.add(field4);
        CMostLongField *field5 = new CMostLongField(0, sLongRange);
        row->m_fields.add(field5);
        CMostStreamField *field6 = new CMostStreamField(4005);
        row->m_fields.add(field6);
        CMostLongField *field7 = new CMostLongField(0, sLongRange);
        row->m_fields.add(field7);
        CMostLongField *field8 = new CMostLongField(0, sLongRange);
        row->m_fields.add(field8);
        CMostByteField *field9 = new CMostByteField(0, sByteRange);
        row->m_fields.add(field9);
        CMostStreamField *field10 = new CMostStreamField(4005);
        row->m_fields.add(field10);
        row->m_startFields.setAccess(7);
        row->m_startFields.add(field0);
        row->m_startFields.add(field1);
        row->m_startFields.add(field7);
        row->m_startFields.add(field8);
        row->m_startFields.add(field9);
        row->m_startFields.add(field10);
        row->m_resultFields.setAccess(8);
        row->m_resultFields.add(field0);
        row->m_resultFields.add(field1);
        row->m_resultFields.add(field2);
        row->m_resultFields.add(field3);
        row->m_resultFields.add(field4);
        row->m_resultFields.add(field5);
        row->m_resultFields.add(field6);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(7, 0);
        row->m_resultRange.set(8, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethoddf3::resetFields(CMostRow *row)
{
    if (row) {
        selectRow(row->m_key);
        row->m_fields.at(0)->initialize();
        row->m_fields.at(1)->initialize();
        row->m_fields.at(2)->initialize();
        row->m_fields.at(3)->initialize();
        row->m_fields.at(4)->initialize();
        row->m_fields.at(5)->initialize();
        row->m_fields.at(6)->initialize();
        row->m_fields.at(7)->initialize();
        row->m_fields.at(8)->initialize();
        row->m_fields.at(9)->initialize();
        row->m_fields.at(10)->initialize();
    }
}

void CMostMethodfcd::createFields(CMostRow *row)
{
    if (row) {
        CMostStringField *field0 = new CMostStringField(CHBString(), 255, 0, 0, 0, 63);
        row->m_fields.add(field0);
        row->m_startFields.setAccess(2);
        row->m_startFields.add(field0);
        row->m_resultFields.setAccess(2);
        row->m_resultFields.add(field0);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(2, 0);
        row->m_resultRange.set(2, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethodf70::createFields(CMostRow *row)
{
    if (row) {
        CMostWordField *field0 = new CMostWordField(0, sWordRange);
        row->m_fields.add(field0);
        CMostWordField *field1 = new CMostWordField(0, sWordRange);
        row->m_fields.add(field1);
        CMostByteField *field2 = new CMostByteField(0, sByteRange);
        row->m_fields.add(field2);
        CMostStreamField *field3 = new CMostStreamField(128);
        row->m_fields.add(field3);
        CMostByteField *field4 = new CMostByteField(0, sByteRange);
        row->m_fields.add(field4);
        CMostStreamField *field5 = new CMostStreamField(4019);
        row->m_fields.add(field5);
        row->m_startFields.setAccess(4);
        row->m_startFields.add(field0);
        row->m_startFields.add(field4);
        row->m_startFields.add(field5);
        row->m_resultFields.setAccess(5);
        row->m_resultFields.add(field0);
        row->m_resultFields.add(field1);
        row->m_resultFields.add(field2);
        row->m_resultFields.add(field3);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(4, 0);
        row->m_resultRange.set(5, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethodf70::resetFields(CMostRow *row)
{
    if (row) {
        selectRow(row->m_key);
        row->m_fields.at(0)->initialize();
        row->m_fields.at(1)->initialize();
        row->m_fields.at(2)->initialize();
        row->m_fields.at(3)->initialize();
        row->m_fields.at(4)->initialize();
        row->m_fields.at(5)->initialize();
    }
}

void CMostMethodf7a::createFields(CMostRow *row)
{
    if (row) {
        CMostStreamField *field0 = new CMostStreamField(16);
        row->m_fields.add(field0);
        CMostSignedLongField *field1 = new CMostSignedLongField((int)0x80000000, sSignedLongRange);
        row->m_fields.add(field1);
        CMostSignedLongField *field2 = new CMostSignedLongField((int)0x80000000, sSignedLongRange);
        row->m_fields.add(field2);
        CMostByteField *field3 = new CMostByteField(0, sByteRange);
        row->m_fields.add(field3);
        CMostStreamField *field4 = new CMostStreamField(128);
        row->m_fields.add(field4);
        CMostByteField *field5 = new CMostByteField(0, sByteRange);
        row->m_fields.add(field5);
        CMostStreamField *field6 = new CMostStreamField(4021);
        row->m_fields.add(field6);
        row->m_startFields.setAccess(3);
        row->m_startFields.add(field5);
        row->m_startFields.add(field6);
        row->m_resultFields.setAccess(6);
        row->m_resultFields.add(field0);
        row->m_resultFields.add(field1);
        row->m_resultFields.add(field2);
        row->m_resultFields.add(field3);
        row->m_resultFields.add(field4);
        row->m_resultAckFields.setAccess(0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(3, 0);
        row->m_resultRange.set(6, 0);
        row->m_resultRange.set(0, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethodf7a::resetFields(CMostRow *row)
{
    if (row) {
        selectRow(row->m_key);
        row->m_fields.at(0)->initialize();
        row->m_fields.at(1)->initialize();
        row->m_fields.at(2)->initialize();
        row->m_fields.at(3)->initialize();
        row->m_fields.at(4)->initialize();
        row->m_fields.at(5)->initialize();
        row->m_fields.at(6)->initialize();
    }
}

void CMostMethodc00::createFields(CMostRow *row)
{
    if (row) {
        CMostWordField *field0 = new CMostWordField(0, sWordRange);
        row->m_fields.add(field0);
        row->m_startFields.setAccess(2);
        row->m_startFields.add(field0);
        row->m_resultFields.setAccess(0);
        row->m_resultAckFields.setAccess(1);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(2, 0);
        row->m_resultRange.set(0, 0);
        row->m_resultRange.set(1, 0);
        row->m_errorRange.set(0, 0);
    }
}

void CMostMethodc01::createFields(CMostRow *row)
{
    if (row) {
        CMostWordField *field0 = new CMostWordField(0, sWordRange);
        row->m_fields.add(field0);
        row->m_startFields.setAccess(2);
        row->m_startFields.add(field0);
        row->m_resultFields.setAccess(0);
        row->m_resultAckFields.setAccess(2);
        row->m_resultAckFields.add(field0);
        row->m_errorFields.setAccess(0);
        row->m_startRange.set(2, 0);
        row->m_resultRange.set(0, 0);
        row->m_resultRange.set(2, 0);
        row->m_errorRange.set(0, 0);
    }
}
