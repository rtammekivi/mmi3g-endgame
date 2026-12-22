/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPMMEPlayerFolderCtrl.h"

void replaceArgument(const CHBString &argument, const CHBString &value, CHBString &sql) __asm__("FUN_0879cd70");

extern const CHBTraceInfo traceBuildSelect __asm__("d_09cfa138");
extern const char sqlDefaultSelect[] __asm__("s_0960fe58");
extern const char sBuildSelectMode[] __asm__("s_0960fef0");
extern const char sUnsupportedMode[] __asm__("s_0960ff30");
extern const char sBuildSelectEmpty[] __asm__("s_0960fe54");
extern const char sFormatInt[] __asm__("s_0960ff58");
extern const char sFormatID[] __asm__("s_0960ff60");
extern const char sArgumentMedium[] __asm__("s_0960ff5c");
extern const char sArgumentFolder[] __asm__("s_0960ff68");
extern const char sArgumentDevice[] __asm__("s_0960ff6c");
extern const char sArgumentEntry[] __asm__("s_0960ff70");
extern const char sArgumentType[] __asm__("s_0960ff74");

void CPMMEPlayerFolderCtrl::buildSelect(const int &mode, const unsigned long long &entryID,
                                        const unsigned long long &folderID, const CHBString &device, int unused,
                                        const unsigned long long &contentType, CHBString &sql)
{
    CHBTrace trace(&traceBuildSelect);
    sql = sqlDefaultSelect;
    trace.info(sBuildSelectMode, mode, folderID, contentType);
    if (mode < m_rowCache.m_tracksessions.count && mode >= 0) {
        if (m_responses->contentFilter() == 0) {
            if (m_playlistMode == 0) {
                sql = m_rowCache.m_tracksessions.data[mode].folderSql;
            } else {
                sql = m_rowCache.m_tracksessions.data[mode].playlistSql;
            }
        } else {
            if (m_playlistMode == 0) {
                sql = m_rowCache.m_tracksessions.data[mode].contentSql;
            } else {
                sql = m_rowCache.m_tracksessions.data[mode].playlistSql;
            }
        }
    } else {
        trace.warning(sUnsupportedMode);
    }
    CHBString value(sBuildSelectEmpty);
    value.format(sFormatInt, m_medium.m_0[2]);
    replaceArgument(CHBString(sArgumentMedium), value, sql);
    value.format(sFormatID, folderID);
    replaceArgument(CHBString(sArgumentFolder), value, sql);
    replaceArgument(CHBString(sArgumentDevice), device, sql);
    value.format(sFormatID, entryID);
    replaceArgument(CHBString(sArgumentEntry), value, sql);
    value.format(sFormatID, contentType);
    replaceArgument(CHBString(sArgumentType), value, sql);
}
