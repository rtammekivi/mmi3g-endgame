/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN28CHBFunctionPropArrayOfRecordD2Ev=0x080a80cc _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZTV23CTelephoneRecordList253=0x09978a4c _ZN23CTelephoneRecordList2538setStateEii=0x09019dd8 _ZN23CTelephoneRecordList25313createRecordsEh=0x0901db08 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZTV23CTelephoneRecordList25a=0x09978be0 _ZN23CTelephoneRecordList25a9setNumberEiRK9CHBString=0x0901aac8 _ZN23CTelephoneRecordList25a13createRecordsEh=0x0901f64c _ZTV23CTelephoneRecordList421=0x099792a8 _ZN23CTelephoneRecordList42115setAvailabilityEii=0x09019bc4 _ZN23CTelephoneRecordList42113createRecordsEh=0x0901f37c _ZN11CHBParaFlagC1Ei=0x0809e614 _ZTV23CTelephoneRecordList425=0x09979494 _ZN23CTelephoneRecordList42513createRecordsEh=0x0901ec5c _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZTV23CTelephoneRecordList500=0x09979aac _ZN23CTelephoneRecordList5008setIndexEii=0x09019a80 _ZN23CTelephoneRecordList500D0Ev=0x0901bbec _ZN23CTelephoneRecordList500D1Ev=0x0901bd7c _ZN23CTelephoneRecordList50013createRecordsEh=0x0901f13c _ZTV23CTelephoneRecordList505=0x09979d8c _ZN23CTelephoneRecordList50513createRecordsEh=0x0901d824 _ZTV23CTelephoneRecordList512=0x0997a034 _ZN23CTelephoneRecordList51213createRecordsEh=0x0901d618 _ZTV23CTelephoneRecordList513=0x0997a0b4 _ZN23CTelephoneRecordList5137setKindEii=0x09019728 _ZN23CTelephoneRecordList51313createRecordsEh=0x0901d4b0 _ZTV23CTelephoneRecordList520=0x0997a1b0 _ZN23CTelephoneRecordList52013createRecordsEh=0x0901ef60 _ZTV23CTelephoneRecordList550=0x0997a360 _ZN23CTelephoneRecordList55013createRecordsEh=0x0901edd8 _ZTV23CTelephoneRecordListc5d=0x0997b3b0 _ZN23CTelephoneRecordListc5d13createRecordsEh=0x0901d144 */
#include "CTelephoneRecordLists.h"
#include "CHBParaString.h"
#include "CHBParaTypes.h"
#include "CHBValueParameter.h"

extern const CHBUInt8Range telephone253StatesRange __asm__("d_09d7d528");
extern const CHBUInt8Range telephone253ModesRange __asm__("d_09d7d518");
extern const CHBUInt8Range telephone421AvailabilityRange __asm__("d_09d7d438");
extern const CHBUInt8Range telephone421TechnologyRange __asm__("d_09d7d428");
extern const CHBUInt8Range telephone425Column1Range __asm__("d_09d7d3e8");
extern const CHBUInt8Range telephone500StatusesRange __asm__("d_09d7d328");
extern const CHBUInt8Range telephone505Column1Range __asm__("d_09d7d2e8");
extern const CHBUInt8Range telephone513KindsRange __asm__("d_09d7d2b8");
extern const CHBUInt8Range telephone520Column1Range __asm__("d_09d7d278");
extern const CHBUInt8Range telephone550Column2Range __asm__("d_09d7d268");
extern const CHBUInt8Range telephonec5dColumn1Range __asm__("d_09d7d0b8");
extern const CHBUInt8Range telephonec5dColumn2Range __asm__("d_09d7d0a8");

void CTelephoneRecordList253::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_states.append(new CHBParaUInt8(0, telephone253StatesRange));
            m_modes.append(new CHBParaUInt8(0, telephone253ModesRange));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_states.at(i));
            m_statusParams.append(m_modes.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

int CTelephoneRecordList253::setState(int index, int value)
{
    int changed = 0;
    if (index < m_maxRecords) {
        createRecords(index + 1);
        if (static_cast<CHBValueParameter *>(m_states.slot(index))->vf40((unsigned char)value)) {
            if (!m_statusMask.isSet(index * m_recordWidth)) {
                m_statusMask.set(index * m_recordWidth);
                changed = 1;
            }
        }
    }
    return changed;
}

void CTelephoneRecordList25a::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            CHBParaString *text0 = new CHBParaString(CHBString(), 40, 0, 0, 0, '?');
            m_numbers.append(text0);
            CHBParaString *text1 = new CHBParaString(CHBString(), 50, 0, 0, 0, '?');
            m_names.append(text1);
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_numbers.at(i));
            m_statusParams.append(m_names.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

int CTelephoneRecordList25a::setNumber(int index, const CHBString &value)
{
    int changed = 0;
    if (index < m_maxRecords) {
        createRecords(index + 1);
        if (static_cast<CHBParaString *>(m_numbers.slot(index))->setValueString(value)) {
            if (!m_statusMask.isSet(index * m_recordWidth)) {
                m_statusMask.set(index * m_recordWidth);
                changed = 1;
            }
        }
    }
    return changed;
}

void CTelephoneRecordList421::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_availability.append(new CHBParaUInt8(0, telephone421AvailabilityRange));
            CHBParaString *text1 = new CHBParaString(CHBString(), 7, 0, 0, 0, '?');
            m_codes.append(text1);
            CHBParaString *text2 = new CHBParaString(CHBString(), 50, 0, 0, 0, '?');
            m_names.append(text2);
            m_technology.append(new CHBParaUInt8(0, telephone421TechnologyRange));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_availability.at(i));
            m_statusParams.append(m_codes.at(i));
            m_statusParams.append(m_names.at(i));
            m_statusParams.append(m_technology.at(i));
        }
        m_getParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_getParams.append(m_availability.at(i));
            m_getParams.append(m_codes.at(i));
            m_getParams.append(m_names.at(i));
            m_getParams.append(m_technology.at(i));
        }
        m_setGetParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_setGetParams.append(m_availability.at(i));
            m_setGetParams.append(m_codes.at(i));
            m_setGetParams.append(m_names.at(i));
            m_setGetParams.append(m_technology.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

int CTelephoneRecordList421::setAvailability(int index, int value)
{
    int changed = 0;
    if (index < m_maxRecords) {
        createRecords(index + 1);
        if (static_cast<CHBValueParameter *>(m_availability.slot(index))->vf40((unsigned char)value)) {
            if (!m_statusMask.isSet(index * m_recordWidth)) {
                m_statusMask.set(index * m_recordWidth);
                changed = 1;
            }
        }
    }
    return changed;
}

void CTelephoneRecordList425::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaFlag(0));
            m_column1.append(new CHBParaUInt8(0, telephone425Column1Range));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
        }
        m_getParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_getParams.append(m_column0.at(i));
            m_getParams.append(m_column1.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

CTelephoneRecordList500::~CTelephoneRecordList500()
{
    int i;
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_indexes.slot(i);
        m_indexes.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_statuses.slot(i);
        m_statuses.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_addresses.slot(i);
        m_addresses.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_dates.slot(i);
        m_dates.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_texts.slot(i);
        m_texts.remove(i, i);
        delete parameter;
    }
}

