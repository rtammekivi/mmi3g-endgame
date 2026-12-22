/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN19CNavDestinationListC1Ev=0x08131134 _ZN19CNavDestinationListD1Ev=0x081310c0 _ZN17CNavRouteDataListC1Ev=0x08156f44 _ZN17CNavRouteDataListD1Ev=0x08153bc4 _ZN13CHBFileStreamC1ERK9CHBStringNS_4ModeE=0x085a1a7c _ZN13CHBFileStreamD1Ev=0x085a1c4c */
#include "CImportExportFSM.h"

extern const CHBTraceInfo traceImportExportAh __asm__("d_09ce13f0");
extern const CHBString lastDestinationsHeader __asm__("d_09ce13e0");
extern const CHBString memoryToursHeader __asm__("d_09ce13dc");
extern const CHBString persistentRouteHeader __asm__("d_09ce13d8");
extern const char sSetPersistentRoute[] __asm__("s_0957687c");
extern const char sSaveToFile[] __asm__("s_095768d0");
extern const char sSaveOpenFailed[] __asm__("s_095768f8");
extern const char sReadFromFile[] __asm__("s_09576930");
extern const char sByteCountMismatch[] __asm__("s_09576958");
extern const char sHeaderOrCountMismatch[] __asm__("s_095769a0");
extern const char sHeaderNotFound[] __asm__("s_09576a04");
extern const char sReadOpenFailed[] __asm__("s_09576a40");

void ImportExportAh::setPersistentRoute(const CNavRouteDataList &routes, const int &status)
{
    CHBTrace trace(&traceImportExportAh);
    if (trace.isEnabled(64))
        trace.debug(sSetPersistentRoute, status);
    if (status) {
        CNavRouteRecord record;
        if (routes.m_count > 0) {
            record.setRoute(routes[0].m_route);
            m_ctrl->updateRmPersistentRoute(record);
            m_listener->m_routeMemoryProxy->requestRmPersistentRouteSet(m_listener->routeMemoryListener(), routes);
        } else {
            setStatus(0);
        }
    }
}

void ImportExportAh::saveToFile(const CHBString &fileName, const CNavDestinationList &lastDestinations,
                                const CNavRouteDataList &memoryTours, const CNavRouteDataList &persistentRoute)
{
    CHBTrace trace(&traceImportExportAh);
    if (trace.isEnabled(64))
        trace.debug(sSaveToFile, fileName.c_str());
    CHBFileStream stream(fileName, CHBFileStream::WRITE_TEXT);
    if (stream.isOpen()) {
        stream << lastDestinationsHeader;
        lastDestinations.write(stream);
        stream << stream.getWrittenBytes();
        stream << memoryToursHeader;
        memoryTours.write(stream);
        stream << stream.getWrittenBytes();
        stream << persistentRouteHeader;
        persistentRoute.write(stream);
        stream << stream.getWrittenBytes();
        setStatus(1);
    } else {
        setStatus(0);
        if (trace.isEnabled(2))
            trace.critical(sSaveOpenFailed, fileName.c_str());
    }
}

void ImportExportAh::readFromFile(const CHBString &fileName)
{
    CHBTrace trace(&traceImportExportAh);
    if (trace.isEnabled(64))
        trace.debug(sReadFromFile, fileName.c_str());
    CHBFileStream stream(fileName, CHBFileStream::READ_TEXT);
    if (stream.isOpen()) {
        CHBString header;
        CNavDestinationList lastDestinations;
        CNavRouteDataList memoryTours;
        CNavRouteDataList persistentRoute;
        unsigned expectedBytes;
        stream >> header;
        if (header == lastDestinationsHeader) {
            lastDestinations.read(stream);
            unsigned doneBytes = stream.getReadBytes();
            stream >> expectedBytes;
            m_fsm->m_lastDestinations = lastDestinations;
            stream >> header;
            if (header == memoryToursHeader && doneBytes == expectedBytes) {
                memoryTours.read(stream);
                doneBytes = stream.getReadBytes();
                stream >> expectedBytes;
                m_fsm->m_memoryTours = memoryTours;
                stream >> header;
                if (header == persistentRouteHeader && doneBytes == expectedBytes) {
                    persistentRoute.read(stream);
                    doneBytes = stream.getReadBytes();
                    stream >> expectedBytes;
                    m_fsm->m_persistentRoute = persistentRoute;
                    if (doneBytes == expectedBytes) {
                        setStatus(1);
                    } else {
                        setStatus(0);
                        if (trace.isEnabled(2))
                            trace.critical(sByteCountMismatch, doneBytes, expectedBytes);
                    }
                } else {
                    setStatus(0);
                    if (trace.isEnabled(2))
                        trace.critical(sHeaderOrCountMismatch, persistentRouteHeader.c_str(), doneBytes, expectedBytes);
                }
            } else {
                setStatus(0);
                if (trace.isEnabled(2))
                    trace.critical(sHeaderOrCountMismatch, memoryToursHeader.c_str(), doneBytes, expectedBytes);
            }
        } else {
            setStatus(0);
            if (trace.isEnabled(2))
                trace.critical(sHeaderNotFound, lastDestinationsHeader.c_str());
        }
    } else {
        setStatus(0);
        if (trace.isEnabled(2))
            trace.critical(sReadOpenFailed, fileName.c_str());
    }
}
