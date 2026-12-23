/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CRBDiagExecInfoC1Ev=0x093b657c _ZN19CRBDiagAsyncSectionD2Ev=0x093ac884 _ZN19CRBDiagAsyncSectionD1Ev=0x093ac8dc _ZN19CRBDiagAsyncSectionD0Ev=0x093ac934 _ZTV19CRBDiagAsyncSection=0x09a252e0 _ZdlPv=0x0807e414 _Znwj=0x0807e738 */
#include "CRBDiagAsyncSection.h"
#include "CRBDiagBlockFactory.h"

CRBDiagAsyncSection::~CRBDiagAsyncSection()
{
    for (unsigned char i = 0; i < SectionCount; i++) {
        if (m_execInfos) {
            delete m_execInfos[i];
            m_execInfos[i] = 0;
        }
    }
    m_factory = 0;
}

CRBDiagExecInfo *CRBDiagAsyncSection::getExecInfo(int section)
{
    if (m_isSynchronous == 1) {
        if (section == 0)
            return m_execInfos[0];
        return 0;
    }
    m_current = section;
    return m_execInfos[section];
}

void CRBDiagAsyncSection::leave(unsigned section)
{
    if (m_isSynchronous != 1) {
        unsigned char mask = 1 << section;
        if (m_current == section)
            m_current = NoSection;
        int isActive = mask & m_active;
        if (!isActive) {
            if (section < SectionCount && m_execInfos[section]) {
                delete m_execInfos[section];
                m_execInfos[section] = 0;
            }
        }
    }
}

int CRBDiagAsyncSection::remove(int section)
{
    if (!m_active || m_isSynchronous)
        return 0;
    unsigned char mask = 1 << section;
    m_active &= ~mask;
    if (m_execInfos[section]) {
        delete m_execInfos[section];
        m_execInfos[section] = 0;
    }
    m_events[section] = 0;
    return 1;
}

CRBDiagExecInfo *CRBDiagAsyncSection::resume(int section)
{
    if (!m_active || m_isSynchronous)
        return 0;
    unsigned char mask = 1 << section;
    m_active &= ~mask;
    m_events[section] = 0;
    m_current = section;
    return m_execInfos[section];
}

void CRBDiagAsyncSection::suspend(int section, unsigned char event)
{
    if (m_execInfos[section] && !m_isSynchronous) {
        unsigned char mask = 1 << section;
        m_active |= mask;
        m_events[section] = event;
    }
}

int CRBDiagAsyncSection::continueEvent(int output, CRBDiagExecInfo *execInfo, CDiagParameters *values, CRBDiagBlock *block)
{
    int isBusy = 0;
    block->sendOutput(output, m_factory, execInfo, values);
    if (m_factory && m_factory->isBusy())
        isBusy = 1;
    return isBusy;
}

int CRBDiagAsyncSection::enter(CRBDiagExecInfo *execInfo, int event, int isSynchronous)
{
    unsigned char matches = 0;
    int isCurrent = 0;
    if (m_isSynchronous)
        return 1;
    if (isSynchronous) {
        m_current = 0;
        m_execInfos[0] = new CRBDiagExecInfo;
        int canCopy = m_execInfos[0] && execInfo;
        if (canCopy)
            m_execInfos[0]->copy(execInfo);
        m_isSynchronous = 1;
        m_events[0] = event;
        return 1;
    }
    if (m_current < SectionCount && m_execInfos[m_current] == execInfo) {
        if (m_events[m_current] == event) {
            unsigned char mask = 1 << m_current;
            m_active |= mask;
            return 1;
        }
        isCurrent = 1;
    }
    if (m_active == 15)
        return 0;
    unsigned char i;
    unsigned char mask = 1;
    for (i = 0; i < SectionCount; i++) {
        if (m_events[i] == event && !(mask & m_active))
            matches++;
        mask <<= 1;
    }
    if (matches > 1)
        return 0;
    mask = 1;
    for (i = 0; i < SectionCount; i++) {
        int isFree = 1;
        if (isCurrent == 1)
            isFree &= m_current != i;
        int isUnused = !(mask & m_active);
        isFree &= isUnused;
        if (isFree) {
            if (m_execInfos[i]) {
                delete m_execInfos[i];
                m_execInfos[i] = 0;
            }
            m_execInfos[i] = new CRBDiagExecInfo;
            int canCopy = m_execInfos[i] && execInfo;
            if (canCopy)
                m_execInfos[i]->copy(execInfo);
            m_events[i] = event;
            m_active |= mask;
            return 1;
        }
        mask <<= 1;
    }
    return 1;
}
