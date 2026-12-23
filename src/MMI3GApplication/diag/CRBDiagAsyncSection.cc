/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CRBDiagAsyncSectionD2Ev=0x093ac884 _ZN19CRBDiagAsyncSectionD1Ev=0x093ac8dc _ZN19CRBDiagAsyncSectionD0Ev=0x093ac934 _ZTV19CRBDiagAsyncSection=0x09a252e0 _ZdlPv=0x0807e414 */
#include "CRBDiagAsyncSection.h"

CRBDiagAsyncSection::~CRBDiagAsyncSection()
{
    for (unsigned char i = 0; i < SectionCount; i++) {
        if (m_execInfos) {
            delete m_execInfos[i];
            m_execInfos[i] = 0;
        }
    }
    m_target = 0;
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
