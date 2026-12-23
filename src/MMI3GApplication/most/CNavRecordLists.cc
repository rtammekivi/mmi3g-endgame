/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN28CHBFunctionPropArrayOfRecordD2Ev=0x080a80cc _ZTV17CNavRecordList473=0x0985e110 _ZN17CNavRecordList473D0Ev=0x08e1c138 _ZN17CNavRecordList473D1Ev=0x08e1c244 _ZN17CNavRecordList4735resetEv=0x08e1bf3c _ZN17CNavRecordList47313createRecordsEh=0x08e1ee7c _ZN17CNavRecordList4739setActiveEii=0x08e1bea0 _ZTV17CNavRecordList264=0x0985d718 _ZN17CNavRecordList264D0Ev=0x08e1c348 _ZN17CNavRecordList264D1Ev=0x08e1c454 _ZN17CNavRecordList2645resetEv=0x08e1c088 _ZN17CNavRecordList26413createRecordsEh=0x08e1efe4 _ZN17CNavRecordList2649setActiveEii=0x08e1bfec */
#include "CNavRecordLists.h"
#include "CHBParaTypes.h"
#include "CHBValueParameter.h"

CNavRecordList473::~CNavRecordList473()
{
    int i;
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_active.slot(i);
        m_active.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_routeHandles.slot(i);
        m_routeHandles.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_states.slot(i);
        m_states.remove(i, i);
        delete parameter;
    }
}

void CNavRecordList473::reset()
{
    vf2c();
    int i;
    for (i = 0; i < m_recordCount; i++)
        m_active.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_routeHandles.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_states.slot(i)->initialize();
    m_196 = 0;
}

void CNavRecordList473::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_active.append(new CHBParaFlag(0));
            m_routeHandles.append(new CHBParaUInt16(0, uint16Range));
            m_states.append(new CHBParaUInt8(0, uint8Range));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_active.at(i));
            m_statusParams.append(m_routeHandles.at(i));
            m_statusParams.append(m_states.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

int CNavRecordList473::setActive(int index, int isActive)
{
    int changed = 0;
    if (index < m_maxRecords) {
        createRecords(index + 1);
        if (static_cast<CHBValueParameter *>(m_active.slot(index))->vf38(isActive)) {
            if (!m_statusMask.isSet(index * m_recordWidth)) {
                m_statusMask.set(index * m_recordWidth);
                changed = 1;
            }
        }
    }
    return changed;
}

CNavRecordList264::~CNavRecordList264()
{
    int i;
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_active.slot(i);
        m_active.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_routeHandles.slot(i);
        m_routeHandles.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_values.slot(i);
        m_values.remove(i, i);
        delete parameter;
    }
}

void CNavRecordList264::reset()
{
    vf2c();
    int i;
    for (i = 0; i < m_recordCount; i++)
        m_active.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_routeHandles.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_values.slot(i)->initialize();
    m_196 = 0;
}

void CNavRecordList264::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_active.append(new CHBParaFlag(0));
            m_routeHandles.append(new CHBParaUInt16(0, uint16Range));
            m_values.append(new CHBParaUInt16(0, uint16Range));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_active.at(i));
            m_statusParams.append(m_routeHandles.at(i));
            m_statusParams.append(m_values.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

int CNavRecordList264::setActive(int index, int isActive)
{
    int changed = 0;
    if (index < m_maxRecords) {
        createRecords(index + 1);
        if (static_cast<CHBValueParameter *>(m_active.slot(index))->vf38(isActive)) {
            if (!m_statusMask.isSet(index * m_recordWidth)) {
                m_statusMask.set(index * m_recordWidth);
                changed = 1;
            }
        }
    }
    return changed;
}
