/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGTmcFilters.h"
#include "CTmcSharedMemory.h"

void *hbMemset(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");

extern const char s_noFreeFlowingTrue[] __asm__("s_0983c844");
extern const char s_noFreeFlowingFalse[] __asm__("s_0983c84c");
extern const char s_noFreeFlowing[] __asm__("s_0983c854");
extern const char s_incidentTrue[] __asm__("s_0983c908");
extern const char s_incidentFalse[] __asm__("s_0983c910");
extern const char s_incident[] __asm__("s_0983c918");
extern const char s_rejectedTrue[] __asm__("s_0983c9d4");
extern const char s_rejectedFalse[] __asm__("s_0983c9dc");
extern const char s_rejected[] __asm__("s_0983c9e4");
extern const char s_extremeUrgentTrue[] __asm__("s_0983ca7c");
extern const char s_extremeUrgentFalse[] __asm__("s_0983ca84");
extern const char s_extremeUrgent[] __asm__("s_0983ca8c");
extern const char s_areaTrue[] __asm__("s_0983cb20");
extern const char s_areaFalse[] __asm__("s_0983cb28");
extern const char s_area[] __asm__("s_0983cb30");
extern const char s_country[] __asm__("s_0983cbbc");
extern const char s_class[] __asm__("s_0983cc64");

int CGTmcSdarsNoFreeFlowingFilter::matches(const int &storageId)
{
    if (!m_memory)
        return 0;
    int isAffected = 0;
    int isStopAndGo = 0;
    m_memory->readRouteCalculationAffected(storageId, isAffected);
    m_memory->readStopAndGo(storageId, isStopAndGo);
    if (!isAffected && isStopAndGo)
        return 0;
    return 1;
}

CHBString CGTmcSdarsNoFreeFlowingFilter::describe(const int &storageId)
{
    CHBString text;
    if (m_memory) {
        int isAffected = 0;
        int isStopAndGo = 0;
        m_memory->readRouteCalculationAffected(storageId, isAffected);
        m_memory->readStopAndGo(storageId, isStopAndGo);
        text.format(s_noFreeFlowing, isAffected ? s_noFreeFlowingTrue : s_noFreeFlowingFalse,
                    isStopAndGo ? s_noFreeFlowingTrue : s_noFreeFlowingFalse);
    }
    return text;
}

CHBString CGTmcSdarsIncidentFilter::describe(const int &storageId)
{
    CHBString text;
    if (m_memory) {
        int value = 0;
        m_memory->readIncident(storageId, value);
        text.format(s_incident, value ? s_incidentTrue : s_incidentFalse);
    }
    return text;
}

CHBString CGTmcRejectedEventCodeFilter::describe(const int &storageId)
{
    CHBString text;
    text.format(s_rejected, hasOtherCode(storageId) ? s_rejectedTrue : s_rejectedFalse);
    return text;
}

int CGTmcRejectedEventCodeFilter::hasOtherCode(const int &storageId)
{
    if (!m_memory)
        return 0;
    unsigned short codes[4] = {0, 0, 0, 0};
    m_memory->readUnmappedCodes(storageId, codes, 4);
    switch (m_rejected) {
    case 1: {
        int isFound[4];
        hbMemset(isFound, 0, sizeof(isFound));
        if (codes[0] == 0)
            isFound[0] = 1;
        if (codes[1] == 0)
            isFound[1] = 1;
        if (codes[2] == 0)
            isFound[2] = 1;
        if (codes[3] == 0)
            isFound[3] = 1;
        for (int i = 0; i < m_codes.count(); i++) {
            if (m_codes[i] == codes[0])
                isFound[0] = 1;
            if (m_codes[i] == codes[1])
                isFound[1] = 1;
            if (m_codes[i] == codes[2])
                isFound[2] = 1;
            if (m_codes[i] == codes[3])
                isFound[3] = 1;
        }
        if (isFound[0] && isFound[1] && isFound[2] && isFound[3])
            return 0;
        break;
    }
    case 0:
        for (int i = 0; i < m_codes.count(); i++) {
            if (m_codes[i] == codes[0] || m_codes[i] == codes[1] || m_codes[i] == codes[2] || m_codes[i] == codes[3])
                return 0;
        }
        break;
    }
    return 1;
}

CHBString CGTmcIsExtremeUrgentFilter::describe(const int &storageId)
{
    CHBString text;
    if (m_memory) {
        int value = 0;
        m_memory->readExtremelyUrgent(storageId, value);
        text.format(s_extremeUrgent, value ? s_extremeUrgentTrue : s_extremeUrgentFalse);
    }
    return text;
}

CHBString CGTmcIsAreaFilter::describe(const int &storageId)
{
    CHBString text;
    if (m_memory) {
        int value = 0;
        m_memory->readLocationText(storageId, value);
        text.format(s_area, value ? s_areaTrue : s_areaFalse);
    }
    return text;
}

CHBString CGTmcCountryFilter::describe(const int &storageId)
{
    CHBString text;
    if (m_memory) {
        int country = m_memory->readField(storageId, 13);
        text.format(s_country, m_country, country);
    }
    return text;
}

int CGTmcClassFilter::matches(const int &storageId)
{
    if (m_memory) {
        unsigned location = m_memory->readField(storageId, 0);
        int locationType = (location >> 28) & 15;
        int roadType = (location >> 16) & 0xfff;
        int roadClass = location & 0xffff;
        if (locationType == 2 && (roadType == 1 || roadType == 2) && roadClass == m_roadClass)
            return 1;
    }
    return 0;
}

CHBString CGTmcClassFilter::describe(const int &storageId)
{
    CHBString text;
    if (m_memory) {
        unsigned location = m_memory->readField(storageId, 0);
        int locationType = (location >> 28) & 15;
        int roadType = (location >> 16) & 0xfff;
        int roadClass = location & 0xffff;
        text.format(s_class, 2, 1, 2, m_roadClass, locationType, roadType, roadClass);
    }
    return text;
}
