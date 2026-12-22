/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1ERK9CHBStringi=0x08328e10 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN18CPMMEFolderSelectsC1ERK9CHBStringS2_=0x087d6740 _ZTV18CPMMEFolderSelects=0x0962a1a4 */
#include "CPMMEFolderSelects.h"
extern const CHBTraceInfo traceCDDACreateTrackTemp __asm__("d_09cfa684");
extern const CHBTraceInfo tracePlaylistDataCreateTrackTemp __asm__("d_09cfa6dc");
extern const CHBTraceInfo tracePlaylistListCreateTrackTemp __asm__("d_09cfa730");
extern const CHBTraceInfo traceContentCreateTrackTemp __asm__("d_09cfa8c8");
extern const CHBTraceInfo traceNormalCreateTrackTemp __asm__("d_09cfa91c");
extern const char sFCdropTempReplace[] __asm__("s_09629d34");
extern const char sFCcreateTempReplace[] __asm__("s_09629d48");
extern const char sUsingFCinsertTrackTempCDDAReplace[] __asm__("s_09629d60");
extern const char sFCinsertTrackTempCDDAReplace[] __asm__("s_09629d88");
extern const char sUsingFCinsertFolderTempCDDAReplace[] __asm__("s_09629da8");
extern const char sFCinsertFolderTempCDDAReplace[] __asm__("s_09629dd0");
extern const char sMDMSFacadeWas0[] __asm__("s_09629df0");
extern const char sFolderpathSizeWas0[] __asm__("s_09629e04");
extern const char sFCdropTempReplace2[] __asm__("s_0962a3d8");
extern const char sFCcreateTempReplace2[] __asm__("s_0962a3ec");
extern const char sUsingFCinsertTrackTempPlaylistReplace[] __asm__("s_0962a404");
extern const char sFCinsertTrackTempPlaylistReplace[] __asm__("s_0962a430");
extern const char sMDMSFacadeWas1[] __asm__("s_0962a300");
extern const char sFolderpathSizeWas1[] __asm__("s_0962a39c");
extern const char sFCdropTempReplace3[] __asm__("s_0962a8b8");
extern const char sFCcreateTempReplace3[] __asm__("s_0962a8cc");
extern const char sUsingFCinsertFolderTempPlaylistReplace[] __asm__("s_0962a8e4");
extern const char sFCinsertFolderTempPlaylistReplace[] __asm__("s_0962a910");
extern const char sMDMSFacadeWas2[] __asm__("s_0962a80c");
extern const char sFolderpathSizeWas2[] __asm__("s_0962a7d8");
extern const char sFCdropTempReplace4[] __asm__("s_0962ba90");
extern const char sFCcreateTempReplace4[] __asm__("s_0962baa4");
extern const char sUsingFCinsertTrackTempContentFilterReplace[] __asm__("s_0962babc");
extern const char sFCinsertTrackTempContentFilterReplace[] __asm__("s_0962baec");
extern const char sFmt[] __asm__("s_0962bb14");
extern const char sFmt2[] __asm__("s_0962bb1c");
extern const char sUsingFCinsertFolderTempContentFilterReplace[] __asm__("s_0962bb20");
extern const char sFCinsertFolderTempContentFilterReplace[] __asm__("s_0962bb50");
extern const char sMDMSFacadeWas3[] __asm__("s_0962ba5c");
extern const char sFolderpathSizeWas3[] __asm__("s_0962bb7c");
extern const char sFCdropTempReplace5[] __asm__("s_0962bef4");
extern const char sFCcreateTempReplace5[] __asm__("s_0962bf08");
extern const char sUsingFCinsertTrackTempReplace[] __asm__("s_0962bf20");
extern const char sFCinsertTrackTempReplace[] __asm__("s_0962bf44");
extern const char sUsingFCinsertFolderTempReplace[] __asm__("s_0962bf60");
extern const char sFCinsertFolderTempReplace[] __asm__("s_0962bf84");
extern const char sMDMSFacadeWas4[] __asm__("s_0962be88");
extern const char sFolderpathSizeWas4[] __asm__("s_0962bebc");

void CHBVariantListBuilder::clear()
{
    if (m_list.data() != 0)
        m_list.get()->clear();
}

CPMMEFolderSelects::CPMMEFolderSelects(const CHBString &trackTable, const CHBString &folderTable)
    : m_4(0), m_trackTable(trackTable), m_folderTable(folderTable)
{
}