void CTelephoneRecordList500::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_indexes.append(new CHBParaUInt16(0, uint16Range));
            m_statuses.append(new CHBParaUInt8(0, telephone500StatusesRange));
            CHBParaString *text2 = new CHBParaString(CHBString(), 10, 0, 0, 0, '?');
            m_addresses.append(text2);
            CHBParaString *text3 = new CHBParaString(CHBString(), 7, 0, 0, 0, '?');
            m_dates.append(text3);
            CHBParaString *text4 = new CHBParaString(CHBString(), 40, 0, 0, 0, '?');
            m_texts.append(text4);
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_indexes.at(i));
            m_statusParams.append(m_statuses.at(i));
            m_statusParams.append(m_addresses.at(i));
            m_statusParams.append(m_dates.at(i));
            m_statusParams.append(m_texts.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

int CTelephoneRecordList500::setIndex(int index, int value)
{
    int changed = 0;
    if (index < m_maxRecords) {
        createRecords(index + 1);
        if (static_cast<CHBValueParameter *>(m_indexes.slot(index))->vf44(value)) {
            if (!m_statusMask.isSet(index * m_recordWidth)) {
                m_statusMask.set(index * m_recordWidth);
                changed = 1;
            }
        }
    }
    return changed;
}

void CTelephoneRecordList505::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt16(0, uint16Range));
            m_column1.append(new CHBParaUInt8(0, telephone505Column1Range));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

void CTelephoneRecordList512::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt16(0, uint16Range));
            m_column1.append(new CHBParaUInt16(0, uint16Range));
            m_column2.append(new CHBParaUInt16(0, uint16Range));
            m_column3.append(new CHBParaUInt8(0, uint8Range));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
            m_statusParams.append(m_column2.at(i));
            m_statusParams.append(m_column3.at(i));
        }
        m_getParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_getParams.append(m_column0.at(i));
            m_getParams.append(m_column1.at(i));
            m_getParams.append(m_column2.at(i));
            m_getParams.append(m_column3.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

void CTelephoneRecordList513::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_kinds.append(new CHBParaUInt8(0, telephone513KindsRange));
            m_used.append(new CHBParaUInt16(0, uint16Range));
            m_totals.append(new CHBParaUInt16(0, uint16Range));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_kinds.at(i));
            m_statusParams.append(m_used.at(i));
            m_statusParams.append(m_totals.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

int CTelephoneRecordList513::setKind(int index, int value)
{
    int changed = 0;
    if (index < m_maxRecords) {
        createRecords(index + 1);
        if (static_cast<CHBValueParameter *>(m_kinds.slot(index))->vf40((unsigned char)value)) {
            if (!m_statusMask.isSet(index * m_recordWidth)) {
                m_statusMask.set(index * m_recordWidth);
                changed = 1;
            }
        }
    }
    return changed;
}

void CTelephoneRecordList520::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt16(0, uint16Range));
            m_column1.append(new CHBParaUInt8(0, telephone520Column1Range));
            CHBParaString *text2 = new CHBParaString(CHBString(), 10, 0, 0, 0, '?');
            m_column2.append(text2);
            CHBParaString *text3 = new CHBParaString(CHBString(), 7, 0, 0, 0, '?');
            m_column3.append(text3);
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
            m_statusParams.append(m_column2.at(i));
            m_statusParams.append(m_column3.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

void CTelephoneRecordList550::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaFlag(0));
            CHBParaString *text1 = new CHBParaString(CHBString(), 40, 0, 0, 0, '?');
            m_column1.append(text1);
            m_column2.append(new CHBParaUInt8(0, telephone550Column2Range));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
            m_statusParams.append(m_column2.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

void CTelephoneRecordListc5d::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt8(0, uint8Range));
            m_column1.append(new CHBParaUInt8(0, telephonec5dColumn1Range));
            m_column2.append(new CHBParaUInt8(0, telephonec5dColumn2Range));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
            m_statusParams.append(m_column2.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}
