/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"

extern const CHBTraceInfo traceSelectedFolders __asm__("d_09cf96d8");
extern const CHBTraceInfo tracePartialFolders __asm__("d_09cf96c0");
extern const CHBTraceInfo traceSelectedTracks __asm__("d_09cf96f0");
extern const char sNoFacade[] __asm__("s_09603e30");
extern const char sFolderCount[] __asm__("s_09604364");
extern const char sqlFolderCount[] __asm__("s_096043ac");
extern const char sqlTrackCount[] __asm__("s_096043d8");
extern const char sqlTrackCountOfKind[] __asm__("s_096043f8");

void CPMMEMediaRecorderDMS::requestSelectedFolderCount(const unsigned long long &folderID)
{
    CHBTrace trace(&traceSelectedFolders);
    if (m_dmsFacade) {
        int flags = 0;
        getSelectionFlags(flags, m_folderKind, 1);
        CHBVariantListBuilder builder(3, 1);
        builder.append(CHBVariant64(folderID));
        builder.append(CHBVariant64(flags));
        builder.append(CHBVariant64(flags));
        CHBVariant64 arguments(builder.list());
        trace.info(sFolderCount, folderID, flags);
        m_selectedFolderQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, CHBString(sqlFolderCount), 0, -1, 0, 0,
                                                       &arguments, -1);
    } else {
        trace.error(sNoFacade);
    }
}

void CPMMEMediaRecorderDMS::requestPartialFolderCount(const unsigned long long &folderID)
{
    CHBTrace trace(&tracePartialFolders);
    if (m_dmsFacade) {
        int flags = 0;
        getSelectionFlags(flags, m_folderKind, 2);
        CHBVariantListBuilder builder(3, 1);
        builder.append(CHBVariant64(folderID));
        builder.append(CHBVariant64(flags));
        builder.append(CHBVariant64(flags));
        CHBVariant64 arguments(builder.list());
        trace.info(sFolderCount, folderID, flags);
        m_partialFolderQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, CHBString(sqlFolderCount), 0, -1, 0, 0,
                                                       &arguments, -1);
    } else {
        trace.error(sNoFacade);
    }
}

void CPMMEMediaRecorderDMS::requestSelectedTrackCount(const unsigned long long &folderID)
{
    CHBTrace trace(&traceSelectedTracks);
    if (m_dmsFacade) {
        if (m_folderKind == 0) {
            CHBVariant64 arguments(folderID);
            m_trackQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, CHBString(sqlTrackCount), 0, -1, 0, 0,
                                                    &arguments, -1);
        } else {
            CHBVariantListBuilder builder(2, 1);
            builder.append(CHBVariant64(folderID));
            builder.append(CHBVariant64((unsigned)m_folderKind));
            CHBVariant64 arguments(builder.list());
            m_trackQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, CHBString(sqlTrackCountOfKind), 0, -1, 0,
                                                    0, &arguments, -1);
        }
    } else {
        trace.error(sNoFacade);
    }
}
