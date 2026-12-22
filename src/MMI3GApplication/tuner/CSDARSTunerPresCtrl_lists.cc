/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN17CSDARSVersionInfoC1Ev=0x0907ae28 _ZN13CSDARSStationC1Ev=0x0907a5d0 _ZN13CSDARSStationD1Ev=0x0871b9cc _ZN14CSDARSCategoryC1Ev=0x0907a860 _ZN14CSDARSCategoryD1Ev=0x0871bb10 */
#include "CSDARSTunerPresCtrl.h"

extern const CHBTraceInfo traceUpdateStationList __asm__("d_09d05000");
extern const CHBTraceInfo traceUpdateCategoryList __asm__("d_09d04ff4");
extern const CHBTraceInfo traceProcessResultVersionInfo __asm__("d_09d050a8");
extern const char sProcessResultVersionInfoCurrentStatus[] __asm__("s_096e8d74");
extern const char sProcessResultVersionInfoNoErrorOccuredSelectionDone[] __asm__("s_096e8da0");
extern const char sProcessResultVersionInfoRequestingNextVersionInfo[] __asm__("s_096e8de0");
extern const char sProcessResultVersionInfoAllVersionInfosHaveBeenRequested[] __asm__("s_096e8e1c");
extern const char sProcessResultVersionInfoErrorOccuredSelectionFailedRequestingNo[] __asm__("s_096e8e60");
extern const char sProcessResultVersionInfoNewStatus[] __asm__("s_096e8ec4");

void CSDARSTunerPresCtrl::updateStationList()
{
    CHBTrace trace(&traceUpdateStationList);
    CListProperty *property = m_tuner->stationList();
    CSDARSStation station;
    stationList().clear();
    for (unsigned pos = 0; pos <= 254; ++pos) {
        if (m_stationPositions.isSet(pos) == 1) {
            if ((unsigned char)property->getNumber(property->m_columns[0], pos) != 255) {
                unsigned char number = property->getNumber(property->m_columns[0], pos);
                unsigned char sid = property->getNumber(property->m_columns[1], pos);
                const CHBString &shortName = property->getText(property->m_columns[2], pos);
                const CHBString &longName = property->getText(property->m_columns[3], pos);
                int subscribed = property->getNumber(property->m_columns[4], pos) == 1   ? 2
                                 : property->getNumber(property->m_columns[4], pos) == 2 ? 1
                                                                                         : 0;
                unsigned char category = property->getNumber(property->m_columns[5], pos);
                station.set(number, sid, shortName, longName, subscribed, category);
                if (station.m_longName.isEmpty())
                    station.m_longName = station.m_shortName;
                stationList().append(station);
            } else {
                m_stationPositions.reset(pos);
            }
        }
    }
    printStationList();
    CSPHSDARSTunerStub::notify(SDARS_NOTIFY_STATION_LIST);
}

void CSDARSTunerPresCtrl::updateCategoryList()
{
    CHBTrace trace(&traceUpdateCategoryList);
    CListProperty *property = m_tuner->categoryList();
    CSDARSCategory category;
    categoryList().clear();
    for (unsigned pos = 0; pos <= 254; ++pos) {
        if (m_categoryPositions.isSet(pos) == 1) {
            if ((unsigned char)property->getNumber(property->m_columns[0], pos) != 255) {
                unsigned char id = property->getNumber(property->m_columns[0], pos);
                const CHBString &shortName = property->getText(property->m_columns[1], pos);
                category.set(id, shortName, property->getText(property->m_columns[2], pos));
                if (category.m_longName.isEmpty())
                    category.m_longName = category.m_shortName;
                categoryList().append(category);
            } else {
                m_categoryPositions.reset(pos);
            }
        }
    }
    printCategoryList();
    CSPHSDARSTunerStub::notify(SDARS_NOTIFY_CATEGORY_LIST);
}

void CSDARSTunerPresCtrl::processResultVersionInfo(int error)
{
    CHBTrace trace(&traceProcessResultVersionInfo);
    m_debugTimer.stop();
    printRequestStatus(sProcessResultVersionInfoCurrentStatus, m_debugStatus);
    if (error == 0) {
        trace.info(sProcessResultVersionInfoNoErrorOccuredSelectionDone);
        CDebugCommandProperty *property = m_tuner->debugCommand();
        CSDARSVersionInfo info;
        unsigned char system = property->m_system.getValue();
        unsigned char genId = property->m_genId.getValue();
        unsigned char version = property->m_version.getValue();
        unsigned char majorRevision = property->m_majorRevision.getValue();
        unsigned char minorRevision = property->m_minorRevision.getValue();
        const CHBString &description = property->m_description.getValue();
        info.set(system, genId, version, majorRevision, minorRevision, description);
        versions().append(info);
        if (m_versionSystem >= 0 && m_versionSystem < 8) {
            ++m_versionSystem;
            trace.info(sProcessResultVersionInfoRequestingNextVersionInfo, (unsigned char)m_versionSystem);
            sendVersionRequest(m_versionSystem);
        } else {
            m_debugStatus = error;
            trace.info(sProcessResultVersionInfoAllVersionInfosHaveBeenRequested);
            printVersions();
            CSPHSDARSTunerEngineeringStub::notify(0xc0000003);
        }
    } else {
        m_versionSystem = 8;
        trace.warning(sProcessResultVersionInfoErrorOccuredSelectionFailedRequestingNo);
        m_debugStatus = 0;
        printVersions();
        CSPHSDARSTunerEngineeringStub::notify(0xc0000003);
    }
    printRequestStatus(sProcessResultVersionInfoNewStatus, m_debugStatus);
}
