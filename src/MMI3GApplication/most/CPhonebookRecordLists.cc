/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN28CHBFunctionPropArrayOfRecordD2Ev=0x080a80cc _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZTV23CPhonebookRecordList204=0x0997760c _ZN23CPhonebookRecordList20410setStorageEii=0x090093c8 _ZN23CPhonebookRecordList204D0Ev=0x090099b4 _ZN23CPhonebookRecordList204D1Ev=0x09009b84 _ZN23CPhonebookRecordList2045resetEv=0x09009604 _ZN23CPhonebookRecordList20413createRecordsEh=0x0900b8f4 _ZTV23CPhonebookRecordList205=0x0997768c _ZN23CPhonebookRecordList2055setIdEii=0x0900908c _ZN23CPhonebookRecordList20513createRecordsEh=0x0900b794 */
#include "CPhonebookRecordLists.h"
#include "CHBParaString.h"
#include "CHBParaTypes.h"
#include "CHBValueParameter.h"

extern const CHBUInt8Range phonebook204StorageRange __asm__("d_09d7d098");
extern const CHBUInt8Range phonebook204AccessRange __asm__("d_09d7d088");
extern const CHBUInt8Range phonebook204GroupsRange __asm__("d_09d7d078");

CPhonebookRecordList204::~CPhonebookRecordList204()
{
    int i;
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_storage.slot(i);
        m_storage.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_names.slot(i);
        m_names.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_ids.slot(i);
        m_ids.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_access.slot(i);
        m_access.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_available.slot(i);
        m_available.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_groups.slot(i);
        m_groups.remove(i, i);
        delete parameter;
    }
}

void CPhonebookRecordList204::reset()
{
    vf2c();
    int i;
    for (i = 0; i < m_recordCount; i++)
        m_storage.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_names.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_ids.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_access.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_available.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_groups.slot(i)->initialize();
    m_196 = 0;
}

void CPhonebookRecordList204::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_storage.append(new CHBParaUInt8(0, phonebook204StorageRange));
            CHBParaString *text1 = new CHBParaString(CHBString(), 20, 0, 0, 0, '?');
            m_names.append(text1);
            m_ids.append(new CHBParaUInt16(0, uint16Range));
            m_access.append(new CHBParaUInt8(0, phonebook204AccessRange));
            m_available.append(new CHBParaFlag(0));
            m_groups.append(new CHBParaUInt8(0, phonebook204GroupsRange));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_storage.at(i));
            m_statusParams.append(m_names.at(i));
            m_statusParams.append(m_ids.at(i));
            m_statusParams.append(m_access.at(i));
            m_statusParams.append(m_available.at(i));
            m_statusParams.append(m_groups.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

int CPhonebookRecordList204::setStorage(int index, int value)
{
    int changed = 0;
    if (index < m_maxRecords) {
        createRecords(index + 1);
        if (static_cast<CHBValueParameter *>(m_storage.slot(index))->vf40((unsigned char)value)) {
            if (!m_statusMask.isSet(index * m_recordWidth)) {
                m_statusMask.set(index * m_recordWidth);
                changed = 1;
            }
        }
    }
    return changed;
}

void CPhonebookRecordList205::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_ids.append(new CHBParaUInt16(0, uint16Range));
            m_totals.append(new CHBParaUInt16(0, uint16Range));
            m_used.append(new CHBParaUInt16(0, uint16Range));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_ids.at(i));
            m_statusParams.append(m_totals.at(i));
            m_statusParams.append(m_used.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

int CPhonebookRecordList205::setId(int index, int value)
{
    int changed = 0;
    if (index < m_maxRecords) {
        createRecords(index + 1);
        if (static_cast<CHBValueParameter *>(m_ids.slot(index))->vf44(value)) {
            if (!m_statusMask.isSet(index * m_recordWidth)) {
                m_statusMask.set(index * m_recordWidth);
                changed = 1;
            }
        }
    }
    return changed;
}
