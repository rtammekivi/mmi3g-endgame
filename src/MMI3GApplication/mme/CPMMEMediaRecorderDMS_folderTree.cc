/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"

extern const CHBTraceInfo traceFolderTree __asm__("d_09cf9738");
extern const char sNoFacade[] __asm__("s_09603e30");
extern const char textSelecting[] __asm__("s_09604464");
extern const char textDeselecting[] __asm__("s_09604470");
extern const char sFolderTree[] __asm__("s_0960447c");
extern const char sSql[] __asm__("s_096044d0");
extern const char sqlCopyFolders[] __asm__("s_096044f8");

const char *entryTypeName(int type) __asm__("FUN_09077b74");

void CPMMEMediaRecorderDMS::selectFolderTree(const unsigned long long &folderID, const unsigned &mediaType,
                                             int isSelected, const int &kind)
{
    CHBTrace trace(&traceFolderTree);
    if (m_dmsFacade) {
        int clearFlag = -1;
        getSelectionFlags(clearFlag, kind, 0);
        int selectionFlag = 0;
        getSelectionFlags(selectionFlag, kind, toFlag(isSelected));
        CHBVariantListBuilder builder(5, 1);
        builder.append(CHBVariant64(clearFlag));
        builder.append(CHBVariant64(selectionFlag));
        builder.append(CHBVariant64((unsigned)kind));
        builder.append(CHBVariant64(folderID));
        builder.append(CHBVariant64(mediaType));
        CHBVariant64 arguments(builder.list());
        trace.info(sFolderTree, isSelected ? textSelecting : textDeselecting, folderID, clearFlag, selectionFlag,
                   entryTypeName(kind));
        trace.info(sSql);
        m_dmsFacade->execute((CMediaDMSListener *)this, CHBString(sqlCopyFolders), 0, &arguments, 1);
    } else {
        trace.error(sNoFacade);
    }
}
