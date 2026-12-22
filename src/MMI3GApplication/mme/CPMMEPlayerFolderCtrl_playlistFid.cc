/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1ERK9CHBStringi=0x08328e10 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 */
#include "CPMMEPlayerFolderCtrl.h"

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

extern const CHBTraceInfo tracePlaylistFidByPath __asm__("d_09cf9dfc");
extern const char sPlaylistPathFormat[] __asm__("s_096119b4");
extern const char sPlaylistPathID[] __asm__("s_0960ffac");
extern const char sPlaylistFidByPath[] __asm__("s_096119c0");
extern const char sqlPlaylistFileByPath[] __asm__("s_096119f8");
extern const FolderQueryHandler playlistFidHandler __asm__("d_09611a1c");

void CPMMEPlayerFolderCtrl::requestPlaylistFidByPath(const CHBString &path)
{
    CHBTrace trace(&tracePlaylistFidByPath);
    long long fileID = 0;
    long long folderID = 0;
    CHBString text;
    scanText(path.c_str(), sPlaylistPathFormat, &folderID, &fileID);
    trace.info(sPlaylistFidByPath, folderID, fileID);
    CHBVariantListBuilder builder(3, 1);
    text.format(sPlaylistPathID, fileID);
    builder.append(CHBVariant64(text, 0));
    builder.append(CHBVariant64(m_medium.m_0[2]));
    text.format(sPlaylistPathID, folderID);
    builder.append(CHBVariant64(text, 0));
    CHBVariant64 arguments(builder.list());
    CHBString sql(sqlPlaylistFileByPath);
    m_modeCtrl.cancel(m_modeCtrl.m_fidQuery);
    m_modeCtrl.m_fidQuery = m_modeCtrl.select(playlistFidHandler, 8, -1, sql, 0, -1, 0, 0, &arguments, -1);
}
