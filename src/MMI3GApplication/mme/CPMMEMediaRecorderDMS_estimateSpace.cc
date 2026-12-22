/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"

extern const CHBTraceInfo traceEstimateSpace __asm__("d_09cf9768");
extern const char sEstimateSpace[] __asm__("s_0960451c");
extern const char sNoFacade[] __asm__("s_09603e30");
extern const char fmtText[] __asm__("s_09604554");
extern const char sqlSubFolderSize[] __asm__("s_09604558");
extern const char sqlSubFolderTypeSize[] __asm__("s_0960456c");
extern const char sqlFolderSize[] __asm__("s_09604584");
extern const char sqlFolderTypeSize[] __asm__("s_09604594");
extern const char sqlFileSize[] __asm__("s_096045a8");
extern const char sqlPlaylistSize[] __asm__("s_096045b8");
extern const char sWrongType[] __asm__("s_096045cc");

void CPMMEMediaRecorderDMS::estimateRequiredSpace(long long entryID, const int &entryType,
                                                  const unsigned &mediaType, int isRecursive, const unsigned &fileType)
{
    CHBTrace trace(&traceEstimateSpace);
    trace.info(sEstimateSpace);
    m_trackCount = 0;
    int valid = 1;
    if (m_dmsFacade) {
        CHBString sql;
        CHBVariant64 arguments;
        if ((entryType == 4 || entryType == 7 || entryType == 8 || entryType == 9 || entryType == 11) != 0) {
            if (isRecursive) {
                if (fileType == 0) {
                    sql.format(fmtText, sqlSubFolderSize);
                    CHBVariantListBuilder builder(2, 1);
                    builder.append(CHBVariant64(entryID));
                    builder.append(CHBVariant64(mediaType));
                    arguments = CHBVariant64(builder.list());
                } else {
                    sql.format(fmtText, sqlSubFolderTypeSize);
                    CHBVariantListBuilder builder(3, 1);
                    builder.append(CHBVariant64(entryID));
                    builder.append(CHBVariant64(mediaType));
                    builder.append(CHBVariant64(fileType));
                    arguments = CHBVariant64(builder.list());
                }
            } else {
                if (fileType == 0) {
                    arguments = CHBVariant64(entryID);
                    sql.format(fmtText, sqlFolderSize);
                } else {
                    sql.format(fmtText, sqlFolderTypeSize);
                    CHBVariantListBuilder builder(2, 1);
                    builder.append(CHBVariant64(entryID));
                    builder.append(CHBVariant64(fileType));
                    arguments = CHBVariant64(builder.list());
                }
            }
        } else {
            arguments = CHBVariant64(entryID);
            if ((entryType == 1 || entryType == 2 || entryType == 3 || entryType == 10) != 0) {
                sql.format(fmtText, sqlFileSize);
            } else if (entryType == 5) {
                sql.format(fmtText, sqlPlaylistSize);
            } else {
                valid = 0;
                trace.error(sWrongType, (long long)(unsigned)entryType);
            }
        }
        if (valid)
            m_spaceQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, sql, 0, -1, 0, 0, &arguments, -1);
    } else {
        valid = 0;
        trace.error(sNoFacade);
    }
    if (!valid)
        m_presCtrl->updateFolderEmpty(int(valid));
}
