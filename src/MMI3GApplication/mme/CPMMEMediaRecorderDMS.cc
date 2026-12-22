/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI15SRecorderFolderEvPT_PKS1_i=0x087a6d3c _ZN7CHBListI15SRecorderFolderE7reserveEi=0x087a6db8 */
#include "CHBList.h"
#include "CPMMEMediaRecorderDMS.h"

extern const CHBTraceInfo traceFolderCount __asm__("d_09cf9708");
extern const CHBTraceInfo traceFolderFlag __asm__("d_09cf9774");
extern const char sUpdateFolderFlag[] __asm__("s_09604628");
extern const char sqlInsertCopyFolder[] __asm__("s_09604654");
extern const char sMarkingFolder[] __asm__("s_09604674");
extern const char sSelectionFlags[] __asm__("s_096046a0");
extern const char sNoFacade[] __asm__("s_09603e30");
extern const char sqlFolderCount[] __asm__("s_096042a8");

void CPMMEMediaRecorderDMS::getFolderBits(const unsigned &bits, const int &kind, unsigned &value)
{
    int index = -1;
    if (kind == 0) {
        value = bits & 15;
    } else {
        for (int i = 0; i < m_folders.size(); i++) {
            if (kind == m_folders[i].kind) {
                index = i;
                break;
            }
        }
        value = 0;
        int valid = index != -1 && index < 8;
        if (valid)
            value = (bits >> (index * 4)) & 15;
    }
}

void CPMMEMediaRecorderDMS::requestFolderCount(const unsigned long long &folderID)
{
    CHBTrace trace(&traceFolderCount);
    if (folderID != 0) {
        if (m_dmsFacade) {
            m_folderID = folderID;
            CHBVariant64 arguments(folderID);
            m_countQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, CHBString(sqlFolderCount), 0, -1, 0, 0,
                                                    &arguments, -1);
        } else {
            trace.error(sNoFacade);
            m_presCtrl->updateFolderEmpty(0);
        }
    } else {
        updateTrackCount(hasTracks(), m_totalCount);
    }
}

void CPMMEMediaRecorderDMS::updateFolderFlag(const long long &folderID, const int &, const int &selected)
{
    CHBTrace trace(&traceFolderFlag);
    trace.info(sUpdateFolderFlag);
    if (m_dmsFacade) {
        trace.info(sqlInsertCopyFolder);
        trace.info(sMarkingFolder, folderID, selected);
        if (selected == 1)
            m_trackCount = 1;
        m_totalCount = selected;
        int clearFlag = -1;
        getSelectionFlags(clearFlag, m_folderKind, 0);
        int selectionFlag = 0;
        getSelectionFlags(selectionFlag, m_folderKind, int(selected));
        trace.info(sSelectionFlags, clearFlag, selectionFlag, m_folderKind);
        CHBVariantListBuilder builder(4, 1);
        builder.append(CHBVariant64(clearFlag));
        builder.append(CHBVariant64(selectionFlag));
        builder.append(CHBVariant64(m_folderKind));
        builder.append(CHBVariant64(folderID));
        CHBVariant64 arguments(builder.list());
        m_dmsFacade->execute((CMediaDMSListener *)this, CHBString(sqlInsertCopyFolder), 0, &arguments, 1);
    } else {
        trace.error(sNoFacade);
    }
}

template void CHBList<SRecorderFolder>::reserve(int n);