int CPMMEFolderSelectsCDDA::executeCreateTrackTemp()
{
    CHBTrace trace(&traceCDDACreateTrackTemp);
    int query = 0;
    if (m_folderPath.size() > 0) {
        if (m_dms != 0) {
            CHBString number;
            CHBVariant64 table;
            CHBString dropTemp(sFCdropTempReplace);
            table.set(m_folderTable, 0);
            m_dms->execute(m_listener, dropTemp, 0, &table, 1);
            table.set(m_trackTable, 0);
            m_dms->execute(m_listener, dropTemp, 0, &table, 1);
            CHBString createTemp(sFCcreateTempReplace);
            table.set(m_folderTable, 0);
            m_dms->execute(m_listener, createTemp, 0, &table, 1);
            table.set(m_trackTable, 0);
            m_dms->execute(m_listener, createTemp, 0, &table, 1);
            CHBVariantListBuilder builder(2, 2);
            builder.append(CHBVariant64(m_trackTable, 0));
            builder.append(CHBVariant64(m_folderPath.last().id));
            CHBVariant64 arguments(builder.list());
            trace.info(sUsingFCinsertTrackTempCDDAReplace);
            CHBString sql(sFCinsertTrackTempCDDAReplace);
            m_dms->execute(m_listener, sql, 0, &arguments, 1);
            builder.clear();
            builder.append(CHBVariant64(m_folderTable, 0));
            builder.append(CHBVariant64(m_folderPath.last().id));
            arguments = builder.list();
            trace.info(sUsingFCinsertFolderTempCDDAReplace);
            sql = sFCinsertFolderTempCDDAReplace;
            query = m_dms->execute(m_listener, sql, 0, &arguments, 1);
        } else {
            trace.error(sMDMSFacadeWas0);
        }
    } else {
        trace.error(sFolderpathSizeWas0);
    }
    return query;
}

int CPMMEFolderSelectsPlaylistData::executeCreateTrackTemp()
{
    int query = 0;
    CHBTrace trace(&tracePlaylistDataCreateTrackTemp);
    if (m_folderPath.size() > 0) {
        if (m_dms != 0) {
            CHBVariant64 table;
            CHBString dropTemp(sFCdropTempReplace2);
            table.set(m_folderTable, 0);
            m_dms->execute(m_listener, dropTemp, 0, &table, 1);
            table.set(m_trackTable, 0);
            m_dms->execute(m_listener, dropTemp, 0, &table, 1);
            CHBString createTemp(sFCcreateTempReplace2);
            table.set(m_folderTable, 0);
            m_dms->execute(m_listener, createTemp, 0, &table, 1);
            table.set(m_trackTable, 0);
            m_dms->execute(m_listener, createTemp, 0, &table, 1);
            trace.info(sUsingFCinsertTrackTempPlaylistReplace);
            CHBString sql(sFCinsertTrackTempPlaylistReplace);
            CHBVariantListBuilder builder(2, 1);
            builder.append(CHBVariant64(m_trackTable, 0));
            builder.append(CHBVariant64(m_folderPath.last().id));
            CHBVariant64 arguments(builder.list());
            query = m_dms->execute(m_listener, sql, 0, &arguments, 1);
        } else {
            trace.error(sMDMSFacadeWas1);
        }
    } else {
        trace.error(sFolderpathSizeWas1);
    }
    return query;
}

int CPMMEFolderSelectsPlaylistList::executeCreateTrackTemp()
{
    CHBTrace trace(&tracePlaylistListCreateTrackTemp);
    int query = 0;
    if (m_folderPath.size() > 0) {
        if (m_dms != 0) {
            CHBVariant64 table;
            CHBString dropTemp(sFCdropTempReplace3);
            table.set(m_folderTable, 0);
            m_dms->execute(m_listener, dropTemp, 0, &table, 1);
            table.set(m_trackTable, 0);
            m_dms->execute(m_listener, dropTemp, 0, &table, 1);
            CHBString createTemp(sFCcreateTempReplace3);
            table.set(m_folderTable, 0);
            m_dms->execute(m_listener, createTemp, 0, &table, 1);
            table.set(m_trackTable, 0);
            m_dms->execute(m_listener, createTemp, 0, &table, 1);
            trace.info(sUsingFCinsertFolderTempPlaylistReplace);
            CHBString sql(sFCinsertFolderTempPlaylistReplace);
            CHBVariantListBuilder builder(2, 1);
            builder.append(CHBVariant64(m_folderTable, 0));
            builder.append(CHBVariant64(m_source.mediaId));
            CHBVariant64 arguments(builder.list());
            query = m_dms->execute(m_listener, sql, 0, &arguments, 1);
        } else {
            trace.error(sMDMSFacadeWas2);
        }
    } else {
        trace.error(sFolderpathSizeWas2);
    }
    return query;
}

