/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"

extern const char sqlRootFolder[] __asm__("s_09604608");

void CPMMEMediaRecorderDMS::requestRootFolder(int isImporting, const int &source, const int &state, const long long entryID,
                                              const int &entryType, const unsigned &mediaType, int isRecursive)
{
    unsigned fileType = 0;
    if (isImporting && (source == 1 || (source == 2 && state == 1))) {
        CHBVariantListBuilder builder(5, 1);
        builder.append(CHBVariant64(entryType));
        builder.append(CHBVariant64(isRecursive));
        builder.append(CHBVariant64(mediaType));
        builder.append(CHBVariant64(1));
        builder.append(CHBVariant64(mediaType));
        CHBVariant64 arguments(builder.list());
        m_rootQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, CHBString(sqlRootFolder), 0, -1, 0, 0, &arguments, -1);
        return;
    }
    estimateRequiredSpace(entryID, entryType, mediaType, isRecursive, fileType);
}