int CPMMEFolderSelectsContent::executeCreateTrackTemp()
{
    CHBTrace trace(&traceContentCreateTrackTemp);
    int query = 0;
    if (m_folderPath.size() > 0) {
        if (m_dms != 0) {
            CHBString number;
            CHBVariant64 table;
            CHBString dropTemp(sFCdropTempReplace4);
            table.set(m_folderTable, 0);
            m_dms->execute(m_listener, dropTemp, 0, &table, 1);
            table.set(m_trackTable, 0);
            m_dms->execute(m_listener, dropTemp, 0, &table, 1);
            CHBString createTemp(sFCcreateTempReplace4);
            table.set(m_folderTable, 0);
            m_dms->execute(m_listener, createTemp, 0, &table, 1);
            table.set(m_trackTable, 0);
            m_dms->execute(m_listener, createTemp, 0, &table, 1);
            CHBVariantListBuilder builder(4, 1);
            builder.append(CHBVariant64(m_trackTable, 0));
            builder.append(CHBVariant64(m_folderPath.last().id));
            builder.append(CHBVariant64(m_contentType));
            builder.append(CHBVariant64(m_4));
            CHBVariant64 arguments(builder.list());
            trace.info(sUsingFCinsertTrackTempContentFilterReplace);
            CHBString sql(sFCinsertTrackTempContentFilterReplace);
            m_dms->execute(m_listener, sql, 0, &arguments, 1);
            builder.clear();
            builder.append(CHBVariant64(m_folderTable, 0));
            number.format(sFmt, m_folderPath.last().id);
            builder.append(CHBVariant64(number, 0));
            number.format(sFmt2, m_contentType);
            builder.append(CHBVariant64(number, 0));
            number.format(sFmt, m_4);
            builder.append(CHBVariant64(number, 0));
            arguments = builder.list();
            trace.info(sUsingFCinsertFolderTempContentFilterReplace);
            sql = sFCinsertFolderTempContentFilterReplace;
            query = m_dms->execute(m_listener, sql, 0, &arguments, 1);
        } else {
            trace.error(sMDMSFacadeWas3);
        }
    } else {
        trace.error(sFolderpathSizeWas3);
    }
    return query;
}

int CPMMEFolderSelectsNormal::executeCreateTrackTemp()
{
    CHBTrace trace(&traceNormalCreateTrackTemp);
    int query = 0;
    if (m_folderPath.size() > 0) {
        if (m_dms != 0) {
            CHBString number;
            CHBVariant64 table;
            CHBString dropTemp(sFCdropTempReplace5);
            table.set(m_folderTable, 0);
            m_dms->execute(m_listener, dropTemp, 0, &table, 1);
            table.set(m_trackTable, 0);
            m_dms->execute(m_listener, dropTemp, 0, &table, 1);
            CHBString createTemp(sFCcreateTempReplace5);
            table.set(m_folderTable, 0);
            m_dms->execute(m_listener, createTemp, 0, &table, 1);
            table.set(m_trackTable, 0);
            m_dms->execute(m_listener, createTemp, 0, &table, 1);
            CHBVariantListBuilder builder(3, 2);
            builder.append(CHBVariant64(m_trackTable, 0));
            builder.append(CHBVariant64(m_folderPath.last().id));
            builder.append(CHBVariant64(m_4));
            CHBVariant64 arguments(builder.list());
            trace.info(sUsingFCinsertTrackTempReplace);
            CHBString sql(sFCinsertTrackTempReplace);
            m_dms->execute(m_listener, sql, 0, &arguments, 1);
            builder.clear();
            builder.append(CHBVariant64(m_folderTable, 0));
            builder.append(CHBVariant64(m_folderPath.last().id));
            builder.append(CHBVariant64(m_4));
            arguments = builder.list();
            trace.info(sUsingFCinsertFolderTempReplace);
            sql = sFCinsertFolderTempReplace;
            query = m_dms->execute(m_listener, sql, 0, &arguments, 1);
        } else {
            trace.error(sMDMSFacadeWas4);
        }
    } else {
        trace.error(sFolderpathSizeWas4);
    }
    return query;
}
